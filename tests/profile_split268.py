"""Exercise profile-only native separation and optional device diagnostics."""
from pathlib import Path
import re
import subprocess
import sys
import tempfile

root = Path(__file__).resolve().parents[1]
main = (root/'Tweak.m').read_text()
bar = (root/'WCDBarButtons242.inc').read_text()
stage = (root/'WCDNativeEntry264.inc').read_text()
split = (root/'WCDProfileSplit268.inc').read_text()
slots = (root/'WCDProfileNative262.inc').read_text()
assert 'WCDGlass117 0.5.342 diagnostic' in main
for token in ('profileCommit266', 'profileSettle266', 'profileMaterial266', 'profileArrival266',
              'profile-pair-wait-266', 'profilePair266', 'profileJoined266', 'profilePlatter266',
              'WCDProfilePair266', 'WCDProfilePolicy266'):
    assert token not in main+stage+bar+slots+split
for token in ('layoutIfNeeded', 'setNeedsLayout', 'CADisplayLink', 'NSTimer', 'dispatch_', 'transform=',
              'performWithoutAnimation', 'setCustomView:', 'addTarget:', 'addSubview:', 'addAnimation:',
              'setHighlighted:', 'hitTest:', 'transitionCoordinator', 'UIImage', 'snapshot', 'UIBlurEffect',
              'nativeSurface246(', 'wcgSearchStyleSurface573(', 'backgroundColor=', 'method_setImplementation'):
    assert token not in split, token
assert 'if(items.count>1)return nil;' in main.split('static UIBarButtonItem *profileButton528(')[1].split('\n}')[0]
assert 'if(neighbor==plate){\n            if(profilePage525(page))return NO;' in slots
assert 'if(right&&profilePage525(page)&&page.navigationItem.rightBarButtonItems.count==2)' in main
assert main.index('return profileRoute268(') < main.index('NSString *firstRoute=retainedRoute265(')
assert 'if(split)' in bar and 'if(profileConfigure268(entry,button,host))return entry;' in bar
assert 'stage||(profile268&&profileFlags268(self.topItem.rightBarButtonItems)>0)' in main
assert 'item.rightBarButtonItems.count==2&&profilePage525(page)' in stage
assert 'BOOL split=right&&items.count==2&&profilePage525(page);' in stage
assert 'item.leftBarButtonItem.customView==hosts[i]' in stage
assert 'hidden||(split&&profileShares268(button))' in stage
assert 'if(!pendingSplit&&(firstSide||!pendingButton265(item)))return nil;' in stage
load = main.split('static void profileLoad268(')[1].split('\n}')[0]
assert load.count('originalProfileLoad268(')==1
assert load.index('originalProfileLoad268(')<load.index('profilePreflight268(page)')
assert 'prepareDeclared265(nav.navigationBar,nav,page,NO,NO,1)' in stage
assert 'control.class!=NSClassFromString(@"MMBarButton")' in stage
assert 'if(!pendingSplit)continue;' in stage
assert 'nativeReveal264(state,page,button,hosts[i],globalItem544(state,button),repair,split)' in stage
layout = main.split('static void barLayout(UINavigationBar *self, SEL cmd) {')[1].split('\n}')[0]
assert layout.index('nativeStage265(self,owner,') < layout.index('BOOL ready268=') < layout.rindex('originalBarLayout(self,cmd);')
assert layout.rindex('originalBarLayout(self,cmd);') < layout.index('profileFirstLayout268(') < layout.index('if(late265&&nav')
assert 'profileTransition268(from)||profileTransition268(to)' in main
assert 'profileDuration268(splitStart268,context.isCancelled);' in main
assert 'profileReport268(page,bar,out);' in main
for token in ('sharingAPI239(button)&&emptyBackgroundAPI513(button)', 'button.buttonGroup.barButtonItems.count<=1',
              'profileShares268(button)', 'profileSetShares268(button,NO)', 'emptyBackgroundSet513(button,NO)',
              'profileSetShares268(button,YES)', 'emptyBackgroundSet513(button,YES)', 'WCDProfileClaim268',
              'objc_getAssociatedObject(button,&GlobalNavBackgroundClaim546)==claim', 'splitRepeats268++',
              'plates[0]&&plates[0]==plates[1]', 'wcdProfileGeometry262(', 'UIPlatformGlassInteractionView',
              'profileSplit268 current=', 'firstReady=', 'firstContainers=', 'firstJoined=', 'transitionMs='):
    assert token in split, token
configure = split.split('static BOOL profileConfigure268(')[1].split('\n}')[0]
assert configure.index('if(profileShares268(button))') < configure.index('profileSetShares268(button,NO)') < configure.index('if(emptyBackgroundGet513(button))') < configure.index('emptyBackgroundSet513(button,NO)')
assert 'profileRestore268(button,(WCDProfileClaim268 *)claim)' in main
with tempfile.TemporaryDirectory() as tmp:
    exe = Path(tmp)/'split'
    subprocess.run(['cc','-std=c11','-Wall','-Wextra','-Werror','-O2','-I',str(root),'-x','c','-',
                    '-lm','-o',str(exe)],text=True,check=True,input=r"""
#include <assert.h>
#include "WCDProfilePolicy268.h"
#include "WCDProfilePolicy262.h"
#include "WCDEntryPolicy265.h"
int main(void){
    assert(wcdProfileHost268(0,0,1)&&!wcdProfileHost268(0,0,0));
    assert(wcdProfileHost268(48,44,0)&&!wcdProfileHost268(104,44,0));
    assert(wcdProfileHost268(32,32,1)&&!wcdProfileHost268(104,44,1));
    assert(!wcdProfileHost268(NAN,44,0)&&!wcdProfileHost268(48,INFINITY,1));
    int a=wcdProfileGeometry262(48,44,48,44), b=wcdProfileGeometry262(48,44,104,44);
    assert(wcdIndependent268(a,a,0)==2&&wcdIndependent268(a,b,0)==1);
    assert(wcdIndependent268(b,b,1)==0&&wcdIndependent268(a,a,1)==0);
    for(unsigned mask=0;mask<16;mask++){
        unsigned held[2]={0},writes[2]={0};
        unsigned initial[2]={mask&3,mask>>2};
        for(int pass=0;pass<2000;pass++)for(int i=0;i<2;i++){
            unsigned flags=pass?0:initial[i];
            unsigned current=wcdProfileFlags268(flags&1,flags&2);
            assert(current==flags);
            unsigned plan=wcdFirst265(pass>0,!pass,pass>0,pass>0,held[i],current,0,0);
            if(plan==WCDPrepare265||plan==WCDRepair265){
                held[i]|=current;
                writes[i]+=!!(current&1)+!!(current&2);
            }
            assert(held[i]==initial[i]);
            assert(writes[i]==(unsigned)(!!(initial[i]&1)+!!(initial[i]&2)));
        }
        for(int i=0;i<2;i++)for(unsigned current=0;current<4;current++)for(int owner=0;owner<2;owner++){
            unsigned restore=0;
            for(unsigned bit=1;bit<=2;bit*=2)
                if(wcdProfileRestore268(held[i],bit,current&bit,owner))restore|=bit;
            assert(restore==(owner?(initial[i]&~current):0u));
        }
    }
    for(int mask=0;mask<512;mask++){
        int top=mask&1,push=mask&2,attached=mask&4,local=mask&8,held=mask&16;
        int pending=wcdProfileFlags268(mask&32,mask&64);
        int conflict=mask&128,pressing=mask&256;
        unsigned action=wcdFirst265(top,push,attached,local,held,pending,conflict,pressing);
        int write=action==WCDPrepare265||action==WCDRepair265;
        assert(write==((attached?(top&&local):(top||push))&&pending&&!conflict&&!pressing));
    }
}
""")
    subprocess.run([str(exe)],check=True)
print('268: 16 initial pairs, 64000 item checks, 256 restores and 512 eligibility cases passed')
for path in sys.argv[1:]:
    log=Path(path).read_text()
    assert log.startswith(('WCDGlass117 0.5.268 diagnostic','WCDGlass117 0.5.273 diagnostic','WCDGlass117 0.5.274 diagnostic','WCDGlass117 0.5.275 diagnostic','WCDGlass117 0.5.276 diagnostic','WCDGlass117 0.5.277 diagnostic','WCDGlass117 0.5.278 diagnostic','WCDGlass117 0.5.279 diagnostic','WCDGlass117 0.5.280 diagnostic','WCDGlass117 0.5.281 diagnostic','WCDGlass117 0.5.282 diagnostic','WCDGlass117 0.5.283 diagnostic','WCDGlass117 0.5.284 diagnostic','WCDGlass117 0.5.285 diagnostic','WCDGlass117 0.5.286 diagnostic','WCDGlass117 0.5.287 diagnostic','WCDGlass117 0.5.288 diagnostic','WCDGlass117 0.5.289 diagnostic','WCDGlass117 0.5.290 diagnostic','WCDGlass117 0.5.291 diagnostic','WCDGlass117 0.5.292 diagnostic','WCDGlass117 0.5.293 diagnostic','WCDGlass117 0.5.294 diagnostic','WCDGlass117 0.5.295 diagnostic','WCDGlass117 0.5.296 diagnostic','WCDGlass117 0.5.297 diagnostic','WCDGlass117 0.5.298 diagnostic','WCDGlass117 0.5.299 diagnostic','WCDGlass117 0.5.300 diagnostic','WCDGlass117 0.5.301 diagnostic','WCDGlass117 0.5.302 diagnostic','WCDGlass117 0.5.303 diagnostic','WCDGlass117 0.5.304 diagnostic','WCDGlass117 0.5.305 diagnostic','WCDGlass117 0.5.306 diagnostic','WCDGlass117 0.5.307 diagnostic','WCDGlass117 0.5.308 diagnostic','WCDGlass117 0.5.309 diagnostic','WCDGlass117 0.5.310 diagnostic','WCDGlass117 0.5.311 diagnostic','WCDGlass117 0.5.312 diagnostic','WCDGlass117 0.5.313 diagnostic','WCDGlass117 0.5.314 diagnostic','WCDGlass117 0.5.315 diagnostic','WCDGlass117 0.5.316 diagnostic','WCDGlass117 0.5.317 diagnostic','WCDGlass117 0.5.318 diagnostic','WCDGlass117 0.5.319 diagnostic','WCDGlass117 0.5.320 diagnostic','WCDGlass117 0.5.321 diagnostic','WCDGlass117 0.5.322 diagnostic','WCDGlass117 0.5.323 diagnostic','WCDGlass117 0.5.324 diagnostic','WCDGlass117 0.5.325 diagnostic','WCDGlass117 0.5.326 diagnostic','WCDGlass117 0.5.327 diagnostic','WCDGlass117 0.5.328 diagnostic','WCDGlass117 0.5.330 diagnostic','WCDGlass117 0.5.331 diagnostic','WCDGlass117 0.5.332 diagnostic','WCDGlass117 0.5.333 diagnostic','WCDGlass117 0.5.334 diagnostic','WCDGlass117 0.5.335 diagnostic','WCDGlass117 0.5.336 diagnostic','WCDGlass117 0.5.337 diagnostic','WCDGlass117 0.5.338 diagnostic','WCDGlass117 0.5.339 diagnostic','WCDGlass117 0.5.340 diagnostic','WCDGlass117 0.5.341 diagnostic','WCDGlass117 0.5.342 diagnostic'))
    row=re.search(r'^profileSplit268 (.+)$',log,re.M)
    assert row
    data=dict(x.split('=',1) for x in row[1].split())
    for key,want in dict(current='1',containers='2',joined='0',sharesBackground='0,0',
                         hidesSharedBackground='0,0',firstItems='2',firstReady='1',firstContainers='2',
                         firstJoined='0',firstShares='0,0',firstHides='0,0',failures='0').items():
        assert data[key]==want,(key,data[key])
    assert int(data['firstLayouts'])>0
    print('268 device sample matches geometry and flags, repeatWrites',data['repeatWrites'],'transitionMs',data['transitionMs'])
