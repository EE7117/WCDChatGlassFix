"""Verify dock ownership, bounded wake-up and the UIKit regression fixture."""
from pathlib import Path
import re
import sys

root = Path(__file__).resolve().parents[1]
def read(file):
    return (root/file).read_text()

layout = read('WCDSnowLayout.inc')
arrival = read('WCDSnowArrival327.inc')
renderer = read('WCDSnowRenderer.inc')
manager = read('WCDSnow291.inc')
assert layout.count('wsDockOwned328(v,page,root)') == 2
assert 'wsDockCarrier328(items.firstObject,root)' in layout and 'wsDockCarrier328(side,root)' in layout
assert 'page.hidesBottomBarWhenPushed' in layout and 'nav.viewControllers.firstObject!=page' in layout
assert 'selected!=page&&selected!=nav' in layout and 'tabs.tabBar.hidden' in layout
assert 'wsLocalDock328(p)&&(p==v||p==v.superview)' in arrival
assert 'wsDockReplica328(t,body)' in arrival and 'copy.window!=body.window' in arrival
assert 't->rest->hint.dockClass328' in arrival and 'child.class!=type' in arrival
assert 'count<=40' in arrival and 'count!=t->childCount328' in arrival
assert 'f.dock328||f.anchor' in arrival and 't->cap.superlayer!=parent.layer' in arrival
assert 'wsFind291' not in arrival and 'dispatch_after' not in arrival
assert 'wsAdvance' not in arrival and 'wsDeposit' not in arrival
assert '__weak WCDSnowRest325 *_lateDock328[2]' in renderer
assert '_lateDock328[0]=nil;_lateDock328[1]=nil' in renderer
assert '_nextBase=_nextDiscovery=0;_wake328++' in renderer and 'localEntry?nil:canvas' in renderer
assert 'snow328 dock=' in manager and manager.count('displayLinkWithTarget:')==1
fixture=read('tests/TitleSimulator/SnowHost316.inc')
for key in ('snowDock328(root.view)','twin==snowPath327(carrier)','snow->_wake328==1',
            'snow->_probes327==probes','fabs(w->landed-25)','!wsDockOwned328(rim,b,stage)'):
    assert key in fixture
assert 'v[@"dock328"] intValue],1023' in read('tests/TitleSimulator/TitleUI.m')
for name in sys.argv[1:]:
    data=Path(name).read_text()
    assert re.search(r'parent=4 depth=4 WCLiquidGlassTabBarView rect=',data)
    assert re.search(r'parent=324 depth=5 UIView rect=',data)
    assert re.search(r'parent=325 depth=6 UIVisualEffectView rect=',data)
    assert len(re.findall(r'parent=325 depth=6 MMMainTabBarItemView rect=',data))>=4
    assert 'snow327 early=' in data and 'chatClass=NewMainFrameViewController' in data
    print('Confirmed external 4-item dock with material and local carrier')
print('PASS 328 dock recovery and UIKit coverage wiring')
