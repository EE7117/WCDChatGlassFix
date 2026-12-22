"""Exercise the production search geometry and check page ownership on snow return."""
from pathlib import Path
import re
import subprocess
import sys
import tempfile

root=Path(__file__).resolve().parents[1]
main=(root/'Tweak.m').read_text()
snow=(root/'WCDSnowRenderer.inc').read_text()
def body(src,signature):
    i=src.index(signature)
    return src[i:src.index('\n}',i)+2]

apply=body(main,'static void webSearchChromeApply568(UIViewController *page){')
assert apply.index('cardExistingGlass(backHost')<apply.index('else if(home){')<apply.index('searchRim325(')<apply.index('searchMount325(')
assert 'if(home)[UIView performWithoutAnimation:place]' in body(main,'static UIView *searchMount325(')
assert 'search325 trims=' in main and 'return325 saved=' in (root/'WCDSnow291.inc').read_text()
transition=body(snow,'- (void)transition:(id<UIViewControllerTransitionCoordinator>)context page:(UIViewController *)page {')
assert transition.index('if(changed){')<transition.index('[self park325]')<transition.index('wsLeavePage294(')<transition.index('[self take325:page]')
assert 'isDescendantOfView:from.viewIfLoaded' in transition and '_shelves325.count>12' in snow
scope=(root/'WCDSnowReturn325.inc').read_text()
assert '__weak UIViewController *owner' in scope and '__weak UIView *anchor' in scope
assert 'wsHeading325(parent)' in scope and 'isChat(page)' in scope
assert not any(t in scope for t in ('NSUserDefaults','NSLog(','dispatch_after','NSClassFromString','valueForKey:'))
assert '[entry->route isEqual:route]' in snow and 'r->lane!=lane' in snow and 'wsMatchRest327(_waiting325,f,_lanes325[k]' in snow
assert 'f.toast318' in body(snow,'- (void)park325 {')
assert '_waiting325=nil;_shelves325=nil' in body(snow,'- (void)clearSnow {')
assert '_waiting325=nil;_shelves325=nil' in body(snow,'- (void)applyWeather:(WSConfig)config {')
assert 'entry->body==page.viewIfLoaded' in snow and 'r->part!=f.part' in snow and 'wsResume325(' in snow
assert 'resume325:face' in body(snow,'- (void)bind:(WCDSnowSurface291 *)face slot:(int)k {')

c="""
#include <math.h>
#include <assert.h>
typedef double CGFloat;
typedef int BOOL;
typedef struct {double top,left,bottom,right;} UIEdgeInsets;
typedef struct {struct {double x,y;} origin; struct {double width,height;} size;} CGRect;
#define CGRectGetMinX(r) ((r).origin.x)
#define CGRectGetMaxX(r) ((r).origin.x+(r).size.width)
"""
c+=body(main,'static BOOL goodRect(CGRect r) {')+'\n'+body(main,'static CGRect searchRim325(')
c+="""
int main(void){
    for(int width=320;width<=1024;width+=4)for(int left=12;left<=20;left+=2){
        CGRect bar={{7,0},{width,65}};
        for(int n=0;n<=left*2;n++){
            CGRect raw={{7+left,10},{width-2*left+n*.5,55}};
            CGRect out=searchRim325(bar,raw,(UIEdgeInsets){0});
            assert(out.origin.x==raw.origin.x&&out.origin.y==10&&out.size.height==55);
            assert(out.size.width==width-2*left);
            assert(searchRim325(bar,raw,(UIEdgeInsets){0,32,0,0}).size.width==raw.size.width);
        }
        CGRect shortRow={{7+left,10},{width-2*left-40,55}};
        assert(searchRim325(bar,shortRow,(UIEdgeInsets){0}).size.width==shortRow.size.width);
    }
}
"""
with tempfile.TemporaryDirectory() as td:
    exe=Path(td)/'rim'
    subprocess.run(['cc','-std=c11','-x','c','-o',str(exe),'-','-lm'],input=c,text=True,check=True)
    subprocess.run([exe],check=True)
for arg in sys.argv[1:]:
    for path in Path(arg).glob('*.txt'):
        log=path.read_text()
        assert 'chatClass=FTSHomeViewController ' in log
        assert 'WCWebSearchBar rect={{0, 54}, {440, 65}}' in log
        for name in ['WCGlassEffectView','UIStackView']:
            assert name+' rect={{16, 64}, {408, 55}}' in log
        counts=re.search(r'searchPrime627 taps=(\d+) preMounts=(\d+) adopted=(\d+)',log)
        assert counts and len(set(counts.groups()))==1
        print('FTS combined rim and prime/adoption counts verified',counts.groups())
print('PASS page-local snow ownership and combined home search entry geometry')
