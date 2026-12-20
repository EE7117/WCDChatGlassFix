"""Run the actual refresh and deadline gates. Optional arguments: two 273 diagnostics."""
from pathlib import Path
import re
import subprocess
import sys
from tempfile import TemporaryDirectory

root=Path(__file__).resolve().parents[1]
main=(root/'Tweak.m').read_text()
glyph=(root/'WCDProfileGlyph273.inc').read_text()
queue=(root/'WCDProfileRefresh274.inc').read_text()
location=(root/'WCDPlusLocation259.inc').read_text()
screen=(root/'WCDPlusScreen253.inc').read_text()
flow=(root/'.github/workflows/build.yml').read_text()
assert '#import "WCDProfileRefresh274.inc"' in main
assert 'WCDGlass117 0.5.276 diagnostic' in main
assert 'profileGlyph274' in main and 'location274 direct=' in (root/'WCDAttachment249.inc').read_text()
assert 'profileGlyph274' in flow and 'location274 direct=' in flow

# The visible owner can be the destination or the source after cancellation.
completion=main.split('if(splitStart268)profileDuration268',1)[1].split('current.measured=NO;',1)[0]
for token in ('context.isCancelled?', 'UITransitionContextFromViewControllerKey:UITransitionContextToViewControllerKey',
              'current.nav.topViewController==shown', 'current.bar.topItem==shown.navigationItem',
              'shown.viewIfLoaded.window==current.bar.window', 'current.settledProfile274=shown'):
    assert token in completion,token
assert 'state.settledProfile274==page' in glyph and 'ProfileFirstLayoutKey268) isEqual:@1' in glyph
assert main.count('state.settledProfile274=nil;')==2
assert 'profileQueue274(page,page.navigationController.navigationBar,nil)' in main
assert 'profileQueue274(vc,bar,view)' in main
assert queue.count('dispatch_async(')==1
for token in ('host!=items.firstObject.customView&&host!=items.lastObject.customView',
              'epoch!=live.transitionEpoch','live.glyphPending274!=item','live.bar.topItem!=item',
              'live.nav.topViewController!=current','live.transitioning||visualBarLayout518||visualFinishing',
              'live.nav.transitionCoordinator.isAnimated','current.transitionCoordinator.isAnimated'):
    assert token in queue,token
for token in ('removeAllAnimations', 'layoutIfNeeded','snapshotView','dispatch_after','CADisplayLink',
              'setNeedsLayout','install(', 'setSharesBackground:', 'emptyBackgroundSet513(', 'addSubview:'):
    assert token not in glyph+queue+location,token
for token in ('sample.control==control&&sample.icon==icon&&sample.image==image',
              'visible=layer.presentationLayer','!left||!right||!a||!b||a==b',
              'hold.removedOnCompletion=YES','hold.duration=.05;', 'layer.animationKeys.count>0',
              'profileOwner268(entry,item,owner)', 'if(!fades[0]&&!fades[1]&&!blurs[0]&&!blurs[1])'):
    assert token in glyph,token
assert not re.search(r'\.(image|contents|opacity|hidden)\s*=(?!=)',glyph.replace('sample.image=image;', ''))

# The direct path requires proof of the original primary page and the new heading.
callback=screen.split('static void plusWindow258(',1)[1].split('@implementation WCDPlusScreen253',1)[0]
assert callback.index('screen.matched&&[screen active]')<callback.index('[screen attachLocation274:')<callback.index('[screen schedule]')
direct=screen.split('- (void)attachLocation274:(UIView *)header menu:(UIView *)menu{',1)[1].split('\n}',1)[0]
for token in ('self.levels.firstObject','plusMarked258','plusArrival259','plusHeader259(list,self.locationName)!=header',
              'top.superview!=menu||page.superview!=menu','source.window!=self.binding.base',
              '!self.matched','page==top','UIAccessibilityIsVoiceOverRunning()','UIAccessibilityIsReduceMotionEnabled()'):
    assert token in direct,token
assert 'visibleCells' not in direct+callback
assert 'if(stillAttached||' in screen and 'objc_getAssociatedObject(header,&plusLease259)==self.handoff' in screen
assert 'play:fade layer:page.layer key:plusExit274' in location
assert 'BOOL elapsed=observed>=now+plusExitDuration273;' in location
assert 'UIAccessibilityIsReduceMotionEnabled()||elapsed' in location
assert 'self.foldEnd=0;' in location.split('animationDidStop:',1)[1].split('\n}',1)[0]
deadline=float(re.search(r'plusExitDuration273=([.0-9]+);',location)[1])
fallback=int(re.search(r'self.handoff.backs\)\?@(\d+):@64',screen)[1])
assert 0 < deadline*1000 <= fallback <= 85
def function(text,prefix):
    a=text.index(prefix)
    return text[a:text.index('\n}',a)+2]+'\n'

c='#include <math.h>\n#include <assert.h>\n#define BOOL int\n'
c+=function(glyph,'static BOOL profileHold274(')
c+=function(location,'static double plusStartClock274(')
c+=r'''
int main(void) {
    int held=0;
    for(int mask=0;mask<32;mask++) {
        int can=profileHold274(mask&1, mask&2, mask&4, mask&8, mask&16);
        assert(can==(mask==15));
        held+=can;
    }
    assert(held==1);
    assert(plusStartClock274(NAN,100)==100);
    assert(plusStartClock274(INFINITY,100)==100);
    assert(plusStartClock274(101,100)==100);
    assert(plusStartClock274(0,100)==100);
    for(int d=0;d<=400;d++) {
        double t=100+d*.001;
        double start=plusStartClock274(100,t);
        assert(start==100);
        double remaining=fmax(0,start+DEADLINE-t);
        assert(fabs(remaining-fmax(0,DEADLINE-d*.001))<1e-12);
        if(d>=80)assert(remaining==0);
    }
}
'''.replace('DEADLINE',str(deadline))
with TemporaryDirectory() as tmp:
    binary=Path(tmp)/'refresh'
    subprocess.run(['cc','-std=c11','-Wall','-Werror','-x','c','-','-lm','-o',binary],
                   input=c,text=True,check=True)
    subprocess.run([binary],check=True)
print('PASS 32 foreground cases, 401 delayed matches, invalid clocks, owner, reuse and cancellation guards')
if len(sys.argv)>1:
    chat,profile=(Path(p).read_text() for p in sys.argv[1:])
    for s in (chat,profile):
        assert s.startswith('WCDGlass117 0.5.273 diagnostic')
        assert 'profileGlyph273 refresh=0 checks=0 pairs=0 blur=0' in s
        assert 'location261 folds=11 titles=0 late=0' in s
        assert 'location260 collapsed=11 restored=11' in s
    assert 'profileAppearChecks526=0' in profile
    assert 'profileSplit268 current=1 containers=2 joined=0' in profile
    assert 'event=transition-completed' in profile
    assert 'firstReady=1 firstContainers=0' in profile
    assert profile.count('result=profile-split-268')>=2
    print('PASS 273 input evidence matches both diagnostics. No claim of iOS rendering.')
