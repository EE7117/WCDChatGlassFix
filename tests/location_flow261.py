"""Exercise the shipping page transform. Optional argument is the 260 submenu trace."""
from pathlib import Path
from tempfile import TemporaryDirectory
import re, subprocess, sys
root=Path(__file__).resolve().parents[1]
s=(root/'WCDPlusLocation259.inc').read_text()
screen=(root/'WCDPlusScreen253.inc').read_text()
assert 'WCDGlass117 0.5.285 diagnostic' in (root/'Tweak.m').read_text()
assert 'location261 folds=' in (root/'WCDAttachment249.inc').read_text()
assert 'plusAttachTitle261(screen.sourceRow,content,screen.locationName)' in screen
assert 'screen.matched&&[screen active]' in screen
assert 'plusHeader259(list,name)!=header' in s and 'plusDisclosure259(header,YES)' in s
assert 'slide.additive=YES' in s and 'slide.toValue=@0' in s
assert 'removeAnimationForKey:plusTitle261' in screen and 'removeAnimationForKey:plusTitle261' in s
assert 'objc_getAssociatedObject(layer,&plusMotion261)!=self' in s
assert 'if(!page||back.superview!=page||page==top' in s
assert 'if(reduced)continue;' in s and 'UIAccessibilityIsVoiceOverRunning()' in s
assert 'out.additive=YES;' in s and 'CATransform3DIdentity' in s
assert 't.m41=fold.dx;t.m42=fold.dy;' in s and 'page.layer.anchorPoint' in s
assert 'CGRect title=[header convertRect:header.bounds toView:page];' in s
assert 'anim.beginTime=[layer convertTime:now fromLayer:nil]' in s
assert re.findall(r'play:(\w+) layer:(\w+).layer key:(\w+) at:now',s)==[
    ('out','page','plusOut259'),('fade','page','plusExit274')]
assert 'fade.additive=YES;' in s and 'fade.toValue=@(-1)' in s
assert 'fade.duration=plusExitDuration273' in s and 'fade.fillMode=kCAFillModeBoth' in s
assert 'back==front||page==front.superview' in s and 'if(primary)fade.delegate=effect;' in s
assert 'plusPlay275(effect,page,back==origin,source,header,now)' in s
assert all(k not in s for k in ('plusIn259','plusOpacity259','plusArrival259,@','[front.layer addAnimation:',
                                 'snapshotView','afterScreenUpdates','removeAllAnimations','dispatch_after'))
print('PASS verified parent page only, native submenu reveal, header attachment and owned cleanup')

# The same 250 x 272 pt native page and its 97% background transform after
# selecting the first row. Convert the system header into local coordinates.
page=(176.1666666667,658.16,242.5,263.84,250.,272.)
header=(168.6666666667,665.86,250.,42.)
if len(sys.argv)>1:
    log=Path(sys.argv[1]).read_text()
    assert 'WCDGlass117 0.5.260 diagnostic' in log
    assert 'location260 collapsed=20 restored=19' in log and 'handoff=20 restored=19 native=0' in log
    def box(i,p,kind,hidden):
        m=re.search(r'(?m)^%d parent=%d depth=\d+ %s rect=\{\{([.\d]+), ([.\d]+)\}, \{([.\d]+), ([.\d]+)\}\} bounds=\{\{0, 0\}, \{([.\d]+), ([.\d]+)\}\} hidden=%d ' % (i,p,kind,hidden),log)
        assert m,kind
        return tuple(map(float,m.groups()))
    page=box(188,187,'_UIContextMenuListView',1)
    child=box(189,187,'_UIContextMenuListView',0)
    assert child[4:]==(250,166) and page[4:]==(250,272)
    header=box(206,203,'_UIContextMenuCellContentView',0)[:4]
    assert abs(header[2]-250)<.001 and abs(header[3]-42)<.001
    print('PASS 260 trace, outgoing page hidden and heading inside native 250 x 166 pt location page')
px,py,pw,ph,w,h=page
hx,hy,hw,hh=header
target=((hx+hw*.5-px)*w/pw,(hy+hh*.5-py)*h/ph,hw*w/pw,hh*h/ph)
# Test the actual C calculation, not Objective-C lookalikes. Endpoints must
# map every corner into the heading, even when UIKit chooses a corner anchor.
c=r'''
#include <assert.h>
#include <math.h>
#include <stdbool.h>
#include <stdio.h>
typedef double CGFloat;
typedef bool BOOL;
#define YES true
#define NO false
#define MIN(x,y) ((x)<(y)?(x):(y))
#define MAX(x,y) ((x)>(y)?(x):(y))
'''
c+=s[s.index('typedef struct { CGFloat scale,dx,dy;'):s.index('static CABasicAnimation *plusContract261')]
c+=r'''
static unsigned cases;
static void check(double w,double h,double row,double x,double y,double width,double height){
    for(int i=0;i<=4;i++)for(int j=0;j<=4;j++){
        double ax=i*.25,ay=j*.25;
        WCDPlusFold261 f={0};
        assert(plusFold261(w,h,ax,ay,row,x,y,width,height,&f));
        assert(f.scale>0&&f.scale<1);
        double left=ax*w*(1-f.scale)+f.dx,top=ay*h*(1-f.scale)+f.dy;
        assert(fabs(left+w*.5*f.scale-x)<1e-8&&fabs(top+row*f.scale-y)<1e-8);
        assert(left>x-width*.5&&left+w*f.scale<x+width*.5);
        assert(top>y-height*.5&&top+h*f.scale<y+height*.5);
        cases++;
    }
}
int main(void){
'''
c+='    check('+','.join(map(str,(w,h,31,*target)))+');\n'
c+=r'''
    for(int count=1;count<=7;count++)for(int size=36;size<=70;size+=2){
        double h=count*size+20;
        for(int i=0;i<count;i++){
            double row=10+(i+.5)*size;
            for(int width=180;width<=360;width+=30)for(int shift=-1;shift<=1;shift++){
                check(width,h,row,width*.5+shift*6,row+shift*14,width,size);
            }
        }
    }
    WCDPlusFold261 t;
    assert(!plusFold261(250,272,.5,.5,NAN,125,31,250,42,&t));
    assert(!plusFold261(250,272,.5,.5,31,125,INFINITY,250,42,&t));
    assert(!plusFold261(250,272,.5,.5,31,125,31,250,0,&t));
    assert(!plusFold261(250,272,-1,.5,31,125,31,250,42,&t));
    assert(!plusFold261(250,272,.5,.5,31,125,31,250,42,NULL));
    printf("PASS %u projected folds including corners, row positions and sizes\n",cases);
}
'''
with TemporaryDirectory() as tmp:
    binary=Path(tmp)/'fold'
    subprocess.run(['cc','-std=c11','-Wall','-Werror','-O2','-x','c','-','-lm','-o',binary],input=c,text=True,check=True)
    subprocess.run([str(binary)],check=True)

# Sample the specified cubic timing curve, without simulating UIKit.
duration=float(re.search(r'plusCollapseDuration261=([.0-9]+);',s)[1])
a,b,c,d=map(float,re.search(r'out.timingFunction=\[CAMediaTimingFunction functionWithControlPoints:([.\d]+) :([.\d]+) :([.\d]+) :([.\d]+)\]',s).groups())
assert b==0 and d==1 and .16<=duration<=.24
def cubic(t,p,q):return 3*t*(1-t)**2*p+3*t*t*(1-t)*q+t**3
def progress(x):
    lo,hi=0.,1.
    for _ in range(45):
        mid=(lo+hi)/2
        if cubic(mid,a,c)<x:lo=mid
        else:hi=mid
    return cubic(hi,b,d)
for hz in (60,90,120):
    count=round(hz*duration)
    path=[progress(t/count) for t in range(count+1)]
    assert all(0<y-x<.24 for x,y in zip(path,path[1:]))
    assert path[1]<.05 and 1-path[-2]<.015
print('PASS monotonic fold, soft start and landing at 60, 90 and 120 Hz (curve sampling only)')
