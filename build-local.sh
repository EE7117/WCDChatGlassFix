#!/usr/bin/env bash
# Codex 的本地 arm64 交付。默认并行跑版本门禁和指定回归，不上传、不签名、不覆盖旧包。
set -euo pipefail
cd "$(dirname "$0")"
root=$PWD
sdk=${WCD_SDK:-/tmp/wcd524-build/sdk-source/iPhoneOS18.5.sdk}
llvm=${WCD_LLVM:-/tmp/wcd524-build/llvm/usr/lib}
runtime=${WCD_RUNTIME:-$root/../331/os_version_check.c}
out=${WCD_OUT:-/workspace}
export PATH="$llvm/llvm-19/bin:$PATH" LD_LIBRARY_PATH="$llvm/x86_64-linux-gnu:${LD_LIBRARY_PATH:-}"
test -d "$sdk" && test -d "$out" || { echo '请检查 SDK 和输出目录' >&2; exit 1; }
echo "388bff44b6342bd6644e1df0fcfab2a96fc24b902a9a655f430ea7afa9aa1bb4  $runtime" | sha256sum -c -
rev=$(git rev-parse HEAD)
git diff --exit-code --quiet "$rev" -- || { echo '有未提交的修改，停止打包' >&2; exit 1; }
work=$(mktemp -d /dev/shm/wcd-build.XXXXXXXX)
trap 'rm -rf -- "$work"' EXIT
export TMPDIR="$work"
git archive "$rev" | tar -x -C "$work"
cd "$work"
version=$(sed -nE 's/.*WCDGlass117 ([0-9]+\.[0-9]+\.[0-9]+) diagnostic.*/\1/p' Tweak.m)
[[ $version =~ ^[0-9]+\.[0-9]+\.[0-9]+$ ]] || exit 1
file=WCDGlass117-$version
name=$file-${rev:0:10}-local
mkdir -p dist
echo "开始 $name"
compile_local() {
    local flags=(-isysroot "$sdk" -target arm64-apple-ios15.0 -O2)
    clang "${flags[@]}" -fvisibility=hidden -c "$runtime" -o runtime.o
    clang "${flags[@]}" -fobjc-arc -c Tweak.m -o Tweak.o
    ld64.lld -arch arm64 -platform_version ios 15.0 18.5 -syslibroot "$sdk" -dylib -no_adhoc_codesign \
      -o "dist/$file.dylib" Tweak.o runtime.o -lSystem -lobjc -framework CoreMotion -framework AVFoundation \
      -framework Foundation -framework UIKit -framework QuartzCore -framework CoreGraphics -framework CoreText \
      -framework UniformTypeIdentifiers -install_name @rpath/WCDChatGlassFix.dylib
}
check_local() {
    python3 -IB tests/build284.py
    for t in "$@"; do
        case "$t" in
            tests/build284.py) continue ;;
            tests/*.py) python3 -IB "$t" ;;
            tests/*.c) cc -std=c11 -O2 "$t" -lm -o unit && ./unit || return 1 ;;
            *) echo "未知测试 $t" >&2; return 1 ;;
        esac
    done
}
compile_local & build=$!
check_local "$@" & checks=$!
result=0
wait "$checks" || result=1
wait "$build" || result=1
if ((result)); then exit 1; fi
strings "dist/$file.dylib" >dist/strings.txt
flow=.github/workflows/build.yml
grep -Fq "test \"\$versions\" = 'WCDGlass117 $version diagnostic'" "$flow"
sed -n '/^          grep -F /,/^          rm dist\/strings.txt/p' "$flow" >gate.sh
grep -q '^          rm dist/strings.txt' gate.sh
bash -euo pipefail gate.sh >markers.log
python3 - "$file" "$version" <<'PY'
import re,struct,sys,zipfile
from pathlib import Path
name,version=sys.argv[1:]
binary=Path('dist',name+'.dylib')
data=binary.read_bytes()
magic,arch,_,kind,n,_,flags=struct.unpack_from('<7I',data)
if (magic,arch,kind)!=(0xfeedfacf,0x100000c,6) or not flags&1:
    sys.exit('arm64 Mach-O 检查失败')
if re.findall(rb'WCDGlass117 ([0-9.]+) diagnostic',data)!=[version.encode()]:
    sys.exit('插件内部版本号不唯一或与源码不符')
offset=32
platform=install=False
for _ in range(n):
    cmd,size=struct.unpack_from('<II',data,offset)
    if cmd==0x32: platform=struct.unpack_from('<II',data,offset+8)==(2,15<<16)
    if cmd==13: install=data[offset+24:offset+size].split(b'\0')[0]==b'@rpath/WCDChatGlassFix.dylib'
    offset+=size
if not platform or not install: sys.exit('部署版本或安装名不符')
with zipfile.ZipFile('dist/local.zip','w',zipfile.ZIP_DEFLATED,compresslevel=3) as z:
    z.write(binary,binary.name)
with zipfile.ZipFile('dist/local.zip') as z:
    if z.namelist()!=[binary.name] or z.read(binary.name)!=data: sys.exit('压缩包回读失败')
PY
cd "$root"
test "$rev" = "$(git rev-parse HEAD)"
git diff --exit-code --quiet "$rev" --
for ext in dylib zip; do
    src="$work/dist/$file.dylib"
    if [[ $ext == zip ]]; then src="$work/dist/local.zip"; fi
    dst="$out/$name.$ext"
    if [[ -e $dst ]]; then
        if [[ $ext == zip ]]; then unzip -p "$dst" "$file.dylib" | cmp - "$work/dist/$file.dylib"
        else cmp "$src" "$dst"; fi
    else
        install -m 644 "$src" "$dst"
    fi
    sha256sum "$dst"
done
echo "已校验 arm64、内部版本、安装名和 ZIP。耗时 ${SECONDS} 秒。"
