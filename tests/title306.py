"""Title lift driver. Optional local input: four 305 reports in any order."""
from pathlib import Path
import re
import sys

root=Path(__file__).resolve().parents[1]
title=(root/'WCDTitle288.inc').read_text()
button=(root/'WCDTitleButton305.inc').read_text()
lift=(root/'WCDTitleLift306.inc').read_text()
assert '#import "WCDTitleLift306.inc"' in title
assert 'titleReport306(out);' in (root/'Tweak.m').read_text()
assert 'title306 lift=' in lift
for token in ('button.tracking','[lift raise306:p]', '[titleLiftForButton306(button) lower306:YES]',
              '@selector(down:event:)','[event touchesForView:button]'):
    assert token in button, token
assert button.count('[titleLiftForButton306(button) lower306:NO]')==3
for token in ('[lift addSubview:glass]', 'lift.userInteractionEnabled=button!=nil;',
              'if(candidate.control303)[candidate.lift306 raise306:p]',
              '[v.lift306 reset306]', 'if(hidden)[_lift306 reset306]',
              'if(inside&&v.lift306)[v.lift306 raise306:[touch locationInView:v]]',
              'else if(!inside)[v.lift306 lower306:NO]'):
    assert token in title, token
for token in ('UIViewPropertyAnimator','UIAccessibilityIsReduceMotionEnabled()',
              'if(!self.window)[self reset306]', 'stopAnimation:YES', 'view->_spring!=owner',
              'if(view->_releaseAtPeak)[view lower306:NO]', 'self.layer.presentationLayer'):
    assert token in lift, token
for token in ('CADisplayLink','NSTimer','hitTest:', 'dispatch_', 'UIGraphics',
              'removeAllAnimations','addGestureRecognizer:', 'setHighlighted:',
              'UIVisualEffectView','UIButton', 'UIWindow','addTarget:'):
    assert token not in lift, token
assert 'if(_button305||_control303)return;' in title
print('PASS title306 isolated spring, exact drag boundary, quick tap and lifecycle guards')

if len(sys.argv)>1:
    expected={'FindFriendEntryViewController':(124,38,19),
              'NewContactsViewController':(125,38,15),
              'BaseMsgContentViewController':(51,38,24),
              'AddContactToChatRoomViewController':(93,36,28)}
    for name in sys.argv[1:]:
        log=Path(name).read_text()
        assert log.startswith('WCDGlass117 0.5.305 diagnostic')
        page=re.search(r'chatClass=(\w+)',log)[1]
        w,h,total=expected.pop(page)
        stats=dict(re.findall(r'(\w+)=(\d+)',re.search(r'^title305 .+',log,re.M)[0]))
        assert all(int(stats[k])==total for k in ('down','tracking','highlight','release'))
        assert stats['fallback']==stats['bypass']=='0'
        assert int(stats['upIn'])+int(stats['upOut'])==total
        assert 'menu=0 control=0 gesture=0 scroll=0 miss=0 error=0' in log
        surface=log.split(' WCDTitleSurface289 rect=',1)[1].splitlines()
        assert 'bounds={{0, 0}, {'+str(w)+', '+str(h)+'}}' in surface[0]
        assert 'UIButton rect=' in surface[1]
    assert not expected
    print('PASS four 305 device reports show full tracking and highlights, no geometry evidence')
