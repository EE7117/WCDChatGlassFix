"""Location menu teardown and crash prevention.
Optional inputs in order: 275 menu trace, LoadControl log, llvm-objdump --macho -d of its dylib.
"""
from pathlib import Path
import re, sys

root=Path(__file__).resolve().parents[1]
def read(name):return (root/name).read_text()
main=read('Tweak.m')
s=read('WCDPlusLocation259.inc')
tap=read('WCDPlusTap275.inc')
flow=read('.github/workflows/build.yml')
assert 'WCDGlass117 0.5.341 diagnostic' in main
source=main+'\n'+'\n'.join(file.read_text() for file in root.glob('WCD*.inc'))
for key in ('UIUpdateLink','setRequiresContinuousUpdates:','glyphLink275','beforeCATransactionCommit'):
    assert key not in source and key in flow,key
# The tap-specific clock has been retired; the shared curve is tested in location277.
assert 'plusTapExit276' not in s+tap and 'plusRevealTime276' not in s+tap
assert s.index('self.backs=nil;')<s.index('removeAnimationForKey:plusExit274')
assert 'if(!NSThread.isMainThread||!self.backs)return;' in s

print('PASS 276 location menu teardown and crash exclusion')

assert len(sys.argv)<=4
if len(sys.argv)>1:
    menu=Path(sys.argv[1]).read_text()
    assert menu.startswith('WCDGlass117 0.5.275 diagnostic')
    assert 'location275 taps=4 adopted=4 aborted=0 reveals=4' in menu and 'hideMs=75.8' in menu
    print('PASS 275 menu trace')
if len(sys.argv)>2:
    crash=Path(sys.argv[2]).read_text()
    assert 'signal=SIGTRAP' in crash and 'culprit=WCDGlass117-0.5.275-50580653717-1' in crash
    frames=re.findall(r'^\d+ +WCDGlass117.*? (0x[0-9a-f]+) (\w+) \+ (\d+)',crash,re.M)
    assert [row[1] for row in frames]==['nativeReveal264','prepareDeclared265','nativeStage265','barLayout']
    print('PASS historical SIGTRAP stack')
if len(sys.argv)>3:
    asm=Path(sys.argv[3]).read_text()
    slides=set()
    target='setRequiresContinuousUpdates:'
    for addr,name,offset in frames:
        symbol=int(re.search(r'^_'+name+r':\n +([0-9a-f]+):',asm,re.M)[1],16)
        resume=symbol+int(offset)
        slides.add(int(addr,16)-resume)
        call=re.search(f'^ +{resume-4:x}:.*',asm,re.M)[0]
        assert target in call,call
        target=name
    assert len(slides)==1
    print('PASS 275 trace and four call sites checked against the exact arm64 release')
