"""Build the actual header used in the dylib and check its UIKit wiring."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

root = Path(__file__).resolve().parents[1]
with TemporaryDirectory() as td:
    exe = Path(td) / "snow"
    subprocess.run(["cc", "-std=c11", "-Wall", "-Wextra", "-Werror", "-O2",
                    str(root/"tests/snow291.c"), "-lm", "-o", str(exe)], check=True)
    subprocess.run([exe], check=True)

def read(name):
    return (root/name).read_text()

source = read("Tweak.m")
manager = read("WCDSnow291.inc")
layout = read("WCDSnowLayout.inc")
renderer = read("WCDSnowRenderer.inc")
settings = read("WCDSnowSettings.inc")
parts = layout + renderer + manager + settings
for token in ["NSClassFromString", "method_setImplementation", "addGestureRecognizer",
              "UITouch", "hitTest:", "CAEmitterLayer", "dispatch_after", "NSTimer",
              "makeKeyWindow", "makeKeyAndVisible", "bringSubviewToFront:", "valueForKey:"]:
    assert token not in parts, token
for token in ["self.userInteractionEnabled=NO", "self.accessibilityElementsHidden=YES",
              "wsAdvance(", "wsGeometry(", "wsSnowPath291(", "wsDiscover291(", "free(_world)"]:
    assert token in renderer
assert "wsReadRect291" in layout and "presentationLayer" in layout and "wsItemRow291" in layout
assert manager.count("displayLinkWithTarget:")==1 and manager.count("startDeviceMotionUpdates]")==1
for token in ["stopDeviceMotionUpdates", "invalidate]", "weak) WCDSnowManager291 *owner",
              "UIAccessibilityIsReduceMotionEnabled", "UISceneDidDisconnectNotification",
              "UISceneWillDeactivateNotification", "UIApplicationDidEnterBackgroundNotification",
              "lowPowerModeEnabled", "NSProcessInfoThermalStateSerious", "setDisableActions:YES",
              "wsLoad291()", "userAcceleration", "wsLateral("]:
    assert token in manager
assert "wsBootstrap291();" in source and "@(SnowRow291)" in source
assert "WCDGlassSettings176Snow291 alloc" in source and "wsSave291(wsDefaults())" in settings
assert "#if DEBUG" in renderer and "#if DEBUG" in settings
for target in ["build-ios.sh", ".github/workflows/build.yml"]:
    assert "-framework CoreMotion" in read(target)
print("PASS snow release wiring, public layout, motion, lifecycle and settings checks")
