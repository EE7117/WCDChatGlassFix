"""Exercise native handoff through pop completion and the two profile carriers."""
from pathlib import Path
from tempfile import TemporaryDirectory
import re, subprocess

root=Path(__file__).resolve().parents[1]
def read(name):return (root/name).read_text()
src=read('Tweak.m')
flow=read('.github/workflows/build.yml')
home=read('WCDHomeLanding281.inc')
proof=read('WCDHomeReturn280.inc')
guard=read('WCDOwnedButtons281.inc')
art=read('WCDProfileArtwork281.inc')
glyph=read('WCDProfileGlyph273.inc')
bridge=read('WCDProfileVisibility279.inc')
stage=read('WCDNativeEntry264.inc')
for key in ('WCDGlass117 0.5.282 diagnostic','home281 armed=','profileGlyph281 live=',
            'profileNative262 left=','profileSplit268 current='):
    assert key in flow and key in src+read('WCDProfileSplit268.inc')+read('WCDProfileNative262.inc'),key
assert src.index('homeFinish281(hold,stayed);') < src.index('if(!stayed&&cardKind(top))homeAppearPrime(top);')
for key in ('hold.emptyPairMode516','!homeNativeBar637(page,bar)','ticket.hold!=hold',
            'ticket.item!=page.navigationItem.rightBarButtonItem','ticket.window!=hold.bar.window',
            'ticket.landing=YES','ticket.host!=ticket.item.customView','homePlusScheduleChecks(host,page,state)'):
    assert key in home,key
for key in ('standalone==ticket.item','host.window==ticket.window','homeBar.topItem==vc.navigationItem',
            'wideModel||widePresented,busyControl','if(last&&state.plusCheckToken==token)',
            'ticket.landing&&yield&&ready','if(i==3&&state.return281.landing)'):
    assert key in src,key
assert 'ticket?:objc_getAssociatedObject' in proof
assert 'state.plusCheckToken++;state.plusCheckPending=NO' in proof
assert 'ticket.host=item.customView' in proof
assert 'if(heldSingle&&(!ticket||ticket.item!=standalone||ticket.host!=host' in src
assert 'ticket.host==host' in src and 'state.return281.host!=host' in guard
assert 'plusRectNear515(actual,model)' in proof and 'BOOL icon=atRest&&plusIconReady515(host)' in proof
assert guard.count('previous(item,sel,value);')==1
for key in ('object_getClass(item)==cls','class_getInstanceMethod(class_getSuperclass(cls),sel)',
            'class_getInstanceMethod(cls,sel)!=m','wcgArg(m,2,"Bc")','method_getNumberOfArguments(m)!=3',
            'cls==UIBarButtonItem.class','if(requested&&NSThread.isMainThread&&!evaluating',
            'entry.backgroundClaim!=claim','entry.button!=item','owner!=bar.topItem','!ownsNative265',
            'state.return281.item!=item','steadyMerged512(host,bar)','peer.host!=other.customView',
            'a.tracking||b.tracking','other.buttonGroup.barButtonItems.count>1','!profileOwner268',
            'WCDShares268:WCDHides268','control.highlighted||control.tracking'):
    assert key in guard,key
assert src.index('binding.entry281=nil')<src.index('profileRestore268(button,(WCDProfileClaim268 *)claim)')
assert stage.index('nativeReveal264(')<stage.index('bindButtons281(state,page,items,split)')
for key in ('!profileOwner268(','control.highlighted','control.tracking','v.superview!=claim.control281',
            'CGRectEqualToRect(v.bounds,claim.applied281)','UIContentSizeCategoryIsAccessibilityCategory',
            'claims[0].fits281>=3','claims[1].fits281>=3','profileFlags268(pair)!=0','v.bounds=claim.applied281'):
    assert key in art,key
for code in (home,proof,guard,art):
    for key in ('removeAllAnimations','addAnimation:', 'UIUpdateLink','CADisplayLink',
                'dispatch_after','layoutIfNeeded','setNeedsLayout','addSubview:', 'addTarget:',
                'setCustomView:', 'setHighlighted:', 'sendActions', 'hitTest:', 'snapshotView'):
        assert key not in code,key
    assert not re.search(r'\.(?:image|opacity|alpha|hidden|transform|frame|center|contents)\s*=(?!=)',code)
assert 'presented[0]==presented[1]' in glyph and 'depth==6&&layer.superlayer==plate.layer' in glyph
assert 'profileCarrier281(left)!=2||profileCarrier281(right)!=2' in bridge
assert 'live.superlayer.opacity<.99' in bridge
code=r'''
#include <assert.h>
#include <math.h>
#include "WCDNavigationPolicy280.h"
#include "WCDNavigationPolicy281.h"
int main(void){
    for(int m=0;m<64;m++){
        int same=m&1,held=m&2,landing=m&4,other=m&8,wide=m&16,down=m&32;
        int valid=same&&!wide&&!down;
        assert(wcdReturn281(same,held,landing,other,wide,down)==
               (valid&&((landing&&!other)||(!landing&&held))));
    }
    for(int m=0;m<128;m++){
        int pair=m&1,share=m&2,lease=m&4,current=m&8,front=m&16,external=m&32,press=m&64;
        int allow=m==28||m==29||m==31;
        assert(wcdRetain281(pair,share,lease,current,front,external,press)==allow);
    }
    for(int hz=60;hz<=120;hz+=60){
        // 278 home recording: the glyph is present for nine 60Hz frames
        // while its edge is missing. Finish half way through that gap.
        int gap=9*hz/60,visible=0,changes=0,first=-1,ready=0;
        for(int i=0;i<=gap+3;i++){
            int landing=i>=gap/2;
            assert(wcdReturn281(1,!landing,landing,0,0,0));
            int painted=i>=gap;
            int aligned=i>=gap+1;
            int step=wcdProof280(painted&&aligned,first>=0,1,(i-first)/(double)hz);
            if(step==WCDPrime280)first=i;
            ready=(step==WCDReady280);
            int useNative=wcdYield281(1,painted,aligned,ready,visible);
            if(useNative!=visible)changes++;
            visible=useNative;
            if(i<=gap+1)assert(!visible);
        }
        assert(visible&&changes==1);
        // No re-show for a hidden backup and a real, already visible plate.
        assert(wcdYield281(1,1,0,0,1));
        assert(!wcdYield281(1,0,1,1,1));
        assert(!wcdYield281(0,1,1,1,1));
        assert(!wcdReturn281(1,0,0,0,0,0));
        assert(!wcdReturn281(1,0,1,1,0,0));
        // Six 60Hz profile frames, including the live-only portion.
        for(int i=0;i<hz/10;i++){
            double model=i>=hz/20?1.:0.;
            assert(wcdCarrier281(model,0)==(model?2:1));
        }
    }
    assert(!wcdCarrier281(1,1)&&!wcdCarrier281(.5,0)&&!wcdCarrier281(1,.4));
    assert(!wcdCarrier281(1,NAN)&&!wcdCarrier281(NAN,0));
    assert(wcdArtwork281(48,44,27,27,27,27,0));
    assert(wcdArtwork281(48,44,27,27,25,25,1));
    assert(!wcdArtwork281(48,44,27,27,25,25,0));
    assert(!wcdArtwork281(48,44,14,27,27,27,0));
    assert(!wcdArtwork281(104,44,27,27,27,27,0));
    assert(!wcdArtwork281(48,44,27,27,28,27,0));
    return 0;
}
'''
with TemporaryDirectory() as td:
    exe=Path(td)/'native'
    subprocess.run(['cc','-std=c11','-Wall','-Wextra','-Werror','-I',str(root),'-x','c','-','-o',exe],
                   check=True,text=True,input=code)
    subprocess.run([exe],check=True)
print('PASS 281 pop lifecycle, original setters, 60/120 Hz samples, pair geometry and claim release')
