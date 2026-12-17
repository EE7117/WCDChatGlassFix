"""Exercise the profile's shared platter geometry and partial commit recovery."""
from pathlib import Path
import subprocess
import tempfile

root = Path(__file__).resolve().parents[1]
main = (root/'Tweak.m').read_text()
pair = (root/'WCDProfilePair266.inc').read_text()
stage = (root/'WCDNativeEntry264.inc').read_text()
route = (root/'WCDProfileNative262.inc').read_text()
assert 'WCDGlass117 0.5.266 diagnostic' in main
load = main.split('static void profileLoad266(')[1].split('\n}')[0]
assert load.count('originalProfileLoad266(')==1
assert load.index('originalProfileLoad266(')<load.index('profileArrival266(page,NO)')
assert 'install(profile,@selector(viewDidLoad),(IMP)profileLoad266' in main
layout = main.split('static void barLayout(UINavigationBar *self, SEL cmd) {')[1].split('\n}')[0]
assert layout.rindex('originalBarLayout(self,cmd)')<layout.index('if(!late265)profileArrival266(')<layout.index('profileFirstLayout266(')
assert 'profileSettle266(top,context.isCancelled)' in main
assert 'if(items.count>1)return nil;' in main.split('static UIBarButtonItem *profileButton528(')[1].split('\n}')[0]
assert stage.index('if(!ready)continue;')<stage.index('profileCommit266(')<stage.index('nativeReveal264(')
assert 'profile-pair-wait-266' in stage and 'pairOnly?1:0' in stage
assert 'profileMaterial266(state,page,button,control,plate)' in route
for token in ('!profilePage525(page)', 'nativeShape264(', 'MMBarButton', 'button.buttonGroup.barButtonItems.count>1',
              'plate!=tracePlate(b,bar)', 'UIPlatformGlassInteractionView', 'profileJoined266(items,state.bar)!=plate',
              'performWithoutAnimation:', 'ownsNative265(', 'entryCandidate264(', 'items[i].customView!=hosts[i]',
              'wcdProfileFinish266(', 'globalDiscard544(state,entry)', 'action==WCDUndoRepair266',
              'homeNeutralOpaquePaint579', 'CGColorEqualToColor', 'homePlusNativeDraws(plate,peer.customView)',
              'control.tracking||control.highlighted','profilePair266 commits=', 'profilePlatter266 joined='):
    assert token in pair, token
for token in ('dispatch_', 'CADisplayLink', 'addSubview:', 'addTarget:', 'sendActions', 'setSharesBackground:',
              'setCustomView:', 'layoutIfNeeded', 'setNeedsLayout', 'hitTest:', 'transform=', '.frame=',
              'setHighlighted:', 'transitionCoordinator', 'gestureRecognizer', 'animateWithDuration:', 'UIImage',
              'nativeSurface246(', 'wcgSearchStyleSurface573(', 'setAlpha:', 'addAnimation:'):
    assert token not in pair, token

with tempfile.TemporaryDirectory() as tmp:
    exe = Path(tmp)/'profile'
    subprocess.run(['cc','-std=c11','-O2','-Wall','-Wextra','-Werror','-I',str(root),'-x','c','-',
                    '-lm','-o',str(exe)],check=True,text=True,input=r"""
#include <assert.h>
#include "WCDProfilePolicy266.h"
int main(void){
    assert(wcdProfileHost266(0,0,1)&&!wcdProfileHost266(0,0,0));
    assert(!wcdProfileHost266(NAN,44,1)&&!wcdProfileHost266(48,INFINITY,1));
    for(int w=60;w<=148;w++)for(int h=28;h<=60;h++)for(int gap=-2;gap<=18;gap++){
        int normal=wcdProfileJoined266(w,h,0,0,48,44,48+gap,0,48,44);
        int reverse=wcdProfileJoined266(w,h,48+gap,0,48,44,0,0,48,44);
        assert(normal==reverse);
        assert(normal==(w==104&&h==44&&gap>=6&&gap<=10));
    }
    assert(!wcdProfileJoined266(104,44,0,0,44,44,56,0,48,44));
    assert(!wcdProfileJoined266(104,44,0,0,48,44,56,3,48,44));
    assert(!wcdProfileJoined266(104,44,0,0,48,44,NAN,0,48,44));
    for(int i=0;i<256;i++){
        int held=i&1, hidden=i&2, live=i&4, blocked=i&8, pressing=i&16;
        int peerFailed=i&32, hostChanged=i&64, tokenLost=i&128;
        unsigned plan=wcdFirst265(live,!live,live,live,held,hidden,blocked,pressing);
        int complete=!(peerFailed||hostChanged||tokenLost);
        unsigned result=wcdProfileFinish266(plan,complete,!(hostChanged||tokenLost));
        if(!hidden||blocked||pressing)assert(result==WCDIgnore266);
        else if(!held)assert(result==(complete?WCDStage266:WCDDiscard266));
        else if(hostChanged||tokenLost)assert(result==WCDIgnore266);
        else assert(result==(peerFailed?WCDUndoRepair266:WCDReused266));
    }
    // The pair remains owned through return and cancelled pop. If WeChat
    // hides one background again it may need a repair, never a second owner.
    for(int i=0;i<2;i++){
        unsigned plan=wcdFirst265(0,1,0,0,0,1,0,0);
        assert(wcdProfileFinish266(plan,1,1)==WCDStage266);
        for(int n=0;n<2000;n++){
            plan=wcdFirst265(1,0,1,1,1,i==1&&n==3,0,0);
            assert(wcdProfileFinish266(plan,1,1)==(i==1&&n==3?WCDReused266:WCDIgnore266));
        }
    }
}
""")
    subprocess.run([str(exe)],check=True)
print('266: 61677 paired geometries in both orders, 256 ownership states and 4000 reuse checks passed')
