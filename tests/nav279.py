"""Three navigation regressions. Optional 278 fixtures: room, home, profile, home video, profile video."""
from pathlib import Path
from tempfile import TemporaryDirectory
import re, subprocess, sys

root=Path(__file__).resolve().parents[1]
def read(name):return (root/name).read_text()
main=read('Tweak.m')
nav=read('WCDNativeEntry264.inc')
glyph=read('WCDProfileGlyph273.inc')
bridge=read('WCDProfileVisibility279.inc')
refresh=read('WCDProfileRefresh274.inc')
def function(text,start):
    i=text.index(start)
    return text[i:text.index('\n}',i)+2]+'\n'

home=function(nav,'static BOOL homeReturnSingle279(')
for check in ('!hold.nativeHome637','hold.emptyPairMode516','hold.bar!=bar','hold.home!=page',
              'hold.nav.topViewController!=page','!homeNativeBar637','bar.topItem!=page.navigationItem',
              '&PlusLiveItem520Key','rightBarButtonItems.count!=1','host.window==bar.window',
              'isWithin(host,bar)','tabControl265(page,button,host)','!steadyMerged512(host,bar)'):
    assert check in home,check
assert 'held&&(pushing||!homeReturnSingle279(' in nav and 'if(held&&!tab)continue;' in nav
assert nav.index('if(held&&!tab)continue;')<nav.index('if(!entryCandidate264(')<nav.index('nativeReveal264(')
update=function(main,'static void homePlusUpdate(UIView *host,UIViewController *vc,WCGCardState *s){')
for check in ('!proxyOwns&&!wideModel&&!widePresented','!returning&&nativeVisible246(',
              'if(!returning&&narrow','if((returning||plateChanged)&&!nativeDraws)',
              'BOOL grace=!returning&&','homePlusDraws279(plate,host,returning,returning?&candidate:NULL)','tabReserved265('):
    assert check in update,check
assert 'returning?profileLayerHasPaint527(l.presentationLayer)' in main
assert 'p&&b&&w&&homePlusLayerCovers(p,b,w)' in main
assert 'roomInfo279(page)' in function(main,'static BOOL managedTitle195(')
title=function(main,'static void settingsTitleSync529(')
for check in ('room?roomTitle279','direct||suffix||room','settings||device||record||room',
              'settingsTitleWidth596','belowSubview:foreground','visualHoldForBar(bar)'):
    assert check in title,check
assert 'kind==WCGGroupRoomSettings545&&root.window&&!visualBarLayout518' in main
assert 'if(one)return nil;' in function(main,'static UIView *roomTitle279(')
assert 'roomInfo279(page)&&roomTitle279(page,bar)==view' in main
assert 'profileRelease279(state);' in refresh
for check in ('profileIdle273(state,page)','profileNativeSlot262(','!next||next==plate','layer!=plate.layer',
              'depths[0]==depths[1]','dim[0]!=dim[1]','!multiple&&dim[0]&&dim[1]'):
    assert check in glyph,check
assert glyph.index('if(layer!=plate.layer)return;')<glyph.index('profileKeepPair279(')
for check in ('removeAllAnimations','dispatch_', 'setNeedsLayout','addSubview:', 'layoutIfNeeded',
              'UIUpdateLink','CADisplayLink','snapshotView','setSharesBackground:', 'emptyBackgroundSet513('):
    assert check not in bridge+home+title,check
assert not re.search(r'\.(image|contents|opacity|hidden|alpha|transform)\s*=(?!=)',bridge)
for check in ('profileRenewal276(state,page.navigationItem)','state.settledProfile274==page',
              'a.highlighted||b.highlighted','hold.removedOnCompletion=YES','now<state.glyphBridgeUntil279'):
    assert check in bridge,check
for marker in ('nav279 homeEarly=', 'profileGlyph279 paired='):
    assert marker in main and marker in read('.github/workflows/build.yml')

# Run the shipped predicates, including the 1pt title host with a 105pt label.
c=r'''
#include <assert.h>
#include <math.h>
typedef int BOOL;
typedef double CGFloat;
typedef struct {struct {double x,y;} origin;struct {double width,height;} size;} CGRect;
#define CGRectGetMidX(t) ((t).origin.x+(t).size.width*.5)
#define CGRectGetMidY(t) ((t).origin.y+(t).size.height*.5)
#define CGRectMake(x,y,w,h) ((CGRect){{x,y},{w,h}})
#define CGRectNull CGRectMake(NAN,NAN,0,0)
#define MIN fmin
#define MAX fmax
#define NO 0
'''
c+=function(main,'static CGRect titleCapsuleFrame195(')+function(bridge,'static BOOL profileDrop279(')
c+=r'''
int main(void){
    CGRect label=CGRectMake(-52,0,105,36);
    CGRect frame=titleCapsuleFrame195(label,105,288,1);
    assert(CGRectGetMidX(frame)==.5 && frame.size.width==133 && frame.size.height==36);
    assert(isnan(titleCapsuleFrame195(label,105,100,1).origin.x));
    assert(titleCapsuleFrame195(label,105,120,1).size.width==120);
    for(int renewal=0;renewal<2;renewal++)for(int i=-1;i<=30;i++){
        double age=i/100.;
        int allow=renewal||(i>=0&&i<=25);
        assert(profileDrop279(renewal,age,0,0,0,0)==allow);
        assert(profileDrop279(renewal,age,1,1,1,1)==allow);
        assert(!profileDrop279(renewal,age,1,0,1,1));
        assert(!profileDrop279(renewal,age,0,0,.5,.5));
        assert(!profileDrop279(renewal,age,0,0,0,1));
        assert(!profileDrop279(renewal,age,1,1,0,0));
        assert(!profileDrop279(renewal,age,0,0,.01,.09));
        assert(!profileDrop279(renewal,age,0,0,NAN,0));
    }
}
'''
with TemporaryDirectory() as td:
    exe=Path(td)/'nav'
    subprocess.run(['cc','-std=c11','-Wall','-Werror','-x','c','-','-lm','-o',exe],input=c,text=True,check=True)
    subprocess.run([exe],check=True)

if len(sys.argv)>1:
    assert len(sys.argv)==6
    room,home,profile=[Path(p).read_text() for p in sys.argv[1:4]]
    for log in (room,home,profile):assert log.startswith('WCDGlass117 0.5.278 diagnostic')
    assert re.search(r'groupRoomPage547=ChatRoomInfoViewController .* title=0 ',room)
    assert re.search(r'MMTitleView rect=.*bounds=\{\{0, 0\}, \{1, 36\}\}.*clips=0.*\n.*MMUILabel rect=.*\{105, 36\}',room)
    assert 'home native single plus' in home and 'result=tab-system-265' in home
    assert 'profileSplit268 current=1 containers=2 joined=0' in profile
    # Historical failure reproduced. Do not weaken the device acceptance
    # check in profile_split268.py (it still requires two at first layout).
    assert 'firstReady=1 firstContainers=0 firstJoined=0' in profile
    assert 'profileNative262 left=1 right=2 unhidden=3 interactive=3 backing=3' in profile
    assert re.search(r'profileGlyph275 .* blocked=0 dim=3 ',profile)
    assert re.search(r'profileGlyph274 settled=3 .*replaced=0 changed=0 gaps=0 ',profile)
    import numpy as np
    def pixels(path):
        data=subprocess.check_output(['ffmpeg','-v','error','-i',path,'-vf',
            'fps=60,crop=400:198:904:154,format=gray','-f','rawvideo','-'])
        return np.frombuffer(data,np.uint8).reshape(-1,198,400)
    def ink(a,x):return (a[:,63:133,x-35:x+35]<110).sum(axis=(1,2))
    def rim(a,x):return a[:,76:121,x-74:x-68].std(axis=(1,2))
    home,profile=map(pixels,sys.argv[4:])
    assert (ink(home,284)[76:86]>600).all()
    assert (rim(home,284)[76:85]<1).all() and rim(home,284)[85]>4
    for x in (104,284):
        counts=ink(profile,x)
        assert counts[57]>250 and counts[64]>250 and not counts[58:64].any()
        assert (rim(profile,x)[57:65]>15).all()
    print('278 baseline at 60 Hz: nine home frames without the rim, six profile frames without both icons')
print('PASS home pop ownership, hosted group title geometry, paired drop and bridge lifetime')
