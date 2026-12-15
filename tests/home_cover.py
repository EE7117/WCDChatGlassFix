"""Exercise login, diagnostic and delayed home repaint ownership with UIKit stand-ins."""
from pathlib import Path
import re
import subprocess
import sys
import tempfile

root = Path(__file__).resolve().parents[1]
source = (root / "Tweak.m").read_text()
style = (root / "WCDDevice194.inc").read_text()


def function(name, text=source):
    match = re.search(r"^static [^\n]+ " + name + r"\([^;\n]*\)\{", text, re.M)
    return text[match.start():text.index("\n}", match.start())+2]


# Use the actual ownership checks. Translate just the ObjC object plumbing.
names = ["homeCoverActive197", "homeReleaseCover197", "homeLoginCover197",
         "homeDuplicateExport197", "homePaintInvalidated197"]
code = "\n".join(function(name) for name in names)
code = code.replace("objc_getAssociatedObject(page,&HomeSessionCardsKey561)", "page->cards")
code = code.replace("UIApplication.sharedApplication.applicationState", "background")
code = code.replace("NSThread.isMainThread", "mainThread")
code = code.replace("homeState(page).", "page->")
code = code.replace("cards.table.window", "cards.table->window")
code = code.replace("owner.navigationController.topViewController", "owner.navigationController->topViewController")
code = code.replace(".viewIfLoaded.window", ".viewIfLoaded->window")
code = code.replace("cards.surfaces.count", "cards.count")
code = code.replace("table.layer.needsLayout", "table.dirty")
code = code.replace("[table setNeedsLayout]", "table->dirty=true")
code = code.replace("[share isKindOfClass:UIActivityViewController.class]", "(share&&share->activity)")
code = code.replace("(id)cards.", "cards.")
code = re.sub(r"\b(cards|table|owner|share|content|host|cover|current)\.", r"\1->", code)
cpp = r"""
#include <cassert>
#define nil nullptr
#define YES true
#define NO false
using BOOL=bool;
struct UIWindow {};
struct UIViewController;
struct UIView { UIWindow *window; UIViewController *owner; };
struct UITableView { UIWindow *window; bool tracking,dragging,decelerating,dirty; };
struct WCGProfileFillObserver535 {};
struct WCGSettingsCards530 {
    UITableView *table;
    UIWindow *homeCoverWindow197;
    UIViewController *homeCover197;
    WCGProfileFillObserver535 *profileFillObserver;
    bool homeLogin197;
    int count,groupLayoutSignature,homeLayoutRequests197;
};
struct UIViewController {
    WCGSettingsCards530 *cards;
    UIWindow *homeWindow590;
    UIViewController *navigationController,*topViewController,*presented;
    bool selected,menu,sheet,activity;
    UIView *viewIfLoaded;
    UIViewController *parentViewController;
};
bool isWithin(UIView *a,UIView *b){return a==b;}
using UIActivityViewController=UIViewController;
UIViewController *homeSessionPage561;
int homeLogins197,homeInvalidations197,homeDuplicateShares197,stops;
bool background,mainThread=true;
constexpr bool UIApplicationStateBackground=true;
bool homeSessionSelected563(UIViewController *p){return p->selected;}
UIViewController *homePresented673(UIViewController *p){return p->presented;}
UIViewController *deviceOwner194(UIView *v){return v->owner;}
bool homeSheetActive673(UIViewController *p,UITableView *){return p->sheet;}
bool homeAnchoredMenuForPage579(UIViewController *p){return p->menu;}
void homeWatchMenuPaint579(UIViewController *,WCGSettingsCards530 *,bool on){if(!on)stops++;}
""" + code + r"""
int main(){
    UIWindow base{},other{};
    WCGProfileFillObserver535 observer{}, stale{};
    UIViewController home{},nav{},login{},second{},share{};
    UIView content{&base,&login}, host{&base,nullptr};
    UITableView table{&base},replacement{&base};
    WCGSettingsCards530 cards{&table};
    cards.profileFillObserver=&observer;
    cards.count=3;
    home.cards=&cards;
    home.selected=true;
    home.homeWindow590=&base;
    homeSessionPage561=&home;
    login.navigationController=&nav;
    nav.topViewController=&login;
    home.presented=&second;
    homeLoginCover197(&content);
    assert(!cards.homeCover197);
    home.presented=&nav;
    table.window=nullptr;
    homeLoginCover197(&content);
    assert(cards.homeLogin197&&homeLogins197==1&&!homeCoverActive197(&home,&table));
    table.window=&base;
    homeLoginCover197(&content);
    assert(homeLogins197==1&&homeCoverActive197(&home,&table));
    assert(!homeCoverActive197(&home,&replacement));
    home.presented=nullptr;
    for(int i=0;i<1024;i++){
        table.window=i&1?&other:&base;
        table.tracking=i&2;
        table.dragging=i&4;
        table.decelerating=i&8;
        home.selected=!(i&16);
        home.presented=i&32?&second:i&64?&nav:nullptr;
        homeSessionPage561=i&128?&second:&home;
        background=i&256;
        table.dirty=false;
        cards.homeLayoutRequests197=0;
        assert(homeCoverActive197(&home,&table)==!(i&191));
        homePaintInvalidated197(i&512?&stale:&observer,&home);
        assert(table.dirty==!(i&959));
    }
    homeSessionPage561=&home;
    home.selected=true;
    home.presented=nullptr;
    table={&base};
    background=false;
    homeInvalidations197=0;
    for(int i=0;i<20;i++){
        table.dirty=false;
        for(int row=0;row<11;row++)homePaintInvalidated197(&observer,&home);
        assert(table.dirty==(i<3));
    }
    assert(homeInvalidations197==3);
    homeReleaseCover197(&home,&cards);
    assert(stops==1&&!homeCoverActive197(&home,&table));
    cards.homeCoverWindow197=&base;
    cards.homeCover197=&share;
    share.activity=true;
    share.viewIfLoaded=&host;
    UIView remote{&base,nullptr};
    second.viewIfLoaded=&remote;
    home.presented=&second;
    assert(!homeCoverActive197(&home,&table));
    second.parentViewController=&share;
    assert(homeCoverActive197(&home,&table));
    remote.window=&other;
    assert(!homeCoverActive197(&home,&table));
    home.presented=&share;
    assert(homeDuplicateExport197(&base)&&!homeDuplicateExport197(&other));
    home.presented=nullptr;
    assert(homeDuplicateExport197(&base));
    host.window=nullptr;
    assert(!homeDuplicateExport197(&base)&&homeCoverActive197(&home,&table));
    home.menu=true;
    homeReleaseCover197(&home,&cards);
    assert(stops==1&&!homeCoverActive197(&home,&table));
}
"""
with tempfile.TemporaryDirectory() as temp:
    exe = Path(temp) / "cover"
    subprocess.run(["c++", "-std=gnu++17", "-x", "c++", "-", "-o", exe], input=cpp, text=True, check=True)
    subprocess.run([exe], check=True)

for prefix in ("deviceLoginLayout", "deviceLoginWindow"):
    hook = function(prefix + "Hook196", style)
    assert hook.index(prefix + "IMP196(content,cmd)") < hook.index("homeLoginCover197(content)")
assert "homeLoginCover197" not in function("deviceLayout194", style)
assert "homePaintActive197" in function("homeSessionReady563")
assert "cards.groupLayoutSignature=0" in function("homeWillAppear59")
assert "homeSheetRepair673" in function("homeExportVisible197")
assert "homePaintActive197" in function("homeMenuObservedPaint579")
watch = function("homeWatchMenuPaint579")
assert "rows.count<=24" in watch and "plates=[state.fills copy]" in watch
assert "homeDevicePlate563" in watch and "homeDeviceButton563" in watch
for op in ("dispatch_after", "CADisplayLink", "layoutIfNeeded", "reloadData", "setContentOffset", "snapshotView"):
    assert op not in code + watch
print("1024 cover states, login rejoin, late paints, export deduplication and cleanup passed.")

# Optional UI-only check for a pair of baseline exports. Use only one window tree per file.
for filename in sys.argv[1:]:
    trace = Path(filename).read_text()
    views = trace.split("WINDOW 1 ", 1)[1].split("BOTTOM TREE", 1)[0]
    table = re.search(r"^(\d+) parent=\d+ depth=\d+ MainFrameTableView rect=", views, re.M)
    assert table
    rows = re.findall(r"^\d+ parent=" + table[1] + r" depth=\d+ (NewMainFrameCell|MainFrameBannerCell) rect=.*? hidden=0 .*? bg=([\d.]+) ", views, re.M)
    assert rows
    print("First home table: %d visible row views, %d opaque" % (len(rows), sum(float(bg)>.95 for _,bg in rows)))
