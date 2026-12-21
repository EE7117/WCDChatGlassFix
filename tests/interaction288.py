"""Return through the glass edge and native title feedback.

Optional inputs: the original 287 diagnostic and portrait recording, in that
order. Reproduce the old symptom in memory, not a device run of this build.
"""
from pathlib import Path
import subprocess
import sys
import tempfile

root = Path(__file__).resolve().parents[1]
src = (root / 'Tweak.m').read_text()
edge = (root / 'WCDCardFade285.inc').read_text()
title = (root / 'WCDTitle288.inc').read_text()
feed = (root / 'WCDFeedHeader205.inc').read_text()


def body(text, sig):
    start = text.index(sig)
    return text[start:text.index('\n}', start) + 2]


def require(text, *tokens):
    for token in tokens:
        assert token in text, token


# The opening still counter-animates the mask. A return must bypass that
# path, including a synchronous position write before UIKit adds its spring.
animation = body(src, 'static void swipeAnimation287(CALayer *layer,CABasicAnimation *source,NSString *key){')
opening = animation.index('[source copy]')
require(animation[:opening], 'delta>0', 'mask removeAnimationForKey:SwipeCounter287',
        'record.restX288+delta', '[record armFade286]', 'layer.mask!=mask')
assert animation[:opening].rstrip().endswith('return;\n        }\n        CABasicAnimation *inverse=')
require(animation[opening:], '[mask addAnimation:inverse forKey:SwipeCounter287]')
row = body(src, 'static void swipeFade285(WCGSwipeMenu605 *record,CGRect card,BOOL settling){')
require(row, 'if(!returning)record.returnUntil288=0;', 'record.returnUntil288=now+.70;',
        'paired=!restoring', 'content.layer.presentationLayer', 'swipeReturn288(valid?actual:NAN',
        'record.displayTick288', 'rest=quiet>=2', '(!restoring||rest)', 'swipeLeft288(')
require(body(src, 'static void swipeMenuSync605(UIView *host){'), 'priorRow.table286==table',
        'priorRow.foreground287==cell.contentView.layer', 'priorRow.fade285.owner==priorRow.foreground287',
        'record.travel288=carry;')
require(body(src, '- (void)stopFade285 {'), '_returnUntil288=0;_travel288=0;_quiet288=0;')
require(src, 'titleBacking288(self.bounds,radius,self.titleAnchor288)', 'glass.titleAnchor288=labels.firstObject',
        'titleBacking288(CGRectMake(0,0,width,38),19,label)', 'titleControlBacking303(f,20,title)',
        'titleBacking288(frame,radius,anchor)', 'titleTracking288.window.windowScene==n.object',
        'if(!title176()||!On176(G_master))titleReset288()', 'titleTracking288.window==self.viewIfLoaded.window')
for factory in ('titleBacking288','titleControlBacking303'):
    assert factory+'((CGRect){CGPointZero,frame.size},height/2,title)' in src
require(feed, 'i==1?titleControlBacking303(bounds,frame.size.height/2,canvas):nil', 'feedChrome205(view,map',
        'wcgSearchStyleSurface573(bounds,frame.size.height/2,NULL)')
require(title, 'weakToWeakObjectsMapTable', 'nativeHost246(bounds,radius)', 'anchor.window!=window',
        'UITouchPhaseBegan','UITouchPhaseEnded','UITouchPhaseCancelled', 'v.tracking!=touch',
        'candidate.tracking=touch', 'candidate.inside=YES', 'v.inside=inside', 'v.tracking=nil',
        'if(!v.direct)[v press289:inside animated:YES]', 'titleRelease289(ending',
        'p.hidden||p.alpha<.02', 'if(!touch.view||nativeTracking246)return')
hook = body(src, 'static void messageInstallMediaTouch615(void){')
assert hook.index('prior)(window,sel,event);', hook.index('plusTouch252(window,touch)')) < hook.index('titleAfterEvent288(window,touch)')
for forbidden in ('sendActions', 'addTarget:', 'hitTest:', 'addGestureRecognizer:', 'addAnimation:',
                  'CADisplayLink','NSTimer','transform=', 'dispatch_after(', 'method_setImplementation'):
    assert forbidden not in title, forbidden

# Compile the same calculations that are used by the display link and title.
code = r"""
#include <assert.h>
#include <math.h>
""" + (root/'WCDTitlePolicy303.h').read_text().replace('#pragma once', '') + r"""
typedef double CGFloat;
typedef int BOOL;
#define NO 0
#define MIN fmin
#define MAX fmax
"""
for text, sig in [(edge, 'static CGFloat swipeReturn288('), (edge, 'static CGFloat swipeLeft288('),
                  (title, 'static BOOL titleInside288(')]:
    code += body(text, sig) + '\n'
code += r"""
int main(void){
    for(int start=1;start<=747;start++){
        for(int hz=30;hz<=120;hz*=2){
            CGFloat last=start/3.;
            unsigned quiet=0;
            // Many layout callbacks cannot exhaust the two-tick gate.
            for(int j=0;j<80;j++)assert(swipeReturn288(0,last,0,&quiet)==last);
            assert(!quiet);
            assert(swipeReturn288(0,last,1,&quiet)==last&&quiet==1);
            assert(swipeReturn288(NAN,last,1,&quiet)==last&&quiet==0);
            for(int i=0;i<hz/3;i++){
                double vis=start/3.*pow(1.-3.*i/hz,2.);
                if(vis<=.25)break;
                double x=swipeReturn288(vis,last,1,&quiet);
                assert(!quiet&&x==vis);
                for(int j=-2;j<=2;j++){
                    double row=j*2.5, origin=-j*.5, edge=row+13.5;
                    double local=swipeLeft288(origin,row,edge,x);
                    assert(fabs((local-origin)+(row-vis)-edge)<1e-9);
                    // On a monotone return even one display interval of
                    // sampling latency must not leak ink left of the card.
                    assert(swipeLeft288(origin,row,edge,last)-origin+row-vis>=edge-1e-9);
                }
                last=x;
            }
            assert(swipeReturn288(.05,last,1,&quiet)==last&&quiet==1);
            assert(swipeReturn288(8,last,1,&quiet)==8&&quiet==0);
            assert(swipeReturn288(-1,8,1,&quiet)==0&&quiet==0);
            assert(swipeReturn288(0,0,1,&quiet)==0&&quiet==1);
            assert(swipeReturn288(0,0,1,&quiet)==0&&quiet==2);
        }
    }
    for(int h=36;h<=52;h+=2){
        for(int w=h;w<=300;w+=3){
            assert(titleInside288(w,h,w*.5,h*.5));
            assert(!titleInside288(w,h,w+1,h*.5));
            assert(!titleInside288(w,h,0,0));
            assert(!titleInside288(w,h,w-1,h-1));
            assert(titleInside288(w,h,1,h*.5));
            assert(!titleInside288(w,h,-1,h*.5));
            assert(titleInside288(w,h,w*.5,1));
        }
    }
    assert(!titleInside288(0,0,0,0)&&!titleInside288(111,38,NAN,19));
    return 0;
}
"""
with tempfile.TemporaryDirectory() as temp:
    exe = Path(temp) / 'interaction'
    subprocess.run(['cc', '-std=c11', '-Wall', '-Werror', '-x', 'c', '-', '-lm', '-o', str(exe)],
                   input=code, text=True, check=True)
    subprocess.run([exe], check=True)
print('288 production geometry, 2241 return sequences, title scope and cancellation guards passed')

if len(sys.argv) == 3:
    log = Path(sys.argv[1]).read_text()
    require(log, 'WCDGlass117 0.5.287 diagnostic', 'edge285 swipe=37 recent=0 released=37 occupied=0',
            'swipe287 writes=283 paired=39 tails=3 fallback=0', 'MFTitleView rect=', 'WCGGlassSurface rect=')
    frames = subprocess.check_output(['ffmpeg', '-v', 'error', '-t', '4.15', '-i', sys.argv[2],
        '-vf', 'crop=34:152:0:1940', '-fps_mode', 'passthrough', '-pix_fmt', 'rgb24', '-f', 'rawvideo', '-'])
    size = 34*152*3
    indices = []
    for i in range(len(frames)//size):
        f = frames[i*size:(i+1)*size]
        if any(r+g+b>180 for r,g,b in zip(f[::3], f[1::3], f[2::3])):
            indices.append(i)
    assert indices == list(range(64,71))+list(range(127,139))+list(range(191,204)), indices
    print('287 reference only: outside left glass during returns 7/12/13 frames, openings 0')
