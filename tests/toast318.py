"""Wiring and negative scope checks. Live behavior is tested in ToastHost318."""
from pathlib import Path
root = Path(__file__).resolve().parents[1]
read = lambda path: (root/path).read_text()
code = read('WCDToast318.inc')
main = read('Tweak.m')
layout = read('WCDSnowLayout.inc')
assert 'G_global_toast' in main and '@"global_toast"' in main
assert 'if(all||dirt176[G_global_toast])toastRefresh318(nil);' in main
assert 'toastRefresh318(window);' in main and 'toastReport318(out);' in main
assert 'toastInstall318();' in main and 'toast318 hooks=' in code
assert 'NSClassFromString(@"MMToastView")' in code and 'cls==UIView.class' in code
assert 'wcgReturnsObject(label)' in code and 'wcgArg(m,2,"d")' in code
assert 'objc_msgSend)(v,sel)' in code and '[part isDescendantOfView:v]' in code
for token in ('UIActivityIndicatorView.class','UIProgressView.class','UIControl.class','NSLinkAttributeName',
              'customView','activityIndicatorView','sightIconView','accessibilityElementsHidden=YES',
              'userInteractionEnabled=NO','wcgSearchStyleSurface573','UIAccessibilityIsReduceMotionEnabled',
              'UIAccessibilityIsReduceTransparencyEnabled','[s.pill removeFromSuperview]',
              'child.layer.mask==ours','peer.superview!=v.superview','toastWeather318(s.pill,NO)',
              'toastWeather318(pill,YES)','toastWeather318(p,NO)','[toastViews318 removeObject:v]',
              'if(s.busy)return','s.retired','[o bind:nil slot:k]'):
    assert token in code, token
for token in ('UIWindow alloc','makeKeyWindow','UIApplication.sharedApplication','UIPasteboard','dispatch_after',
              'NSTimer','CADisplayLink','snapshotView','addGestureRecognizer','sendActionsForControlEvents:',
              'install(UIView.class','QuickReplyMsg','MMMsgCommonTipsView','WAWebToastView','showToast',
              'hideToast','UIAlertController','NSUserDefaults','NSLog('):
    assert token not in code, token
assert 'wsToastRims318' in layout and 'w.windowScene==base.windowScene' in layout
assert 'face.toast318=YES;face.mount=pill;' in layout
assert 'face.toast318&&wsToastWindow318(mount,self.window)' in read('WCDSnowRenderer.inc')
assert 'testToast318' in read('tests/TitleSimulator/run.py')
assert '#import "WCDToast318.inc"' in read('tests/TitleSimulator/ToastHost318.inc')
assert 'toast318 hooks=' in read('.github/workflows/build.yml')
print('PASS toast scope, native material, ownership, transient weather and lifecycle')
