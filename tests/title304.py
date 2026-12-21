"""Guard actual delivery vs hit-test queries. Optional four 303 reports, any order."""
from pathlib import Path
import re
import sys

root = Path(__file__).resolve().parents[1]
main = (root/'Tweak.m').read_text()
route = (root/'WCDTitleRoute303.inc').read_text()
title = (root/'WCDTitle288.inc').read_text()
resolve = route.split('static UIView *titleResolve303(')[1].split('\n}',1)[0]
assert 'titleOccupied290(' not in route and 'title304 empty=' in main
assert resolve.index('titleAtPoint303(') < resolve.index('titleOwnsPoint303(hit,bar,chosen)')
assert resolve.index('titleOwnsPoint303(hit,bar,chosen)') < resolve.index('[receiver hitTest:')
assert resolve.index('titleOverlap303++') < resolve.index('[receiver hitTest:')
assert 'titleDirectHost289(shell.superview,label,shell)' in route
assert 'if(!hit){titleEmpty304++;return YES;}' in route
assert route.index('titleMenu303(') < route.index('titleEmpty304++')
for guard in ('titleSystem304(p.class)','wcdTitleFull304(', 'node.appInteraction=true',
              'titleLayoutNode304(p,bar)','wcdTitleDecision304(node)', 'c.allControlEvents||c.allTargets.count',
              'p.bounds.size.width<=2&&isWithin(label,p)','titleMiss304++','titleFailed304++'):
    assert guard in route, guard
assert 'addGestureRecognizer:' not in route and 'sendActions' not in route
delivery = title.split('static WCDTitleSurface289 *titleRecipient304(')[1].split('\n}',1)[0]
assert delivery.index('isWithin(touch.view,candidate.receiver305)') < delivery.index('if(only)ambiguous=YES;')
assert 'return ambiguous?nil:only;' in delivery
for token in ('titleDirectCancel304++','titleDirectEnd304++','titleDirectOut304++','titleDirectBack304++'):
    assert token in title and token not in route
print('PASS title304 original owner, narrow capsule, native delivery and release guards')

if len(sys.argv)>1:
    expected={'AddContactToChatRoomViewController': (93,36,1,26),
              'NewMainFrameViewController': (111,38,83,18),
              'BaseMsgContentViewController': (51,38,1,24),
              'NewContactsViewController': (125,38,1,20)}
    for name in sys.argv[1:]:
        log=Path(name).read_text()
        assert log.startswith('WCDGlass117 0.5.303 diagnostic')
        page=re.search(r'chatClass=(\w+)',log)[1]
        w,h,slot,protected=expected.pop(page)
        assert f'title303 routed=0 protected={protected} overlap=0 narrowDirect=0' in log
        assert 'title290 bar=0 local=3 caption=0' in log
        tree=log.split(' WCCustomNavigationBar rect=',1)[1]
        assert 'bounds={{0, 0}, {440, 54}}' in tree.splitlines()[0]
        assert re.search(r'(?:MM|MF)TitleView rect=.*?bounds=\{\{0, 0\}, \{'+str(slot)+r', 36\}\}', tree)
        assert 'UIKit.NavigationBarTransitionContainer rect=' in tree
        assert 'SwiftUI._UIInheritedView rect=' in tree
        surface=tree.split(' WCDTitleSurface289 rect=',1)[1].splitlines()
        assert 'bounds={{0, 0}, {'+str(w)+', '+str(h)+'}}' in surface[0]
        assert 'UIVisualEffectView' in surface[1] and 'effect=UIGlassEffect' in surface[2]
    assert not expected
    print('PASS 303 source data: four title geometries, live materials and blocked routing counters')
