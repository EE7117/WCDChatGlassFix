"""Check the location submenu exit clock and optional 273 diagnostics."""
from pathlib import Path
import re
import subprocess
import sys
from tempfile import TemporaryDirectory

root=Path(__file__).resolve().parents[1]
main=(root/'Tweak.m').read_text()
location=(root/'WCDPlusLocation259.inc').read_text()
screen=(root/'WCDPlusScreen253.inc').read_text()
flow=(root/'.github/workflows/build.yml').read_text()
assert 'WCDGlass117 0.5.329 diagnostic' in main
assert 'location274 direct=' in (root/'WCDAttachment249.inc').read_text()
assert 'location274 direct=' in flow
for token in ('removeAllAnimations', 'layoutIfNeeded','snapshotView','dispatch_after','CADisplayLink',
              'setNeedsLayout','install(', 'setSharesBackground:', 'emptyBackgroundSet513(', 'addSubview:'):
    assert token not in location,token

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
c+=function(location,'static double plusStartClock274(')
c+=r'''
int main(void) {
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
    binary=Path(tmp)/'clock'
    subprocess.run(['cc','-std=c11','-Wall','-Werror','-x','c','-','-lm','-o',binary],
                   input=c,text=True,check=True)
    subprocess.run([binary],check=True)
print('PASS 401 delayed matches, invalid clocks, owner, reuse and cancellation guards')
if len(sys.argv)>1:
    for path in sys.argv[1:]:
        s=Path(path).read_text()
        assert s.startswith('WCDGlass117 0.5.273 diagnostic')
        assert 'location261 folds=11 titles=0 late=0' in s
        assert 'location260 collapsed=11 restored=11' in s
    print('PASS supplied 273 menu diagnostics')
