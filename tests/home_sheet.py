"""Offline checks for the two home overlays and the incoming pinned-message bar."""
from pathlib import Path
import subprocess
import tempfile

source = (Path(__file__).resolve().parents[1] / "Tweak.m").read_text()


def function(signature):
    start = source.index("static " + signature)
    return source[start:source.index("\n}", start) + 2]


# Run the actual ticket ownership and teardown branches with inert UI stand-ins.
# Only translate Objective-C property reads and the associated storage calls.
active = function("BOOL homeSheetActive673(")
end = function("void homeSheetEnd673(")
presented = function("UIViewController *homePresented673(")
body = "\n".join([function("BOOL homeSheetMatches673("), presented, active, end])
for obj in ("ticket", "table", "cards", "p"):
    body = body.replace(obj + ".", obj + "->")
body = body.replace("objc_getAssociatedObject(page,&HomeSheetKey673)", "page->ticket")
body = body.replace("objc_getAssociatedObject(page,&HomeSessionCardsKey561)", "page->cards")
body = body.replace("objc_setAssociatedObject(page,&HomeSheetKey673,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);",
                    "page->ticket=nullptr;")
body = body.replace("[ticket removeFromSuperview];", "ticket->detached=true;")

cpp = r"""
#include <cassert>
#define nil nullptr
#define NO false
using BOOL=bool;
struct UITableView {int window;};
struct WCGSettingsCards530 {UITableView *table;};
struct WCGHomeSheet673;
struct UIViewController {
    UIViewController *parentViewController, *presentedViewController;
    WCGHomeSheet673 *ticket;
    WCGSettingsCards530 *cards;
    bool menu;
};
struct WCGHomeSheet673 {
    UIViewController *home,*destination;
    UITableView *table;
    int base;
    bool bound, detached;
};
UIViewController *homeSessionPage561;
int homeSheetRestores673, repairs, stops;
bool homeAnchoredMenuForPage579(UIViewController *p){return p->menu;}
void homeWatchMenuPaint579(UIViewController *,WCGSettingsCards530 *,bool active){assert(!active);++stops;}
void homeSheetRepair673(UIViewController *p,UITableView *t){assert(p->ticket && t->window==1);++repairs;}
""" + body + r"""
int main(){
    for(unsigned i=0;i<1024;i++){
        UIViewController home{}, nav{}, target{}, other{};
        UITableView table{(i&1)?2:1}, replacement{1};
        WCGSettingsCards530 cards{(i&2)?&replacement:&table};
        WCGHomeSheet673 first{&home,(i&4)?&target:nil,&table,1,bool(i&8),false}, later{};
        home.cards=&cards;
        home.ticket=(i&16)?&later:&first;
        homeSessionPage561=(i&32)?&other:&home;
        home.parentViewController=&nav;
        auto live=(i&64)?&other:(i&128)?&target:nil;
        if(i&256)home.presentedViewController=live;
        else nav.presentedViewController=live;
        home.menu=i&512;
        repairs=stops=homeSheetRestores673=0;
        bool owns=home.ticket==&first;
        bool expected=owns && table.window==1 && homeSessionPage561==&home
                      && (!live || first.destination==live || (!first.bound && !first.destination));
        assert(homeSheetActive673(&home,&table)==expected);
        assert(!homeSheetActive673(&home,&replacement));
        homeSheetEnd673(&first);
        homeSheetEnd673(&first);
        assert(repairs==int(expected) && homeSheetRestores673==repairs);
        assert(stops==int(owns && cards.table==&table && !home.menu));
        assert(first.detached==owns && home.ticket==(owns?nullptr:&later));
    }
}
"""
with tempfile.TemporaryDirectory() as temp:
    binary = Path(temp) / "home"
    subprocess.run(["c++", "-std=c++17", "-x", "c++", "-", "-o", binary], input=cpp, text=True, check=True)
    subprocess.run([binary], check=True)

repair = function("void homeSheetRepair673(UIViewController *page,UITableView *table){")
assert repair.index("cards.groupLayoutSignature=0") < repair.index("homeSessionCards561(page,table)")
for guard in ("cards.table!=table", "homeSessionReady563", "profileBackdropBehind532", "homeMiniReturnActive590",
              "homeSearchInMotion570", "flatListMaterials592", "viewport.contentView!=host.canvas"):
    assert guard in repair
begin = function("void homeSheetBegin673(UIViewController *page,UIActivityViewController *share){")
bind = function("void homeSheetBind673(")
touch = function("void homeDeviceTouch673(")
assert "share.completionWithItemsHandler=" in begin and "homeSheetEnd673(ticket)" in begin
assert "ticket.userInteractionEnabled=NO" in begin and "ticket.accessibilityElementsHidden=YES" in begin
assert bind.index("if(diagnostic)return") < bind.index("[root addSubview:ticket]")
assert "if(!self.window)homeSheetEnd673(self)" in source and "context.isCancelled" in bind
assert "homeDeviceButton563(cell)" in touch and "isWithin(touch.view,button)" in touch
assert "if(presenter==homeSessionPage561)homeSheetBegin673(presenter,share)" in source
assert "if(overlay)homeWatchMenuPaint579" in source
assert "if(banner&&(!device||homeDeviceButton563(cell).highlighted))return;" in source

row = function("void pinEntryRow673(")
plate = function("void pinEntryPlate673(")
assert row.index("!pinMounted(row)") < row.index("pinCollectCollapsedDecor")
assert 'pinClass(child,@"MMMsgTipsTopBackdropView")' in row
assert "common.superview.superview!=nav" in row and "PinParentSourcesKey" in row and "PinStackSourcesKey" in row
assert "pinEntering673==vc" in function("void pinPrepareCollapsed(")
assert source.count("if(pinEntering673==self)pinEntering673=nil;")==2
for operation in ("dispatch_after(", "NSTimer", "CADisplayLink", "snapshotView", "setContentOffset:",
                  "reloadData", "removeAllAnimations", "addGestureRecognizer:", "setDelegate:"):
    assert operation not in repair + begin + bind + end + touch + row + plate
print("1024 home sheet cases and scoped device, diagnostic and pin entry checks passed.")
