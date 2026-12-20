"""Run production edge math for a moving row and stationary picker viewport."""
from pathlib import Path
import re
import subprocess
import sys
import tempfile

root = Path(__file__).resolve().parents[1]
main = (root / 'Tweak.m').read_text()
fwd = (root / 'WCDForward212.inc').read_text()
fade = (root / 'WCDCardFade285.inc').read_text()
swipe = main[main.index('#import "WCDCardFade285.inc"'):main.index('static void swipeMenuInstall605(void){')]
assert 'layer.mask&&layer.mask!=_mask' in fade and 'if(_mask&&layer.mask==_mask)' in fade
assert '[_mask addSublayer:_header]' in fade and 'if(t!=_fraction)' in fade
assert 'if(_owner!=layer)[self clear]' in fade
assert 'solid,solid,strong,soft,clear]' in fade
assert 'if(recent)forwardFades285++;else swipeFades285++' in fade
for token in ('static CGRect swipeCardFrame285(', 'candidate.table==table', 'isWithin(surface,cell)',
              'content.superview!=cell', 'isWithin(record.host,content)', 'isWithin(record.bar,content)',
              'apply:content band:local', 'local.origin.x+=travel-model', '[outgoing stopFade285]',
              'content.layer.presentationLayer', 'record.until285=now+.65', 'now<record.until285',
              '[record.settle285 invalidate]', '[_settle285 invalidate]', 'cell,&SwipeCellKey605)!=self',
              'swipeMenuRestore605(current)', 'edge285 swipe=', 'swipeFade285(record,card,NO)'):
    assert token in swipe, token
assert not re.search(r'\b(?:cell|content)\.layer\.mask\s*=(?!=)', swipe)
assert '[record finishFade287]' in swipe.split('static void swipeMenuRestore605(')[1].split('\n}')[0]
assert '[self stopFade285]' in swipe.split('- (void)finishFade287 {')[1].split('\n}')[0]
assert '[tail stopFade285]' in swipe.split('static void swipeMenuClearCell606(')[1].split('\n}')[0]
assert 'swipeMenuClearCell606(cell)' in main
assert 'if(picker&&!cards){[s.recentFade clear];return;}' in fwd
assert fwd.index('if(cards)forwardCards212(')<fwd.index('if(picker)forwardFade285(page,s,visibleRecent)')
for token in ('cards.surfaces[s.recent]', 'visibleRecent=recent', 'strip.superview!=recent',
              'remarkChild538(recent,@"MMActionSheetScrollView")','[strip convertRect:strip.bounds toView:recent]',
              '[surface convertRect:surface.bounds toView:recent]', 'apply:recent band:band',
              '[_recentFade clear]', 'cards.table!=s.table'):
    assert token in fwd, token
for token in ('setContentOffset:', 'setContentInset:', 'addGestureRecognizer:', 'setDelegate:', 'CADisplayLink'):
    assert token not in fade+fwd,token

c = r"""
#include <assert.h>
#include <math.h>
typedef double CGFloat;
typedef int BOOL;
typedef struct {struct {double x,y;} origin;struct {double width,height;} size;} CGRect;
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
for text, sig in [(main,'BOOL goodRect('), (fade,'CGRect swipeBand285('), (fade,'CGRect recentBand285(')]:
    p=text.index('static '+sig)
    c+=text[p:text.index('\n}',p)+2]+'\n'
c+=r"""
int main(void) {
    CGRect row=CGRectMake(0,0,440,80.667), card=CGRectMake(12,-80,416,400);
    CGFloat ramp=0;
    for(int i=0;i<=747;i++){
        double travel=i/3.;
        CGRect band=swipeBand285(row,card,travel,&ramp);
        if(!i){assert(!ramp&&!band.size.width);continue;}
        assert(ramp>0&&ramp<=20&&CGRectGetMaxX(band)==440);
        for(int j=0;j<3;j++){
            double model=j==0?travel:j==1?0:249;
            double local=band.origin.x+model;
            local+=travel-model;
            assert(fabs(local-travel-13.5)<1e-8);
        }
    }
    assert(!swipeBand285(row,card,-1,&ramp).size.width);
    assert(!swipeBand285(row,card,NAN,&ramp).size.width);
    card.origin.y=81;
    assert(!swipeBand285(row,card,10,&ramp).size.width);
    CGRect strip=CGRectMake(0,30,440,132.667);
    CGRect behind=CGRectMake(16,-9,408,168.667);
    CGRect g=recentBand285(strip,behind,32,&ramp);
    assert(g.origin.y==30 && g.origin.x==17.5 && CGRectGetMaxX(g)==422.5);
    assert(g.origin.x+ramp==32&&CGRectGetMaxX(g)-ramp==408);
    assert(!recentBand285(strip,CGRectZero,32,&ramp).size.width);
    assert(!recentBand285(strip,behind,NAN,&ramp).size.width);
    for(int w=180;w<=1024;w++){
        strip.size.width=w;behind.size.width=w-32;
        g=recentBand285(strip,behind,32,&ramp);
        assert(ramp>0 && ramp*2<g.size.width);
        assert(g.origin.x>16 && CGRectGetMaxX(g)<w-16);
        assert(fabs(g.origin.x+CGRectGetMaxX(g)-w)<1e-8);
    }
}
"""
with tempfile.TemporaryDirectory() as td:
    exe=Path(td)/'edge'
    subprocess.run(['cc','-std=c11','-Wall','-Wextra','-Werror','-x','c','-','-lm','-o',str(exe)],
                   input=c,text=True,check=True)
    subprocess.run([str(exe)],check=True)
print('285: 748 swipe distances, 3 motion states, 845 picker widths and mask ownership passed')
if len(sys.argv)>1:
    rest,half,opened,picker=[Path(p).read_text() for p in sys.argv[1:]]
    for sample,x in [(rest,'0'),(half,'-79.66'),(opened,'-249')]:
        assert re.search(r'UITableViewCellContentView rect=\{\{'+re.escape(x)+r'\d*, [^}]+\}, \{440, 80\.',sample)
    assert 'MenuButton rect={{360.33' in half and 'MenuButton rect={{191,' in opened
    assert 'RecentForwardScrollView rect={{0, 218}, {440, 162.' in picker
    assert 'MMActionSheetScrollView rect={{0, 248}, {440, 132.' in picker
    assert 'WCGlassEffectView rect={{16, 209}, {408, 168.' in picker
    assert 'scroll inset={0, 32, 0, 32}' in picker
    print('285: stationary, half-open and open row frames, card and scroll viewport matched exports')
