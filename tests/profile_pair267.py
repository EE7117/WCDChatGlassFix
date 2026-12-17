"""针对资料页共享背景的本地策略回归和 Objective-C 接线检查。"""
from pathlib import Path
import subprocess
import tempfile

root = Path(__file__).resolve().parents[1]
main = (root / 'Tweak.m').read_text()
pair = (root / 'WCDProfilePair266.inc').read_text()
prime = (root / 'WCDProfileEntry267.inc').read_text()
stage = (root / 'WCDNativeEntry264.inc').read_text()
assert main.count('0.5.267') == 5 and '0.5.266' not in main
assert 'profileReport267(out);' in main
push = main.split('static void pushChat(UINavigationController *self,SEL cmd,UIViewController *vc,BOOL animated) {')[1].split('\n}')[0]
assert push.index('entry.pushing267=self') < push.index('originalPushChat(') < push.index('entry.pushing267=nil')
assert push.index('undoStage265(self.navigationBar,entry.staged267)') < push.index('if(entry)profileTransition267(vc)')
assert prime.index('if(entry.coordinated267)return;') < prime.index('animateAlongsideTransition:')
assert 'if(entry.staged267.count&&self.topViewController!=vc)' in push
assert 'items[0].customView.window||items[1].customView.window' in stage
assert 'prepareDeclared265(entrance.bar,incoming,page,YES,NO,YES)' in stage
assert 'if(!pairOnly&&!pendingButton265(item))' in stage
assert '(!pairOnly||!profileShareMask267(' in stage
commit = pair.split('static void profileCommit266(')[1].split('\n}')[0]
assert commit.index('nativeClaim264(') < commit.index('profileShareMask267(') < commit.index('profileRequestSharing267(') < commit.index('nativeShow264(')
assert commit.count('profileOwnsPair267(') == 2
assert 'profileRestoreSharing267(' in commit and 'ownsNative265(entry,items[i],owner)' in commit
restore = main.split('static void globalRestoreBackground546(')[1].split('\n}')[0]
assert restore.index('!=claim)return;') < restore.index('emptyBackgroundSet513(') < restore.index('profileRestoreSharing267(')
assert 'if(veil)' in pair and 'profileBacking267(plate,host,peer.customView)!=WCDLive267' in pair
for token in ('sharingAPI239(button)', 'button.customView!=host', 'control.tracking||control.highlighted',
              'profileEntranceCurrent536(entry)', 'entry.bar!=bar', 'root==sideRootFor(b,bar)',
              'state.reconciling596||state.priming666', 'visualBarLayout518||visualFinishing',
              'coordinator.isInteractive', 'context.isCancelled', '__weak WCGProfileEntrance536',
              'profilePair266(page,items)', 'profileJoined266(items,bar)', 'profileCoverage267(layer,a,b)',
              'homePlusLayerCovers(live,a.layer.presentationLayer,window)',
              'homePlusLayerCovers(live,b.layer.presentationLayer,window)',
              'profilePair267 beforeTop=', 'firstSplit=', 'firstLive=', 'startJoined=', 'endBacking='):
    assert token in prime, token
assert prime.count('[bar layoutIfNeeded]') == prime.count('[root layoutIfNeeded]') == 1
assert prime.index('entry.barLayout267=YES') < prime.index('[bar layoutIfNeeded]')
assert prime.index('entry.platterLayout267=YES') < prime.index('[root layoutIfNeeded]')
layout = main.split('static void barLayout(UINavigationBar *self, SEL cmd) {')[1].split('\n}')[0]
assert 'profileTransition267(' not in layout and 'animateAlongsideTransition:' not in layout
for token in ('dispatch_', 'CADisplayLink', 'addSubview:', 'addTarget:', 'removeAnimation',
              'setRightBarButtonItems:', 'addAnimation:', 'setCustomView:', 'setAlpha:', '.alpha=',
              'userInteractionEnabled=', 'addGestureRecognizer:', 'method_setImplementation',
              'setHighlighted:', 'setHidden:', 'loadViewIfNeeded', 'snapshotView', 'wcgSearchStyleSurface573('):
    assert token not in prime + pair, token

with tempfile.TemporaryDirectory() as tmp:
    exe = Path(tmp) / 'profile267'
    subprocess.run(['cc', '-std=c11', '-O2', '-Wall', '-Wextra', '-Werror', '-I', str(root),
                    '-x', 'c', '-', '-lm', '-o', str(exe)], check=True, text=True, input=r"""
#include <assert.h>
#include "WCDProfilePolicy266.h"
#include "WCDProfilePolicy267.h"
int main(void){
    for(int a=-1;a<=1;a++)for(int b=-1;b<=1;b++)for(int own=0;own<4;own++){
        unsigned mask=wcdProfileShare267(a,b,own&1,own&2);
        if(a<0||b<0||own!=3)assert(mask==0);
        else assert(mask==(unsigned)((a==0)+2*(b==0)));
    }
    for(int m=0;m<128;m++){
        int current=m&1,busy=m&2,ready=m&4,root=m&8,inside=m&16,barTried=m&32,rootTried=m&64;
        unsigned action=wcdProfileLayout267(current,busy,ready,root,inside,barTried,rootTried);
        int can=current&&!busy&&!ready&&!rootTried;
        assert((action==WCDBar267)==(can&&!root&&!inside&&!barTried));
        assert((action==WCDPlatter267)==(can&&root));
        assert((action==WCDWait267)==(!can||(!root&&(inside||barTried))));
    }
    // Before attachment, split during UIKit layout, then re-entry and reuse.
    for(int cycle=0;cycle<2000;cycle++){
        int bar=0,root=0;
        for(int n=0;n<40;n++){
            int common=n>0,inside=n==1,joined=n>=3;
            unsigned plan=wcdProfileLayout267(1,0,joined,common,inside,bar,root);
            bar+=plan==WCDBar267;
            root+=plan==WCDPlatter267;
            assert(bar==1&&root==(n>0));
        }
        assert(wcdProfileLayout267(0,0,0,1,0,0,0)==WCDWait267);
        assert(wcdProfileLayout267(1,0,1,1,1,0,0)==WCDWait267);
    }
    assert(wcdProfileVeil267(.91,.90,.92,.50));
    assert(wcdProfileVeil267(.09,.09,.09,.94));
    assert(!wcdProfileVeil267(.91,.91,.91,.49));
    assert(!wcdProfileVeil267(.09,.09,.09,.95));
    assert(!wcdProfileVeil267(.05,.85,.12,.90));
    assert(!wcdProfileVeil267(NAN,0,0,.75));
    assert(!wcdProfileVeil267(.5,.5,.5,INFINITY));
    assert(!wcdProfileJoined266(48,44,0,0,48,44,56,0,48,44));
    assert(wcdProfileJoined266(104,44,0,0,48,44,56,0,48,44));
}
""")
    subprocess.run([str(exe)], check=True)
print('267 通过 36 种共享条件、128 种布局状态、2000 轮复用及中性填色边界检查')
