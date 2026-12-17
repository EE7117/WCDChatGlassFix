"""Exercise real tab binding and coordinator selection with a minimal host model."""
from pathlib import Path
import re
import subprocess
import tempfile

src = (Path(__file__).resolve().parents[1]/"Tweak.m").read_text()


def body(name):
    start = re.search(r"^static [^\n]+?\b"+name+r"\([^;{]*?\)\s*\{", src, re.M).start()
    return src[start:src.index("\n}", start)+2]


route = body("homeCategorySearch198")
assert 'source!=categoryHost201(homeSessionPage561)' in route
assert 'home.categoryEntryTable201==home.homeTable' in route
assert 'state.categoryEntryTable201=state.homeTable' in body("webSearchPrepareMotion570")
assert 'state.categoryEntryTable201=nil' in body("homeDidAppear59")
assert 'state.categoryLink201=nil' in body("commonRoomSearchClear542")
for name in ("categoryPreparePaint201", "categoryWillDisappear199", "categoryCoordinator201"):
    for op in ("snapshot", "Snapshot", "CADisplayLink", "layoutIfNeeded", "dispatch_after", "reloadData"):
        assert op not in body(name)


def translate(code):
    # Map Objective-C property/message syntax. Route decisions stay in Tweak.m.
    code = code.replace('id<UIViewControllerTransitionCoordinator>', 'Coordinator')
    code = code.replace('objc_getAssociatedObject(home,&CardStateKey)', 'home.state')
    code = code.replace('NSClassFromString(@"WCWebSearchViewControllerNewH5")', 'H5')
    code = code.replace('NSClassFromString(@"NewMainTabBarViewController")', 'Tab')
    code = code.replace('[owner isKindOfClass:UITabBarController.class]', 'owner.tab')
    code = code.replace('((UITabBarController *)owner)', 'owner')
    code = code.replace('.class', '.kind')
    code = code.replace('[WCGCategoryCover201 new]', '&binding')
    for key in ['From', 'To']:
        code = code.replace('[candidate viewControllerForKey:UITransitionContext'+key+'ViewControllerKey]',
                            'candidate.'+key.lower())
    code = code.replace("categoryHost201(home).transitionCoordinator", "hostMotion(categoryHost201(home))")
    code = code.replace("nav.viewControllers.firstObject", "nav.first")
    return re.sub(r'\.(?=[A-Za-z])', '->', code)


header = r"""
#include <cassert>
#include <cstddef>
using BOOL=bool;
using NSUInteger=std::size_t;
constexpr bool YES=true,NO=false;
#define nil nullptr
enum { H5=1,Tab,G_home,G_home_search };
struct UIViewController;
struct WCGCardState;
using UINavigationController=UIViewController;
struct UIWindow {};
struct UIView {
    UIWindow *window;
    UIView *superview=nullptr;
    bool tracking=false,dragging=false,decelerating=false;
};
using UITableView=UIView;
struct Motion { UIViewController *from,*to; bool isAnimated=true; };
using Coordinator=Motion *;
struct UIViewController {
    int kind=0;
    bool tab=false,isBeingDismissed=false;
    UIViewController *parentViewController=nullptr,*selectedViewController=nullptr;
    UIViewController *navigationController=nullptr,*topViewController=nullptr,*first=nullptr;
    UIViewController *presentedViewController=nullptr,*source=nullptr;
    UIView *viewIfLoaded=nullptr;
    Coordinator transitionCoordinator=nullptr;
    WCGCardState *state=nullptr;
};
struct WCGCategoryCover201 {
    UIViewController *page=nullptr,*host=nullptr;
    UIView *bar=nullptr,*table=nullptr;
    UIWindow *window=nullptr;
} binding;
struct WCGCardState { UIWindow *homeWindow590; UIView *homeTable; WCGCategoryCover201 *categoryCover201=nullptr; };
struct WCGSettingsCards530 { UIView *categoryBar198; WCGCategoryCover201 *categoryLink201=nullptr; };
UIViewController *homeSessionPage561;
int categoryBinds201=0,categoryOuter201=0;
bool lists=true,selected=true,enabled=true;
bool homeSessionSelected563(UIViewController *){return selected;}
bool On176(int){return enabled;}
bool listCardsAllowed592(){return lists;}
bool isWithin(UIView *child,UIView *parent){return child&&child->superview==parent;}
UIViewController *webSearchSource198(UIViewController *page){return page->source;}
Coordinator hostMotion(UIViewController *host){return host?host->transitionCoordinator:nullptr;}
"""
tests = r"""
int main(){
    UIWindow w,other;
    UIView root{&w},h5{&w},bar{&w,&h5},table{&w,&root},replacement{&w,&root};
    WCGCardState state{&w,&table};
    WCGSettingsCards530 web{&bar};
    UIViewController home,nav,tab,page,sheet,fts,another;
    homeSessionPage561=&home;
    home.state=&state; home.viewIfLoaded=&root;
    home.navigationController=home.parentViewController=&nav;
    nav.parentViewController=&tab; nav.topViewController=&home;
    tab.kind=Tab; tab.tab=true; tab.selectedViewController=&nav;
    page.kind=H5; page.viewIfLoaded=&h5; page.source=&tab;
    page.navigationController=&sheet;
    sheet.first=sheet.topViewController=&page;
    auto bind=[&]{return categoryBind201(&home,&page,&web);};
    auto covered=[&]{return categoryCovered201(&state);};
    assert(!bind()); // the active tab isn't presenting this H5
    tab.presentedViewController=&sheet;
    sheet.first=&fts; assert(!bind()); sheet.first=&page;
    page.source=&another; assert(!bind()); page.source=&tab;
    bar.window=&other; assert(!bind()); bar.window=&w;
    tab.selectedViewController=&another; assert(!bind()); tab.selectedViewController=&nav;
    assert(bind()&&bind()&&categoryBinds201==1&&covered());
    root.window=table.window=nullptr; assert(covered());
    state.homeTable=&replacement; assert(!covered()&&!bind()); state.homeTable=&table;
    root.window=table.window=&w; table.dragging=true; assert(!covered()); table.dragging=false;
    tab.selectedViewController=&another; assert(!covered()); tab.selectedViewController=&nav;
    sheet.topViewController=&another; assert(!covered()); sheet.topViewController=&page;
    lists=false; assert(!covered()); lists=true;
    enabled=false; assert(!covered()); enabled=true;
    tab.presentedViewController=nullptr; assert(!covered());
    sheet.isBeingDismissed=true; assert(covered());
    tab.presentedViewController=&sheet; sheet.isBeingDismissed=false;
    assert(covered()); // interactive cancellation, then retry
    Motion pop{&page,&fts},outer{&sheet,&tab},direct{&page,&home},unrelated{&another,&tab};
    auto choose=[&](Coordinator inner){return categoryCoordinator201(&home,&page,inner);};
    assert(!choose(nullptr)); tab.transitionCoordinator=&outer;
    assert(choose(&pop)==&outer&&choose(nullptr)==&outer);
    assert(choose(&direct)==&direct);
    tab.transitionCoordinator=&unrelated; assert(choose(&pop)==&pop);
    tab.transitionCoordinator=&outer; outer.isAnimated=false; assert(!choose(nullptr));
    state.categoryCover201=nullptr; assert(!covered());
}
"""
names = ["webSearchOwnsHome568", "categoryDirect201", "categoryHost201",
         "categoryCovered201", "categoryBind201", "categoryCoordinator201"]
model = header + "\n".join(translate(body(name)) for name in names) + tests
with tempfile.TemporaryDirectory() as tmp:
    binary = Path(tmp)/"binding"
    subprocess.run(["c++", "-std=c++17", "-x", "c++", "-", "-o", binary],
                   input=model, text=True, check=True)
    subprocess.run([binary], check=True)
print("PASS direct tab binding, presentation identity, detach, cancel/retry and outer coordinator.")
