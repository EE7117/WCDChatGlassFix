"""Offline checks. Optional input is one local diagnostic with the chat + menu open."""
from pathlib import Path
import re
import subprocess
import sys
import tempfile

source = (Path(__file__).resolve().parents[1] / "Tweak.m").read_text()
menu = source[source.index("// 0.5.162 — chat attachment"):source.index("// 0.5.152 — the chat shortcut")]
for token in ("sendActionsForControlEvents:", "addGestureRecognizer:", "addTarget:", "makeKey",
              "dispatch_after(", "CADisplayLink", "snapshotView", "objc_msgSend", "currentTitle",
              "accessibilityLabel", "selectedIndex", "MMAnchoredMenuContentViewController"):
    assert token not in menu, token
assert menu.count("dispatch_async(") == 1
assert "UIPopoverArrowDirectionDown" in menu and "UIModalPresentationPopover" in menu
assert "pop.sourceView=self.anchorView" in menu and "pop.sourceRect=CGRectNull" in menu
assert "isWithin(hit,self.menu.viewIfLoaded)?hit:nil" in menu
assert "panel.layer.mask==self.blank" in menu
assert "self.list.superview==self.menu.viewIfLoaded" in menu
assert "objc_getAssociatedObject(base,&AttachmentDeck662)==self" in menu
for method in ("originalAttachmentMove662", "originalAttachmentLayout662", "originalAttachmentHidden662"):
    assert menu.count(method + "(") == 1
for field in ("autoresizingMask", "contentInsetAdjustmentBehavior", "frame"):
    assert "self.list." + field + "=self.old" in menu
assert menu.index("if(self.finished)return;") < menu.index("self.finished=YES;")
assert menu.index("self.closing=YES;") < menu.index("dismissViewControllerAnimated:YES")

assert 'finish:@"inactive"' not in menu
assert "UISceneDidActivateNotification" in menu and "UISceneDidDisconnectNotification" in menu
assert menu.index("selector:@selector(deactivate:)") < menu.index("dispatch_async(")
assert menu.index("self.paused663=YES") < menu.index("self.paused663=NO")
assert menu.index('[self finish:@"return-rebind"]') < menu.index("attachmentSwitch662(overlay);")
assert "animated:!self.restoring663&&!UIAccessibilityIsReduceMotionEnabled()" in menu
assert "diagCurrent(base)!=self.chat" in menu and "self.panel.layer.mask!=self.blank" in menu

action = source[source.index("static char CallTapKey652"):source.index("static void (*originalClearSheetLayout554)")]
assert "attachmentTouch663(" not in action
assert "static void plusLocation251(" in action and "tap.rowRect663=row;" in action
assert "tap.deadline=CACurrentMediaTime()+.85;" in action
assert "case WCGLocation663:return @[@(WCGSendPlace663),@(WCGSharePlace663)]" in action
assert 'isEqualToString:@"发送位置"' in action and 'isEqualToString:@"共享实时位置"' in action
assert 'commands.count!=rows.count+1||!commands[@(WCGCallCancel652)]' in action
assert action.index("!callCommands652(panel") < action.index("[menu maskPaint:panel]")
assert action.count("sendActionsForControlEvents:") == 1
assert action.index("self.delivered=YES") < action.index("sendActionsForControlEvents:")
assert "sender==self.shield?WCGCallCancel652" in action and "self.delivered||!self.closing" in action
assert "if(self.tap.kind==WCGLocation663){[self move663:NO role:role];return;}" in action
assert "if(end==UIViewAnimatingPositionEnd)[menu completeLocation664:role]" in action
assert "else [self completeLocation664:role]" in action
assert "if(expanded)[self expand663:YES];" in action
close, fade = map(float, re.search(r"locationClose665=([.0-9]+),locationFade665=([.0-9]+)", action).groups())
assert 0.12 < fade < close <= 0.25
assert all((close - fade) * fps >= 2 for fps in (60, 90, 120))
assert "veil.opacity=0;" in action and "fade.toValue=@0" in action
assert "self.view.layer.mask=veil;" in action and "self.plate663.alpha=" not in action
closed = action[action.index("- (void)completeLocation664:"):action.index("- (void)move663:")]
assert closed.index("[self.plate663 removeFromSuperview]") < closed.index("[self.viewIfLoaded removeFromSuperview]") < closed.index("[self finish:role]")
assert "self.delivered" in closed and "[self.shield removeFromSuperview]" not in closed
assert "locationPlate664(b,expanded)" in action
assert action.count("wcgSearchStyleSurface573(") == 1
assert "CGAffineTransformMakeScale" not in action and "CLLocation" not in action

assert 'boolForKey:WCGDiagnosticHidden664' in source
assert 'setBool:hidden forKey:WCGDiagnosticHidden664' in source
assert 'touch.tapCount!=3' in source and 'if(mainPageKind(page)!=1||page.presentedViewController)' in source
assert 'if(self.hidden||!self.userInteractionEnabled' in source
assert 'actionWithTitle:@"隐藏诊断按钮"' in source
assert 'noticeSearchActions619(page,bar,plate,[plate convertRect:plate.bounds toView:bar])' in source
assert 'const NSInteger rowsPerCard=folded?5:7;' in source
assert 'indexPathForRow:path.row/groupSize*groupSize inSection:path.section' in source
assert 'MIN(anchor.row+groupSize-1,count-1)' in source
overlay = source[source.index("static BOOL timelineRoute664("):source.index("@interface WCDGlobalGlassBar544")]
assert "WCTimelineFlutterProfileViewController" in overlay and "FlutterTextInputView" in overlay
assert "self.userInteractionEnabled=NO;" in overlay and "kCAFillRuleEvenOdd" in overlay
assert 'searchActionPlate664(' in overlay and 'wcgSearchStyleSurface573(' in overlay
assert all(x not in overlay for x in ("sendActions", "addGestureRecognizer", "snapshotView", ".text", "hitTest:"))
assert "tracePlate(host,bar)" in overlay and "reconcileSources(self.plates665,wanted)" in overlay
assert "restoreSources(self.plates665)" in overlay and "[state.slots666 releasePlates665]" in source
assert "host.clipsToBounds=YES" in overlay and "host.layer.shadowOpacity=0" in overlay
web = source[source.index('static BOOL momentsWebSearch665('):source.index('static void webSearchChromeSync567(UIViewController *page){')]
assert 'NSClassFromString(@"WCWebSearchViewControllerNewH5")' in web
assert 'NSClassFromString(@"WCTimeLineViewController")' in web
assert 'BOOL backOnly=allowBackOnly&&!cancel;' in web and 'backOnly?NULL:&b' in web
assert 'readerSearchActionSync619(actions.back' in web and 'art.layer.mask=state.clip' in web
assert all(x not in web for x in ('sendActionsForControlEvents:', 'addTarget:', 'evaluateJavaScript:', 'setTitleColor:'))
if len(sys.argv) == 2:
    log = Path(sys.argv[1]).read_text()
    assert "page=BaseMsgContentViewController" in log
    trees = log.split("WINDOW 1 iConsoleWindow", 1)[1].split("WINDOW 2", 1)[0].split("BOTTOM TREE")
    assert len(trees) == 2
    inactive = "phase=inactive rows=6" in log
    if inactive:
        assert "attachmentMenu662 probes=" in log and "anchor={{360.524" in log
    for index, tree in enumerate(trees):
        rows = {}
        for key, parent, name, frame, hidden, alpha in re.findall(
                r"^(\d+) parent=(\d+) depth=\d+ (\S+) rect=(.+?) bounds=.*? hidden=(\d+) alpha=([\d.]+)",
                tree, re.M):
            rows[int(key)] = (int(parent), name, tuple(map(float, re.findall(r"-?[\d.]+", frame))),
                              hidden == "0" and float(alpha) >= .01)
        def children(key):
            return [i for i, r in rows.items() if r[0] == key and r[3]]
        overlay, = [i for i in children(1) if rows[i][1] == "WXChatAttachmentFloatingOverlay"]
        # The top-area traversal skips the offscreen lower panel in the
        # six-row inactive capture. Require it in the bottom traversal.
        if inactive and index == 0 and not children(overlay):
            continue
        panel, = children(overlay)
        if inactive:
            assert re.search(rf"^{panel} parent={overlay} .*? mask=- ", tree, re.M)
        scroll, = children(panel)
        assert rows[panel][1] == "UIView" and rows[scroll][1] == "UIScrollView"
        items = [rows[i] for i in children(scroll) if "ScrollIndicator" not in rows[i][1]]
        if inactive:
            assert len(items) == 6 and rows[scroll][2][2:] == (87, 228)
        assert items and all(r[1] == "WXChatAttachmentFloatingRowControl" for r in items)
        assert sum(r[2][3] for r in items) == rows[scroll][2][3]
        bar, = [i for i in rows if rows[i][1] == "InputToolViewBar" and rows[i][3]]
        k = rows[bar][0]
        assert rows[k][1] == "InputToolContainerView" and rows[rows[k][0]][1] == "MMInputToolView"
        bx, by, bw, bh = rows[bar][2]
        def button(node, budget, depth=18):
            if not depth or not budget[0] or not rows[node][3]:
                return
            budget[0] -= 1
            _, name, (x, y, w, h), _ = rows[node]
            if name == "MMUIButton":
                if 32 <= w <= 68 and 32 <= h <= 68 and abs(x+w-bx-bw) <= 8 and abs(y+h-by-bh) <= 8:
                    return x, y, w, h
                return
            for i in reversed(children(node)):
                found = button(i, budget, depth-1)
                if found:
                    return found
        anchor = button(bar, [100])
        assert anchor == (368, 884, 48, 48)
        print("Recorded overlay, scroll and anchor", len(items), rows[scroll][2][2:], anchor)

def function(signature):
    start = source.index(signature)
    return source[start:source.index("\n}", start)+2]

# The Flutter slots must be prepared before the native transition takes
# its first snapshot. The source cover and unrelated Flutter pages stay native.
prime = function("static void flutterPrime666(")
route = function("static BOOL flutterWrapper666(") + function("static BOOL flutterTransferPage598(UIViewController *page){")
for name in ("WCTimelineFlutterProfileViewController", "MigrateFlutterViewController", "RoamBackupFlutterViewController"):
    assert name in route
assert all(name not in route for name in ('@"WCListViewController"', '@"FlutterViewController"'))
assert "flutterWrapper666(page)" in prime and "flutterPlaceholder666(" in prime
assert "globalClaimBackground597(" in prime and "entry.owner!=owner" in prime
assert all(x not in prime for x in ("layoutIfNeeded", "transitionCoordinator", "dispatch_", "page.view", "addSubview:"))
push = function("static void pushChat(UINavigationController *self,SEL cmd,UIViewController *vc,BOOL animated) {")
assert push.index("flutterPrime666(self,vc,YES)") < push.index("originalPushChat(") < push.index("flutterPrime666(self,vc,NO)")
assert "slot.owner==vc.navigationItem" in push
assert "flutterBeforeLayout666(self);\n    originalBarLayout(self,cmd);" in source
sync = function("- (void)syncPlates665 {")
assert "self.window" not in sync and "self.hidden" not in sync
assert "isWithin(incoming.customView,plate)" in sync and "icon.image" in sync
drawing = function("static UIView *flutterSearchHost666(")
assert "WCTimelineFlutterProfileViewController" in drawing and "plates.count!=2" in drawing
assert "pair.subviews.count!=2" in drawing and "node.subviews.count!=1" in drawing
assert "sideSharedRoot(node.superview)" in drawing and "return node;" in drawing
assert "[state.slots666 releaseDrawing666]" in function("static void flutterBeforeLayout666(")
assert "host.class!=UIView.class" in function("static BOOL flutterPlaceholder666(")
assert "[state.slots666 releasePlates665]" in function("static void globalReset544(WCDGlobalGlassBar544 *state){")
assert "flutterSlot666" in function("static NSString *globalApplyItem544(")

# 0.5.167 crashed on entry. Never install a commit observer or a layer
# mask on the native Flutter navigation hosts during bar layout.
slots = source[source.index("@implementation WCGFlutterSlots666"):source.index("@interface WCGTimelineSearch664 :")]
assert "layer.mask=" not in slots and "layer.mask =" not in slots
assert "if(!preflight&&bar.topItem==owner)flutterSlots666(state,page,YES,NO);" in prime
adapter = source[source.index("// A common navigation-item adapter."):source.index("static void globalBarWindow544(")]
assert not any(x in adapter for x in ("UIUpdateLink", "beforeCATransactionCommit", "flutterWatch667", "flutterBranches667", "cover667", "flutterCommit667"))

# Late UIKit replacements must still belong to the current page. Preserve
# original IMPs and never register a per-frame or commit-time observer.
life = source[source.index("// A Flutter canvas can rebuild"):source.index("static void installSpecialHooks(void) {")]
for name in ("WCTimelineFlutterProfileViewController", "MigrateFlutterViewController", "RoamBackupFlutterViewController"):
    assert life.count('@"'+name+'"') == 1
for imp in ("load", "layout", "appeared"):
    assert life.count("life->" + imp + ")(") == 1
for guard in ("page.class!=wrapper", "nav.topViewController!=page", "bar.topItem!=page.navigationItem",
              "visualBarLayout518", "state.priming666", "state.reconciling596"):
    assert guard in life
assert not any(t in life for t in ("dispatch_", "UIUpdateLink", "CADisplayLink", "layoutIfNeeded", "layer.mask"))
assert "flutterTransferPage598(page)" in drawing and "icon.layer.contents" in sync
assert "host.gestureRecognizers.count" in sync and "icon.isAccessibilityElement" in sync
assert "!entry.backgroundClaim||entry.surface||entry.settingsOwned597" in prime
assert "moments-search-native-control" in function("static NSString *globalApplyItem544(")

# Only confirmed highlight paint, while suppressed, may drop its old springs.
paint = function("static void pressMute650(")
assert "PressQuiet669,press.completed671?@2:@1" in paint and "removeAllAnimations" not in paint
assert "PressQuiet669,nil" in function("static void pressRestore650(")
anim = function("static void layerAnimation(")
assert anim.index("&SuppressKey") < anim.index("&PressQuiet669") < anim.index("pressFeedback669(")
assert "CAAnimationGroup.class" in function("static BOOL pressFeedback669(")
assert "returning.returning669=NO;" in source
assert "!table.tracking&&!table.dragging&&!table.decelerating" in function("static BOOL pressReturning669(UITableView *table){")

# A completed pop can be followed by a one-frame native repaint. Only
# decoration ownership survives. A fresh touch must win even on a control.
settle = function("static void pressComplete671(")
match = function("static WCGRowPress650 *pressForCell651(")
release = function("static void pressReleaseTail671(")
guard = function("static WCGRowPress650 *pressPaintOwner671(")
touch = function("static WCGRowPress650 *pressTouch650(")
clear = function("static void pressClear650(")
assert "pressComplete671(visible,!context.isCancelled&&visible==returning)" in source
assert "!pressActive651(press)" in settle and "!press.returning669" in settle
assert settle.index("table,&PressSource651,nil") < settle.index("window,&PressTail671,press")
assert "table,&PressSource651,press" not in settle
assert release.index("window,&PressTail671,nil") < release.index("pressFinish651(press)")
assert touch.index("pressReleaseTail671(window)") < touch.index("UIView *hit=touch.view")
assert "tail.table!=table" in guard and "isWithin(table,tail.page.viewIfLoaded)" in guard
for token in ("table.editing", "table.allowsMultipleSelection", "table.tracking",
              "table.dragging", "table.decelerating", "!table.allowsSelection"):
    assert token in settle and token in guard
for token in ("press.rowClass!=cell.class", "![press.path isEqual:path]", "cell.superview!=table",
              "returnSameEdges670(press.rowFrame671,cell.frame", "old.superview==table",
              "[press.overlap671 addObject:old]"):
    assert token in match
assert "if(!owner||owner==cell)pressRestore650(view,press)" in clear
assert "[press.overlap671 removeObject:cell]" in clear
assert "pressPaintOwner671(table)" in function("static void contactSelectionSync560(WCGSettingsCards530 *state){")
for token in ("dispatch_", "CADisplayLink", "UIUpdateLink", "snapshotView", "reloadData",
              "setSelected:", "setHighlighted:", "deselectRowAtIndexPath:", "visibleCells", "layoutIfNeeded"):
    assert token not in settle + match + release + guard

# Only the verified Discover -> Moments tap can claim an unpublished twin.
discover = function("static BOOL discoverRoute672(")
for token in ("FindFriendEntryViewController", "WCTimeLineViewController", "MMMainTableView",
              "MMTableViewCell", "press.page==press.stackTop", "press.path"):
    assert token in discover
assert push.index("discoverRoute672(press,vc)") < push.index("originalPushChat(")
assert "discoverArm672(press,source.navigationController.topViewController)" in function("static void pressCommit650(")
twin = match[match.index("if(press.moments672&&cell.hidden)"):match.index("if(!pressSingle650")]
for token in ("pressEligible672(", "cell.superview!=table", "table.tracking", "![press.path isEqual:path]",
              "returnSameEdges670(", "[press.overlap671 addObject:cell]"):
    assert token in twin
assert "press.cell=cell" not in twin and "press.moments672=NO" in function("static void pressFinish651(")
scan = function("static void discoverScan672(")
keep = function("static BOOL discoverKeep672(")
assert "budget=64" in scan and "groupRoomNoExistingGlass545(" in scan
assert "contactGroupedPlate672(" in scan and "addressBookNeutral558(plate)" in scan
for token in ("press.page!=state.page566", "press.table!=table", "state.surfaces[path]",
              "profileBackdropBehind532(", "addressBookRowRange558(", "discoverFrame672(",
              "discoverScan672(press,match.plates)", "match.frame=glass.frame", "returnFade670("):
    assert token in keep
for token in ("layoutIfNeeded", "dispatch_", "removeAllAnimations", "snapshotView", "CADisplayLink",
              "listCardSurface592(", "cellForRowAtIndexPath:", "setSelected:", "setHighlighted:", "reloadData"):
    assert token not in scan + keep + twin
sync = function("static void addressBookSync558(")
assert sync.index("discoverKeep672(") < sync.index("contactCardsApply531(")
assert "entry=discover?pressPaintOwner671(table):nil" in sync

# All managed glass participates, even if no row was pressed. A navigation
# transition must remain in charge of its own motion and completion.
route = function("static BOOL glassDestination670(")
assert "coordinator.isCancelled" in route and "page.isMovingToParentViewController" in route
assert "from.isMovingFromParentViewController" in route and "from.isBeingDismissed" in route
assert "allowsEdgeAntialiasing=YES" in function("static void wcgRememberEffect551(")
cards = function("static void contactCardsApply531(")
assert "pressReturning669(table)||glassReturning670(state.page566)" in cards
assert "!table.tracking&&!table.dragging&&!table.decelerating" in cards
assert cards.index("returnRowsPending670(") < cards.index("[glass removeFromSuperview]")
gap = function("static BOOL returnRowsPending670(")
for guard in ("glassDestination670(", "glass.superview!=host", "![visible containsObject:path]",
              "cell&&!cell.hidden&&cell.alpha>=.95", "CGRectIntersectsRect(row,table.bounds)",
              "returnSameEdges670(", "recheckCards670("):
    assert guard in gap
finish = function("static BOOL recheckCards670(")
assert "visualBarLayout518||visualFinishing" in finish and "live.settlingCoordinator566!=token" in finish
assert "live.groupLayoutSignature=0" in finish and "live.table!=weakTable" in finish
fade = function("static BOOL returnFade670(")
assert all(x in fade for x in ("fade.delegate", "fade.autoreverses", "fade.repeatCount", 'isEqualToString:@"opacity"'))
prep = function("static void returnPrepare670(")
assert "checked>96" in prep and "isWithin(glass,root)" in prep and "glass.window!=window" in prep
assert "if(glassDestination670(to,coordinator))returnPrepare670(to,returning!=nil)" in source
chat = function("static BOOL returnMessagePending670(")
assert "isWithin(anchor,cell.contentView)" in chat and "isWithin(plate,anchor)" in chat
assert "if(returnMessagePending670(cell,table))return;" in function("static void messageGlassSync608(")
for forbidden in ("dispatch_", "snapshotView", "shouldRasterize", "removeAllAnimations", "layoutIfNeeded",
                  "addGestureRecognizer:", "CADisplayLink", "UIUpdateLink", "reloadData"):
    assert forbidden not in route + prep + finish + gap + chat

# Translation uses bounded geometry and text nodes only. The lower bubble
# must not merge into a wide-text run or disturb a separate quoted message.
pair = function("static WCGMessageCandidate608 *messageTranslation669(")
assert "messageTextNode608(node)" in pair and "messageRoleAncestor608(" in pair
assert "messageAwayFromAvatar608(" in pair and "CGRectIntersectsRect(quote.rect,rect)" in pair
assert not any(t in pair.replace(".text=YES;", "") for t in (".text", "accessibilityLabel", "objc_msgSend", "dispatch_"))
select = function("static NSArray<WCGMessageCandidate608 *> *messageSelect608(")
assert "kind==WCGMessageText608&&primary" in select
assert "translation.translated669=YES;" in select and "@[original,translation,quote]" in select
assert "surface.translated669=candidate.translated669;" in source and "!candidate.translated669&&WCD184Slice(candidate.rect,root.bounds)" in source

# The +1 row uses the same visible MMEmoticonView as a received sticker.
# Keep the normal classification, row layout and cell-reuse path together.
kinds = function("static WCGMessagePlateKind608 messageKindForName661(")
hooks = function("static void messageGlassInstall608(")
assert re.search(r'@"EmoticonMessageCellView"\]\|\|\s+\[name isEqualToString:@"AppEmoticonMessageCellView"\]\)return WCGMessageSticker609;', kinds)
for cls in ("EmoticonMessageCellView", "AppEmoticonMessageCellView"):
    assert hooks.count('NSClassFromString(@"' + cls + '")') == 1
media = function("static UIView *messageMediaSync609(")
assert "kind==WCGMessageSticker609?15:18" in function("static CGFloat messageThumbnailRadius212(")
assert "messageThumbnailRadius212(kind,image.bounds.size)" in media and "messageMediaClipViews610(" in media
assert "messageStickerSync609(state,table)" in media and "messageMediaClear609(cell)" in media
assert "appSticker667 rounded=" in source

c = """
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <stdbool.h>
typedef bool BOOL;
#define NO false
typedef double CGFloat;
typedef struct { double x,y; } CGPoint;
typedef struct { double width,height; } CGSize;
typedef struct { CGPoint origin; CGSize size; } CGRect;
#define CGRectZero ((CGRect){0})
#define CGRectNull ((CGRect){{INFINITY,INFINITY},{0,0}})
#define CGRectMake(x,y,w,h) ((CGRect){{(x),(y)},{(w),(h)}})
#define CGRectInset(r,xIn,yIn) CGRectMake((r).origin.x+(xIn),(r).origin.y+(yIn),(r).size.width-2*(xIn),(r).size.height-2*(yIn))
#define CGRectGetWidth(r) ((r).size.width)
#define CGRectGetHeight(r) ((r).size.height)
#define CGRectGetMinX(r) ((r).origin.x)
#define CGRectGetMaxX(r) ((r).origin.x+(r).size.width)
#define CGRectGetMaxY(r) ((r).origin.y+(r).size.height)
#define MAX(a,b) fmax((a),(b))
#define CGSizeZero ((CGSize){0})
#define CGSizeMake(a,b) ((CGSize){(a),(b)})
#define CGPointMake(a,b) ((CGPoint){(a),(b)})
#define CGRectGetMidX(r) ((r).origin.x+(r).size.width/2)
#define CGRectGetMidY(r) ((r).origin.y+(r).size.height/2)
#define CGRectGetMinY(r) ((r).origin.y)
#define MIN(a,b) fmin((a),(b))
static bool CGRectContainsPoint(CGRect r,CGPoint p){
    return p.x>=r.origin.x&&p.y>=r.origin.y&&p.x<r.origin.x+r.size.width&&p.y<r.origin.y+r.size.height;
}
""" + "\n".join(function(signature) for signature in (
    "static BOOL goodRect(CGRect r) {", "static CGSize attachmentSize662(",
    "static CGRect attachmentArrowRect663(", "static CGRect locationFrame663(",
    "static CGRect locationPlate664(", "static BOOL memberItemFrame664(",
    "static CGRect readerSearchActionFrame620(", "static CGRect timelineField664(",
    "static BOOL returnSameEdges670(", "static BOOL discoverFrame672(",
    "static BOOL messageBelow608(", "static BOOL messageTranslationPair669(",
    "static BOOL timelineSlot665(", "static CGRect brandField633(")) + """
int main(void){
    // The active material cannot shrink to a tiny lens at any point.
    for(int h=52;h<=96;h++)for(int w=2*h;w<=440;w++){
        CGRect full={{0,0},{w,h}},seed=locationPlate664(full,false);
        assert(seed.size.height==h&&seed.size.width==h&&CGRectGetMaxX(seed)==w);
        assert(CGRectGetMidX(seed)==w-h*.5&&CGRectGetMidY(seed)==h*.5);
        assert(locationPlate664(full,true).size.width==w);
    }
    assert(timelineSlot665((CGSize){36,0},false));
    assert(timelineSlot665((CGSize){44,0},false));
    assert(timelineSlot665((CGSize){92,36},true));
    assert(!timelineSlot665((CGSize){44,44},false));
    assert(!timelineSlot665((CGSize){92,36},false));
    assert(!timelineSlot665((CGSize){44,0},true));
    // A change in both width and origin can move the right edge twice.
    // Use the observed Discover row and exercise integral and fractional shifts.
    CGRect moments={{16,117},{408,56}};
    int edgeCases=0;
    for(int scale=1;scale<=3;scale++)for(int left=-4;left<=4;left++)for(int top=-4;top<=4;top++)
    for(int right=-4;right<=4;right++)for(int bottom=-4;bottom<=4;bottom++){
        double step=.5/scale;
        CGRect target={{16+left*step,117+top*step},{408+(right-left)*step,56+(bottom-top)*step}};
        bool stable=left>=-2&&left<=2&&top>=-2&&top<=2&&right>=-2&&right<=2&&bottom>=-2&&bottom<=2;
        assert(returnSameEdges670(moments,target,scale)==stable);
        CGRect slot={{0,1},{440,56}},card={{16,1},{408,56}};
        CGRect shifted={{left*step,1+top*step},{440+(right-left)*step,56+(bottom-top)*step}};
        assert(discoverFrame672(shifted,slot,card,scale)==stable);
        assert(!discoverFrame672(shifted,slot,moments,scale));
        assert(!discoverFrame672(shifted,CGRectMake(0,57,440,56),card,scale));
        assert(!discoverFrame672(shifted,slot,CGRectMake(16,1,408,112),scale));
        edgeCases++;
    }
    assert(!returnSameEdges670(moments,CGRectZero,3));
    assert(!returnSameEdges670(CGRectNull,moments,3));
    assert(!returnSameEdges670(moments,moments,NAN));
    assert(!returnSameEdges670(moments,moments,0));
    printf("%d return edge cases passed.\\n",edgeCases);
    CGRect textRow={{0,0},{440,161}},original={{66,20},{290,64}},translated={{66,88},{290,83}};
    assert(messageTranslationPair669(original,translated,textRow));
    assert(messageTranslationPair669(translated,original,textRow));
    assert(!messageTranslationPair669(original,original,textRow));
    assert(!messageTranslationPair669(original,CGRectMake(66,88,290,18),textRow));
    assert(!messageTranslationPair669(original,CGRectMake(66,116,290,46),textRow));
    assert(!messageTranslationPair669(original,CGRectMake(94,88,240,65),textRow));
    for(int w=320;w<=768;w++){
        CGRect bounds=CGRectMake(0,0,w,140);
        assert(messageTranslationPair669(CGRectMake(60,10,120,42),CGRectMake(60,56,168,66),bounds));
        assert(messageTranslationPair669(CGRectMake(w-180,10,120,42),CGRectMake(w-228,56,168,66),bounds));
    }
    // The feed has no active cancel slot. A directory page must reserve it.
    for(int width=320;width<=768;width++){
        CGRect web={{0,54},{width,58.3333333}},back={0},x={0};
        CGRect input={{40,63},{width-56,44.6666667}};
        CGRect submit={{width-68.6666667,63.3333333},{52.6666667,44}};
        CGRect feed=brandField633(input,submit,web,&back,NULL);
        assert(goodRect(feed)&&goodRect(back)&&feed.size.height==36);
        assert(CGRectGetMidY(feed)==CGRectGetMidY(back));
        assert(fabs(CGRectGetMidY(feed)-CGRectGetMidY(submit))<1e-6);
        assert(CGRectGetMaxX(back)+4<=feed.origin.x&&CGRectGetMaxX(feed)==width-16);
        assert(!goodRect(brandField633(input,submit,web,&back,&x)));
        input.size.width-=44;submit.origin.x-=44;
        assert(goodRect(brandField633(input,submit,web,&back,&x)));
        assert(CGRectGetMidY(x)==CGRectGetMidY(back)&&CGRectGetMaxX(x)<=width-2);
        submit.origin.y+=4;
        assert(!goodRect(brandField633(input,submit,web,&back,NULL)));
    }
    CGRect content={{0,0},{440,71.66666}},item={{5,0},{435,71.66667}};
    assert(memberItemFrame664(item,content)&&memberItemFrame664(content,content));
    assert(!memberItemFrame664((CGRect){{24,0},{416,71.67}},content));
    assert(!memberItemFrame664((CGRect){{5,0},{135,71.67}},content));
    CGRect field={{16,58},{371,36}},bar={{0,54},{440,55}};
    CGRect cancel=readerSearchActionFrame620(field,bar,false);
    assert(CGRectGetMidY(field)==CGRectGetMidY(cancel)&&CGRectGetMidX(cancel)==416);
    assert(CGRectGetMinX(cancel)>CGRectGetMaxX(field)&&CGRectGetMaxX(cancel)<440);
    CGRect header={{0,0},{440,108}},caret={{58,65},{1,1}};
    CGRect search=timelineField664(header,caret);
    assert(search.origin.x==20&&search.origin.y==58&&search.size.width==364&&search.size.height==36);
    assert(!timelineField664(header,CGRectZero).size.width);
    assert(!timelineField664(header,(CGRect){{58,565},{1,1}}).size.width);
    for(int width=320;width<=768;width++){
        header.size.width=width;
        search=timelineField664(header,caret);
        assert(CGRectGetMidY(search)==76&&CGRectGetMaxX(search)==width-56);
    }
    CGRect safe={{0,62},{440,860}},plus={{368,884},{48,48}};
    CGRect arrow=attachmentArrowRect663(plus,safe);
    CGRect pressed={{360.524101,876.523989},{62.951798,62.952021}};
    CGRect other=attachmentArrowRect663(pressed,safe);
    assert(CGRectGetMidX(arrow)==376&&CGRectGetMidX(other)==376);
    assert(CGRectGetMinY(arrow)==884&&CGRectGetMinY(other)==884);
    assert(CGRectGetMidX(arrow)==CGRectGetMidX(plus)-16);
    assert(!attachmentArrowRect663(CGRectZero,safe).size.width);
    CGRect area={{12,70},{416,844}},row={{339,753.44},{87,38}};
    CGSize pill={264,52};
    CGRect target=locationFrame663(area,row,pill);
    assert(fabs(CGRectGetMaxX(target)-26-CGRectGetMidX(row))<=.5);
    assert(fabs(CGRectGetMidY(target)-CGRectGetMidY(row))<=.5);
    assert(!locationFrame663(area,row,(CGSize){430,52}).size.width);
    assert(!locationFrame663(area,row,(CGSize){NAN,52}).size.width);
    assert(!locationFrame663(area,row,(CGSize){230,32}).size.width);
    int anchors=0;
    for(int w=320;w<=956;w+=4){
        area.size.width=w-24;
        for(int y=0;y<956;y+=8){
            row.origin.x=w-101;
            row.origin.y=y;
            CGRect r=locationFrame663(area,row,pill);
            assert(r.size.width==pill.width&&r.size.height==pill.height);
            assert(CGRectGetMaxX(r)<=CGRectGetMaxX(area)&&CGRectGetMinX(r)>=CGRectGetMinX(area));
            assert(CGRectGetMaxY(r)<=CGRectGetMaxY(area)&&CGRectGetMinY(r)>=CGRectGetMinY(area));
            anchors++;
        }
    }
    printf("%d safe-area placements passed.\\n",anchors);
    CGSize eight={87,304};
    CGSize result=attachmentSize662(safe,plus,eight,304);
    assert(result.width==111&&result.height==320);
    assert(attachmentSize662(safe,plus,(CGSize){87,228},228).height==244);
    assert(!attachmentSize662(safe,plus,(CGSize){NAN,304},304).width);
    assert(!attachmentSize662(safe,plus,(CGSize){390,304},304).width);
    int checked=0;
    for(int n=1;n<=32;n++){
        for(int y=70;y<=884;y++){
            plus.origin.y=y;
            CGSize box={87,n*38};
            CGSize fits=attachmentSize662(safe,plus,box,box.height);
            CGSize fixed=attachmentSize662(safe,plus,box,0);
            if(fits.height>0){
                assert(fits.width==111&&fits.height<=box.height+16);
                assert(fits.height-16<=y-62-48);
                assert(fits.height-16>=fmin(76,box.height));
            }
            if(fixed.height>0)assert(fixed.height==box.height+16);
            checked++;
        }
    }
    printf("%d menu and keyboard positions passed.\\n",checked);
}
"""
with tempfile.TemporaryDirectory() as tmp:
    program = Path(tmp) / "geometry"
    subprocess.run(["cc", "-std=c11", "-Wall", "-Wextra", "-Werror", "-x", "c", "-", "-lm",
                    "-o", str(program)], input=c, text=True, check=True)
    subprocess.run([str(program)], check=True)
