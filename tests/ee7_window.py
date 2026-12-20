"""EE7 integration, touch delivery, user switches, and two-window layout regression checks."""
from pathlib import Path
import re
import sys
import subprocess
import tempfile
base = Path(__file__).resolve().parents[1]
src = (base/'EE7Window.inc').read_text()
main = (base/'Tweak.m').read_text()
for token in ('UIWindow alloc', 'self.underlay', 'homeSessionReady563', 'setContentOffset:',
              'UIWindowDidResignKeyNotification', 'UIWindowDidBecomeKeyNotification', 'rootSuperview', 'setRootViewController:', 'dispatch_after(', 'CADisplayLink',
              'scheduledTimer', 'WKWebView', 'NSURLConnection', 'NSURLSession', 'sendEvent:',
              'popViewControllerAnimated:', 'sendActionsForControlEvents:',
              'beginAppearanceTransition:', 'endAppearanceTransition', 'setOrientation:', 'setValue:',
              'object_getIvar', 'UIPasteboard', 'snapshotViewAfterScreenUpdates:', 'WCDChatGlassFix'):
    assert token not in src, token
assert sorted(re.findall(r'MWHook\((\w+),@selector',src))==['cap','container','game','nav','sheet','web']
for name in ('MWLayoutNav','MWCapsuleLayout','MWMenuMoved','MWGameAppeared','MWWebAppeared','MWContainerMoved'):
    assert src.count(name+'(')==1,name
assert 'host.subviews.count!=1' in src and 'host.superview!=deck' in src
assert src.index('NSString *reason=[self prepare]')<src.index('[self createStrip]')
assert 'BOOL attached=nav.presentingViewController||nav.parentViewController||nav.viewIfLoaded.window;' in src
assert 'MWCanRoute([nav isKindOfClass:MWMiniNavigation],!nav.topViewController,initial' in src
assert 'UIWindowLevelNormal+.5' in src and 'initWithWindowScene:scene' in src
assert 'objc_setAssociatedObject(scene,&MWSceneKey,decks,' in src
assert '[decks addObject:deck]' in src and '[decks removeObjectIdenticalTo:self]' in src
assert 'scene&&decks&&!decks.count' in src
assert 'MWFreeSlot(decks.count,other.slot,other.mode,ready)' in src
assert 'other.mini!=nav' in src and 'other.base==base' in src
assert 'MWPlace(area,layout.outer,self.mode,peer.footprint,manual)' in src
assert 'if(self.dragging)return layout;' in src and 'deck.footprint=(MWBox){0}' in src
focus=src[src.index('static void MWRaise('):src.index('- (void)layoutSubviews{')]
assert 'makeKeyWindow' not in focus and 'peer!=MWPeer(deck)' in focus
assert 'peer.mode==MWFull' in focus and 'MWHasSheet(peer)' in focus
assert 'peer.windowLevel=UIWindowLevelNormal+.5' in focus and 'deck.windowLevel=UIWindowLevelNormal+.75' in focus
assert 'objc_setAssociatedObject(scene,&MWSceneKey,nil' in src
assert 'deck.mini==nav&&!deck.finishing&&session.mode!=MWFull' in src
assert 'MWPeerFullscreen(deck))return UIInterfaceOrientationMaskAllButUpsideDown' in src
assert 'if(deck.wideFloating)return UIInterfaceOrientationMaskPortrait' in src
assert 'requestGeometryUpdateWithPreferences:' in src
assert 'if(deck.isKeyWindow)[deck.base makeKeyWindow]' in src
assert 'MWRefreshMain(deck.base)' in src and 'MWDropX(self.mode,x,true)' in src
touch=src[src.index('- (MWHitRegion)regionForHit:'):src.index('- (void)endIfClosed{')]
assert touch.count('hitTest:point withEvent:event]')==1
assert touch.index('[super hitTest:point withEvent:event]')<touch.index('[self regionForHit:hit atPoint:point]')
assert 'if(self.mode==MWFull)return hit;' in touch
assert 'while(branch&&branch.superview!=self)branch=branch.superview;' in touch
assert 'MWShown(bar)&&MWContains(MWBoxFrom(bar.frame),point.x,point.y)' in touch
assert 'if(!MWShown(content))return MWBackdrop;' in touch
assert '[content convertPoint:point fromView:self]' in touch
assert 'MWContains(MWBoxFrom(content.bounds),local.x,local.y)?MWCanvasHit:MWBackdrop' in touch
assert 'self.subviews.reverseObjectEnumerator' in touch
assert touch.index('if(layer==content)break;')<touch.index('if(layer==branch)return MWOverlay;')
assert 'panel.window==self&&MWShown(panel)&&!MWInside(panel,self.content)' in touch
assert 'MWRouteHit(self.mode,region,modal)' in touch
assert touch.index('[peer hasVisibleSheet]') < touch.index('MWRouteHit(self.mode,region,modal)')
assert 'route==MWNativeHit&&hit&&event&&event.type==UIEventTypeTouches' in touch
assert 'queueRaiseForTouch:YES' in touch and 'makeKeyWindow' not in touch
assert 'case MWNativeHit:return hit;' in touch and 'case MWPassHit:return nil;' in touch
assert 'case MWBlockHit:return self;' in touch
assert 'base.rootViewController=' not in src and '[host removeFromSuperview]' not in src
assert src.count('[holder presentViewController:nav')==1
assert 'previous(from,sel,to,animated,done)' in src
assert 'MWInstallPresenter(UIViewController.class)' in src
assert 'if(!MWEnabled179||![to isKindOfClass:MWMiniNavigation]||!MWPresentMini' in src
assert '[source isKindOfClass:WCD117MWPresenter.class]' in src
assert 'if([deck isKindOfClass:WCD117MWWindow.class]' in src
for pair in ('transform=self.previous','hidden=self.hostHidden','cornerRadius=self.hostRadius',
             'maskedCorners=self.hostCorners','cornerCurve=self.hostCurve','clipsToBounds=self.hostClips',
             'accessibilityViewIsModal=self.hostAX'):
    assert pair in src,pair
assert 'original-presenter' not in src and '重新打开小程序再试' not in src
for token in ('MWMakeTools','nativeTools','WCD117MWReturnView','revealPage','MWAlignHome',
              'MWCanRouteGame','[base hitTest:', 'setTableOrigin:', 'withEvent:nil'):
    assert token not in src,token
assert 'self.window.content=self.transitionHost;' in src
assert '[self.window insertSubview:bar aboveSubview:self.transitionHost];' in src
assert 'host.autoresizingMask=self.hostMask' in src
assert 'pinned?session.originalSize:size' in src
assert 'MWKeepFloat(session.mode,linked,nav.isBeingDismissed' in src
assert 'MWCanvas(' in src and 'MWFullProjection(' in src
assert 'panel.frame=display.bounds' not in src and 'fitCanvas:deck.bounds.size' not in src
assert 'MWMoving(s.nav)' in src and 's.requestedWidePage=page' in src
route=src[src.index('static BOOL MWPresentMini('):src.index('static void MWInstallPresenter')]
admission=route[:route.index('initWithWindowScene:scene')]
assert 'interfaceOrientation' not in admission and 'supportedInterfaceOrientations' not in admission
assert 'MWLoadingPage(nav.topViewController)' in admission and 'MWLoadingPage(first)' in admission
assert 'initial=loader!=MWNotLoader||MWEligible(nav)' in admission
assert 'MWGameReady' in src and 'MWWebReady' in src and 'MWRecordSurface(' in src
assert 's.launchToken!=token' in src and 's.nav.topViewController==page' in src
assert 'if(queued)return;' in src and 'if(s.mode!=MWFull)' in src
assert 'self.fitBackground=fit;' in src and 'self.gameDirection==UIInterfaceOrientationLandscapeLeft' in src
assert route.index('MWCanRoute(')<route.index('initWithWindowScene:scene')<route.index('[holder presentViewController:nav')

# An already identified session is selected even at capacity. An app ID
# supplied only at content-ready time is checked before making a new float.
assert admission.index('MWFind190(')<admission.index('MWFreeSlot(')
assert 'if(completion)dispatch_async(dispatch_get_main_queue(),completion);' in admission
assert src.index('if(MWReturnToExisting190(self))return;')<src.index('NSString *reason=[self prepare]')
late=src.split('static BOOL MWReturnToExisting190(',1)[1].split('\n}',1)[0]
assert src.count('dismissViewControllerAnimated:')==1
call=late.index('[presenter dismissViewControllerAnimated:NO completion:')
for check in ('deck.mini!=nav','deck.mode!=MWFull','!deck.started','MWMoving(nav)',
              'MWMenu(nav.viewIfLoaded)','deck.identity190.ambiguous','if(!existing)return NO;',
              'presenter.deck!=deck','WCD117MWPresenter.class','presenter.presentedViewController!=nav',
              'nav.presentingViewController!=presenter','MWHasSheet(existing.window)',
              'existing.busy','deck.retiring190=YES','MWFind190(deck.base,nav,deck.identity190,deck)'):
    assert check in late[:call],check
assert 'MWFocus190(prior)' in late[call:] and '[existing ' not in late
for x in ('[nav dismiss','[existing dismiss', 'paymentRequest','modalPresentationStyle=',
          'setModalPresentationStyle:', 'valueForKey:', 'evaluateJavaScript:'):
    assert x not in src,x
departure=src.split('static void MWObserveDeparture(',1)[1].split('\n}',1)[0]
assert departure.index('[session preserveCover190]')<departure.index('[session leave:')
assert 'if(self.ownsContext190)self.nav.definesPresentationContext=YES;' in src
assert 'self.ownsContext190&&self.nav.definesPresentationContext' in src
assert 'if(s.mode!=MWFull)[s restore:@"menu"]' not in src
assert 'MWKeepCover190(self.mode,owned,nav.isBeingDismissed,sheet)' in src
assert 'MWKeyKind190(value.UTF8String,value.length)' in src
assert 'EE7Window190 reuse=' in main
assert not any(x in main for x in ('.identity190', '.appAccount', 'MWRead190('))
assert "[owner addSubview:control]" in src and "bar.pill.accessibilityLabel" in src
assert "UIView *owner=bar;" in src and "owner=((UIVisualEffectView *)bar.material).contentView;" in src
assert "bar.material.userInteractionEnabled&&" in src and "bar.material=MWMaterial(YES)" in src
assert "bar.minus,bar.grip,bar.zoom,bar.full,bar.pill" in src
assert "[bar addGestureRecognizer:pan]" in src and "[bar.pill addGestureRecognizer:longPress]" in src

# Both modules share the WA navigation lifecycle, not a second swizzle.
assert main.count('__attribute__((constructor))') == 1 and 'constructor' not in src
assert main.count('#import "EE7Window.inc"') == 1
for phase, event in [('DidAppear', 'MWAppeared'), ('WillDisappear', 'MWLeaving'), ('DidDisappear', 'MWLeft')]:
    block = main.split('static void homeMini' + phase + '590(', 1)[1].split('\n}', 1)[0]
    assert block.count('originalMini' + phase + '590(') == 1
    assert block.count(event + '(') == 1
    assert main.count('(IMP)homeMini' + phase + '590,') == 1
    assert 'MW' + phase + '(' not in src
assert 'homeMiniInstall179(nav)' in src and '[deck endIfClosed]' in main
assert 'MWEnabled179' in admission.split('UIViewController *first=')[0]
assert 'MWLegacy179=NSClassFromString(@"WCDMWSession")&&NSClassFromString(@"WCDMWWindow")' in src
assert 'if(!NSThread.isMainThread||!MWEnabled179||MWLegacy179)return;' in src
assert 'entry.accessibilityLabel=MWLabel179' in src and 'MWLabel179=@"EE7浮窗"' in src
assert 'WCDGlass117.EE7WindowEnabled' in src and 'MWLoadPreference179(d)' in main
assert 'EE7SwitchRow179=-3;' in main and '@[@(G_master),@(G_global_top),@(EE7SwitchRow179)]' in main
assert 'return sections181()[s].count;' in main and 'items insertObject:@(EE7SwitchRow179)' in main
assert 'toggle.enabled=mini?!MWLegacy179:' in main
handler = main.split('- (void)toggle176:(UISwitch *)sender {', 1)[1].split('\n}', 1)[0]
assert handler.index('MWSetEnabled179(sender.on)') < handler.index('if(i<0||')
assert 'MWSetEnabled179(YES)' in main
assert 'WCDChatGlassFix.Settings.176' in main and 'WCDChatGlassFix.DiagnosticHidden' in main
assert 'WCDChatGlassFix.DiagnosticPosition' in main
assert 'MWEnabled179||self.busy||self.mode!=MWFull' in src
assert 'if(!MWEnabled179||!s.startQueued||s.launchToken!=token)return;' in src
assert 'WCDGlass117 0.5.285 diagnostic' in main
stop=src.split('static void MWSetEnabled179(BOOL enabled){', 1)[1]
assert 'session.launchToken++;session.startQueued=NO' in stop
assert '[session.entry removeFromSuperview]' in stop
assert not any(x in stop for x in ('endSession', 'dismiss', 'makeKeyWindow', '[session restore:', 'requestRefresh176'))
assert not any(x in src for x in ('prefs176','On176(','G_master','WCGDiagnosticHidden664'))
assert 'WACapsuleButton' not in src
assert 'entry.button=[[UIBarButtonItem alloc] initWithCustomView:control]' in main
assert 'entry.button.accessibilityLabel=@"WCDGlass117 设置"' in main
assert '[control addTarget:entry action:@selector(openSettings176)' in main
with tempfile.TemporaryDirectory() as tmp:
    binary = Path(tmp) / 'layout'
    subprocess.run(['cc','-std=c11','-Wall','-Wextra','-Werror','-O2',str(base/'tests/ee7_geometry.c'),
                    '-lm','-o',str(binary)],check=True)
    subprocess.run([str(binary)],check=True)
print('EE7 lifecycle, search, release routing, original preferences and integration checks passed.')

# Exercise the shipped switch branch with simple substitutes for UIKit objects.
assert 'MWEnabled179=!MWLegacy179&&(![raw isKindOfClass:NSNumber.class]||[raw boolValue]);' in src
body = stop.split('\n}', 1)[0]
for old, new in (
    ('NSThread.isMainThread','mainThread'),
    ('[NSUserDefaults.standardUserDefaults setBool:enabled forKey:MWEnabledKey179];','saved=enabled;writes++;'),
    ('for(WCD117MWSession *session in MWSessions179.allObjects){','for(int i=0;i<2;i++){Session *session=&sessions[i];'),
    ('[session.entry removeFromSuperview];',''),
    ('[session.notice removeFromSuperview];',''),
    ('[session sync];','session.syncCount++;'),
    ('session.nav.viewIfLoaded.window','session.attached'),
    ('session.','session->'), ('=nil;', '=0;')
):
    assert old in body, old
    body = body.replace(old,new)
fixture = """
#include <assert.h>
enum { NO, YES };
enum { MWFull, MWFloat, MWPill };
typedef struct {
    int startQueued, launchToken, entry, notice, visible, mode, attached, syncCount;
} Session;
static Session sessions[2];
static int mainThread, MWLegacy179, MWEnabled179=YES, writes, saved=YES, installs;
static void MWInstall(void){ installs++; }
static void toggle(int enabled){
""" + body + """
}
int main(void){
    toggle(NO);
    mainThread=YES; MWLegacy179=YES;
    toggle(NO);
    assert(MWEnabled179 && writes==0);
    MWLegacy179=NO;
    for(int i=0;i<1000;i++){
        Session *a=&sessions[0], *b=&sessions[1];
        *a=(Session){.startQueued=1, .launchToken=i, .entry=1, .notice=1,
                      .visible=1, .attached=i%2, .mode=MWFull};
        int mode=i%2 ? MWPill : MWFloat;
        *b=(Session){.visible=1,.attached=1,.mode=mode};
        toggle(NO); toggle(NO);
        assert(!saved && !MWEnabled179 && writes==2*i+1);
        assert(!a->startQueued && a->launchToken==i+1 && !a->entry && !a->notice);
        assert(!a->syncCount && b->mode==mode && !b->syncCount);
        toggle(YES); toggle(YES);
        assert(saved && MWEnabled179 && writes==2*i+2 && installs==i+1);
        assert(a->syncCount==a->attached && !a->startQueued);
        assert(b->visible && b->mode==mode && !b->syncCount);
    }
}
"""
with tempfile.TemporaryDirectory() as tmp:
    binary = Path(tmp) / 'toggle'
    subprocess.run(['cc','-std=c11','-Wall','-Wextra','-Werror','-x','c','-','-o',str(binary)],
                   input=fixture,text=True,check=True)
    subprocess.run([str(binary)],check=True)
print('EE7 switch passed 1000 off/on cycles including pending launches and live sessions.')

# Source and page evidence must both be local to this one scene and UI.
tap=src.split('static void MWEntryTouch191(',1)[1].split('static WCD117MWIdentity190 *MWTakeEntry191',1)[0]
for token in ('WAMainFrameTaskBarSectionWeAppCell','WAMainFrameTaskBarSectionWeAppView',
              'WAMainFrameTaskBarSectionMyWeAppView','touch.window!=window','list.dragging||list.decelerating',
              'cell.window!=window','UITouchPhaseEnded','MWPendingKey191'):
    assert token in tap,token
for token in ('titleLabel', 'accessibilityLabel', '.text', 'performSelector:', 'addGestureRecognizer:', 'selectItemAtIndexPath:'):
    assert token not in tap, token
assert main.count('MWEntryTouch191(window,touch)')==1
assert admission.index('MWTakeEntry191(')<admission.index('MWFind190(')<admission.index('MWFreeSlot(')
assert 'page.navigationController==nav&&content.window==deck' in src
assert '(MWLivePage191(deck)||MWHasSheet(deck)||deck.pushed191)' in src
handoff=src.split('static void MWReconcile191(',1)[1].split('static void MWRecheck191',1)[0]
for check in ('current!=MWDecks(current.windowScene).lastObject','current.base!=prior.base',
              'current.windowScene!=prior.windowScene','!MWLivePage191(current)','MWBlocked191(old)',
              'MWEmptyHost191(old)','[s checkFailure]','MWConflict191(', 'MWDispositionFor191(',
              'if(action==MWKeep191)', 'old.renderer191.window==current','prior.retiring190=YES'):
    assert handoff.index(check)<handoff.index('[old leave:'),check
assert handoff.index('[old leave:')<handoff.index('[prior endSession]')<handoff.index('current.slot=slot')
assert '[current endSession]' not in handoff and 'dismissViewController' not in handoff
assert 'MWReconcile191(self,NO)' in src and 'MWReconcile191(s,YES)' in src
assert 's.pageView191.window==deck' in src and 'v.subviews.count||v.layer.animationKeys.count' in src
assert 'UINavigationTransitionView' in src and 'live.opens==generation' in src
assert 'MWKeepPushed191(' in src and 'MWWindowReport191(out,base.windowScene)' in main
assert 'EE7Window191 entries=' in main and 'EE7Slot191 slot=' in src
assert 'MWHasSheet(w)||[w hasVisibleSheet]' in src and 'w.pushed191||s.dragging' in src
print('EE7 source-cell scope, live content, stale callbacks and checkout guards passed.')

# Optional 0.5.190 fixture. Only view types and aggregate counters are read.
# This is not a recording of object identity, navigation stacks or live taps.
if len(sys.argv)==2:
    trace=Path(sys.argv[1]).read_text()
    assert 'EE7Window179 enabled=1 installed=1 standalone=0 active=2' in trace
    assert 'EE7Window190 reuse=0 late=0 unknown=2' in trace
    for typ in ('WAMainFrameTaskBarSectionWeAppCell','WAMainFrameTaskBarSectionWeAppView',
                'WAMainFrameTaskBarSectionMyWeAppView'):
        assert typ in trace and typ in tap
    decks=[]
    for chunk in re.split(r'(?m)^WINDOW \d+ ',trace):
        if not chunk.startswith('WCD117MWWindow '):continue
        evidence=[]
        for tree in re.split(r'(?:TOP|BOTTOM) TREE\n',chunk)[1:]:
            nodes=[(int(i),int(parent),typ) for i,parent,typ in
                re.findall(r'(?m)^(\d+) parent=(\d+) depth=\d+ (\w+) rect=',tree)]
            for i,parent,typ in nodes:
                if typ!='UINavigationTransitionView':continue
                assert any(num==parent and cls=='UILayoutContainerView' for num,_,cls in nodes)
                children=[cls for _,p,cls in nodes if p==i]
                renderers=sum(cls=='MBViewContainer' for _,_,cls in nodes)
                cap=any(cls=='WALiquidGlassCapsuleView' for _,_,cls in nodes)
                evidence.append((len(children),renderers,cap))
        assert evidence
        decks.append(max(evidence))
    assert sorted(decks)==[(0,0,False),(1,3,True)],decks
    print('PASS 190 trace: both source sections, empty navigation host, populated game host and three MBViewContainers.')
