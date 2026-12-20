"""Check fixed left-edge geometry, native motion compensation and tail ownership."""
from pathlib import Path
import re
import subprocess
import sys
import tempfile

root = Path(__file__).resolve().parents[1]
main = (root / 'Tweak.m').read_text()
edge = (root / 'WCDCardFade285.inc').read_text()


def body(text, start):
    i = text.index(start)
    return text[i:text.index('\n}', i)+2]


def require(text, *tokens):
    for token in tokens:
        assert token in text, token


# Native actions run once. The compensating animation belongs to our mask.
hook = body(main, 'static void layerAnimation(')
assert hook.index('originalAnimation(layer,cmd,animation,key)') < hook.index('swipeAnimation287(')
sync = body(main, 'static void swipeAnimation287(CALayer *layer,CABasicAnimation *source,NSString *key){')
require(sync, 'inverse==source', 'swipeRows287 objectForKey:layer', 'record.foreground287!=layer', 'layer.mask!=mask',
        '[source copy]', 'inverse.delegate=nil', 'inverse.additive=YES', 'inverse.keyPath=@"position.x"',
        '[mask addAnimation:inverse forKey:SwipeCounter287]', 'record.motionKey287=key')
assert '[layer addAnimation:' not in sync and '[layer remove' not in sync
assert not re.search(r'source\.\w+\s*=(?!=)', sync)
row = main[main.index('@implementation WCGSwipeMenu605'):main.index('static void swipeMenuInstall605(void){')]
require(row, '[layer addObserver:self forKeyPath:@"position"', '[old removeObserver:self forKeyPath:@"position"',
        '[self syncForeground287:NO]', '[self syncForeground287:YES]', 'objc_getAssociatedObject(cell,&SwipeTail287)!=self',
        'if(tail&&tail!=record)[tail stopFade285]', '[current finishFade287]', 'isWithin(cell,_table286)',
        'if(rest&&now>=record.idleUntil286){[record stopFade285]', 'CACurrentMediaTime()>=_closingUntil287',
        'kCALayerMinXMinYCorner', 'kCALayerMinXMaxYCorner', 'swipe287 writes=')
require(body(row, '- (void)stopFade285 {'), '[self bindForeground287:nil]', '[_settle285 invalidate]',
        'removeAnimationForKey:SwipeCounter287', '[_fade285 clear]', '&SwipeTail287,nil')
require(body(row, 'static void swipeMenuClearCell606('), '[record stopFade285]', '[tail stopFade285]')
require(body(row, 'static void swipeMenuRestore605('), '[record finishFade287]', '[record.bar removeFromSuperview]')
require(body(row, 'static void swipeFade285(WCGSwipeMenu605 *record,CGRect card,BOOL settling){'),
        'if(!paired)local.origin.x+=travel-model', 'swipeRest287(model,actual,paired)',
        'if(rest)[record bindForeground287:nil]', 'content.layer.presentationLayer')
assert 'removeAllAnimations' not in row and 'addGestureRecognizer:' not in row

c = r"""
#include <assert.h>
#include <math.h>
typedef double CGFloat;
typedef int BOOL;
typedef struct {struct {double x,y;} origin; struct {double width,height;} size;} CGRect;
#define CGRectZero ((CGRect){0})
#define CGRectMake(x,y,w,h) ((CGRect){{x,y},{w,h}})
#define MIN fmin
#define MAX fmax
#define CGRectGetMinX(r) ((r).origin.x)
#define CGRectGetMinY(r) ((r).origin.y)
#define CGRectGetMaxX(r) ((r).origin.x+(r).size.width)
#define CGRectGetMaxY(r) ((r).origin.y+(r).size.height)
#define CGRectGetMidY(r) ((r).origin.y+(r).size.height*.5)
"""
c += body(main, 'static BOOL goodRect(CGRect r) {') + '\n'
for func in ('CGRect swipeBand285(', 'CGFloat swipeDelta287(', 'BOOL swipeRest287(',
             'CGRect swipeInterior287(', 'CGFloat swipeTravel286('):
    c += body(edge, 'static ' + func) + '\n'
c += r"""
int main(void) {
    CGRect row=CGRectMake(0,0,440,80.667), card=CGRectMake(12,3,416,558.667);
    double ramp;
    int top,bottom;
    CGRect g=swipeBand285(row,card,80,&ramp);
    CGRect first=swipeInterior287(g,card,&top,&bottom);
    assert(top&&!bottom&&first.origin.y==4.5&&first.origin.x==13.5&&ramp==14.5);
    card.origin.y-=80.667;
    CGRect middle=swipeInterior287(g,card,&top,&bottom);
    assert(!top&&!bottom&&middle.size.height==row.size.height);
    card.origin.y=80.667-3-558.667;
    CGRect last=swipeInterior287(g,card,&top,&bottom);
    assert(!top&&bottom&&fabs(last.size.height-76.167)<.001);
    card.origin.y=3;card.size.height=74.667;
    CGRect both=swipeInterior287(g,card,&top,&bottom);
    assert(top&&bottom&&fabs(both.size.height-71.667)<.001);
    /* Same left edge for either native representation, including overshoot.
       No display-link sampling needed for a paired animation. */
    double endpoints[]={0, 16, 79.667, 176, 249};
    for(int a=0;a<5;a++)for(int b=0;b<5;b++)for(int additive=0;additive<=1;additive++){
        double from=220-endpoints[a], dest=220-endpoints[b];
        double delta=swipeDelta287(additive?from-dest:from,dest,additive);
        for(int hz=30;hz<=120;hz*=2)for(int f=0;f<=hz;f++){
            double t=f/(double)hz, weight=cos(10*t)*exp(-6*t);
            double foreground=dest-220+(from-dest)*weight;
            double mask=first.origin.x+endpoints[b]+delta*weight;
            assert(fabs(foreground+mask-first.origin.x)<1e-8);
        }
    }
    for(int i=1;i<=747;i++){
        double shown=i/3.;
        assert(!swipeRest287(0,shown,0));
        assert(!swipeRest287(shown,0,0));
        assert(swipeTravel286(0,shown,1,1)==shown);
    }
    assert(!swipeRest287(0,0,1));
    assert(swipeRest287(0,.24,0)&&swipeRest287(0,0,0));
    return 0;
}
"""
with tempfile.TemporaryDirectory() as temp:
    out = Path(temp) / 'edge'
    subprocess.run(['cc', '-std=c11', '-Wall', '-Wextra', '-Werror', '-x', 'c', '-', '-lm', '-o', str(out)],
                   input=c, text=True, check=True)
    subprocess.run([str(out)], check=True)
print('287: foreground, masked corners, 10650 spring samples, 747 pre-rest offsets and cleanup passed')

# Optional read-only measurement of the 286 reference; no image content is saved.
if len(sys.argv)>1:
    log = Path(sys.argv[1]).read_text()
    assert 'WCDGlass117 0.5.286 diagnostic' in log
    assert 'edge285 swipe=44 recent=0 released=44 occupied=0' in log
    assert 'noCard=0 noContent=0' in log
    assert 'WCGlassEffectView rect={{12, 634.33' in log
    assert 'ColorGradientView rect={{440, 631.33' in log
    frames = subprocess.check_output(['ffmpeg', '-v', 'error', '-i', sys.argv[2],
        '-vf', 'crop=34:152:0:1940', '-fps_mode', 'passthrough', '-pix_fmt', 'rgb24', '-f', 'rawvideo', '-'])
    span = 34*152*3
    indices = []
    for i in range(len(frames)//span):
        frame = frames[i*span:(i+1)*span]
        if any(r+g+b>180 for r,g,b in zip(frame[::3],frame[1::3],frame[2::3])):
            indices.append(i)
    assert not any(i<20 or i>180 for i in indices)
    windows = [(26,36),(62,80),(98,110),(138,161)]
    counts = [sum(lo<=i<=hi for i in indices) for lo,hi in windows]
    assert min(counts)>0 and counts[1]>counts[0] and counts[3]>counts[2]
    print('286 reference only: frames outside left glass during two openings/returns',counts)
