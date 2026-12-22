"""Use the 0.5.192 collapsed item and 15-category grid as layout fixtures."""
from pathlib import Path
import re
import subprocess
import sys
import tempfile

root = Path(__file__).resolve().parents[1]
main = (root / 'Tweak.m').read_text()
settings = (root / 'WCDPreferences.inc').read_text()
# EE7 has its own real UIControls and explicit opt-ins, checked separately.
ee7=(root / "EE7Window.inc").read_text()
assert ee7.count('setInteractive:') == ee7.count('glassButtonConfiguration') == 1
plugin = main + ''.join(f.read_text() for f in root.glob('*.inc'))
for old in ('WCDChatNav.inc','WCDNativeRows.inc','WCDInteractive.inc'):
    assert not (root / old).exists() and old not in plugin
for token in ('WCD186', 'observePress187', 'chatSync192', 'chatHit192', 'WCDJoinPair190',
              'glassButtonConfiguration', 'setInteractive:', 'refreshButtons190',
              'global_motion','global_nav','global_pills','global_menus','global_rows'):
    if token in ("glassButtonConfiguration","setInteractive:"):
        assert plugin.count(token)==ee7.count(token)==1, token
    else:
        assert token not in plugin, token
for token in ('MWEntryTouch191(window,touch)', 'WCD183Report()', 'WCD184BubbleCheck(window,touch)',
              'WCGRightPan660', 'WCDGlass117 0.5.338 diagnostic', 'entry193 mounted=', 'history193 layouts='):
    assert token in plugin, token

def body(name):
    i = main.index('static '+name)
    return main[i:main.index('\n}',i)+2]

entry = settings.split('@implementation WCDManagerButton181')[1].split('@end')[0]
assert '@interface WCDManagerButton181 : UIControl' in settings
assert 'heightAnchor constraintEqualToConstant:44' in entry and 'widthAnchor constraintEqualToConstant:' in entry
assert entry.count('systemLayoutSizeFittingSize:')==2 and 'self.configuration' not in entry
assert 'entryArea193(control.ink.bounds.size,expected)' in main and 'CGRectIntersection(visible,' in main
ensure = body('void managerEnsure192(')
assert 'On176(G_master)' not in ensure and 'managerCurrent192(page)' in ensure
assert 'stable&&entry.verify193&&!entryVisible193' in ensure
assert 'updated[slot]=title;' in ensure and 'previous.mutableCopy' in ensure
assert 'arrayByAddingObject:entry.button' in ensure and 'removeAllObjects' not in ensure
assert 'entry.burst>=3' in ensure and 'layoutIfNeeded' not in ensure
assert 'animated:NO' in ensure and 'action:@selector(openSettings176)' in ensure
assert 'managerCheck192(navForBar(self).topViewController)' in main

grid = main.split('@implementation WCDHistoryGuide193')[1].split('@end')[0]
assert '_index<_pending.count&&historyBudget193' in grid and 'if(anchors.count==15)break;' in grid
assert '[link invalidate]' in grid and 'if(_index>=_pending.count)' in grid
assert 'link!=_link' in grid and 'search.isBeingDismissed' in grid and 'guide.superview!=search.viewIfLoaded' in grid
assert '[state.history193 stop]' in body('void groupRoomSearchClear545(')
assert '[searchState.history193 stop]' in main
assert 'groupRoomChrome545(' not in body('void groupRoomSearchSync545(')
assert 'roomSearchFieldSync545(' in body('void groupRoomSearchSync545(')
assert not any(x in grid for x in ('sendActionsForControlEvents:', 'setDelegate:', 'layoutIfNeeded',
                                    'addGestureRecognizer:', 'resignFirstResponder', 'setContentOffset:'))

code = r"""
#include <stdbool.h>
#include <assert.h>
#include <math.h>
typedef bool BOOL;
typedef unsigned long NSUInteger;
typedef double CGFloat,CFTimeInterval;
typedef struct {double width,height;} CGSize;
#define MIN fmin
""" + '\n'.join(body(f) for f in ('CGFloat entryWidth192(', 'BOOL entryArea193(',
                                     'BOOL historyBudget193(', 'BOOL historyCell193(')) + r"""
int main(void) {
    assert(!entryArea193((CGSize){44,0},126));
    assert(!entryArea193((CGSize){44,44},126));
    assert(!entryArea193((CGSize){126,0},126));
    assert(!entryArea193((CGSize){126,NAN},126));
    for(unsigned others=0;others<4;others++)for(int w=320;w<=960;w++){
        double target=entryWidth192(others,w);
        assert(target==(!others?126:(others==1&&w>=375?92:48)));
        assert(entryArea193((CGSize){target,40},target));
        assert(!entryArea193((CGSize){target,0},target));
    }
    assert(historyCell193((CGSize){110,33}));
    assert(!historyCell193((CGSize){440,847}));
    assert(!historyCell193((CGSize){0,0}));
    assert(!historyCell193((CGSize){58,INFINITY}));
    assert(historyBudget193(0,.02) && !historyBudget193(1,.0015));
    for(unsigned cost=0;cost<=5000;cost+=10)for(int n=0;n<=15;n++){
        int frames=0, done=0;
        while(done<n){
            int made=0;
            while(done<n && historyBudget193(made,made*cost/1000000.0)){ made++; done++; }
            assert(made>0 && made<=3);
            frames++;
        }
        assert(done==n && frames<=n);
        if(n==15 && cost==0)assert(frames==5);
        if(cost>=1500)assert(frames==n);
    }
}
"""
with tempfile.TemporaryDirectory() as tmp:
    exe = Path(tmp) / 'check'
    subprocess.run(['cc','-Wall','-Wextra','-Werror','-std=c11','-x','c','-','-lm','-o',str(exe)],
                   input=code,text=True,check=True)
    subprocess.run([str(exe)],check=True)
print('PASS passive controls, manager sizing, zero-height rejection and 8016 grid scheduling cases')
if len(sys.argv)==3:
    search,manager = (Path(arg).read_text() for arg in sys.argv[1:])
    assert re.search(r'groupRoomPage547=WCSearchController .*?chrome=15 .*?search=1', search)
    assert re.search(r'MsgSearchGuideBackgroundButton rect=.*?\{440, 847\}', search)
    for name in ('WCDManagerButton181','WCDEntryInk181'):
        assert re.search(name+r' rect=.*?\{44, 0\}',manager)
    print('Verified the category count, guide and collapsed button dimensions against the supplied logs.')
