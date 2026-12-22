"""Run the same geometry policy as the injected plug-in, including reuse boundaries."""
from pathlib import Path
import subprocess
import tempfile
root = Path(__file__).resolve().parents[1]
main = (root/'Tweak.m').read_text()
src = (root/'WCDAppearance331.inc').read_text()
pan = (root/'WCDSearchPan331.inc').read_text()
assert 'load176();\n    installLooks331();' in main
assert main.index('setup();\n            earlyHooks563') < main.index('UIApplicationDidFinishLaunchingNotification object:nil queue:NSOperationQueue.mainQueue usingBlock:^(__unused NSNotification *n){ WCD182RecoverFont')
assert 'i==G_global_lines||i==G_global_avatar' in main and 'prefs176[@"avatar.percent"]=n' in main
assert '@"去除分割线"' in main and '@"头像圆角"' in main and 'avatarPercent331=percent>=1&&percent<=100?percent:100' in main
for cls in ('FakeHeadImageView','MMHeadImageView','MMBrandHeadImageView','NewMainFrameCell','FakeMainFrameCell','MMTableViewCell','NewContactsItemCell','WCTableView','MMTableView','MainFrameTableView'):
    assert '@"'+cls+'"' in src
for token in ('@"UIView"','@"UITableView"','@"UIImageView"','@"UITableViewCell"','dispatch_after','CADisplayLink','reloadData','removeFromSuperview','.mask='):
    assert token not in src,token
assert 'weakToStrongObjectsMapTable' in src and 'weakObjectsHashTable' in src
assert 'wcgArg(m,2,"@")' in pan and 'search.viewIfLoaded.window!=window' in pan
assert 'target&&current!=target' in pan and 'm_oMsgSearchHelper' in pan
assert 'action:self.wcgSearch331?searchPanAction331():edgeAction660()' in main
assert 'self.route=WCGNone657;\n                rightBound660++;searchBinds331++' in main
assert 'right.wcgSearch331' in main and 'search.active=NO' not in pan
for token in ('setDelegate:', 'popViewController','setState:', 'dispatch_after','setTransform:'):
    assert token not in pan

def function(s, sig):
    start=s.index(sig)
    return s[start:s.index('\n}',start)+2]+'\n'
flight = (root/'WCDVoice331.inc').read_text()
assert 'layer.mask' in flight and '_source.mask==_owned' in flight
assert 'if(voice&&voice.table.window==window)' in main
assert 'flight.nextProbe331' in main and 'voiceAttach331(flight,layer,source)' in main
program = """
#include <math.h>
#include <assert.h>
#include <stdbool.h>
typedef bool BOOL;
typedef long NSInteger;
typedef double CGFloat;
typedef struct { double width,height; } CGSize;
typedef struct {double x,y;} CGPoint;
typedef struct { CGPoint origin; CGSize size; } CGRect;
#define CGRectGetMinY(f) ((f).origin.y)
#define CGRectGetMaxY(f) ((f).origin.y+(f).size.height)
#define MIN(a,b) fmin(a,b)
#define MAX(a,b) fmax(a,b)
#define CGRectGetMidX(f) ((f).origin.x+(f).size.width*.5)
#define CGRectGetMidY(f) ((f).origin.y+(f).size.height*.5)
#define CGRectGetMinX(f) ((f).origin.x)
#define CGRectGetMaxX(f) ((f).origin.x+(f).size.width)
#define CGRectContainsRect(b,f) (CGRectGetMinX(f)>=0 && CGRectGetMinY(f)>=0 && CGRectGetMaxX(f)<=CGRectGetMaxX(b) && CGRectGetMaxY(f)<=CGRectGetMaxY(b))
typedef unsigned long NSUInteger;
#define NO false
""" + function(src, 'static CGFloat radius331(') + function(src, 'static BOOL hairline331(') + function(main,'static CGPoint edgeMirror660(') + function(main,'static BOOL goodRect(') + function(main,'static NSUInteger voiceFlightPose624(') + function(flight,'static BOOL flightGreen331(') + """
int main(void) {
    CGRect win={{0,0},{440,956}};
    assert(!voiceFlightPose624((CGRect){{137,434},{167,87}},win));
    assert(voiceFlightPose624((CGRect){{152,467},{158,76}},win)==1);
    assert(voiceFlightPose624((CGRect){{212,601},{126,62}},win)==1);
    assert(voiceFlightPose624((CGRect){{290,776},{84,42}},win)==2);
    assert(!voiceFlightPose624((CGRect){{78,884},{230,48}},win));
    assert(flightGreen331(0,173./255,74./255,1));
    assert(!flightGreen331(.1,.1,.1,1));
    assert(!flightGreen331(.9,.15,.3,1));
    assert(radius331((CGSize){56,56},100)==28);
    assert(radius331((CGSize){0,0},100)==0);
    assert(radius331((CGSize){13,NAN},20)==0);
    CGRect cell={{0,0},{408,58}};
    assert(hairline331((CGRect){{16,57.66667},{392,.33333}},cell));
    assert(!hairline331((CGRect){{16,28},{392,.33333}},cell));
    assert(!hairline331((CGRect){{16,0},{122,1}},cell));
    assert(!hairline331((CGRect){{0,0},{408,2}},cell));
    for(int i=0;i<100000;i++){
        double w=6+(i%470)/3.,h=6+(i%321)/3.;
        double r=radius331((CGSize){w,h},i%100+1);
        assert(r>0 && r<=MIN(w,h)*.5+1e-10);
        CGPoint p={-w,h},q=edgeMirror660(p,true);
        assert(q.x==w && q.y==h && edgeMirror660(q,true).x==p.x && edgeMirror660(p,false).x==p.x);
        CGRect row={{15,i%27},{w+200,h+8}};
        CGRect line={{16,CGRectGetMaxY(row)-.333},{w+163,.333}};
        assert(hairline331(line,row));
        line.origin.y-=5;assert(!hairline331(line,row));
    }
}
"""
with tempfile.TemporaryDirectory() as d:
    path=Path(d)/'appearance.c'
    path.write_text(program)
    subprocess.run(['cc','-std=c11','-O2',str(path),'-o',str(path.with_suffix('')),'-lm'],check=True)
    subprocess.run([str(path.with_suffix(''))],check=True)
print('PASS 100000 avatar, hairline and swipe geometry cases')
