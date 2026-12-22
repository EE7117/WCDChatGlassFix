"""Home return scope, animation ownership and mask geometry. Optional 328 diagnostic."""
from pathlib import Path
import re
import subprocess
import sys
import tempfile

root = Path(__file__).resolve().parents[1]
src = (root / 'Tweak.m').read_text()
edge = (root / 'WCDHomeEdge330.inc').read_text()
assert 'home330 swipes=' in edge and 'homeReport330(out);' in src
assert 'snow329 menus=' not in (root / 'WCDSnow291.inc').read_text()
assert 'if(accepted&&!hold.edge330&&to==hold.home)' in src
assert 'homeEdgeStart330(hold,bar,chat,to,coordinator.initiallyInteractive)' in src
assert src.index('[hold.edge330 finish:stayed]') < src.index('sideFinish(hold,stayed);')
assert 'hold.edge330=nil;' in src and '[hold.edge330 bind];' in src
for test in ('!interactive', '!isChat(chat)', '!cardKind(home)', 'ChatVisualHoldBarKey',
             'MMNavigationBarEdgeEffectView', 'MMNavigationBarSoftEdgeEffectView',
             'WCCustomNavigationBar', 'layer.mask==_clip', 'layer.mask!=_clip',
             'source.layer.presentationLayer', 'edge.layer.presentationLayer', '[_clock invalidate]'):
    assert test in edge, test
for forbidden in ('dispatch_after', 'removeAnimation', 'suppress(', 'setOpacity:', 'addSubview:',
                  'setBackgroundColor:', 'interactivePopGestureRecognizer', 'method_setImplementation'):
    assert forbidden not in edge
assert 'subviews' not in edge.split('- (void)tick:')[1].split('@end')[0]
assert 'testHomeEdge330' in (root / 'tests/TitleSimulator/run.py').read_text()

# Exercise the exact shipped geometry, including a reversal, an overshoot
# and high-velocity jumps. No UIKit dependency on Linux or the Mac runner.
geometry = edge[edge.index('static CGRect homeClip330('):edge.index('@interface')]
harness = """
#include <assert.h>
#include <math.h>
typedef double CGFloat;
typedef struct { double x,y; } CGPoint;
typedef struct { double width,height; } CGSize;
typedef struct { CGPoint origin; CGSize size; } CGRect;
#define MIN fmin
#define MAX fmax
#define CGRectGetMinX(r) ((r).origin.x)
""" + geometry + """
int main(void){
    for (int w=320;w<=1366;w+=23) {
        CGRect b={{-1.25,0},{w,84}};
        double last=-1e6;
        for (int i=-4;i<512;i++){
            int j=i<=256?i:512-i;
            double x=b.origin.x+w*j/250.;
            CGRect clip=homeClip330(b,x);
            assert(clip.origin.y==b.origin.y && clip.size.height==b.size.height);
            assert(clip.origin.x+clip.size.width>=b.origin.x+w);
            if(j<=0)assert(clip.origin.x+8<=b.origin.x);
            if(j>=250)assert(clip.origin.x>=b.origin.x+w);
            if(x>=b.origin.x+8 && j<250)assert(fabs(clip.origin.x-x)<1e-8);
            if(i<256)assert(clip.origin.x>=last);
            else assert(clip.origin.x<=last);
            last=clip.origin.x;
        }
        assert(homeClip330(b,w+300).origin.x>=b.origin.x+w);
        assert(homeClip330(b,-300).origin.x+8<=b.origin.x);
    }
}
"""
with tempfile.TemporaryDirectory() as directory:
    exe = Path(directory) / 'clip330'
    subprocess.run(['cc', '-std=c11', '-x', 'c', '-', '-lm', '-o', str(exe)], input=harness, text=True, check=True)
    subprocess.run([str(exe)], check=True)

if len(sys.argv)>1:
    log=Path(sys.argv[1]).read_text()
    assert log.startswith('WCDGlass117 0.5.328 diagnostic')
    assert 'homeSeam583 sharedPageBase=1 searchPainted=0' in log
    assert 'backdropMuted=1 backdropVisible=0' in log
    assert 'MMNavigationBarEdgeEffectView rect={{0, 0}, {440, 84}}' in log
    paths=re.findall(r'begin top=NewMainFrameViewController .*?gesture=(\d+) interactive=(\d+)',log)
    assert ('5','1') in paths and ('0','0') in paths
    print('328 return paths',len(paths),'interactive',paths.count(('5','1')))
print('PASS 330 interactive chat-to-home scope, ownership and 46 widths with reversals')
