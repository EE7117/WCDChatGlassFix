"""Exercise early background, grouped control and live editor policies. Optional 263 traces."""
from pathlib import Path
import re
import subprocess
import sys
import tempfile

root=Path(__file__).resolve().parents[1]
main=(root/'Tweak.m').read_text()
nav=(root/'WCDNativeEntry264.inc').read_text()
bar=(root/'WCDBarButtons242.inc').read_text()
profile=(root/'WCDProfileNative262.inc').read_text()
editor=(root/'WCDRemarkEntry264.inc').read_text()
tag=(root/'WCDRemarkTag262.inc').read_text()

assert 'WCDGlass117 0.5.304 diagnostic' in main
for k in ('nav.topViewController!=page','bar.topItem!=page.navigationItem','nativeButtonPage242(page)',
          'nativeDeclaredPair264','nativeShape264','nativeControl246','!sides176()','!topPage176(page)',
          'visualHoldForBar(bar)','state.priming666','state.reconciling596','host.layer.hidden',
          'globalExternalBadge544','globalBacking544','globalLegacyOwner544','GlobalNavBackgroundClaim546',
          'ProfileCapsuleItemKey528','PlusCompactLease522Key','groupRoomAllowed545()', 'control.tracking',
          'nativeReveal264','state.items.count+items.count>16','proof.exhausted','button.customView!=hosts[i]',
          'globalSideItems544(bar,right)','state.measured=NO','UIApplicationStateActive'):
    assert k in nav,k
for k in ('nativeReveal264','globalDiscard544','nativeDeclaredPair264','entry.owner==bar.topItem',
          'entry.host==host','holder!=entry.backgroundClaim','!peer.window'):
    assert k in bar,k
assert 'wcdJoined264(' in profile and 'joined264=%d' in profile
assert bar.count('emptyBackgroundSet513(button,NO)')==1
for k in ('dispatch_after','dispatch_async','layoutIfNeeded','CADisplayLink','addTarget:',
          'method_setImplementation','addSubview:','addGestureRecognizer:', 'animateWithDuration:',
          'setSharesBackground:', 'sendActions','hitTest:', 'setHighlighted:', '.image=', '.hidden=', '.alpha='):
    assert k not in nav+editor,k
first=main.index('    WCDGlobalGlassBar544 *pre=objc_getAssociatedObject(self,&GlobalNavBarStateKey544);')
assert first<main.index('nativeStage265(self,owner',first)<main.index('flutterBeforeLayout666(self);',first)<main.index('originalBarLayout(self,cmd);',first)
assert main.index('originalPushChat(self,cmd,vc,animated);')<main.index('nativeEntry264(self.navigationBar,self,vc);')
assert 'nativeEntry264 detached=%lu mounted=%lu' in main
assert main.index('remarkLayout264(state,editor);')<main.index('if(objc_getAssociatedObject(table,&checkedKey)')
for k in ('table.visibleCells','table indexPathForCell:cell','state.surfaces[path]','glass.superview!=state.profileBackdrop',
          'rows.count>16','remarkTagContent262','remarkPrompt264','remarkBlank264','record.kind264!=kind',
          'RemarkGlassRadiusKey538','wcdBlank264','wcdRefresh264','cover.layer.contents','UIStackView','MMUILabel',
          'record.originalRadius264','record.appliedRadius264','@finally{checking=NO;}'):
    assert k in editor,k
assert 'plate.layer.cornerRadius=record.originalRadius264' in tag
assert 'record.madeTransparent264&&!plate.opaque' in tag
with tempfile.TemporaryDirectory() as tmp:
    exe=Path(tmp)/'policy'
    subprocess.run(['cc','-std=c11','-O2','-Wall','-Wextra','-Werror','-I',str(root),'-x','c','-','-lm','-o',str(exe)],
                   check=True,text=True,input=r"""
#include <assert.h>
#include "WCDEntryPolicy264.h"
#include "WCDButtonPolicy242.h"
#include "WCDRemarkPolicy264.h"
#include "WCDProfilePolicy262.h"
int main(void){
    for(int m=0;m<64;m++){
        int allowed=wcdEarly264(m&1,m&2,m&4,m&8,m&16,m&32);
        assert(allowed==(m==5||m==21||m==9));
        assert(wcdBlank264(m&1,m&2,m&4,m&8,m&16,m&32)==(m==1));
    }
    for(int a=28;a<=136;a++)for(int b=28;b<=136;b++)for(int gap=-3;gap<=20;gap++){
        int span=a+b+gap;
        int wanted=gap>=0&&gap<=16;
        assert(wcdJoined264(span,44,0,0,a,44,a+gap,0,b,44)==wanted);
        assert(wcdJoined264(span,44,a+gap,0,b,44,0,0,a,44)==wanted);
    }
    assert(wcdJoined264(104,44,0,0,48,44,56,0,48,44));
    assert(!wcdJoined264(400,44,0,0,48,44,56,0,48,44));
    assert(!wcdJoined264(104,44,0,0,48,44,56,12,48,44));
    assert(!wcdJoined264(104,44,NAN,0,48,44,56,0,48,44));
    for(int trial=0;trial<1000;trial++){
        int owned=0,hidden=1,writes=0;
        for(int stage=0;stage<8;stage++){
            int mounted=stage!=0;
            if(wcdEarly264(hidden,owned,!mounted,mounted,stage==0,0)){
                owned=1;hidden=0;writes++;
            }
            if(mounted)assert(wcdBarPlan242(1,1,1,1,0,owned,hidden)==WCDKeep242);
        }
        assert(owned&&!hidden&&writes==1);
        assert(wcdBarPlan242(0,1,1,1,0,owned,hidden)==WCDRelease242);
    }
    assert(!wcdRefresh264(3,3,0,0));
    assert(wcdRefresh264(3,3,1,0)); /* replacement at the same index */
    assert(wcdRefresh264(3,3,0,1)); /* color reapplied */
    assert(wcdRefresh264(1,3,0,0)); /* the add prompt became a picture */
    assert(!wcdRefresh264(1,1,0,0));
    assert(wcdTagPaint262(0,0,1)==WCDRestore262);
    assert(wcdTagPaint262(0,1,1)==WCDLeave262);
    return 0;
}
""")
    subprocess.run([str(exe)],check=True)
print('264: 64 entry and 64 photo states, 570288 pair layouts, 1000 claim cycles and editor reuse policy passed')
if len(sys.argv)>1:
    navlog,form=[Path(p).read_text() for p in sys.argv[1:]]
    assert all(t.startswith('WCDGlass117 0.5.263 diagnostic') for t in [navlog,form])
    assert navlog.count('result=profile-native-262')==3
    assert 'profileNative262 left=1 right=0 unhidden=1' in navlog
    assert re.search(r'UIPlatformGlassInteractionView rect=\{\{316, 62\}, \{104, 44\}\}',navlog)
    for x in [20,316,372]:
        assert 'MMBarItemCustomView rect={{%d, 62}, {48, 44}}'%x in navlog
    assert 'remarkTag262 watched=1 painted=0' in form
    assert re.search(r'UITableViewCellContentView rect=\{\{24, 399\.33\d+\}, \{392, 54\}\} .*hidden=0 .*bg=1\.00 opaque=1 .*corner=8\.0',form)
    tile=re.search(r'^(\d+) parent=\d+ depth=\d+ CardImageView rect=\{\{24, 606\.33\d+\}, \{126, 126\}\} .*hidden=0 .*corner=8\.0',form,re.M)[1]
    assert re.search(r'parent='+tile+r' depth=\d+ UIStackView rect=',form)
    assert re.search(r'parent='+tile+r' depth=\d+ UIImageView rect=\{\{24, 606\.33\d+\}, \{126, 126\}\} .*hidden=0 .*opaque=1',form)
    print('263 logs: verified one left and two right buttons on two platters, live tag fill and add-photo stack with full-frame image view')
