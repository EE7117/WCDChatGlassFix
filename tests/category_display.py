"""Run the display handoff helpers against a host model. Optional input: the 201 home export."""
import re
import subprocess
import sys
import tempfile
from pathlib import Path

src = (Path(__file__).resolve().parents[1]/"Tweak.m").read_text()
if len(sys.argv) > 1:
    assert len(sys.argv) == 2
    with open(sys.argv[1], 'rb') as stream:
        data = stream.read(4*1024*1024).decode("utf-8").split("TOP TREE")[0]
    assert data.startswith('WCDGlass117 0.5.201 diagnostic\n')
    assert 'chatClass=NewMainFrameViewController ' in data.splitlines()[1]
    for prefix, values in {
        "categoryReturn199": dict(starts=6, completed=6, cancelled=0, declined=0),
        "categoryReturn201": dict(binds=6, tabStarts=6, prepares=12, paints=155),
        "homeContinuity569": dict(searchFrames=17, returnFrames=10),
        "glassHandoffs568": dict(searchReturns=10),
        "searchDisplay571": dict(ready=10, fallback=0),
        "homeSessions561": dict(cards=3),
        "homeRows562": dict(managed=10, painted=0)
    }.items():
        line, = [x for x in data.splitlines() if x.startswith(prefix+" ")]
        for key, value in values.items():
            assert line.split().count(f"{key}={value}") == 1
    print("201 baseline confirmed. Six category completions and ten regular display handoffs.")


def helper(name):
    start = re.search(r"^static [^\n]+?\b"+name+r"\([^;{]*?\)\s*\{", src, re.M).start()
    return src[start:src.index("\n}", start)+2]


assert 'state.categoryFrame202=frame' in helper("webSearchPrepareMotion570")
assert '!frame.categoryEpoch202' in helper('webSearchFinishMotion570')
assert 'categoryRepairBackground202' in helper('homeSessionCards561')
assert 'categoryBackground202' in helper('webSearchHomeGlassReady573')
for name in ['categoryMount202', 'categoryFinish202', 'categoryDetach202']:
    for op in ['dispatch_after', 'webSearchBuildFrame627', 'wcgFreezeViewport575', 'CADisplayLink', 'snapshot', 'reloadData']:
        assert op not in helper(name)


def model(text):
    # ObjC messages to nil return zero. Translate these reads and the
    # display calls only. Use the app's decisions and callback ordering.
    text = (text.replace('if(frame.categoryEpoch202>epoch)', 'if(frame&&frame.categoryEpoch202>epoch)')
            .replace('if(!frame.categoryEpoch202)', 'if(!frame||!frame.categoryEpoch202)')
            .replace('if(frame.categoryEpoch202&&', 'if(frame&&frame.categoryEpoch202&&')
            .replace('UITableView *table=frame.table;', 'UITableView *table=frame?frame.table:nil;')
            .replace('return state.searchDisplayHandoff571.categoryEpoch202!=0;',
                     'return state.searchDisplayHandoff571&&state.searchDisplayHandoff571.categoryEpoch202!=0;')
            .replace('UIApplication.sharedApplication.applicationState', 'app')
            .replace('[frame.frameView removeFromSuperview]', 'frame.frameView.superview=nil')
            .replace('[frame startDisplayHandoff:home]', 'start(frame,home)')
            .replace('[frame discardDisplayHandoff]', 'discard(frame)')
            .replace('[self discardDisplayHandoff]', 'discard(self)')
            .replace('[CATransaction begin];[CATransaction setDisableActions:YES];', '')
            .replace('@try{', '{').replace('@finally{[CATransaction commit];}', ''))
    return re.sub(r"\b(frameView|frame|table|state|self|searchDisplayHandoff571)\.", r"\1->", text)


cpp = r"""
#include <cassert>
#include <cmath>
#include <cstddef>
using BOOL=bool;
using NSUInteger=std::size_t;
#define YES true
#define NO false
#define nil nullptr
enum {WCGSearchIdle570, WCGSearchReturning570, UIApplicationStateActive, UIApplicationStateBackground, G_home,G_home_search};
struct CGSize { double width=0,height=0; };
struct UIView { UIView *superview=nullptr; };
struct UITableView { int window=1; bool tracking=false,dragging=false,decelerating=false; CGSize contentSize{440,900}; };
struct UIViewController {};
struct WCGSearchFrame570 {
    UIView *frameView,*root;
    UITableView *table;
    int window=1;
    bool displayLink=false;
    NSUInteger categoryEpoch202=0,categoryRows202=3,readyPulses=0,displayPulses=0;
    CGSize categorySize202{440,900};
};
struct WCGCardState {
    UITableView *homeTable;
    WCGSearchFrame570 *categoryFrame202,*searchDisplayHandoff571=nullptr;
    UIView *searchTransitionView570=nullptr;
    int homeWindow590=1,searchMotion570=WCGSearchIdle570;
    bool searchPrime627=false;
    NSUInteger categoryEpoch199=1;
    bool categoryCoordinator199=false;
};
UIViewController homeVC,*homeSessionPage561=&homeVC;
UIView root,view;
UITableView t;
WCGSearchFrame570 f{&view,&root,&t};
WCGCardState s{&t,&f};
int categoryMounted202,categorySuperseded202,categoryBusy202,categoryMismatch202,categoryAborts202,categoryReady202;
int categoryFallback202,categoryMiss202,categorySkipped202,searchDisplayFallbacks571,searchDisplayHandoffs571;
int app=UIApplicationStateActive;
bool selected=true,enabled=true,positions=true,ready=false,link=true,canStart=true;
NSUInteger rows=3;
bool On176(int){return enabled;}
bool listCardsAllowed592(){return true;}
bool groupRoomAllowed545(){return true;}
bool flatListMaterials592(){return false;}
bool homeCategoryLive199(WCGCardState *){return true;}
bool homeSessionSelected563(UIViewController *){return selected;}
bool webSearchFrameMatches571(WCGSearchFrame570 *,UIViewController *){return true;}
NSUInteger categoryRows202(UITableView *){return rows;}
bool categoryPositions202(WCGSearchFrame570 *,UITableView *,bool){return positions;}
bool webSearchAttach627(WCGSearchFrame570 *frame,UIViewController *,int){
    frame->frameView->superview=frame->root; s.searchTransitionView570=frame->frameView; return true;
}
bool start(WCGSearchFrame570 *frame,UIViewController *){
    if(!canStart)return false;
    s.searchDisplayHandoff571=frame;frame->displayLink=true;return true;
}
void discard(WCGSearchFrame570 *frame){
    s.searchDisplayHandoff571=nullptr; frame->categoryEpoch202=0;
    frame->displayLink=false; frame->frameView->superview=nullptr; s.searchTransitionView570=nullptr;
}
void homeSheetRepair673(UIViewController *,UITableView *){}
void webSearchPrimeLiveHome576(UIViewController *,UITableView *){}
bool webSearchHomeGlassReady573(UIViewController *,WCGSearchFrame570 *){return ready;}
"""
for name in ["categoryDisplaying202", "categoryMatches202", "categoryDetach202", "categoryDropEntry202",
             "categoryForget202", "categoryMount202", "categoryFinish202"]:
    cpp += model(helper(name)) + "\n"
start = src.index('    if(link!=self.displayLink||state.searchDisplayHandoff571!=self||')
cpp += "void tick(UIViewController *home,WCGCardState *state,WCGSearchFrame570 *self){\n"
cpp += model(src[start:src.index("\n}", start)+2])
cpp += r"""
void pulse(bool ok){ready=ok; tick(&homeVC,&s,&f);}
void reset(){view={}; t={}; f={&view,&root,&t}; s={&t,&f}; positions=enabled=selected=canStart=true; rows=3;app=UIApplicationStateActive;}
void mount(){s.categoryCoordinator199=true;categoryMount202(&homeVC,&s,s.categoryEpoch199);}
void finish(bool cancel=false){auto epoch=s.categoryEpoch199++;s.categoryCoordinator199=false;categoryFinish202(&homeVC,&s,epoch,true,cancel);}
void gone(){assert(!view.superview&&!s.searchTransitionView570&&!f.displayLink&&!f.categoryEpoch202&&!s.searchDisplayHandoff571);}
int main(){
    reset();mount();mount();assert(categoryMounted202==1&&view.superview==&root);
    finish(true);gone();assert(s.categoryFrame202==&f);mount();finish();
    assert(!s.categoryFrame202&&f.displayLink);pulse(true);pulse(false);pulse(true);
    assert(view.superview);pulse(true);gone();assert(categoryReady202==1);
    reset();mount();finish();for(int i=0;i<11;i++)pulse(false);assert(f.displayLink);
    pulse(false);gone();assert(categoryFallback202==1);
    reset();mount();s.categoryEpoch199++;positions=false;mount();gone();finish();gone();
    assert(categorySuperseded202==1); // New coordinator, old frame no longer eligible.
    reset();mount();s.categoryEpoch199++;mount();categoryFinish202(&homeVC,&s,1,true,false);
    assert(view.superview&&f.categoryEpoch202==2);finish();pulse(true);pulse(true);gone();
    reset();mount();categoryForget202(&s);gone();finish();gone();
    reset();mount();finish();categoryForget202(&s);gone();
    reset();mount();canStart=false;finish();gone();
    reset();s.categoryFrame202=nil;mount();finish();gone();
    for(int test=0;test<9;test++){
        reset();mount();finish();assert(f.displayLink);
        switch(test){
            case 0: t.tracking=true;break;
            case 1: app=UIApplicationStateBackground;break;
            case 2: selected=false;break;
            case 3: positions=false;break;
            case 4: t.contentSize.height+=50;break;
            case 5: enabled=false;break;
            case 6: rows++;break;
            case 7: t.window=2;break;
            case 8: s.homeTable=nil;break;
        }
        pulse(true);gone();
    }
    assert(!searchDisplayFallbacks571&&!searchDisplayHandoffs571);
}
"""
with tempfile.TemporaryDirectory() as tmp:
    binary = Path(tmp)/'display'
    subprocess.run(['c++', '-std=c++17', '-x', 'c++', '-', '-o', binary], input=cpp, text=True, check=True)
    subprocess.run([binary], check=True)
print('PASS category display ownership, supersession, cancellation, two consecutive frames, fallback, and invalidation.')
