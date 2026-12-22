"""Check presentation ownership and coverage without bundling UI diagnostics."""
from pathlib import Path
import re
import sys

root = Path(__file__).resolve().parents[1]
def read(name):
    return (root/name).read_text()

scope = read('WCDSnowScope313.inc')
render = read('WCDSnowRenderer.inc')
arrival = read('WCDSnowArrival327.inc')
manager = read('WCDSnow291.inc')
assert 'wsContains329(container,preferred)' in scope
assert 'wsMenu329(page)' in scope and 'MMAnchoredMenuContentViewController' in scope
assert 'UIModalPresentationPopover' in scope and 'wsPartial329' in scope
transition=render[render.index('- (void)transition:',render.index('@implementation WCDSnowOverlay291')):render.index('- (void)clearSnow {')]
assert transition.index('wsPartial329') < transition.index('_transit=YES') < transition.index('[self arrive327:to from:from]')
assert 'page==_page&&_body313==page.viewIfLoaded' in transition
assert 'wsLeaf329(source,_page)' in transition and '[self target329:target front:page]' in transition
assert '![other isDescendantOfView:host]' in transition
assert transition.index('holdCovered329') < transition.index('wsExitClip294(')
assert '[anchor isDescendantOfView:host]' in render and 'nav.topViewController!=owner' in render
assert 'wsHost316(self.window,page)' in arrival and '_incomingHost329=nil' in arrival
assert 'bar.topItem==page.navigationItem' in arrival and 'nav!=from.navigationController' in arrival
assert 'root!=self.superview' in arrival and '_incomingBar329=nil' in arrival
assert manager.count('displayLinkWithTarget:')==1 and 'snow329 menus=' in manager
assert all(k not in scope+render+arrival for k in ('dispatch_after','NSTimer','snapshotViewAfterScreenUpdates','layoutIfNeeded','addGestureRecognizer:'))
fixture=read('tests/TitleSimulator/SnowHost316.inc')
assert 'v[@"cover329"] intValue],511' in read('tests/TitleSimulator/TitleUI.m')
for item in ('snowCover329(home)','snow->_menus329==16','snow->_covers329==1','snow->_returns329==3',
             'snow->_restored325==3','fabs(w->landed-36)','snowPath327(snow)!=c'):
    assert item in fixture,item
if len(sys.argv)>1:
    samples=[]
    for path in sys.argv[1:]:
        s=Path(path).read_text()
        if not s.startswith('WCDGlass117 0.5.328 diagnostic'):continue
        page=re.search(r'chatClass=(\S+)',s)[1]
        ticks=int(re.search(r'snow292 .*?ticks=(\d+)',s)[1])
        moves=int(re.search(r'snow316 .*?moves=(\d+)',s)[1])
        early=int(re.search(r'snow327 early=(\d+)',s)[1])
        if page=='MMAnchoredMenuContentViewController':
            assert 'MMAnchoredMenuOverlayView rect=' in s and 'WCDHomeSearchSurface247 rect=' in s
            assert 'modal=0' in s
        if page=='MultiDeviceManageViewController':
            assert 'modal=1' in s and 'MultiDeviceCardManageContentView rect=' in s
        samples.append((ticks,page,moves,early))
    samples.sort()
    assert [p for _,p,_,_ in samples]==['MMAnchoredMenuContentViewController','NewMainFrameViewController',
                                         'MultiDeviceManageViewController','NewMainFrameViewController']
    assert len({p[3] for p in samples})==1 and samples[-1][2]>samples[0][2]
    print('Verified menu, returning home and device host changes without new previews')
print('PASS 329 presentation ownership, guarded independent chrome and transient menu routing')
