"""Link menu lifecycle tests. Optional positional argument is the old 217 diagnostic."""
from pathlib import Path
import subprocess
import tempfile
import sys

root=Path(__file__).resolve().parents[1]
main=(root/'Tweak.m').read_text()
link=(root/'WCDLinkPopover217.inc').read_text()
methods=main.split('@implementation WCGCallMenu652')[1].split('@end')[0]
snapshot=main.split('static void clearSheetPrepareSnapshot557(UIWindowScene *scene){')[1].split('static void clearSheetLayout554(')[0]
assert snapshot.index('[menu parkLink218]')<snapshot.index('callRelease652(window)')
assert 'menu.tap.kind!=WCGLocation663' in snapshot
assert 'if(!menu.closing&&!menu.delivered&&[menu deferLink218])return;' in main
assert 'if(!self.linkParked218)' in methods
assert 'self.tap.kind!=WCGLink217||self.closing||self.delivered||![self owned]' in methods
assert 'linkScene218(nil,NO);' in main and 'linkScene218(n.object,NO);' in main and 'linkScene218(scene,YES);' in main
assert 'linkRefresh217();' not in main.split('UIApplicationWillResignActiveNotification object:nil queue:NSOperationQueue.mainQueue usingBlock:')[-1].split('UISceneWillDeactivateNotification')[0]
assert 'if(![self valid]||self.host.isBeingDismissed' in methods and 'parts.count!=3' in methods
assert '[self.commands objectForKey:key]!=parts[key]' in methods
assert 'self.anchor.window!=self.sheet' in methods and 'self.shield.superview!=self.host.viewIfLoaded' in methods
assert 'CGRect source=linkSource217(self.tap)' in methods
assert 'popover.sourceView=self.anchor;' in methods and '*rect=self.anchor.bounds;*view=self.anchor;' in methods
assert 'BOOL valid=!attached&&detached&&[self linkSourceValid218];' in methods
keep=methods.split('if(choice==LinkKeep218){')[1].split('}else{')[0]
assert 'linkKept218++' in keep and not any(z in keep for z in ['restore:', '[self open]', 'maskPaint:', 'presentViewController:'])
assert 'menu.linkQueued218=NO;' in methods and 'epoch==menu.linkEpoch218' in methods
assert 'if(controller.presentedViewController!=self||self.closing||[self deferLink218])return;' in methods
assert 'animated:!reopening&&!UIAccessibilityIsReduceMotionEnabled()' in methods
assert 'linkDecision218(' in methods and 'if(choice==LinkKeep218)' in methods
assert 'if(retry&&![self linkInactive218]){' in methods and '[menu scheduleLink218:NO];' in methods
assert 'setCompletionBlock:settled' in methods and 'animateAlongsideTransition:nil' in methods
resume=methods.split('- (BOOL)parkLink218 {')[1].split('- (void)choose:')[0]
assert all(x not in resume for x in ('sendActionsForControlEvents:', 'openURL:', 'dispatch_after', 'NSTimer','[self finish:'))
assert methods.count('sendActionsForControlEvents:')==1
assert 'root.keyboardLayoutGuide.layoutFrame' in link and 'below>above?1:-1' in link
assert 'link218 below=' in link and 'link217 matches=' in link
code=r"""
#include <assert.h>
#include "WCDLinkPolicy218.h"
int main(void){
    assert(linkCancelDecision220(1,0,1,0,0)==LinkCancelWait220);
    assert(linkCancelDecision220(1,1,1,0,0)==LinkCancelOriginal220);
    assert(linkDecision218(1,0,0,0,0,0,0,0)==LinkWait218);
    assert(linkDecision218(1,0,0,1,1,1,0,1)==LinkKeep218);
    assert(linkDecision218(1,0,0,1,1,0,1,0)==LinkShow218);
    assert(linkDecision218(1,0,0,1,1,0,0,1)==LinkWait218);
    // A real 218 failure: UIKit popover survives, cell geometry unavailable.
    assert(linkDecision218(1,0,0,1,0,1,0,0)==LinkKeep218);
    assert(linkDecision218(1,0,0,1,0,0,1,0)==LinkRelease218);
    assert(linkDecision218(1,0,0,1,0,0,0,0)==LinkRelease218);
    for(int f=0;f<128;f++)
        assert(linkAttached219(f&1,f&2,f&4,f&8,f&16,f&32,f&64)==(f==15));
    assert(linkDecision218(1,1,0,1,1,0,1,1)==LinkLeave218);
    assert(linkDecision218(1,0,1,1,1,0,1,1)==LinkLeave218);
    for(int f=0;f<256;f++){
        int choice=linkDecision218(f&1,f&2,f&4,f&8,f&16,f&32,f&64,f&128);
        if((f&7)!=1)assert(choice==LinkLeave218);
        else if(!(f&8))assert(choice==LinkWait218);
        else if((f&96)==32)assert(choice==LinkKeep218);
        else if((f&112)==80)assert(choice==LinkShow218);
        else assert(choice==((f&128)?LinkWait218:LinkRelease218));
    }
}
"""
with tempfile.TemporaryDirectory() as d:
    exe=Path(d)/'resume'
    subprocess.run(['cc','-std=c11','-O2','-Wall','-Wextra','-Werror','-I',root,'-x','c','-','-o',exe],input=code,text=True,check=True)
    subprocess.run([exe],check=True)
print('PASS link foreground policy: 128 attachment and 256 decision cases, stale sheet, user close, duplicate activation and delivery guards.')
if len(sys.argv)>1:
    assert len(sys.argv)==2
    log=Path(sys.argv[1]).read_text()
    assert 'WCDGlass117 0.5.217 diagnostic' in log
    assert 'link217 matches=24 popovers=24 joined=10 closed=21 fallback=3' in log
    row=next(line for line in log.splitlines() if line.startswith('callMenu652 '))
    assert 'phase=interrupted' in row and 'anchor={{341, 297}, {32, 42}}' in row
    assert 'MMTableView rect={{0, 0}, {440, 956}}' in log and 'adjusted={108, 0, 126, 0}' in log
    print('PASS 217 export: interrupted; above 189, below 491. Production geometry checked by share216.py.')
