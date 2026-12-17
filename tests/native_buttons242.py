"""Scope, material ownership and runtime guards for UIKit buttons."""
from pathlib import Path
import subprocess
import tempfile
root=Path(__file__).resolve().parents[1]
src=(root/'Tweak.m').read_text()
ee7=(root/'EE7Window.inc').read_text()
bar=(root/'WCDBarButtons242.inc').read_text()
prefs=(root/'WCDPreferences.inc').read_text()

def region(t,a,b):
    i=t.index(a)
    return t[i:t.index(b,i)]

routes=region(bar,'static BOOL nativeButtonPage242(', 'static BOOL nativeRoute242(')
for guard in ['!momentsBarKind628(', '!flutterWrapper666(page)', '!flutterTransferPage598(page)',
              'nativeControl246(', 'nativePair246(', 'isEqualToArray:items', 'other.customView!=button.customView',
              'MMNavigationAdaptiveButton','MMNavigationStandardButton']:
    assert guard in routes,guard
assert 'NSClassFromString(' not in routes
for s in ['MMBarButtonItem','MMBarItemCustomView','MMBarButton','proof.foreign','proof.legacy','proof.exhausted',
          'proof.native||proof.container','host.window==bar.window','isWithin(control,host)','items.count==1',
          'page.navigationController.topViewController==page','entry.owner==bar.topItem',
          'button.buttonGroup.barButtonItems.count<=1','holder!=entry.backgroundClaim',
          'if(plan==WCDKeep242)','if(plan==WCDRelease242)','emptyBackgroundSet513(button,NO)']:
    assert s in bar,s
for s in ['addTarget:', 'sendActions', 'hitTest:', 'setHighlighted:', 'addGestureRecognizer:', 'displayLink',
          'layer.mask','addSubview:', 'transform=', 'animateWithDuration:', 'dispatch_after(', 'layoutIfNeeded']:
    assert s not in bar,s
restore=region(src,'static void globalRestoreBackground546(', '@implementation WCDGlobalGlassItem544')
assert 'objc_getAssociatedObject(button,&GlobalNavBackgroundClaim546)!=claim' in restore
assert 'emptyBackgroundSet513(button,[claim isKindOfClass:WCDVisibleClaim242.class])' in restore
apply=region(src,'static NSString *globalApplyItem544(', 'static void returnPrepare670(')
assert apply.index('globalLegacyOwner544(')<apply.index('BOOL reveal=!decision&&custom')<apply.index('nativeRoute242(')<apply.index('UIView *replacement=')
assert 'if(!sides176())for(WCDGlobalGlassItem544 *entry' in src
assert 'if(observeBackground&&emptyBackgroundAPI513(button))' in src
assert 'wcdNeedsBacking242(owned,allowed,inGlass,proof.native||proof.container)' in bar
assert 'BOOL placed=plate&&named(plate,@"UIPlatformGlassInteractionView")&&isWithin(host,plate)' in bar
assert 'WCDVisibleClaim242.class])canClaim=NO;' in apply
assert 'if(!enabled){emptyBackgroundSet513(item,YES);return NO;}' in bar
assert 'if(!sharingAPI239(item))' in bar and 'setSharesBackground:' in bar
assert '_capsule.hidden=!active||native;' in prefs
solo=region(ee7,'static UIButtonConfiguration *nativeStyle246(', 'static BOOL MWEnableGlass242(')
tool=region(ee7,'static BOOL MWEnableGlass242(', 'static UIButton *MWButton(')
for k in ['glassButtonConfiguration','method_getNumberOfArguments(factory)!=2',"type[0]!='@'",
          'isKindOfClass:UIButtonConfiguration.class','buttonWithConfiguration:style primaryAction:nil']:
    assert k in solo,k
for k in ['UIGlassEffect','method_getNumberOfArguments(set)!=3','setInteractive:',"ret[0]!='v'",
          "arg[0]!='B'&&arg[0]!='c'",'objc_msgSend)(effect,setter,YES)','toolbar&&MWEnableGlass242(effect)',
          'material.userInteractionEnabled=live;', 'material.accessibilityElementsHidden=!live;']:
    assert k in tool,k
assert tool.index('toolbar&&MWEnableGlass242(effect)')<tool.index('initWithEffect:effect')
assert ee7.count('MWGlassEntry242()')==1 and ee7.count('MWMaterial(YES)')==1
entry=region(ee7,'UIButton *native=MWGlassEntry242();','self.entry=entry;')
assert entry.index('if(!native){')<entry.index('MWMaterial(NO)')<entry.index('[entry addGestureRecognizer:press]')
assert entry.count('action:@selector(start)')==1 and entry.count('action:@selector(diagnose:)')==1
assert ee7.count('owner=((UIVisualEffectView *)bar.material).contentView;')==1
for s in ['sendActions', 'touchesBegan:', 'sendEvent:', 'transform=', 'animateWithDuration:', 'addAnimation:']:
    assert s not in solo+tool+entry,s

c=r'''
#include "WCDButtonPolicy242.h"
#include <assert.h>
#include <stdio.h>
int main(void){
    int count[4]={0};
    for(unsigned n=0;n<128;n++){
        int page=n&1,exact=n&2,single=n&4,api=n&8,other=n&16,own=n&32,hidden=n&64;
        unsigned plan=wcdBarPlan242(page,exact,single,api,other,own,hidden);
        if((n&31)==15)assert(plan==(hidden?WCDReveal242:WCDKeep242));
        else assert(plan==(own?WCDRelease242:WCDSkip242));
        count[plan]++;
    }
    assert(count[WCDReveal242]==2&&count[WCDKeep242]==2);
    assert(count[WCDRelease242]==62&&count[WCDSkip242]==62);
    for(int start=0;start<2;start++){
        int hidden=start,owned=0,writes=0;
        for(int i=0;i<200;i++){
            int action=wcdBarPlan242(1,1,1,1,0,owned,hidden);
            if(action==WCDReveal242){hidden=0;owned=1;writes++;}
            else assert(action==WCDKeep242);
        }
        assert(!hidden&&writes==start);
        int exit=wcdBarPlan242(0,0,0,1,0,owned,hidden);
        if(exit==WCDRelease242)hidden=1;
        assert(hidden==start);
    }
    for(int i=0;i<16;i++){
        int need=wcdNeedsBacking242(i&1,i&2,i&4,i&8);
        assert(need==(i==3));
    }
    int changes=0,old=0;
    for(int i=0;i<100;i++){
        int next=wcdNeedsBacking242(1,1,i>=40,i>=80);
        if(old!=next)changes++;
        old=next;
    }
    assert(changes==2&&!old);
    puts("PASS 16 backing combinations, delayed material arrival, no duplicate backdrop");
    puts("PASS 128 native scope and ownership cases, 400 steady layouts and restoration");
}
'''
with tempfile.TemporaryDirectory() as td:
    exe=Path(td)/'scope'
    subprocess.run(['cc','-std=c11','-O2','-Wall','-Wextra','-Werror','-I',str(root),'-x','c','-','-o',str(exe)],input=c,text=True,check=True)
    subprocess.run([str(exe)],check=True)
print('PASS verified navigation structures, isolated settings item, native EE7 entry and toolbar wiring')
