"""Exercise contact routing and tag paint policy. Optional sanitized checks of three 261 traces."""
from pathlib import Path
import re
import subprocess
import sys
import tempfile

root=Path(__file__).resolve().parents[1]
main=(root/'Tweak.m').read_text()
nav=(root/'WCDProfileNative262.inc').read_text()
tag=(root/'WCDRemarkTag262.inc').read_text()
assert 'WCDGlass117 0.5.341 diagnostic' in main
assert main.index('#import "WCDBarButtons242.inc"') < main.index('#import "WCDProfileNative262.inc"')
route=main[main.index('static NSString *globalApplyItem544('):]
assert route.index('profileRoute262(')<route.index('globalLegacyOwner544(')<route.index('nativeSurface246(')
legacy=main[main.index('static void profileCapsuleUpdate528('):]
assert legacy.index('profileNativeSlot262(')<legacy.index('profileCapsulePrepareHost533(')
assert legacy.index('profileCapsuleRelease528(')<legacy.index('profileClaimBackground528(')
assert 'if(objc_getAssociatedObject(button,&GlobalNavBackgroundClaim546))return;' in legacy
for marker in ('contactNavigationPage529(page)','bar.topItem!=page.navigationItem','nativeControl246(',
               'nativePair246(','nativeRoute242(','globalSideItems544(','emptyBackgroundAPI513(',
               'button.buttonGroup.barButtonItems.count>1','neighbor==plate','!isWithin(host,plate)',
               'ProfileCapsuleItemKey528','PlusCompactLease522Key','SideGateOpacityKey',
               'visualBarLayout518||visualFinishing','proof.foreign','proof.legacy','external||',
               'holder!=entry.backgroundClaim','profileNative262 left=','ProfileRejectedKey262'):
    assert marker in nav,marker
for marker in ('addTarget:', 'hitTest:', 'setHighlighted:', 'addGestureRecognizer:', 'CADisplayLink',
               'transform=', 'addSubview:', 'animateWithDuration:', 'dispatch_after(', 'layoutIfNeeded',
               'emptyBackgroundSet513(', 'nativeSurface246(', 'setSharesBackground:', 'setEnabled:',
               'method_setImplementation', 'UIControlEvent', 'userInteractionEnabled='):
    assert marker not in nav+tag,marker
for marker in ('remarkEditorPage538(state.page566)','remarkTagContent262(content,table)',
               'updatePlates:state.fills','restoreTag262(plate,tag)','tagPainted262(plate)',
               'remarkTag262 watched=', 'clearTag262(state,plate)'):
    assert marker in main,marker
for marker in ('row.superview!=table','row.class!=UITableViewCell.class','contentView!=plate',
               'remarkFillsRow538(plate,row)','@"UIImageView"','@"MMUILabel"',
               'plate.layer.backgroundColor','plate.backgroundColor=UIColor.clearColor',
               'plate.opaque=record.opaque','WCDRestore262'):
    assert marker in tag,marker
assert tag.index('state.fills setObject:')<tag.index('wcdTagPaint262(1,')
assert '.text' not in tag and '.hidden=' not in tag
assert main.index('[plates addObjectsFromArray:group.plates]')<main.index('for(UIView *plate in plates)contactCardClearFill537')
with tempfile.TemporaryDirectory() as tmp:
    exe=Path(tmp)/'policy'
    subprocess.run(['cc','-std=c11','-Wall','-Wextra','-Werror','-I',str(root),'-x','c','-','-o',str(exe)],check=True,text=True,input=r"""
#include <assert.h>
#include <math.h>
#include "WCDProfilePolicy262.h"
#include "WCDButtonPolicy242.h"
int main(void){
    for(unsigned count=0;count<=8;count++)for(int mask=0;mask<16;mask++){
        int right=mask&1,exact=mask&2,separate=mask&4,grouped=mask&8;
        int ok=wcdProfileSide262(count,right,exact,separate,grouped);
        assert(ok==(exact&&!grouped&&(count==1||(right&&count==2&&separate))));
        if(ok){
            assert(wcdBarPlan242(1,1,ok,1,0,0,1)==WCDReveal242);
            assert(wcdBarPlan242(1,1,ok,1,0,1,0)==WCDKeep242);
            assert(wcdBarPlan242(1,1,ok,1,0,0,0)==WCDKeep242);
            assert(wcdBarPlan242(1,1,ok,1,1,0,1)==WCDSkip242);
            assert(wcdBarPlan242(0,1,ok,1,0,1,0)==WCDRelease242);
        }
    }
    assert(wcdProfileGeometry262(48,44,48,44));
    assert(wcdProfileGeometry262(65,44,65,44));
    assert(!wcdProfileGeometry262(48,44,108,44));
    assert(!wcdProfileGeometry262(48,44,0,44));
    assert(!wcdProfileGeometry262(65,0,65,44));
    assert(!wcdProfileGeometry262(NAN,44,65,44));
    assert(wcdTagPaint262(1,0,0)==WCDWatch262);
    assert(wcdTagPaint262(1,1,0)==WCDClear262);
    assert(wcdTagPaint262(1,0,1)==WCDWatch262);
    assert(wcdTagPaint262(1,1,1)==WCDClear262);
    assert(wcdTagPaint262(0,0,1)==WCDRestore262);
    assert(wcdTagPaint262(0,0,0)==WCDLeave262);
    assert(wcdTagPaint262(0,1,1)==WCDLeave262);
    return 0;
}
""")
    subprocess.run([str(exe)],check=True)
print('262 contact scope, 144 side cases, native ownership, platter geometry and tag repaint/restore policy passed')
if len(sys.argv)>1:
    pages={'ContactInfoViewController':([('left','MMBarButton'),('right','MMBarButton'),('right','MMBarButton')],48),
           'ContactSettingViewController':([('left','MMBarButton')],48),
           'NewRemarkViewController':([('left','MMNavigationAdaptiveButton'),('right','MMNavigationStandardButton')],65)}
    for name in sys.argv[1:]:
        text=Path(name).read_text()
        page=re.search(r'^GLOBAL NAVIGATION GLASS enabled=1 page=(\w+)',text,re.M)[1]
        expected,width=pages.pop(page)
        items=re.findall(r'^(left|right) item=MMBarButtonItem host=MMBarItemCustomView control=(\w+) platter=\S+UIPlatformGlassInteractionView .*result=legacy-contact$',text,re.M)
        assert items==expected
        plates=set(re.findall(r'UIPlatformGlassInteractionView rect=\{\{([\d.]+), 62\}, \{'+str(width)+r', 44\}\}',text))
        assert len(plates)==len(expected)
        if page=='NewRemarkViewController':
            assert 'remarkCardsActive538=4' in text
            assert re.search(r'WCDNativeSurface246 rect=\{\{16, 399\.33\d+\}, \{408, 54\}\}',text)
            index=re.search(r'^(\d+) parent=\d+ depth=\d+ UITableViewCellContentView rect=\{\{24, 399\.33\d+\}, \{392, 54\}\} .*bg=1\.00 opaque=1 .*corner=8\.0',text,re.M)[1]
            for cls in ('MMUILabel','UIImageView'):
                assert re.search(r'parent='+index+r' depth=\d+ '+cls+' rect=',text)
        print('261 input verified',page,'independent slots',len(items))
    assert not pages
