"""Single home button admission and paired profile glyph continuity under load."""
from pathlib import Path
from tempfile import TemporaryDirectory
import re, subprocess

root=Path(__file__).resolve().parents[1]
def read(name):return (root/name).read_text()
src=read('Tweak.m')
flow=read('.github/workflows/build.yml')
land=read('WCDHomeLanding281.inc')
stage=read('WCDHomeStage283.inc')
guard=read('WCDOwnedButtons281.inc')
proof=read('WCDHomeReturn280.inc')
glyph=read('WCDProfileGlyph273.inc')
queue=read('WCDProfileRefresh274.inc')
for key in ('home283 staged=', 'profile283 boundary=', 'WCDGlass117 0.5.283 diagnostic'):
    assert key in src and key in flow,key
assert 'if(!item.customView.window)homeStage283(hold,page,item);' in land
assert land.index('homeCloseStage283(hold,stayed)')<land.index('if(!ticket||ticket.hold!=hold)')
for key in ('!hold.nativeHome637||hold.emptyPairMode516','hold.nav!=page.navigationController',
            'host.window||badgeItemBar(host)','steadyMerged512(host,bar)','!emptyBackgroundGet513(item)',
            'control.tracking||control.highlighted||control.selected','tabOwned265(page,item)',
            'state.items.count>=16','entryCandidate264(state,page,item,YES,NO,YES,NO,YES,NO,&plan)',
            'plan!=WCDPrepare265','nativeReveal264(state,page,item,host,nil,NO,NO)',
            'entry.backgroundClaim!=claim','owner.rightBarButtonItem==entry.button',
            'entry.host==entry.button.customView','undoStage265(hold.bar,@[entry])'):
    assert key in stage,key
assert 'tabControl265(' not in stage.split('static void homeCloseStage283',1)[1]
assert guard.index('homeIncoming283(page,bar,item,entry)')<guard.index('if(visualFinishing)return NO;')
assert 'if(!pair&&!share&&(visualFinishing||!host.window)' in guard
assert 'homeTicket283(page,bar,entry.button)' in src
assert 'ticket.item!=item' in guard and 'ticket.host!=host' in guard and 'ticket.window!=bar.window' in guard
lite=proof.split('static BOOL homeLight283(',1)[1].split('static BOOL homeProof280(',1)[0]
assert 'control.subviews.count>8' in lite and 'tabOwned265(record.page,ticket.item)' in lite
assert 'plusPresentation515(icon,&actual,&model)' in lite and 'plusPresentation515(plate,' in lite
assert 'homeMaterial280(' not in lite and 'plusIconReady515(' not in lite
assert 'record.returnLite283==lite' in proof and 'if(lite){' in proof
assert 'work==WCDOff283' in glyph and 'profileInspect280(state,page,YES)' in glyph
assert 'if(state.glyphDeferred283>=2||!profileRenewal276' in queue
assert queue.count('dispatch_async(')==1
deferred=queue.split('if(light||NSProcessInfo.processInfo.thermalState==NSProcessInfoThermalStateSerious){',1)[1]
assert deferred.index('profileBoundary280(live,current)')<deferred.index('return;')<deferred.index('profileForeground273(')
finder=src.split('static void profileFinder283(',1)[1].split('static void profileMediaSync629(',1)[0]
assert 'strip.subviews.count!=5' in finder and 'finderRebuilt283++' in finder
assert not re.search(r'\.(?:image|opacity|bounds|hidden|contents|frame|alpha|transform)\s*=(?!=)',finder+stage+lite)
for key in ('dispatch_after','CADisplayLink','UIUpdateLink','snapshotView','addSubview:',
            'layoutIfNeeded','setNeedsLayout','removeAllAnimations','addTarget:'):
    assert key not in stage+lite+finder+queue,key
code=r'''
#include <assert.h>
#include "WCDEntryPolicy265.h"
#include "WCDNavigationPolicy280.h"
#include "WCDNavigationPolicy281.h"
#include "WCDContinuity283.h"
int main(void){
    for(int k=-1;k<6;k++){
        assert(wcdWork283(k,1)==WCDOff283);
        assert(wcdWork283(k,0)==((k==0||k==1)?WCDFull283:k==2?WCDLight283:WCDOff283));
    }
    for(int i=0;i<128;i++){
        int held=i&1,finish=i&2,land=i&4,attached=i&8,dest=i&16,top=i&32,own=i&64;
        int allow=own&&top&&!land&&((finish&&attached&&dest)||(!finish&&held&&!attached));
        assert(wcdIncoming283(held,finish,land,attached,dest,top,own)==allow);
        assert(wcdStable283(held,finish,land,attached,dest,top,own)==((i&31)==31&&(i&96)));
    }
    assert(wcdFirst265(0,1,0,0,0,1,0,0)==WCDPrepare265);
    assert(wcdFirst265(0,1,0,0,1,1,0,0)==WCDRepair265);
    assert(wcdFirst265(0,1,0,0,0,1,1,0)==WCDWait265);
    for(int hz=60;hz<=120;hz+=60){
        int prime=-1,shown=0,flips=0;
        for(int i=0;i<40;i++){
            int aligned=i>12,ink=i<6||i>=19;
            int good=wcdStable283(1,1,1,aligned,ink,i>=14,shown);
            int proof=wcdProof280(good,prime>=0,1,(i-prime)/(double)hz);
            if(proof==WCDReset280)prime=-1;
            if(proof==WCDPrime280)prime=i;
            int next=wcdYield281(1,good,aligned,proof==WCDReady280,shown);
            flips+=next!=shown;shown=next;
            assert(shown==(i>=20));
        }
        assert(flips==1);
        // The observed blank spans nine 60 Hz intervals in the live pair.
        for(int i=0;i<9*hz/60;i++){
            assert(wcdCarrier281(1,0)==2);
            assert(wcdBridge280(i/(double)hz,.15,0)>0);
        }
        assert(!wcdBridge280(.15,.15,0));
    }
}
'''
with TemporaryDirectory() as td:
    exe=Path(td)/'nav'
    subprocess.run(['cc','-std=c11','-Wall','-Wextra','-Werror','-I',str(root),'-x','c','-','-o',exe],
                   check=True,input=code,text=True)
    subprocess.run([exe],check=True)
print('PASS 283 thermal paths, home stage and cancellation, visible backing, paired glyph scope')
import sys
if len(sys.argv)>1:
    # Optional historical evidence only: 282 home clip, profile clip, profile log, home log.
    from pathlib import Path
    import subprocess
    import numpy as np
    assert len(sys.argv)==5
    home_clip,profile_clip,profile_log,home_log=sys.argv[1:]
    for path,page in ((profile_log,'ContactInfoViewController'),(home_log,'NewMainFrameViewController')):
        log=Path(path).read_text()
        assert log.startswith('WCDGlass117 0.5.282 diagnostic') and 'chatClass='+page in log
        assert 'reduceTransparency=0 lowPower=0 thermal=2 homeAllowed=1' in log
        assert 'home282 trips=0 reference=0 pushGuard=0 steadyGuard=0 matched=0 settled=0' in log
        assert 'home281 armed=15 landing=15 recovered=0 bounded=15' in log
        assert 'profileGlyph275 armed=0 ticks=0' in log and 'profileGlyph279 paired=0 bridged=0' in log

    def crop282(path,x,y,w,h,start,end):
        # Zero-based 60 Hz frames. Do not resample or duplicate a missing frame.
        vf=f"select='between(n,{start},{end})',crop={w}:{h}:{x}:{y},format=gray"
        data=subprocess.check_output(['ffmpeg','-v','error','-threads','3','-i',path,'-vf',vf,
                                      '-vsync','0','-f','rawvideo','-'])
        return np.frombuffer(data,np.uint8).reshape(end-start+1,h,w)
    def ink282(a,x):
        return (a[:,63:133,x-35:x+35]<110).sum(axis=(1,2))
    def rim282(a,x):
        return a[:,76:121,x-74:x-68].std(axis=(1,2))

    home282=crop282(home_clip,904,154,400,198,0,120)
    ink=ink282(home282,284)
    edge=rim282(home282,284)
    assert ink[19]>600 and edge[18]>25 and edge[19]<1
    assert (ink[80:86]>600).all() and (edge[80:86]<1).all()
    assert not ink[86:99].any() and ink[99]>400 and edge[105]>25

    # The two glyphs blank for nine frames. The rims and back button remain.
    profile282=crop282(profile_clip,0,154,1320,1680,82,96)
    for x in (1008,1188):
        ink=ink282(profile282,x)
        assert ink[0]>250 and not ink[1:10].any() and (ink[10:]>250).all()
        assert (rim282(profile282,x)>25).all()
    assert (ink282(profile282,132)>400).all()
    # The video thumbnails blank on the exact frame when the glyphs reappear.
    tiles=np.stack([profile282[:,1528:1652,x:x+124] for x in range(385,1006,155)],axis=1)
    shown=tiles.std(axis=(2,3))>20
    assert shown[:10].all() and not shown[10:13].any()
    assert shown[13].tolist()==[True,False,True,False,False] and shown[14].all()
    assert np.abs(tiles[14].astype(int)-tiles[9]).mean()<1
    moments=profile282[:,1176:1341,380:1160]
    assert np.abs(moments[10].astype(int)-moments[9]).mean()<1
    print('282 baseline at 60 Hz: thermal=2, home glyph gap f86-98, profile pair gap f83-91, video gap f92-94, full recovery f96')
