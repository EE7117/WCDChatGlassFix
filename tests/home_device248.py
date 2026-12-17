"""Exercise the actual device shadow crop used during home search handoff."""
from pathlib import Path
import re
import subprocess
import tempfile

src = (Path(__file__).resolve().parents[1] / 'Tweak.m').read_text()


def body(name):
    i = re.search(r'^static [^\n]*?\b' + name + r'\([^;{]*?\)\s*\{', src, re.M).start()
    return src[i:src.index('\n}', i)+2]


# The device branch still requires the confirmed home device button and its own glass.
scope = body('homeSearchImage263')
for token in ('On176(G_home_device)', 'cards.table!=table', '!cards.homeDeviceVisible673',
              'glass.superview!=state.homeSearch', 'record.homeRole!=1', 'table.adjustedContentInset.top',
              'indexPathForRowAtPoint:', 'cellForRowAtIndexPath:path', 'cell.highlighted', 'cell.selected',
              'homeDeviceButton563(cell)', 'button.highlighted', 'selectionSurfaces560 objectForKey:cell',
              'card.superview!=backdrop.canvas'):
    assert token in scope, token
assert 'MainFrameBannerCell' in body('homeDeviceButton563') and 'MFWebMMBtn' in body('homeDeviceButton563')
make = body('webSearchBuildFrame627')
check = body('webSearchFrameMatches571')
attach = body('webSearchAttach627')
assert make.index('top=searchListTop247(') < make.index('liveHeader?homeSearchImage263(')
assert 'CGRect region=[root convertRect:imageRect toView:window]' in make
assert make.count('wcgFreezeViewport575(window,region,') == 1
assert 'resizableSnapshotViewFromRect:region' in make
assert 'render.frame=imageRect' in make and 'frame.imageRect248=imageRect' in make
assert 'frame.viewport=viewport' in make and 'frame.frameView.frame=frame.imageRect248' in attach
assert 'webSearchFrameMatches571(frame,home)' in attach
assert 'homeSearchImage263(home,header,frame.viewport,' in check
assert 'if(!CGRectEqualToRect(currentImage,frame.imageRect248))return NO;' in check
assert 'convertRect:frame.viewport toView:table' in body('webSearchHomeGlassReady573')
for token in ('addSubview:', 'backgroundColor=', 'opacity=', 'setAlpha:', 'addTarget:',
              'dispatch_after', 'displayLink', 'drawViewHierarchy', 'snapshotView', 'animateWithDuration:'):
    assert token not in scope + body('searchShadowRect263'), token

c = r"""
#include <assert.h>
#include <math.h>
#include <stdbool.h>
#include <stdio.h>
typedef bool BOOL;
typedef double CGFloat;
typedef struct {struct {double x,y;} origin; struct {double width,height;} size;} CGRect;
#define MAX(a,b) ((a)>(b)?(a):(b))
#define CGRectGetMaxY(r) ((r).origin.y+(r).size.height)
#define CGRectGetMinY(r) ((r).origin.y)
#define CGRectGetMaxX(r) ((r).origin.x+(r).size.width)
#define CGRectGetMinX(r) ((r).origin.x)
#define CGRectGetHeight(r) ((r).size.height)
#define CGRectGetWidth(r) ((r).size.width)
#define CGRectMake(x,y,w,h) ((CGRect){{(x),(y)},{(w),(h)}})
static bool CGRectContainsRect(CGRect a,CGRect b){
    return CGRectGetMinX(b)>=CGRectGetMinX(a)&&CGRectGetMaxX(b)<=CGRectGetMaxX(a)
        && CGRectGetMinY(b)>=CGRectGetMinY(a)&&CGRectGetMaxY(b)<=CGRectGetMaxY(a);
}
""" + '\n'.join(body(n) for n in ('goodRect', 'searchListTop247', 'searchShadowRect263')) + r"""
static bool same(CGRect a,CGRect b){
    return a.origin.x==b.origin.x&&a.origin.y==b.origin.y&&a.size.width==b.size.width&&a.size.height==b.size.height;
}
int main(void){
    CGRect h=CGRectMake(0,116,440,58.333333333333343);
    CGRect p=CGRectMake(18,124,404,42.333333333333343);
    CGRect r=CGRectMake(0,174.33333333333334,440,53.666667938232422);
    double top=searchListTop247(116,h,3);
    CGRect l=CGRectMake(0,top,440,870-top);
    CGRect image=searchShadowRect263(l,h,p,r,3);
    assert(fabs(top*3-523)<1e-8 && fabs(image.origin.y*3-499)<1e-8);
    assert(fabs(CGRectGetMaxY(image)-870)<1e-8);
    CGRect jitter=p;
    jitter.origin.y+=1e-11;
    assert(same(searchShadowRect263(l,h,jitter,r,3),image));
    jitter.origin.y+=1;
    assert(!same(searchShadowRect263(l,h,jitter,r,3),image));
    assert(same(searchShadowRect263(l,h,p,r,NAN),l));
    assert(same(searchShadowRect263(l,h,p,r,0),l));
    CGRect changed=r;
    changed.origin.y+=2;
    assert(same(searchShadowRect263(l,h,p,changed,3),l));
    changed=r;changed.size.width-=30;
    assert(same(searchShadowRect263(l,h,p,changed,3),l));
    changed=r;changed.size.height=0;
    assert(same(searchShadowRect263(l,h,p,changed,3),l));
    changed=p;changed.origin.y+=9;
    assert(same(searchShadowRect263(l,h,changed,r,3),l));
    changed=p;changed.size.height=22;
    assert(same(searchShadowRect263(l,h,changed,r,3),l));
    int count=0;
    for(int scale=1;scale<=4;scale++)for(int t=0;t<=800;t++)for(int padding=2;padding<=12;padding++){
        double y=41+t/10.;
        h=CGRectMake(0,y,390,59.25);
        p=CGRectMake(16,y+8,358,51.25-padding);
        r=CGRectMake(0,y+59.25,390,53);
        top=searchListTop247(41,h,scale);
        l=CGRectMake(0,top,390,800-top);
        image=searchShadowRect263(l,h,p,r,scale);
        double edge=CGRectGetMaxY(p);
        assert(image.origin.y<top && image.origin.y>=edge-1e-7 && image.origin.y<edge+1./scale+1e-7);
        assert(fabs(CGRectGetMaxY(image)-800)<1e-7);
        assert(image.origin.x==l.origin.x && image.size.width==l.size.width);
        assert(fabs(image.origin.y*scale-round(image.origin.y*scale))<1e-7);
        count++;
    }
    printf("PASS device shadow: 523 -> 499 px at 3x, %d fractional layouts, stale and invalid cases\n",count);
}
"""
with tempfile.TemporaryDirectory() as d:
    exe = Path(d)/'seam'
    subprocess.run(['cc', '-std=c11', '-Wall', '-Wextra', '-Werror', '-x', 'c', '-', '-lm', '-o', exe],
                   input=c, text=True, check=True)
    subprocess.run([exe], check=True)
