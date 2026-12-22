"""Cold chat ownership and non-interference checks. Optionally pass a 325 device trace."""
from pathlib import Path
import re
import sys

root = Path(__file__).resolve().parents[1]
src = (root/'Tweak.m').read_text()
gate = (root/'WCDColdChat326.inc').read_text()

def body(text, signature):
    i = text.index(signature)
    return text[i:text.index('\n}',i)+2]

push = body(src, 'static void pushChat(UINavigationController *self,SEL cmd,UIViewController *vc,BOOL animated) {')
assert push.count('originalPushChat(')==1
assert push.index('coldBegin326(')<push.index('vc.navigationItem')<push.index('originalPushChat(')<push.index('if(cold)return;')
for k in ['BOOL chat=!cold', 'if(!cold&&!flutter&&!chat', 'if(cold&&self.topViewController!=vc)coldLeave326(vc)',
          'homeRowsReady564>0||homeBodyMounted564>0']:
    assert k in push
will = body(src, 'static void chatWillAppear(')
did = body(src, 'static void chatDidAppear(')
assert will.index('if(!waiting)chatPrepare326')<will.index('originalWillAppear(')<will.index('if(waiting)return;')
assert did.index('originalDidAppear(')<did.index('coldAppeared326(')<did.index('chatFinish326(')
assert 'coldPause326(self)' in body(src,'static void chatWillDisappear(')
assert 'coldLeave326(self)' in body(src,'static void chatDidDisappear513(')
assert 'coldBar326(self)' in body(src,'static void barLayout(UINavigationBar *self, SEL cmd) {')
layout = body(src,'static void chatLayout(UIViewController *self, SEL cmd) {')
assert layout.index('originalChatLayout(')<layout.index('coldQueue326(')<layout.index('messagePrimePayments613(')
for func in ['apply(UINavigationBar *bar,UIViewController *vc) {','steadyPrime511(UIViewController *vc){',
             'emptyPageSync513(UINavigationBar *bar,UIViewController *vc){',
             'messageRefreshVisible610(UIViewController *page){','steadySync511(UINavigationBar *bar,UIViewController *vc){']:
    assert 'coldWaiting326(' in body(src,'static void '+func)
assert 'coldWaiting326(page)' in (root/'WCDSnowReturn325.inc').read_text()
assert 'coldWaiting326(chat)' in (root/'WCDInputIcons315.inc').read_text()
assert 'coldWaiting326(page)' in (root/'WCDNativeEntry264.inc').read_text()
check = body(gate,'static void coldCheck326(')
assert check.index('if(!coldReady326(page))return;')<check.index('cold326.resumed=YES')<check.index('coldDecorate326(')
for k in ('cold326.title||cold326.content','__weak UIViewController *coldOwner326','nav.topViewController!=page',
          'bar.topItem!=page.navigationItem','window.windowScene.activationState','cold326.epoch','cold326.queued',
          'cold326 attempted=', 'cold326.seen', 'animated||homeReady', 'root!=nav.viewControllers.firstObject'):
    assert k in gate
code = re.sub(r'//.*','',gate)
for k in ('visibleCells','layoutIfNeeded','reloadData','numberOfRows','MMMsgCommonTipsView',
          'pushViewController:', 'popViewController', 'NSNotification','NSUserDefaults','valueForKey:',
          'UNUserNotification','setHidden:', 'setTitle:', 'NSTimer', 'dispatch_sync', 'dispatch_after','originalWillAppear('):
    assert k not in code and k not in body(src,'static void coldDecorate326('), k
assert 'protectedDataAvailable' in gate
assert 'coldQueue326(coldOwner326)' in body(src,'static void contentTableInstall564(NSString *name){')
assert 'testCold326' in (root/'tests/TitleSimulator/TitleUI.m').read_text()
for arg in sys.argv[1:]:
    trace = Path(arg).read_text()
    for token in ('WCDGlass117 0.5.325 diagnostic','page=BaseMsgContentViewController',
                  'page=NewMainFrameViewController','rowsMs=-1.0 bodyMs=-1.0',
                  'badgeEntryPushHits=1','rightEntryStarts=0','emptyPageActive=1',
                  'MMMsgCommonTipsView rect=', 'size={440, 0}'):
        assert token in trace, token
    assert re.search(r'MMTitleView rect=.*\n.*MMUILabel rect=.*\{0, 0\}\}', trace)
print('PASS cold chat scope, native lifecycle order, UI-only readiness, cleanup and trace checks')
