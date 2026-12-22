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
cold = (root/'WCDColdAvatar332.inc').read_text()
assert 'if(i==G_global_lines)' in main and '@"去除分割线"' in main
for old in ('global_avatar','avatar.percent','AvatarRow331','头像圆角','圆角程度','hookRadius331','WCDCorner331','heads331'):
    assert old not in main+src+cold,old
assert 'HeadImageView' not in src
for name in ('FakeHeadImageView','MMHeadImageView','NewMainFrameCell','FakeMainFrameCell','WXRoundAvatarHeadState',
             'com.wkk.WeChatX','wkkRoundAvatar','wkkLaunchSnapshot.wkkRoundAvatar','wkkAvatarRadius'):
    assert '"'+name+'"' in cold
for token in ('setObject:', 'setBool:', 'setInteger:', 'standardUserDefaults', 'setConerSize:', 'layoutIfNeeded',
              'method_setImplementation','class_addMethod','removeAllAnimations','dispatch_after','CADisplayLink',
              'borderWidth=', 'borderColor=', '.mask='):
    assert token not in cold,token
assert main.count('coldAvatarRow332(cell);')==2
assert 'if(!launched564)activateColdAvatar332();' in main and 'endColdAvatar332();' in main
assert 'if(!objc_lookUpClass("WXRoundAvatarHeadState"))return 0;' in cold
assert 'if(!target||layer.mask)return NO;' in cold and 'if(!badge)' in cold
assert 'if(!On176(G_global))' in cold and '!cell.window' in cold
for cls in ('NewMainFrameCell','FakeMainFrameCell','MMTableViewCell','NewContactsItemCell','WCTableView','MMTableView','MainFrameTableView'):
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
window=cold[cold.index('typedef struct {'):cold.index('static WCDLaunchWindow332 avatarWindow332;')]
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
#define YES true
typedef double CFTimeInterval;
""" + window + function(cold,'static BOOL allowRow332(') + function(cold,'static NSInteger enabledRatio332(') + function(cold,'static CGFloat launchRadius332(') + function(src, 'static BOOL hairline331(') + function(main,'static CGPoint edgeMirror660(') + function(main,'static BOOL goodRect(') + function(main,'static NSUInteger voiceFlightPose624(') + function(flight,'static BOOL flightGreen331(') + """
int main(void) {
    assert(!enabledRatio332(false,true,97));
    assert(!enabledRatio332(true,false,100));
    assert(!enabledRatio332(true,true,0));
    assert(!enabledRatio332(true,true,-1));
    assert(enabledRatio332(true,true,150)==100);
    assert(fabs(launchRadius332((CGSize){56,56},enabledRatio332(true,true,97))-27.16)<1e-6);
    WCDLaunchWindow332 first={0},late={.deadline=8},slow={.deadline=8},closed={.ended=true};
    assert(allowRow332(&first,30,false)&&allowRow332(&first,31,true)&&first.sawReal);
    assert(allowRow332(&late,.1,false)&&allowRow332(&late,2,true));
    assert(allowRow332(&late,2.5,true)&&!allowRow332(&late,2.61,true));
    assert(!allowRow332(&late,0,false)&&!allowRow332(&closed,0,false));
    assert(allowRow332(&slow,7.9,true)&&!allowRow332(&slow,8,true));
    CGRect win={{0,0},{440,956}};
    assert(!voiceFlightPose624((CGRect){{137,434},{167,87}},win));
    assert(voiceFlightPose624((CGRect){{152,467},{158,76}},win)==1);
    assert(voiceFlightPose624((CGRect){{212,601},{126,62}},win)==1);
    assert(voiceFlightPose624((CGRect){{290,776},{84,42}},win)==2);
    assert(!voiceFlightPose624((CGRect){{78,884},{230,48}},win));
    assert(flightGreen331(0,173./255,74./255,1));
    assert(!flightGreen331(.1,.1,.1,1));
    assert(!flightGreen331(.9,.15,.3,1));
    assert(launchRadius332((CGSize){56,56},100)==28);
    assert(launchRadius332((CGSize){0,0},100)==0);
    assert(launchRadius332((CGSize){13,NAN},20)==0);
    CGRect cell={{0,0},{408,58}};
    assert(hairline331((CGRect){{16,57.66667},{392,.33333}},cell));
    assert(!hairline331((CGRect){{16,28},{392,.33333}},cell));
    assert(!hairline331((CGRect){{16,0},{122,1}},cell));
    assert(!hairline331((CGRect){{0,0},{408,2}},cell));
    for(int i=0;i<100000;i++){
        double w=6+(i%470)/3.,h=6+(i%321)/3.;
        double r=launchRadius332((CGSize){w,h},i%100+1);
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
print('PASS cold start handoff, WeChatX flags, 100000 avatar, hairline and swipe geometry cases')
