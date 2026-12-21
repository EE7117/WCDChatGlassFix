"""Direct titles require a tracking UIControl. Optional input: the four 304 reports."""
from pathlib import Path
import re
import sys

root = Path(__file__).resolve().parents[1]
button = (root/'WCDTitleButton305.inc').read_text()
title = (root/'WCDTitle288.inc').read_text()
route = (root/'WCDTitleRoute303.inc').read_text()
main = (root/'Tweak.m').read_text()

assert 'nativeStyle246()' in button and 'buttonWithConfiguration:style primaryAction:nil' in button
assert 'sender.highlighted' in button and 'button.tracking' in button
assert 'titleReport305(' in main and 'title305 buttons=' in button
assert button.count('addTarget:events') == 6
for event in ['Down', 'DragExit', 'DragEnter', 'UpInside', 'UpOutside', 'Cancel']:
    assert 'forControlEvents:UIControlEventTouch'+event+']' in button
for op in ('setHighlighted:', '.highlighted=', 'sendActions', 'sendEvent:', 'animateWith',
           'addGestureRecognizer:', 'dispatch_after', 'hitTest:', 'transform='):
    assert op not in button, op

assert 'wantsButton=!retainTouch&&!home;' in title
assert 'button=wantsButton?titleButton305(bounds):nil' in title
assert 'live=(button||renderer)?nil:' in title
assert 'if(_button305||_control303)return;' in title
assert 'if(_button305||_expanded==pressed)return;' in title
assert 'isWithin(touch.view,candidate.receiver305)' in title
assert 'surface.button305?:surface.material.contentView?:self' in main
assert 'titleOwnsPoint303(hit,bar,chosen)' in route
assert 'return (UIView *)chosen.button305?:native;' in route
assert 'v.button305.enabled' in route and 'v.button305.configuration' in route
print('PASS title305 direct UIKit tracking, unique material, no manual replay, preserved home and action owners')

if len(sys.argv)>1:
    expected={'FindFriendEntryViewController':(124,38,12),
              'NewContactsViewController':(125,38,12),
              'BaseMsgContentViewController':(94,44,13),
              'ChatRoomInfoViewController':(132,36,14)}
    for name in sys.argv[1:]:
        log=Path(name).read_text()
        assert log.startswith('WCDGlass117 0.5.304 diagnostic')
        page=re.search(r'chatClass=(\w+)',log)[1]
        w,h,total=expected.pop(page)
        assert f'title289 direct={total} bridge=0 outsideHost=0 unavailable=0' in log
        assert 'menu=0 control=0 gesture=0 scroll=0 miss=0 error=0' in log
        surface=log.split(' WCDTitleSurface289 rect=',1)[1].splitlines()
        assert 'bounds={{0, 0}, {'+str(w)+', '+str(h)+'}}' in surface[0]
        assert 'UIVisualEffectView rect=' in surface[1] and 'effect=UIGlassEffect' in surface[2]
    assert not expected
    print('PASS four 304 reports show material hits without a title button')
