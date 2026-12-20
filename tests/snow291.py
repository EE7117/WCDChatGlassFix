"""Build the actual header used in the dylib and check its UIKit wiring."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

root = Path(__file__).resolve().parents[1]
with TemporaryDirectory() as td:
    for name in ("snow291", "snow292", "snow293"):
        exe = Path(td) / name
        subprocess.run(["cc", "-std=c11", "-Wall", "-Wextra", "-Werror", "-O2",
                        str(root/"tests"/(name+".c")), "-lm", "-o", str(exe)], check=True)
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
assert "wcgRegisteredEffects548()" in layout and "wsRememberNav292(nav,self)" in source
assert "wsRememberButton292(button,radius)" in read("WCDPreferences.inc")
assert "titleAnchors288.keyEnumerator" in layout and "wsSameRim292" in layout
assert "wsPredict292(" in renderer and "CAKeyframeAnimation" in renderer
assert "!_transit&&now>=_nextDiscovery" in renderer and "if(_transit&&dt<1./30" in renderer
assert "transitionCoordinator.isAnimated" in manager and "snow292 extra=" in manager
assert "snow292.c" in read(".github/workflows/build.yml")
assert "wsDust(" not in renderer+manager+layout
assert "if(!s->visible||!s->loaded)continue" in renderer
assert "wsClear293(" in renderer and "[v clearSnow]" in manager
assert "wsChat293(nav.topViewController" in layout and "wsTools293(" in layout
assert "wsComposer293(" in layout and "chatInputBar293(page)" in layout
assert "snow.page" not in renderer and "trackingOnly:YES" in renderer
assert "UIKeyboardWillChangeFrameNotification" in manager
assert "snow293 hits=" in manager and "snow293.c" in read(".github/workflows/build.yml")
print("PASS snow release wiring, public layout, motion, lifecycle and settings checks")
