"""Build the actual header used in the dylib and check its UIKit wiring."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

root = Path(__file__).resolve().parents[1]
with TemporaryDirectory() as td:
    for name in ("snow291", "snow292", "snow293", "snow294", "snow295", "snow296", "weather297", "rain298"):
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
parts = layout + renderer + manager + read("WCDSnowScope313.inc") + read("WCDSnowReturn325.inc") + read("WCDSnowArrival327.inc") + settings + read("WCDRainRenderer297.inc")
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
assert "if(_transit&&dt<1./30" in renderer
update=renderer[renderer.index("- (void)updateSurfaces:"):renderer.index("- (void)placeSnow:")]
assert update.index("||_transit)return") < update.index("[self discover:now]")
assert "context.isAnimated" in manager and "snow292 extra=" in manager
assert "snow292.c" in read(".github/workflows/build.yml")
assert "wsDust(" not in renderer+manager+layout
assert "if(!s->visible)continue" in renderer and "if(!wsHasCap297(s)){" in renderer
assert "wsWeather297(_world,config.weather)" in renderer and "removeAllAnimations" in renderer
assert 'stored[@"weather"]' in manager and '@"weather":@(c.weather)' in manager
assert 'wsKey291=@"WCDGlass117.Snow.v1"' in manager and "applyWeather:wsOptions291" in manager
assert 'UISegmentedControl' in settings and '@[@"雪天",@"雨天",@"雨雪"]' in settings
assert 'weather297 mode=' in manager and "weather297.c" in read(".github/workflows/build.yml")
assert '天气特效 圣诞飘雪' in source and 'wsNames297()' in source
assert "wsClear293(" in renderer and "[self clearSnow]" in renderer and "[v applyWeather:c]" in manager
assert "wsChat293(nav.topViewController" in layout and "wsTools293(" in layout
assert "wsComposer293(" in layout and "chatInputBar293(page)" in layout
assert "snow.page" not in renderer and "wsExitClip294(from,to,self,canvas,&_lastSpan)" in renderer
assert "wsFront313(base,root,nav)" in manager and "[view transition:context page:front]" in manager
assert manager.index("[view transition:context") < manager.index("[view render:now")
transition=renderer[renderer.index("- (void)transition:",renderer.index("@implementation WCDSnowOverlay291")):renderer.index("- (void)clearSnow {")]
assert "waterLayers:k" in renderer and "wsPaintWater297(" in renderer and "wsHasCap297(s)" in transition
assert transition.index("surfaces[k].visible=false") < transition.index("CGRectIntersection(clip,exposed)") < transition.index("[self alignCap:")
assert "changed=_hasPage&&(_crossed||page!=_page||_body313!=page.viewIfLoaded)" in transition and "wsLeavePage294(_world)" in transition
assert "[self hideDeposits]" in transition and "_faces[k]=nil" in transition
assert "_items=nil" in transition and "wsClear293(" not in transition and "_resetFlights" not in transition
assert "wsStack294" in layout and "wsExposed294" in layout
assert layout.index("if(wsInputGroup294(") < layout.index("int role=wsComposer293(")
assert "if(button&&v!=bar)return" not in layout and "wsRow294(boxes" in layout
assert "snow294 swaps=" in manager and "snow294.c" in read(".github/workflows/build.yml")
assert "UIKeyboardWillChangeFrameNotification" in manager
assert "snow296 emoji=" in manager and "snow296.c" in read(".github/workflows/build.yml")
assert "parts[3]=boxes[row.emoji]" in layout and "targets.count==4?4:3" in layout
assert layout.index("if(shortField)return NO") < layout.index("if(wsBottom295(size.width")
assert "content.layer.cornerRadius,view.layer.cornerRadius" in layout and "surface.role=WS296_BOARD" in layout
assert "(board||radius>0)?WCDSnowRounded291" in layout
assert "field.bounds.size.width-face.fieldWidth" in update and "_snow[k].path=nil" in update
assert "if(item.method==1)return CGRectNull" in layout
assert "land[WS296_EMOJI]" in manager and "face.part<=WS296_EMOJI" in manager
assert "snow295 direct=" in manager and "snow295.c" in read(".github/workflows/build.yml")
assert "wsRowFromBar295(bar,root,items)" in layout and "wsTier295(" in layout and "wsBottom295(" in layout
assert layout.index("wsRowFromBar295(bar,root,items)") < layout.index("wsTools293(sibling")
assert "face.part=i+1" in layout and "face.mount=bar;" in layout
assert "!used[j]&&visible[j].anchor==v&&visible[j].part==_faces[k].part" in renderer
assert "(!face.part&&!CGRectEqualToRect" in renderer and "wsPartRect295(item,v,src)" in layout
assert "if(mount==v)item.placement=local" in layout and "CGRect r=face.placement;" in renderer
assert "if(local)[parent addSublayer:box]" in renderer and "if(!_transit&&mount" in renderer
assert renderer.count("[_snowClip[k] removeFromSuperlayer]")>=4
assert "AVPlayerLayer.class" in manager and "AVSampleBufferDisplayLayer.class" in manager
assert manager.index("if(movie){view->_videoSkips++;continue;}") < manager.index("[view render:now")
assert "wsVideoLayer295" in manager and "wsMovie295" in manager and "_resetFlights=YES" in renderer
for target in ["build-ios.sh", ".github/workflows/build.yml"]:
    assert "-framework AVFoundation" in read(target)
assert "snow293 hits=" in manager and "snow293.c" in read(".github/workflows/build.yml")
print("PASS snow release wiring, public layout, motion, lifecycle and settings checks")
assert "wsPaintSplash298(" in renderer and "retireSplashes298" in transition
assert "rain298 bursts=" in manager and "rain298.c" in read(".github/workflows/build.yml")
assert "WSN_SPRAY" not in read("WCDSnowPhysics.h") and "wsJetPoint298" in read("WCDRainRenderer297.inc")
assert "view->_world->conserve=" in manager and "wsSplash298(" in read("WCDRain297.h")
