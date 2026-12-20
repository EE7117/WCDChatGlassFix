"""Home single-plus push and return. Optional 281 recording followed by its log."""
from pathlib import Path
from tempfile import TemporaryDirectory
import re, subprocess, sys

root=Path(__file__).resolve().parents[1]
def read(name):return (root/name).read_text()
src=read('Tweak.m')
trip=read('WCDHomeTrip282.inc')
proof=read('WCDHomeReturn280.inc')
land=read('WCDHomeLanding281.inc')
guard=read('WCDOwnedButtons281.inc')
for marker in ('WCDGlass117 0.5.283 diagnostic','home282 trips='):
    assert marker in src and marker in read('.github/workflows/build.yml')
for key in ('!animated','!cardVisiblePage(page)','!tabOwned265(page,item)','steadyMerged512(host,bar)',
            'host!=state.plusHost','!record.glass.hidden','record.glass.superview!=host','control.tracking',
            'control.highlighted','control.selected','lowPowerModeEnabled','thermalState',
            'homePlusDraws279(plate,host,YES,&backing)','plusIconReady515(host)'):
    assert key in trip,key
assert src.index('trip282.pushing=YES;')<src.index('originalPushChat(self,cmd,vc,animated);')<src.index('trip282.pushing=NO;')
assert 'state.trip282.chat!=hold.chat' in land
assert src.index('trip282=homeTrip282(from,')<src.index('homeReturnPlusCache(from,')
assert 'local&&!local.hidden&&local.opacity>.01' in trip
assert 'if(!profileLayerHasPaint527(child))continue;' in proof
assert 'record.returnMatched282==matched' in proof
assert 'state.trip282.landed=YES' not in land
assert src.index('if(ticket.landing&&yield&&ready)')<src.index('s.trip282.landed=YES;')
assert 'trip.landed&&state.plusCheckPending&&cardVisiblePage(page)' in guard
assert 'if(state.trip282.landed)state.trip282=nil;' in src
assert 'if(!item.customView.window)homeStage283(hold,page,item)' in land
assert 'if(tabOwned265(page,item))' in read('WCDHomeStage283.inc')
detached=guard.split('static void homeDetachedClaim282(',1)[1].split('static BOOL keepButton281(',1)[0]
for check in ('visualBarLayout518','!groupRoomAllowed545()','PlusLiveItem520Key','!control.enabled',
              'host.window||control.window||badgeItemBar(host)','!ownsNative265(entry,item,page.navigationItem)',
              '!emptyBackgroundGet513(item)','@finally{state.priming666=NO;}'):
    assert check in detached,check
assert detached.count('emptyBackgroundSet513(item,NO);')==1
assert 'trip.bar==bar&&bar.window&&bar.window==trip.window' in proof
assert 'item==trip.item&&trip.host&&item.customView==trip.host' in proof
assert 'ticket.landing&&ticket.source282&&backing' in proof
assert 'ticket.landing,owned,plate.userInteractionEnabled,atRest,icon' in proof
assert 'model&&shown?' in proof and 'live.bounds.size.width>65' in proof
assert 'visualHoldForBar(bar)||visualGestureActive(nav)' in guard
assert 'current&&nativeVisible246(bar,item,host)' in guard
assert 'state.plusHost==host,blocked,pushing,destination' in guard
assert guard.count('previous(item,sel,value);')==1
last=src.split('if(last&&state.plusCheckToken==token){',1)[1].split('});',1)[0]
assert last.index('state.return281=nil;')<last.index('expired.host==h')<last.index('homePlusSync(h,page,state);')
for token in ('UIUpdateLink','CADisplayLink','dispatch_after','forceDisplay','setNeedsLayout',
              'layoutIfNeeded','snapshotView','addAnimation:', 'setHidesSharedBackground:', 'addSubview:'):
    assert token not in trip+proof+land,token
assert not re.search(r'\.(?:alpha|hidden|image|frame|contents|opacity|transform)\s*=(?!=)',trip+proof+land)
# Exercise the exact predicates compiled into the tweak.
code=r'''
#include <assert.h>
#include "WCDNavigationPolicy280.h"
#include "WCDNavigationPolicy281.h"
#include "WCDHomePolicy282.h"
int main(void){
    for(int i=0;i<128;i++){
        int same=i&1,blocked=i&2,pushing=i&4,dest=i&8,landed=i&16,current=i&32,native=i&64;
        int guard=wcdGuard282(same,blocked,pushing,dest,landed,current,native);
        if(guard==WCDPush282)assert(same&&!blocked&&pushing&&dest&&!landed);
        if(guard==WCDSteady282)assert(same&&!blocked&&!pushing&&landed&&current&&native);
        assert((guard!=WCDPass282)==(same&&!blocked&&(pushing?(dest&&!landed):(landed&&current&&native))));
    }
    for(unsigned i=0;i<32;i++){
        unsigned ref=(32u<<9)|32u;
        int landed=i&1,owned=i&2,live=i&4,aligned=i&8,icon=i&16;
        assert(wcdMatch282(ref,ref,landed,owned,live,aligned,icon)==(i==31));
        assert(!wcdMatch282(ref,ref+1,landed,owned,live,aligned,icon));
        assert(!wcdMatch282(0,0,landed,owned,live,aligned,icon));
    }
    for(int hz=60;hz<=120;hz+=60){
        int first=-1,shown=0,changes=0;
        for(int frame=0;frame<12;frame++){
            int aligned=frame>=3,icon=frame!=4;
            int matched=wcdMatch282(55,55,frame>=2,1,1,aligned,icon);
            int same=first>=0&&frame!=6; // replacement plate invalidates first observation
            int proof=wcdProof280(matched,same,1,(frame-first)/(double)hz);
            if(proof==WCDReset280)first=-1;
            if(proof==WCDPrime280)first=frame;
            int next=wcdYield281(1,matched,aligned&&icon,proof==WCDReady280,shown);
            if(next!=shown)changes++;
            shown=next;
            assert(shown==(frame>=7));
        }
        assert(changes==1);
    }
}
'''
with TemporaryDirectory() as td:
    exe=Path(td)/'home'
    subprocess.run(['cc','-std=c11','-Wall','-Wextra','-Werror','-I',str(root),'-x','c','-','-o',exe],
                   check=True,input=code,text=True)
    subprocess.run([exe],check=True)

if len(sys.argv)>1:
    assert len(sys.argv)==3
    log=Path(sys.argv[2]).read_text()
    assert log.startswith('WCDGlass117 0.5.281 diagnostic')
    assert 'home281 armed=40 landing=40 recovered=0 bounded=40' in log
    assert 'home280 primed=0 lost=0 waited=657 confirmed=0' in log
    import numpy as np
    data=subprocess.check_output(['ffmpeg','-v','error','-i',sys.argv[1],'-vf',
        'crop=400:198:904:154,format=gray','-vsync','0','-f','rawvideo','-'])
    frames=np.frombuffer(data,np.uint8).reshape(-1,198,400)
    assert len(frames)==145
    ink=(frames[:,63:133,249:319]<110).sum(axis=(1,2))
    left=frames[:,76:121,210:216].std(axis=(1,2))
    assert (ink[10:14]>600).all() and left[10]>25 and (left[11:14]<1).all()
    y,x=np.indices(frames.shape[1:])
    radius=np.hypot((x-283.5)/72,(y-97.5)/66)
    rim=frames[:,(radius>.935)&(radius<1.055)].std(axis=1)
    delta=np.abs(frames[91].astype(int)-frames[90])
    assert (ink[80:]>600).all() and rim[90]>20 and max(rim[91:93])<14 and rim[101]>20
    assert not (delta[radius<.5]>10).any() and not (delta[radius>1.25]>10).any()
    print('281 baseline: 145 frames, push rim absent f11-13, return f90/91/92/101',rim[[90,91,92,101]].round(1))
print('PASS 282 home push scope, calibrated backing, bounded fallback and 60/120 Hz ownership')
