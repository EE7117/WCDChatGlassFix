"""Native glass backing ownership, cancellation and fallback checks, no iOS required."""
from pathlib import Path
import hashlib
import subprocess
import tempfile

root=Path(__file__).resolve().parents[1]
src=(root/'Tweak.m').read_text()
glass=(root/'WCDNativeSurface246.inc').read_text()
prefs=(root/'WCDPreferences.inc').read_text()
bar=(root/'WCDBarButtons242.inc').read_text()
ee=(root/'EE7Window.inc').read_text()
def region(t,a,b):
    start=t.index(a)
    return t[start:t.index(b,start)]
for f,h in [('WCDNativeGlass239.inc','2a5d3440adc5e6103c385eca991609ed8e9f52bee971416ad1163cdb7aa243c2'),
            ('WCDFeedHeader205.inc','5d6132e5d11a4b3700006d918ae1213674e253c360b41ef2985b344eeb0e3572')]:
    code=(root/f).read_bytes()
    if f=='WCDNativeGlass239.inc':
        guard=b"""                // The shared owner still manages grouping. A staged item
                // already has exactly one restorer for its visibility.
                if(objc_getAssociatedObject(item,&GlobalNavBackgroundClaim546))request&=~WCDHidden239;
"""
        assert code.count(guard)==1
        code=code.replace(guard,b'')
    if f=='WCDFeedHeader205.inc':
        # Only the middle title renderer changed. Pin the remainder, including
        # both side buttons, input transparency and foreground layout.
        renderer=b'i==1?titleControlBacking303(bounds,frame.size.height/2,canvas):nil'
        assert code.count(renderer)==1
        code=code.replace(renderer,b'i==1?titleBacking288(bounds,frame.size.height/2,canvas):nil')
    assert hashlib.sha256(code).hexdigest()==h
assert 'WCDGlass117 0.5.338 diagnostic' in src
for word in ('WCDRightCapsule243','WCDMomentButton244','WCDMomentsHaptic245','UIImpactFeedbackGenerator',
             'transform=', 'animateWithDuration:', 'addAnimation:', 'dispatch_after(', 'dispatch_async(',
             'hitTest:', 'sendActions','addTarget:', 'addGestureRecognizer:', 'method_setImplementation'):
    assert word not in glass+bar,word
for word in ['weakToWeakObjectsMapTable','__weak WCDNativeSurface246','v.tracking!=touch',
             'source.window==window','objectForKey:source]==v','source.touchInside','UITouchPhaseCancelled',
             'UITouchPhaseEnded','if(!self.window)[self reset246]', 'view.accessibilityElementsHidden=YES',
             'view.userInteractionEnabled=NO','depth<10','wcdPress246(', 'if(hidden)[self reset246]']:
    assert word in glass,word
observer=region(src,'static void messageInstallMediaTouch615(void){','        if(voice&&voice.table.window==window)')
assert observer.count('nativeAfterEvent246(window,touch)')==1
assert observer.rindex('prior)(window,sel,event)')<observer.index('nativeAfterEvent246(window,touch)')
assert '[nativeTracking246 reset246]' in src.split('addObserverForName:UIApplicationWillResignActiveNotification')[-1][:620]
route=region(src,'static NSString *globalApplyItem544(', 'static void returnPrepare670(')
assert route.index('globalLegacyOwner544(')<route.index('external-native-unread')<route.index('nativeRoute242(')<route.index('nativeSurface246(')<route.index('nativeBind246(surface,control)')
assert 'nativeHost&&shared==0' in route and 'nativeHost&&!barePlate246' in route
assert 'other.buttonGroup.barButtonItems.count<=1' in bar and 'eligibleSide' in bar
assert 'nativeVisible246(bar,items[0]' in src and 'nativeVisible246(bar,items[1]' in src
assert 'nativeVisible246(bar,vc.navigationItem.leftBarButtonItem' in src
assert 'nativeVisible246(bar,vc.navigationItem.rightBarButtonItem' in src
assert 'nativeBind246(g,host)' in src and 'nativeBind246(glass,globalForeground544(host))' in src
assert 'nativeBind246(glass,[row' in src and 'record.glass=nativeSurface246(' in src
assert 'WCDNativePill246.class:WCGMomentsPill659.class' in src
assert '[live.contentView addSubview:row]' in src and '[_live246.contentView addSubview:_field]' in prefs
assert 'if(!_field.isFirstResponder)' in prefs
assert 'renderer.highlighted=_pressed246' in prefs and '_capsule.pressed246=NO' in prefs
assert 'nativeStyle246()' in ee and 'nativeStyle246()' in src and 'nativeStyle246()' in prefs
assert 'MWEnableGlass242(effect)' in src and 'style,radius,tint,live&&attempt==0' in src
assert 'wcdSingleRow246(' in src and 'nativeRow246([state.selectionSurfaces560 objectForKey:cell],cell,NO)' in src
assert 'nativeRow246(old,cell,NO)' in src
print('PASS 242 timeline + feed header hashes, shared material order, original event owner, reuse and cancellation wiring')
c=r'''
#include <assert.h>
#include <stdio.h>
#include "WCDPressPolicy246.h"
int main(void){
    int stop=0,in=0,out=0;
    for(int n=0;n<64;n++){
        unsigned r=wcdPress246(n&1,n&2,n&4,n&8,n&16,n&32);
        if((n&7)!=7 || !(n&40)){assert(r==WCDStop246);stop++;}
        else if((n&24)==8){assert(r==WCDOutside246);out++;}
        else{assert(r==WCDInside246);in++;}
    }
    assert(in==4&&out==2&&stop==58);
    for(int t=0;t<1000;t++){
        assert(wcdPress246(1,1,1,1,1,0)==WCDInside246);
        assert(wcdPress246(1,1,1,1,0,1)==WCDOutside246);
        assert(wcdPress246(1,1,1,1,1,1)==WCDInside246);
        assert(wcdPress246(1,1,1,0,0,0)==WCDStop246);
        assert(wcdPress246(0,1,1,1,1,1)==WCDStop246);
    }
    for(int h=0;h<=180;h++)for(int row=0;row<=240;row++){
        int allowed=h>=32&&h<=112&&row>=h-4&&row<=h+12;
        assert(!wcdSingleRow246(row,h,0));
        assert(wcdSingleRow246(row,h,1)==allowed);
    }
    puts("PASS 64 tracking states, 1000 exit/re-entry and retirement cycles, 87242 row bounds cases");
}
'''
with tempfile.TemporaryDirectory() as d:
    exe=Path(d)/'glass'
    subprocess.run(['cc','-I',str(root),'-std=c11','-Wall','-Wextra','-Werror','-x','c','-','-o',str(exe)],input=c,text=True,check=True)
    subprocess.run([str(exe)],check=True)
