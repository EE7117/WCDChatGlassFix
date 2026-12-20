"""Continuity boundaries. Optional 279 diagnostics in attachment order (profile, home, home)."""
from pathlib import Path
import re
import subprocess
import sys
from tempfile import TemporaryDirectory

root = Path(__file__).resolve().parents[1]
def read(name):
    return (root/name).read_text()

src=read('Tweak.m')
home=read('WCDHomeReturn280.inc')
profile=read('WCDProfileGlyph273.inc')
bridge=read('WCDProfileVisibility279.inc')
queue=read('WCDProfileRefresh274.inc')
flow=read('.github/workflows/build.yml')
for marker in ('WCDGlass117 0.5.283 diagnostic','home280 primed=', 'profileGlyph280 early='):
    assert marker in src and marker in flow
for token in ('record.returnOwner280==owner','record.returnPlate280==plate',
              'record.returnBacking280==backing','pass!=record.returnPass280','backing.presentationLayer',
              'unsigned budget=16','depth>=3','homePlusLayerVisible(button,root)','wcdProof280(good,'):
    assert token in home,token
for token in ('if(returning&&!independent&&!retained&&!group&&',
              'state.plusPass280++;homePlusSync(h,page,state);','wcdYield281(nativeDraws&&!emptyBackgroundGet513(standalone),painted,aligned,ready,r.glass.hidden)',
              'homePlusScheduleChecks(host,vc,s)','profileBoundary280(current,shown);'):
    assert token in src,token
bar=src.split('static void barLayout(UINavigationBar *self, SEL cmd) {')[1].split('\n}',1)[0]
assert bar.rindex('originalBarLayout(self,cmd);') < bar.index('profileBoundary280(pre,profile268);')
for token in ('profileIdle273(state,page)','profileNativeSlot262(','depths[i]!=6',
              'dim[i].superlayer!=plate.layer','SwiftUI._UIInheritedView',
              'profileFlags268(pair)==0','state.glyphBusy276=YES','@finally{state.glyphBusy276=NO;}',
              'if(boundary||dim[i])continue;','profileRecover280(state,icons[0],icons[1]);'):
    assert token in profile,token
assert queue.index('if(host&&!visualBarLayout518&&!state.priming666)') < queue.index('dispatch_async(')
for token in ('profileBright280(left)&&profileBright280(right)','actual.opacity<.99',
              'layer.opacity<.99','state.glyphBrightAt280=0','wcdBridge280(now,until,active)',
              'hold.duration=duration','until>0?until:now+duration','glyphVisibilityKey279'):
    assert token in bridge,token
for token in ('UIUpdateLink','CADisplayLink','snapshotView','dispatch_after','addSubview:',
              'removeAllAnimations','layoutIfNeeded','setNeedsLayout','setSharesBackground:', 'emptyBackgroundSet513('):
    assert token not in home+bridge+profile+queue,token
assert not re.search(r'\.(opacity|hidden|image|alpha|contents|transform)\s*=(?!=)',home+bridge)

# Use the exact shipped C predicates in simulated observation sequences.
code=r'''
#include <assert.h>
#include <math.h>
#include "WCDNavigationPolicy280.h"
int main(void){
    for(int hz=60;hz<=120;hz+=60){
        double tick=1./hz;
        assert(wcdProof280(0,0,0,0)==WCDReset280);
        assert(wcdProof280(1,0,0,0)==WCDPrime280);
        // Even an expensive nested layout in this same pass cannot retire the backup.
        for(int j=0;j<100;j++)assert(wcdProof280(1,1,0,tick*j)==WCDWait280);
        assert(wcdProof280(1,1,1,.001)==WCDWait280);
        assert(wcdProof280(1,1,1,tick)==WCDReady280);
        // Swapped plate, new return, lost coverage, late models, cancelled navigation.
        assert(wcdProof280(1,0,1,2*tick)==WCDPrime280);
        assert(wcdProof280(0,1,1,3*tick)==WCDReset280);
        assert(wcdProof280(1,0,1,4*tick)==WCDPrime280);
        assert(wcdProof280(0,1,1,5*tick)==WCDReset280);
        // The 279 drop lasted about 100ms in the reference sequence.
        double end=wcdBridge280(0,0,0);
        assert(end==.15);
        for(int frame=1;frame<hz/10;frame++){
            double now=frame*tick;
            assert(!wcdBridge280(now,end,1));
            double remainder=wcdBridge280(now,end,0);
            assert(remainder>0 && fabs(now+remainder-end)<1e-9);
        }
        assert(!wcdBridge280(end,end,0));
        assert(!wcdBridge280(end+tick,end,0));
        // Bright model but dim presentation cannot advance either observation.
        for(int a=0;a<2;a++)for(int b=0;b<2;b++)for(int busy=0;busy<2;busy++){
            int ready=a&&b&&!busy;
            assert((wcdProof280(ready,1,1,tick)==WCDReady280)==ready);
        }
    }
    assert(!wcdMaterial280(1,1,1,0,0,0));
    assert(!wcdMaterial280(.95,1,1,1,1,1));
    assert(!wcdMaterial280(1,.89,1,1,1,1));
    assert(!wcdMaterial280(1,1,.89,1,1,1));
    assert(!wcdMaterial280(NAN,1,1,1,1,1));
    assert(wcdMaterial280(1,.9,.9,0,1,0));
    assert(wcdMaterial280(1,1,1,1,0,0));
    assert(wcdMaterial280(1,1,1,0,0,.1));
    return 0;
}
'''
with TemporaryDirectory() as temp:
    exe=Path(temp)/'timing'
    subprocess.run(['cc','-std=c11','-O2','-Wall','-Wextra','-Werror','-I',str(root),'-x','c','-','-lm','-o',exe],
                   input=code,text=True,check=True)
    subprocess.run([exe],check=True)

if len(sys.argv)>1:
    assert len(sys.argv)==4
    logs=[Path(path).read_text() for path in reversed(sys.argv[1:])]
    def field(log,row,name):
        line=re.search('^'+row+r' (.+)$',log,re.M)[1]
        return int(re.search(r'\b'+name+r'=(\d+)',line)[1])
    for i,log in enumerate(logs):
        assert log.startswith('WCDGlass117 0.5.279 diagnostic')
        assert field(log,'homeNative637','single')==field(log,'nav279','handoff')==13+i*3
        assert field(log,'nav279','cover')==0
        assert field(log,'profileGlyph279','bridged')==field(log,'profileGlyph275','dim')==[5,5,6][i]
        assert field(log,'profileGlyph279','hidden')==0
        assert field(log,'profileGlyph279','depth')==6
    nodes={}
    matches=0
    for row in logs[-1].splitlines():
        hit=re.match(r'^(\d+) parent=(\d+) depth=(\d+) (\S+) rect=',row)
        if not hit:continue
        idx,parent,depth,kind=hit.groups()
        nodes[idx]=(parent,kind)
        if depth!='21' or kind!='UIImageView' or '{27, 27}' not in row:continue
        chain=[]
        while idx in nodes and len(chain)<8:
            idx,name=nodes[idx];chain.append(name)
        if len(chain)==8 and chain[-1].endswith('UIPlatformGlassInteractionView'):
            assert chain[6]=='SwiftUI._UIInheritedView' and chain[2]=='MMBarItemCustomView'
            matches+=1
    assert matches==2
    print('279 evidence confirmed: compact transfers 13/16/19, paired drops 5/5/6, both depth-6 paths')
print('PASS 280 material coverage, stable handoff, ownership changes and paired recovery at 60/120 Hz')
