"""Build the production layout policies and optionally match redacted view trees."""
import os
from pathlib import Path
import re
import subprocess
import sys
import tempfile

root = Path(__file__).resolve().parents[1]
main = (root/'Tweak.m').read_text()
call = (root/'WCDVoIP333.inc').read_text()
for token in ('G_global_voip','"global_voip"', 'voipInstall333();', 'voipRefresh333(window);',
              'voipPause333(nil);','voipPause333(n.object);','voipReport333(out);',
              'underDock?wcgFreezeViewport575(root,imageRect,base,hole)',
              'underDock?[root resizableSnapshotViewFromRect:imageRect','if(underDock)bottom=CGRectGetMaxY(viewport)',
              'homeTabItems574(dock,NO).count!=4','homeTabReplica574(root)','search333 full='):
    assert token in main, token
for token in ('VoIPInvitationBreadthView','VoIPNewMTInvitationBreadthInviteView','VoIPMiniInAppView',
              'VoipMinimizeView','VoIPMainWindow','MinimizeAbsorbFloatingView','VoipDescriptionButton',
              'callFull333(p,v)','callFull333(t,p)','callRevert333(s,YES)','callEqual333(p.applied,callRead333',
              'callRestore333(s)','prominentGlassButtonConfiguration','scene.coordinateSpace',
              'UIAccessibilityIsReduceTransparencyEnabled','bannerMotion317()', 'owner&&flight333(owner)==f',
              'view.class==cls','callHooks333==8','weakObjectsHashTable','voip333 hooks=',
              'voip335 confirmed=', 'callCommit335','callStop335(f);','CFRunLoopObserverInvalidate',
              'pending.checks>=48','pending.lastCheck','callScreenRect335','presentationLayer',
              'isEqualToString:@"已拒绝通话"','isEqualToString:@"发消息"','callResultGuard335',
              'callIcon333(s,icon,UIColor.systemRedColor)','callClearButtons335',
              'f.target==CallResult333','prior.arrival==source','callPress335(s,NO,YES)',
              'callIs333(view,@"VoIP2PInvitationFullScreenView")','CAAnimationGroup',
              'callIs333(w,@"VoIPMainWindow")','scene.keyWindow','callLookup335'):
    assert token in call,token
for token in ('sendActions', 'UIWindow alloc', 'windowLevel=', 'addGestureRecognizer:', 'addTarget:',
              'CADisplayLink','NSTimer','dispatch_after','removeAllAnimations','hitTest:', 'snapshotView',
              '.text=', '.attributedText', 'drawViewHierarchy', 'XImageMetalView','performSelector:'):
    assert token not in call,token
assert 'testVoIP333' in (root/'tests/TitleSimulator/TitleUI.m').read_text()

def function(source, name):
    i = re.search('^static (?:BOOL|void) '+name+r'\(',source,re.M).start()
    return source[i:source.index('\n}',i)+2]+'\n'

c = r"""
#include <assert.h>
#include <math.h>
#include <stdbool.h>
#define BOOL bool
#define NO false
#define YES true
#define CGFloat double
#define CFTimeInterval double
typedef struct {double x,y;} CGPoint;
typedef struct {double width,height;} CGSize;
typedef struct {CGPoint origin;CGSize size;} CGRect;
#define CGRectGetMinY(r) ((r).origin.y)
#define CGRectGetMaxX(r) ((r).origin.x+(r).size.width)
#define CGRectGetMaxY(r) ((r).origin.y+(r).size.height)
#define CGRectGetMidY(r) ((r).origin.y+(r).size.height*.5)
#define CGRectMake(x,y,w,h) ((CGRect){{x,y},{w,h}})
#define CGRectInset(r,dx,dy) CGRectMake((r).origin.x+(dx),(r).origin.y+(dy),(r).size.width-2*(dx),(r).size.height-2*(dy))
static bool CGRectContainsRect(CGRect a,CGRect b){
    return a.origin.x<=b.origin.x&&a.origin.y<=b.origin.y&&CGRectGetMaxX(a)>=CGRectGetMaxX(b)&&CGRectGetMaxY(a)>=CGRectGetMaxY(b);
}
"""
c += function(main,'goodRect')+function(main,'searchUnderDock333')
for func in ('callPair333','callMiniSize333','callCompactSize333','callDrag333','callFresh333','callResultGuard335','callFinish335'):
    c += function(call,func)
c += r"""
int main(void){
    CGRect a,b,screen=CGRectMake(0,0,440,956),dock=CGRectMake(48,870,344,62);
    assert(searchUnderDock333(screen,dock,174.33));
    assert(!searchUnderDock333(screen,CGRectMake(0,870,440,86),174));
    assert(!searchUnderDock333(screen,CGRectMake(48,770,344,62),174));
    assert(!searchUnderDock333(screen,CGRectMake(-30,870,344,62),174));
    assert(!searchUnderDock333(screen,CGRectMake(48,NAN,344,62),174));
    assert(!searchUnderDock333(screen,dock,800));
    assert(callMiniSize333((CGSize){72,72})&&callMiniSize333((CGSize){88,132}));
    assert(!callMiniSize333(screen.size)&&!callMiniSize333((CGSize){0,0}));
    assert(callCompactSize333((CGSize){408,56},440));
    assert(!callCompactSize333((CGSize){408,144},440)&&!callCompactSize333((CGSize){72,72},440));
    assert(callFresh333(.4,true)&&!callFresh333(.4,false)&&!callFresh333(.81,true));
    assert(!callFresh333(NAN,true)&&!callFresh333(-.1,true));
    for(int i=0;i<32;i++){
        bool direct=i&1, pair=i&2, control=i&4, icon=i&8, material=i&16;
        bool match=callResultGuard335(direct,pair,control,icon,material);
        if(!material||(!pair&&!direct)||(!control&&!icon))assert(!match);
        if(material&&((direct&&control)||(pair&&(icon||control))))assert(match);
    }
    assert(!callResultGuard335(true,false,false,true,true));
    for(int i=0;i<8;i++)assert(callFinish335(i&1,i&2,i&4)==(i==3));
    assert(callDrag333((CGPoint){160,160},(CGPoint){153,160}));
    assert(!callDrag333((CGPoint){160,160},(CGPoint){163,162}));
    for(int width=280;width<=1024;width++){
        CGRect panel=CGRectMake(0,0,width-32,144),photo=CGRectMake(20,20,48,48);
        assert(callPair333(panel,photo,84,21,&a,&b));
        assert(CGRectGetMaxY(a)<CGRectGetMinY(b)&&CGRectGetMaxY(b)<84&&a.origin.x>68);
        assert(CGRectContainsRect(panel,a)&&CGRectContainsRect(panel,b));
        assert(!callPair333(panel,photo,84,36,&a,&b));
        for(int n=0;n<13;n++){
            CGRect vp=CGRectMake(0,0,width,660+n*30);
            CGRect t=CGRectMake(24,vp.size.height-86,width-48,62);
            assert(searchUnderDock333(vp,t,173));
        }
    }
}
"""
with tempfile.TemporaryDirectory() as temp:
    path = Path(temp)
    (path/'policy.c').write_text(c)
    subprocess.run([os.getenv('CC','cc'),'-std=c11','-Wall','-Werror','-O2',path/'policy.c','-lm','-o',path/'policy'],check=True)
    subprocess.run([path/'policy'],check=True)
print('PASS call layout, size, gesture and handoff guards, 9685 floating dock layouts')
for arg in sys.argv[1:]:
    raw = Path(arg).read_text()
    # Extract only ids, class names and geometry. Do not emit message text.
    nodes = re.findall(r'^(\d+) parent=(\d+) depth=\d+ (\w+) rect=\{\{[^}]+\}, \{([^}]+)\}\}',raw,re.M)
    def children(parent):
        return [(k,n,size) for k,p,n,size in nodes if p==parent]
    if 'VoIPNewMTInvitationBreadthInviteView rect=' in raw:
        k,parent,_,size = next(r for r in nodes if r[2]=='VoIPNewMTInvitationBreadthInviteView')
        assert size=='408, 144' and any(r[0]==parent and r[2]=='VoIPInvitationBreadthView' for r in nodes)
        parts=set(children(k))
        assert sum(n=='VoipDescriptionButton' for _,n,_ in parts)==2
        assert {'MMUILabel','VoipAutoUpdateLabel','MultiTalkHDHeadView','MMUIButton'}<={n for _,n,_ in parts}
        assert any(n=='UIImageView' and s==size and any(t=='UIVisualEffectView' for _,t,_ in children(i)) for i,n,s in parts)
    elif 'VoIPMiniInAppView rect=' in raw:
        k,parent,_,size=next(r for r in nodes if r[2]=='VoIPMiniInAppView')
        assert size in ('72, 72','88, 132')
        hud=next(z for i,n,s in children(k) if n=='UIView' and s==size for z,t,d in children(i) if t=='VoipMinimizeView' and d==size)
        assert {'MMTimerLabel','UIVisualEffectView','UIImageView','UILabel'}<={n for _,n,_ in children(hud)}
    elif raw.startswith('WCDGlass117 0.5.334 diagnostic') and 'voip333 hooks=' in raw:
        line=next(line for line in raw.splitlines() if line.startswith('voip333 hooks='))
        values=dict(re.findall(r'(\w+)=(\d+)',line))
        assert all(int(values[k])==0 for k in ('live','results','compact','expand','errors'))
        assert int(values['fold'])>0 and 'VoIPMainWindow rect=' not in raw
        print('PASS baseline counters, feedback already dismissed at export')
        continue
    else:
        assert 'NewMainFrameViewController' in raw and 'MainFrameTableView' in raw
        k,_,_,size=next(r for r in nodes if r[2]=='WCLiquidGlassTabBarView')
        assert size=='344, 62' and any(sum(t=='MMMainTabBarItemView' for _,t,_ in set(children(i)))==4 for i,n,s in children(k))
    print('PASS supplied UI structure')
