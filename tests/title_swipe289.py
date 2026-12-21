"""Check real title bounds and the fixed left edge under rapid reversals.

Optional inputs: 288 Contacts and WeChat home diagnostics. No message content
is needed for the UI structure and no user data is printed or stored.
"""
from pathlib import Path
from tempfile import TemporaryDirectory
import subprocess
import sys

root = Path(__file__).resolve().parents[1]
main = (root/'Tweak.m').read_text()
title = (root/'WCDTitle288.inc').read_text()
viewport = (root/'WCDSwipeViewport289.inc').read_text()
edge = (root/'WCDCardFade285.inc').read_text()


def body(text, key):
    i = text.index(key)
    return text[i:text.index('\n}', i)+2]


def require(text, *items):
    for item in items:
        assert item in text, item


require(title, 'nativeHost246(bounds,radius)', 'wcgBuildSearchStyle661(bounds,radius,NULL,NULL,NO)',
        'candidate.interactiveMaterial&&isWithin(touch.view,candidate.receiver305)',
        'if(candidate.direct){\n                titleDirect289++;', 'if(!v.direct)[v press289:inside animated:YES]',
        'UIViewAnimationOptionBeginFromCurrentState|UIViewAnimationOptionAllowUserInteraction',
        'UIAccessibilityIsReduceMotionEnabled()', 'UIAccessibilityIsReduceTransparencyEnabled()',
        'titleRelease289(NO)', 'if(!self.window&&self==titleTracking288)', 'anchor.superview!=host',
        'anchor.userInteractionEnabled||[host isKindOfClass:UIControl.class]', 'CGRectIntersectsRect(v.frame,shell.frame)')
assert '.highlighted=' not in title and 'UIButtonConfiguration' not in title
text_shell = main.split('@implementation WCDTextGlass289')[1].split('@end')[0]
require(text_shell, 'surface.material.contentView', '[parent addSubview:self.contentView]',
        'surface.ink=self.contentView', 'titleDirectHost289(self.superview,self.titleAnchor288,self)',
        'titleInside288(', 'self.titleAnchor288.superview==self.superview')
assert 'addSubview:anchor' not in title+text_shell and 'addSubview:label' not in title+text_shell
fixed = body(main, 'static BOOL swipeFixed289(')
require(fixed, 'isWithin(record.surface286,cell)', 'owner.mask&&owner.mask!=view.mask',
        'content.layer.mask&&content.layer.mask!=record.fade285.mask', '[record.fade285 clear]',
        'view.feather=swipeFeather289(', 'if(record.displayTick288)', 'swipeViewportBand289(row,card',
        '[view install:owner row:row band:band', 'now>=record.until285', '[record.settle285 invalidate]')
assert 'convertRect:band' not in fixed and 'addAnimation:' not in fixed+viewport
require(main, 'if(swipeFixed289(record,content,card,model,now))return;', 'priorRow.viewport289.owner==cell.layer',
        'cell.layer.mask==priorRow.viewport289.mask', 'priorRow.foreground287==cell.contentView.layer',
        'priorRow.viewport289=nil;', 'record.viewport289=handoff;', '[_viewport289 clear];_viewport289=nil;',
        'CGRectGetMinX(action)>CGRectGetMinX(card)+48', 'title289 direct=', 'swipe289 fixed=')
require(viewport, '_owner.mask==_mask', 'owner.mask&&owner.mask!=_mask', '[_mask addSublayer:_body]',
        '[_mask addSublayer:_edge]', 'if(_fraction!=f)', 'if(_edge.maskedCorners!=corners')
code = r"""
#include <math.h>
""" + (root/'WCDTitlePolicy303.h').read_text().replace('#pragma once', '') + r"""
#include <assert.h>
typedef double CGFloat;
typedef int BOOL;
typedef struct { struct {double x,y;} origin; struct {double width,height;} size;} CGRect;
#define NO 0
#define CGRectZero ((CGRect){0})
#define MIN fmin
#define MAX fmax
#define CGRectMake(x,y,w,h) ((CGRect){{x,y},{w,h}})
#define CGRectGetMinX(r) ((r).origin.x)
#define CGRectGetMinY(r) ((r).origin.y)
#define CGRectGetMaxX(r) ((r).origin.x+(r).size.width)
#define CGRectGetMaxY(r) ((r).origin.y+(r).size.height)
#define CGRectGetMidY(r) ((r).origin.y+(r).size.height*.5)
static CGRect CGRectInset(CGRect b,double dx,double dy){
    return CGRectMake(b.origin.x+dx,b.origin.y+dy,b.size.width-2*dx,b.size.height-2*dy);
}
"""
for src, signature in [(main,'BOOL goodRect('), (title,'BOOL titleInside288('),
                       (title,'CGRect titleMaterialFrame289('), (edge,'CGRect swipeBand285('),
                       (edge,'CGRect swipeInterior287('), (viewport,'CGRect swipeViewportBand289('),
                       (viewport,'CGFloat swipeFeather289('), (viewport,'BOOL swipeQuiet289(')]:
    code += body(src,'static '+signature)+'\n'
code += r"""
int main(void) {
    int widths[]={38,83,111,125,200,305};
    for(int w=0;w<6;w++)for(int h=36;h<=52;h+=2){
        CGRect b=CGRectMake(0,0,widths[w],h);
        CGRect down=titleMaterialFrame289(b,1,0);
        assert(down.size.width>b.size.width&&down.size.height>b.size.height);
        assert(fabs(down.origin.x*2+down.size.width-b.size.width)<1e-8);
        assert(fabs(down.origin.y*2+down.size.height-b.size.height)<1e-8);
        assert(titleMaterialFrame289(b,0,0).size.width==b.size.width);
        assert(titleMaterialFrame289(b,1,1).size.height==b.size.height);
        assert(!titleInside288(b.size.width,h,down.origin.x,h*.5));
        assert(titleInside288(b.size.width,h,b.size.width*.5,h*.5));
    }
    CGRect row=CGRectMake(0,0,440,80.667);
    for(int part=0;part<4;part++){
        CGRect card=CGRectMake(12,part&1?3:-90,416,(part&2?78:210)-(part&1?3:-90));
        for(int hz=30;hz<=120;hz*=2){
            double width=2.25;
            unsigned quiet=0;
            for(int i=0;i<2400;i++){
                int phase=i%23;
                double shown=phase<7?phase*41.5:(phase<11?(11-phase)*62.25:(phase<16?(phase-11)*36:(23-phase)*26));
                double model=(phase>6&&phase<12)||phase>15?0:shown;
                BOOL top=0,bottom=0;
                CGRect g=swipeViewportBand289(row,card,&top,&bottom);
                assert(g.origin.x==13.5&&g.size.width==426.5);
                assert(top==(part&1)&&bottom==((part>>1)&1));
                double next=swipeFeather289(shown,width,1./hz);
                assert(next>=2.25&&next<=16&&fabs(next-width)<=300./hz+1e-6);
                assert(!swipeQuiet289(model,shown,model!=shown,next,&quiet));
                width=next;
            }
            for(int j=0;j<12;j++)width=swipeFeather289(0,width,1./hz);
            assert(width==2.25);
            assert(!swipeQuiet289(0,0,0,width,&quiet));
            assert(!swipeQuiet289(0,NAN,0,width,&quiet)&&quiet==0);
            assert(!swipeQuiet289(0,0,1,width,&quiet)&&quiet==0);
            for(int j=1;j<=3;j++)assert(swipeQuiet289(0,0,0,width,&quiet)==(j==3));
            assert(!swipeQuiet289(180,0,0,width,&quiet)&&quiet==0);
        }
    }
    return 0;
}
"""
with TemporaryDirectory() as td:
    exe=Path(td)/'check'
    subprocess.run(['cc','-std=c11','-Wall','-Werror','-x','c','-','-lm','-o',str(exe)],
                   input=code, text=True, check=True)
    subprocess.run([exe],check=True)
print('289: 54 title sizes, 28800 reversal samples, release and owner guards passed')
if len(sys.argv)==3:
    contacts,home=(Path(f).read_text() for f in sys.argv[1:3])
    for log in (contacts,home):
        require(log,'WCDGlass117 0.5.288 diagnostic','swipe288 returns=161 samples=4623 settled=4',
                'swipe287 writes=1274 paired=140 tails=6 fallback=0','WCDNativeSurface246 rect=')
    require(contacts,'NewContactsViewController','title288 mounted=59 down=16 out=8 back=0 ended=16',
            'MMTitleView rect={{219.3333','WCGGlassSurface rect={{157.5, 70}, {125, 38}}')
    require(home,'NewMainFrameViewController','title288 mounted=57 down=8 out=8 back=0 ended=8',
            'MFTitleView rect={{178.3333','WCGGlassSurface rect={{164.3333','NewMainFrameCell rect={{0, 631.33')
    print('288 reference only: original title hits and common swipe counters reproduced')
