"""Check banner scope, ownership and optional redacted device structure."""
from pathlib import Path
import re
import sys

root = Path(__file__).resolve().parents[1]
main = (root/'Tweak.m').read_text()
code = (root/'WCDInApp317.inc').read_text()
assert 'G_global_banner' in main and '@"global_banner"' in main
assert 'if(all||dirt176[G_global_banner])bannerRefresh317(nil)' in main
assert 'bannerRefresh317(window);' in main and 'bannerPause317(n.object);' in main
assert 'bannerPause317(nil);' in main and 'bannerReport317(out);' in main
assert main.count('bannerEvent317(window,touch);') == 1
assert code.count('install(view,@selector(') == 2
for token in ('QuickReplyMsgWindow','QuickReplyMsgNotifyView','UIBlurEffect.class',
              'candidate.contentView.subviews.count','isKindOfClass:UIControl.class',
              'nativeBacking246(face.bounds,radius)', 's.glass.highlighted=YES',
              'UIAccessibilityIsReduceMotionEnabled','UIAccessibilityIsReduceTransparencyEnabled',
              'if(s.busy)return', 'weakObjectsHashTable', 'blur.effect=s.effect',
              'blur.contentView.backgroundColor=s.wash', '[s.glass removeFromSuperview]',
              'clip.layer.cornerRadius==s.radius','[s.lip removeFromSuperlayer]',
              'UITouchPhaseCancelled','bannerEnd317(s)','banner317 hooks='):
    assert token in code, token
for token in ('.text','.attributedText','.image','snapshotView','sendActions',
              'dispatch_after','CADisplayLink','NSTimer','addGestureRecognizer:',
              'UIWindow alloc','hitTest:', 'userInteractionEnabled=YES', 'UNUserNotificationCenter'):
    assert token not in code,token
fixture = (root/'tests/TitleSimulator/BannerHost317.inc').read_text()
assert '#import "WCDInApp317.inc"' in fixture and 'bannerEvent317(self,t)' in fixture
assert 'testBanner317' in (root/'tests/TitleSimulator/run.py').read_text()
for path in sys.argv[1:]:
    # Only UI node IDs and class names enter this check. Never print content.
    tree = Path(path).read_text().split('depth=0 QuickReplyMsgWindow rect=',1)[1].split('topCount=',1)[0]
    rows = re.findall(r'^(\d+) parent=(\d+) depth=\d+ (\w+) rect=',tree,re.M)
    def children(parent):
        return [(k,n) for k,p,n in rows if parent==p]
    target = next(k for k,p,n in rows if n=='QuickReplyMsgNotifyView')
    clip = next(k for k,n in children(target) if n=='UIView')
    face = next(k for k,n in children(clip) if n=='UIView')
    assert any(n=='MMUIButton' for _,n in children(clip))
    assert sum(n=='UIVisualEffectView' for _,n in children(face))==1
    assert sum(n=='MMUILabel' for _,n in children(face))==2
print('PASS app banner isolation, native press, restoration and',len(sys.argv)-1,'device trees')
