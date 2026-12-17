"""Run the home header's row policy, crop and stale-frame checks without UIKit."""
from pathlib import Path
import re
import subprocess
import tempfile

src = (Path(__file__).resolve().parents[1] / 'Tweak.m').read_text()


def body(name):
    start = re.search(r'^static [^\n]*?\b' + name + r'\([^;{]*?\)\s*\{', src, re.M).start()
    return src[start:src.index('\n}', start)+2]


# Only a successful raster can include corners. A system snapshot must never
# hide part of the pill, even when the initial render failed.
build = body('webSearchBuildFrame627')
raster = body('wcgFreezeViewport575')
assert raster.count('drawViewHierarchyInRect:') == 1
assert 'format.opaque=!cutout;' in raster and 'view.opaque=!cutout;' in raster
assert 'bezierPathWithRoundedRect:livePill cornerRadius:CGRectGetHeight(livePill)*.5' in raster
assert raster.index('drawViewHierarchyInRect:') < raster.index('addClip]') < raster.index('CGContextClearRect(cg,livePill)')
assert 'CGRectOffset(seam.pill,-imageRect.origin.x,-imageRect.origin.y)' in build
assert build.index('if(!render){') < build.index('corners=NO;') < build.index('imageRect=straight;')
assert build.index('imageRect=straight;') < build.rindex('region=[root convertRect:imageRect') < build.index('resizableSnapshotViewFromRect:')
assert 'root.backgroundColor,CGRectNull)' in body('wcgMakeSwitcherFrame576')
match = body('webSearchFrameMatches571')
assert 'searchSameSeam263(frame.seam263,currentSeam)' in match
assert 'if(frame.corners263)currentImage=searchCornerRect263(' in match
assert 'frame.seam263=seam;' in build and 'frame.corners263=corners;' in build
assert 'homeSearchSeam263 pinned=' in src and 'frame.viewport=viewport;' in build

# Use the actual production selection block, substituting only the UI reads.
scope = body('homeSearchImage263')
policy = scope[scope.index('    WCDSearchRow263 kind;'):scope.index('    UIView *card=')]
policy = policy.replace('return list;', 'return WCDSearchNone263;')
policy = policy.replace('button.highlighted', 'pressed').replace('button.hidden', 'hidden')
policy = policy.replace('cards.homeDeviceVisible673', 'device').replace('homeSessionRow561(cell)', 'session')
policy = policy.replace('path.section', 'section')
types = src[src.index('typedef NS_ENUM(NSUInteger,WCDSearchRow263)'):src.index('@interface WCGSearchFrame570 : NSObject')]
types = types.replace('typedef NS_ENUM(NSUInteger,WCDSearchRow263){', 'typedef enum {').replace('};', '} WCDSearchRow263;', 1)
code = r"""
#include <assert.h>
#include <math.h>
#include <stdbool.h>
#include <stdio.h>
#define BOOL bool
#define NO false
#define CGFloat double
#define G_home_device 1
#define G_home_pinned 2
#define G_home_sessions 4
#define On176(flag) (flags & (flag))
typedef struct {struct {double x,y;} origin; struct {double width,height;} size;} CGRect;
#define CGRectMake(x,y,w,h) ((CGRect){{x,y},{w,h}})
#define CGRectGetMinY(r) ((r).origin.y)
#define CGRectGetMaxY(r) ((r).origin.y+(r).size.height)
#define CGRectGetMidY(r) ((r).origin.y+(r).size.height*.5)
#define CGRectGetMinX(r) ((r).origin.x)
#define CGRectGetMaxX(r) ((r).origin.x+(r).size.width)
#define CGRectGetWidth(r) ((r).size.width)
#define CGRectGetHeight(r) ((r).size.height)
""" + types + '\n'.join(body(n) for n in ('goodRect', 'contactCardSameFrame566', 'searchCornerRect263', 'searchSameSeam263')) + r"""
static int choose(bool device,bool button,bool pressed,bool hidden,bool session,int section,int flags){
""" + policy + r"""
    return kind;
}
int main(void){
    int cases=0;
    for(int mask=0;mask<32;mask++)for(int section=0;section<4;section++)for(int flags=0;flags<8;flags++){
        bool device=mask&1,button=mask&2,pressed=mask&4,hidden=mask&8,session=mask&16;
        int actual=choose(device,button,pressed,hidden,session,section,flags),expected=WCDSearchNone263;
        if(device&&button&&!pressed&&!hidden&&(flags&1))expected=WCDSearchDevice263;
        if(!device&&!button&&session&&section==1&&(flags&2))expected=WCDSearchPinned263;
        if(!device&&!button&&session&&section==2&&(flags&4))expected=WCDSearchOrdinary263;
        assert(actual==expected);
        ++cases;
    }
    CGRect p=CGRectMake(18,124,404,127./3);
    CGRect row=CGRectMake(0,523./3,440,80.666664123535156);
    CGRect straight=CGRectMake(0,499./3,440,870-499./3);
    CGRect extended=searchCornerRect263(straight,p,3);
    assert(fabs(extended.origin.y*3-436)<1e-8 && fabs(CGRectGetMaxY(extended)-870)<1e-8);
    assert(searchCornerRect263(straight,p,NAN).origin.y==straight.origin.y);
    assert(searchCornerRect263(straight,(CGRect){0},3).origin.y==straight.origin.y);
    for(int k=1;k<=3;k++){
        WCDSearchSeam263 a={k,p,row},b=a;
        assert(searchSameSeam263(a,b));
        b.pill.origin.x+=1e-10;
        assert(searchSameSeam263(a,b));
        b.pill.origin.x+=1./3;
        assert(!searchSameSeam263(a,b));
        b=a; b.row.size.height=53.666667938232422;
        assert(!searchSameSeam263(a,b));
        for(int next=0;next<=3;next++){
            b=a; b.kind=next;
            assert(searchSameSeam263(a,b)==(next==k));
        }
    }
    for(int scale=1;scale<=4;scale++)for(int h=80;h<200;h++){
        p.size.height=h/3.;
        straight.origin.y=ceil(CGRectGetMaxY(p)*scale)/scale;
        extended=searchCornerRect263(straight,p,scale);
        double y=extended.origin.y;
        assert(y>=CGRectGetMidY(p)-1e-8 && y<CGRectGetMidY(p)+1./scale);
        assert(fabs(y*scale-round(y*scale))<1e-8 && fabs(CGRectGetMaxY(extended)-CGRectGetMaxY(straight))<1e-8);
    }
    printf("PASS home shadow: %d row/option states, 480 corner crops, stale layouts, fallback and live cutout\n",cases);
}
"""
with tempfile.TemporaryDirectory() as tmp:
    exe = Path(tmp)/'seam263'
    subprocess.run(['cc', '-std=c11', '-Wall', '-Wextra', '-Werror', '-x', 'c', '-', '-lm', '-o', exe],
                   input=code, text=True, check=True)
    subprocess.run([exe], check=True)
