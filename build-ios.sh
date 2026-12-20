#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
if ! command -v xcrun >/dev/null; then
    echo "未找到 xcrun，构建需要 macOS、Xcode 和 iPhoneOS SDK。" >&2
    exit 1
fi
SDK="$(xcrun --sdk iphoneos --show-sdk-path)"
mkdir -p dist
xcrun --sdk iphoneos clang \
    -arch arm64 -isysroot "$SDK" -miphoneos-version-min=15.0 \
    -dynamiclib -fobjc-arc -O2 \
    -framework CoreMotion -framework AVFoundation -framework Foundation -framework UIKit -framework QuartzCore \
    -framework CoreGraphics -framework CoreText -framework UniformTypeIdentifiers \
    -Wl,-install_name,@rpath/WCDGlass117.dylib \
    Tweak.m -o dist/WCDGlass117.dylib
xcrun lipo -verify_arch arm64 dist/WCDGlass117.dylib
file dist/WCDGlass117.dylib
