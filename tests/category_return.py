"""Exercise the category return guard and completion code with a host-side UIKit stand-in."""
from pathlib import Path
import re
import subprocess
import tempfile

source = (Path(__file__).resolve().parents[1] / "Tweak.m").read_text()


def function(name):
    start = re.search(r"^static [^\n]*?\b" + name + r"\([^;{]*?\)\s*\{", source, re.M).start()
    return source[start:source.index("\n}", start)+2]


join = function("webSearchCategoryReturn199")
will = function("categoryWillDisappear199")
prepare = function("webSearchPrepareFromHome573")
assert will.count("originalCategoryWillDisappear199(page,selector,animated)") == 1
assert will.index("webSearchCategoryReturn199") < will.index("originalCategoryWillDisappear199(")
assert prepare.index("webSearchCategoryReturn199") < prepare.index("webSearchRoot573")
assert "state.categoryRoot199=nil" in function("commonRoomSearchClear542")
assert "homeCategoryLive199(state)" in function("homeSearchInMotion570")
assert "homeSearchInMotion570(state)" in function("homeSearchBackingSync567")
assert "homeSearchInMotion570(home)" in function("homeSessionCards561")
assert "webSearchCategoryReturn199" in function("webSearchPrepareMotion570")
for check in ("UITransitionContextFromViewControllerKey", "UITransitionContextToViewControllerKey",
              "webSearchOwnsHome568(to,home)", "web.categoryRoot199", "stack.viewControllers[index-1]==root",
              "FTSCategoryVisited199", "isWithin(web.categoryBar198,page.viewIfLoaded)",
              "page.viewIfLoaded.window==window", "On176(G_home_search)", "On176(G_home)"):
    assert check in join, check
for op in ("dispatch_after", "CADisplayLink", "snapshot", "Snapshot", "webSearchMountHome570",
           "layoutIfNeeded", "reloadData", "GestureRecognizer", "homeSessionCardsClear"):
    assert op not in join + will + function("categoryRefresh199"), op


# Translate property access and block syntax only. The guard, epoch and
# release order are taken from Tweak.m, so a stale callback can fail this test.
def host(text):
    text = re.sub(r"\b(state|current|table|home|owner|context|homeTable|categoryTable199)\.", r"\1->", text)
    return (text.replace("__weak ", "").replace("nil", "nullptr")
            .replace("UIApplication.sharedApplication.applicationState", "app")
            .replace("[current->homeTable setNeedsLayout]", "current->homeTable->requestLayout()")
            .replace("[transition animateAlongsideTransition:^(__unused id<UIViewControllerTransitionCoordinatorContext> context){",
                     "transition->schedule([=](Context *context){")
            .replace("} completion:^(id<UIViewControllerTransitionCoordinatorContext> context){",
                     "},[=](Context *context){")
            .replace("}];", "});"))


cpp = r"""
#include <cassert>
#include <functional>
#include <string>
// Sequence records requests to the helpers, not actual onscreen presentation.
std::string calls;
void expect(const char *sequence){ assert(calls==sequence); calls.clear(); }
using BOOL=bool;
using NSUInteger=unsigned long;
constexpr bool YES=true,NO=false;
struct UIWindow {};
struct UITableView { UIWindow *window; int superview; int layouts=0; void requestLayout(){calls+="L";layouts++;} };
struct UIViewController { int viewIfLoaded; };
struct Context { bool isCancelled; };
struct Transition {
    bool accept=true;
    std::function<void(Context*)> during,complete;
    bool schedule(decltype(during) a,decltype(complete) b){
        calls+="S"; during=a; complete=b; return accept;
    }
    void finish(bool cancelled){ Context c{cancelled}; complete(&c); }
};
struct WCGCardState {
    UITableView *categoryTable199=nullptr,*homeTable=nullptr;
    UIWindow *categoryWindow199=nullptr,*homeWindow590=nullptr;
    Transition *categoryCoordinator199=nullptr;
    NSUInteger categoryEpoch199=0;
};
UIViewController *homeSessionPage561;
bool selected=true, glass=true, lists=true;
constexpr int G_home=0,G_home_search=1;
bool On176(int){return glass;}
bool listCardsAllowed592(){return lists;}
bool homeSessionSelected563(UIViewController *){return selected;}
int categoryCancelled199,categorySettled199,categoryReturns199,categoryDeclined199;
int app=0, UIApplicationStateBackground=1, refreshes=0;
void webSearchSyncHomeField573(UIViewController*){calls+="H";}
NSUInteger mountedEpoch=0;
void categoryMount202(UIViewController *home,WCGCardState *state,NSUInteger epoch){
    assert(home==homeSessionPage561 && state->categoryCoordinator199);
    assert(state->categoryEpoch199==epoch && (!mountedEpoch||mountedEpoch==epoch));
    mountedEpoch=epoch;
    calls+="M";
}
void categoryFinish202(UIViewController *home,WCGCardState *state,NSUInteger epoch,bool sameTable,bool cancelled){
    assert(home==homeSessionPage561 && mountedEpoch==epoch);
    assert(!state->categoryCoordinator199 && !state->categoryTable199 && !state->categoryWindow199);
    assert(state->categoryEpoch199==epoch+1);
    mountedEpoch=0;
    // F = completed, C = cancelled, D = detached, X = rejected registration.
    calls+=sameTable?(cancelled?"C":"F"):(cancelled?"X":"D");
}
""" + function("categoryRoute199") + host(function("homeCategoryLive199")) + host(function("categoryRelease199")) + r"""
void categoryRefresh199(UIViewController *h,WCGCardState *s) {
    calls+="R";
    if(h==homeSessionPage561 && homeCategoryLive199(s))refreshes++;
}
bool start(UIViewController *home,WCGCardState *state,Transition *transition){
    UIWindow *window=state->homeWindow590;
"""
cpp += host(next(line for line in join.splitlines() if "if(state.categoryCoordinator199==transition)" in line))
cpp += "\n" + host(join[join.index("    state.categoryCoordinator199=transition;"):])
cpp += r"""
int main(){
    for(int mask=0;mask<32;mask++)
        assert(categoryRoute199(mask&1,mask&2,mask&4,mask&8,mask&16)==(mask==31));
    UIWindow w,other; UITableView t{&w,5},replacement{&w,5}; UIViewController h{5};
    homeSessionPage561=&h;
    WCGCardState s; s.homeWindow590=&w; s.homeTable=&t;
    Transition a,b,rejected;
    start(&h,&s,&a); start(&h,&s,&a);
    expect("MSR"); // mount before registration, then refresh once despite duplicate start
    a.during(nullptr);
    expect("MR");
    assert(categoryReturns199==1 && homeCategoryLive199(&s));
    selected=false; assert(!homeCategoryLive199(&s)); selected=true;
    glass=false; assert(!homeCategoryLive199(&s)); glass=true;
    lists=false; assert(!homeCategoryLive199(&s)); lists=true;
    t.window=nullptr; assert(homeCategoryLive199(&s));
    t.window=&other; assert(!homeCategoryLive199(&s));
    t.window=&w; a.finish(true);
    expect("CH");
    assert(!homeCategoryLive199(&s) && !t.layouts && categoryCancelled199==1);
    start(&h,&s,&b);
    expect("MSR");
    a.finish(false); a.during(nullptr);
    expect("");
    b.during(nullptr);
    expect("MR");
    assert(homeCategoryLive199(&s) && !t.layouts && !categorySettled199);
    int before=refreshes;
    b.finish(false); b.finish(false);
    expect("RFHL");
    assert(refreshes==before+1 && !homeCategoryLive199(&s));
    assert(t.layouts==1 && categorySettled199==1);
    rejected.accept=false; start(&h,&s,&rejected); rejected.finish(false);
    rejected.during(nullptr);
    expect("MSXH");
    assert(!homeCategoryLive199(&s) && categoryDeclined199==1 && t.layouts==1);
    start(&h,&s,&a); s.homeTable=&replacement; a.finish(false);
    expect("MSRD");
    assert(!homeCategoryLive199(&s) && !replacement.layouts);
    start(&h,&s,&a); selected=false; a.finish(false);
    expect("MSRD");
    assert(!s.categoryCoordinator199 && !replacement.layouts);
    selected=true;
    start(&h,&s,&a); app=UIApplicationStateBackground; a.finish(false);
    expect("MSRD");
    assert(!homeCategoryLive199(&s) && !replacement.layouts);
    assert(!mountedEpoch);
}
"""
with tempfile.TemporaryDirectory() as scratch:
    program = Path(scratch) / "return"
    subprocess.run(["c++", "-std=c++17", "-x", "c++", "-", "-o", program],
                   input=cpp, text=True, check=True)
    subprocess.run([program], check=True)
print("PASS mount/finish order, return gates, duplicate events, cancellation, retry, stale callbacks, refusal, table/window change and background.")
