"""Exercise menu-first drags, a quiet hold, reversal, spring and device press."""
from pathlib import Path
import re
import subprocess
import sys
import tempfile

root = Path(__file__).resolve().parents[1]
src = (root / 'Tweak.m').read_text()
fade = (root / 'WCDCardFade285.inc').read_text()


def function(text, signature):
    pos = text.index(signature)
    return text[pos:text.index('\n}', pos) + 2]


body = function(src, 'static void swipeFade285(WCGSwipeMenu605 *record,CGRect card,BOOL settling){')
assert body.index('[record armFade286]') < body.index('swipeTravel286(') < body.index('swipeBand285(')
assert 'swipeSurfaceFrame286(record.surface286,cell)' in body
assert 'swipeCardFrame285(record,record.table286)' in body
assert 'if(settling)[record stopFade285]' in body
assert 'isWithin(record.gradientView,content)' in body
assert 'record.lastModel286=model;' in body
assert 'record.idleUntil286=now+.12;' in body
arm = function(src, '- (void)armFade286 {')
assert '_settle285||_retired606' in arm and '_lastModel286=NAN' in arm
assert 'NSRunLoopCommonModes' in arm and 'animationForKey:' not in arm
wake = function(src, 'static void swipeCarrierMoved286(')
for token in ('view.class!=cls', 'record.cell!=cell', '!On176(G_home_slide)', 'record.settle285', '[record armFade286]'):
    assert token in wake
install = function(src, 'static void swipeCarrierInstall286(')
assert 'method_getNumberOfArguments(method)!=3' in install
assert '@encode(CGRect):@encode(CGPoint)' in install and 'strcmp(result,"v")' in install
assert install.count('prior)(view,sel,next);') == 2
assert src.count('swipeCarrierInstall286(gradient,@selector(') == 2
assert 'static void swipeMenuInstall605(void){' in src
for token in ('_retired606', '!cell.window', '!isWithin(cell,_table286)', 'UIApplicationStateActive', '[self stopFade285]'):
    assert token in function(src, '- (void)syncForeground287:(BOOL)tick {')
assert '[self syncForeground287:YES]' in function(src, '- (void)settleRow285:(CADisplayLink *)link {')
device = function(src, 'static void homeDevicePress286(')
for token in ('G_home_device', 'G_global_press', 'HomeSessionCardsKey561', 'wcdSingleRow246(',
              'button.superview!=cell.contentView', 'contactSelectionClip560(button,cell,state)',
              'contactSelectionRestore560(state,button)'):
    assert token in device
assert 'homeDevicePress286(cell,state,homeDeviceButton563(cell))' in src
assert 'homeDevicePress286(cell,state,button)' in function(src, 'static void homeBannerPrime562(')
assert not any(s in device for s in ('.frame=', 'addTarget:', 'setHighlighted:', 'gestureRecognizers', '.alpha='))
assert 'host.mask==lease.clip' in function(src, 'static void contactSelectionRelease561(')
assert 'CGFloat inset=2.5;' in function(src, 'static void contactSelectionClip560(')

c = r"""
#include <assert.h>
#include <math.h>
#include "WCDPressPolicy246.h"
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
c += function(src, 'static BOOL goodRect(CGRect r) {') + '\n'
for name in ('CGRect swipeBand285(', 'CGFloat swipeTravel286(', 'BOOL swipeFollow286('):
    c += function(fade, 'static ' + name) + '\n'
c += r"""
static void check(double model, double shown, int spring, double expected) {
    CGRect row=CGRectMake(0,0,440,80.667), card=CGRectMake(12,3,416,558.667);
    double x=swipeTravel286(model,shown,spring,1);
    double ramp;
    CGRect mask=swipeBand285(row,card,x,&ramp);
    assert(fabs(x-expected)<1e-8);
    if(expected<=.25){assert(!mask.size.width&&ramp==0);return;}
    double local=mask.origin.x+model+(x-model);
    assert(fabs(local-expected-13.5)<1e-8);
    assert(ramp>0&&ramp<=14.5);
    if(expected>=16)assert(fabs(local-expected+ramp-28)<1e-8);
}
int main(void){
    for(int hz=30;hz<=120;hz*=2){
        /* First layout has zero motion and no animation. */
        for(int i=0;i<3;i++)assert(swipeFollow286(0,0,(double)i/hz,.12));
        for(int i=1;i<=hz;i++){
            double d=79.667*i/hz;
            check(d,d-79.667/hz,0,d);
        }
        assert(!swipeFollow286(79.667,79.667,1.2,1.12));
        for(int i=0;i<hz/2;i++){
            double d=79.667+(249-79.667)*2*i/hz;
            check(249,d,1,d);
            assert(swipeFollow286(d,249,(double)i/hz,.12));
        }
        check(249,249,0,249);
        assert(!swipeFollow286(249,249,.2,.12));
        for(int i=hz;i>=0;i--)check(0,249.*i/hz,1,249.*i/hz);
        check(0,0,0,0);
    }
    assert(swipeTravel286(0,249,1,0)==0);
    assert(swipeTravel286(23,NAN,1,1)==23);
    assert(wcdSingleRow246(53.667,47.667,1));
    assert(!wcdSingleRow246(53.667,47.667,0));
    assert(!wcdSingleRow246(53.667,397.333,1));
    return 0;
}
"""
with tempfile.TemporaryDirectory() as d:
    exe = Path(d) / 'swipe'
    subprocess.run(['cc', '-I', str(root), '-std=c11', '-Wall', '-Wextra', '-Werror',
                    '-x', 'c', '-', '-lm', '-o', str(exe)], input=c, text=True, check=True)
    subprocess.run([str(exe)], check=True)
print('286: 30/60/120 Hz, menu before motion, hold, resumption, spring, cancel and device ownership passed')

if len(sys.argv)>1:
    home, picker, device_log = (Path(p).read_text() for p in sys.argv[1:])
    for log in (home, picker):
        assert 'edge285 swipe=0 recent=2' in log
        assert re.search(r'^swipeMenu606 .* mounts=[1-9]\d* ', log, re.M)
    assert 'WCGlassEffectView rect={{12, 542.33' in home
    assert 'ColorGradientView rect={{440, 539.33' in home
    assert 'homeDevice563 card=1 plate=1' in device_log
    assert 'WCGlassEffectView rect={{12, 177.33' in device_log
    banner = device_log.split(' MainFrameBannerCell rect={{0, 174.33', 1)[1].split(' NewMainFrameCell ', 1)[0]
    assert re.search(r' WCHoverBackgroundView .* mask=CALayer', banner)
    assert re.search(r' MFWebMMBtn rect=.*\{440, 53\.66.* mask=-', banner)
    assert re.search(r' UIImageView rect=.*\{440, 53\.66.* hidden=1', banner)
    print('286: matched previous menu counters, card, button image and sibling hover mask')
