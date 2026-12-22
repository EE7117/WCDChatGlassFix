"""Exercise home header clipping and the focus policy with the actual functions."""
from pathlib import Path
import re
import subprocess
import tempfile

root = Path(__file__).resolve().parents[1]
src = (root / 'Tweak.m').read_text()


def body(name):
    start = re.search(r'^static [^\n]*?\b' + name + r'\([^;{]*?\)\s*\{', src, re.M).start()
    return src[start:src.index('\n}', start)+2]


def method(prefix):
    start = src.index(prefix)
    return src[start:src.index('\n}', start)+2]


assert 'WCDGlass117 0.5.327 diagnostic' in src
home = body('homeSearchUpdate')
assert home.count('homeSearchSurface247(') == 1
assert 'nativeSurface246(' not in home and 'nativeBind246(' not in home
assert 'g.userInteractionEnabled=NO' in home and 'g.accessibilityElementsHidden=YES' in home
factory = body('homeSearchSurface247')
assert 'wcgSharedListGlass582()' in factory and 'native,NULL,NO)' in factory
assert 'listCardsAllowed592()&&!flatListMaterials592()' in factory and 'return glass;' in factory
assert 'wcgGlassStyle548(NO)' in body('wcgBuildSearchStyle661')
assert 'wcgBuildSearchStyle661(frame,radius,fromWeChat,NULL,YES)' in body('wcgSearchStyleSurface573')
assert 'interactive&&main' in body('wcgWeChatBuild661')
assert 'if(interactive&&' in body('wcgUIKitEffect247')
assert 'wcgUIKitEffect247(style,YES)' in body('wcgUIKitGlassEffect548')
align = method('- (void)align247 {')
assert 'self.material.superview!=canvas' in align and 'toView:canvas' in align
for op in ('addTarget:', 'addGestureRecognizer:', 'dispatch_after', 'animateWithDuration:',
           'tintColor=', 'setHighlighted:', 'sendActions', 'becomeFirstResponder', 'resignFirstResponder'):
    assert op not in factory + align + body('homeSearchUpdate')
sync = body('homeSearchBackingSync567')
callback = method('- (void)homeSearchFocusChanged567:(UITextField *)field {')
for owner, code in (('record', sync), ('self', callback)):
    assert 'BOOL editing=[' + owner + ' searchEditing247];' in code
    assert 'showNativeSearchChrome584:editing]' in code
    assert '.glass.hidden=editing;' in code and 'performWithoutAnimation:' in code
assert 'shared?base:UIColor.clearColor' in sync
assert 'shared&&![self searchEditing247]' in method('- (void)useSearchPageBase583:(BOOL)shared {')
frame = body('webSearchBuildFrame627')
assert frame.index('top=searchListTop247(') < frame.index('CGRect region=') < frame.index('wcgFreezeViewport575(')
assert 'resizableSnapshotViewFromRect:region' in frame and 'frame.headerRect575=liveHeader?header' in frame
assert 'CGRectGetMinY(headerToRoot)' not in frame
check = body('webSearchFrameMatches571')
assert 'contactCardSameFrame566(current,frame.headerRect575)' in check
assert 'CGRectGetMaxY(header)>CGRectGetMinY(frame.viewport)' in check
assert 'webSearchEffectPresented575(record.glass,window)' in body('webSearchHomeGlassReady573')
for name in ('webSearchDropPrime627', 'webSearchPrime627', 'webSearchPrepareMotion570', 'webSearchFinishMotion570'):
    assert 'webSearchSyncHomeField573(home)' in body(name)
assert 'state.searchPrime627!=frame' in body('webSearchDropPrime627')
assert 'objc_getAssociatedObject(home,&CardStateKey)==state' in body('webSearchDropPrime627')

# Compile the production crop, motion test and editing decision. Represent
# object identities and UIView reads with small C values, without UIKit.
hold = re.search(r'record.holdsSearch247=([^;]+);', sync)[1].replace('state.', 'state->')
edit = method('- (BOOL)searchEditing247 {').split('{', 1)[1]
motion = body('homeSearchInMotion570').replace('state.', 'state->')
c = r"""
#include <assert.h>
#include <math.h>
#include <stdbool.h>
#include <stdio.h>
#define MAX(a,b) ((a)>(b)?(a):(b))
#define nil 0
typedef bool BOOL;
typedef double CGFloat;
typedef struct {struct {double x,y;} origin; struct {double width,height;} size;} CGRect;
static double CGRectGetMaxY(CGRect r){return r.origin.y+r.size.height;}
enum { WCGSearchIdle570, WCGSearchEntering570, WCGSearchReturning570 };
typedef struct {
    int searchMotion570;
    bool searchTransitionPage570,searchPrime627,searchDisplayHandoff571,category;
} WCGCardState;
static bool homeCategoryLive199(WCGCardState *s){return s->category;}
typedef struct {int homeRole; bool holdsSearch247; struct {bool isFirstResponder;} nativeSearchField567;} Record;
""" + body('goodRect') + '\n' + body('searchListTop247') + '\n' + motion + '''
static bool editing(Record self,WCGCardState *state){
    self.holdsSearch247=''' + hold + ';' + edit + r"""
int main(void){
    int cases=0,positions=0;
    for(int phase=0;phase<=2;phase++)for(int bits=0;bits<32;bits++)for(int role=0;role<3;role++){
        WCGCardState s={phase,bits&1,bits&2,bits&4,bits&8};
        Record r={role,0,{bits&16}};
        bool transitioning=((bits&1)&&phase!=0)||(bits&14);
        assert(editing(r,&s)==((bits&16)&&!(role==1&&transitioning)));
        cases++;
    }
    CGRect h={{0,116},{440,58+1.0/3}};
    assert(fabs(searchListTop247(116,h,3)-523.0/3)<1e-8);
    for(int scale=1;scale<=4;scale++)for(int i=-3000;i<=4000;i++){
        h.origin.y=i/10.0;
        double result=searchListTop247(116,h,scale);
        double bottom=CGRectGetMaxY(h);
        assert(result>=116 && result>=bottom-1e-8);
        assert(result<=fmax(116,bottom)+1.0/scale+1e-8);
        if(bottom<=116)assert(result==116);
        positions++;
    }
    h.origin.y=NAN;
    assert(searchListTop247(116,h,3)==116);
    h.origin.y=116;
    assert(searchListTop247(116,h,0)==175 && searchListTop247(116,h,NAN)==175);
    printf("PASS home search: %d focus and motion cases, %d header crops, shared material and fallback checks\n",cases,positions);
}
"""
with tempfile.TemporaryDirectory() as work:
    exe = Path(work)/'header'
    subprocess.run(['cc', '-std=c11', '-Wall', '-Wextra', '-Werror', '-x', 'c', '-', '-lm', '-o', exe],
                   input=c, text=True, check=True)
    subprocess.run([exe], check=True)
