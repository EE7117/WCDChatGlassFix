"""Host regression checks for the 219 switcher -> outside tap recording.
An optional path checks only the relevant counts from a 219 diagnostic.
"""
from pathlib import Path
import subprocess
import sys
import tempfile

root=Path(__file__).resolve().parents[1]
src=(root/'Tweak.m').read_text()
menu=src.split('@implementation WCGCallMenu652')[1].split('@end')[0]
resolve=menu.split('- (UIButton *)linkCancelButton220 {')[1].split('- (void)finish:')[0]
choose=menu.split('- (void)choose:')[1].split('- (void)presentationControllerDidDismiss:')[0]
dismiss=menu.split('- (void)presentationControllerDidDismiss:')[1].split('- (void)viewDidDisappear:')[0]
finish=menu.split('- (void)finish:')[1].split('- (void)expand663:')[0]
begin=menu.split('- (void)beginLinkCancel220 {')[1].split('- (UIButton *)linkCancelButton220')[0]
assert 'WCDGlass117 0.5.313 diagnostic' in src
assert 'menu.linkScene220=scene;' in src
assert 'link220 original=' in (root/'WCDLinkPopover217.inc').read_text()
assert all(token in begin for token in ['self.linkEpoch218++','self.linkParked218=NO','self.linkQueued218=NO','self.linkCancelling220=YES'])
assert 'self.tap.kind==WCGLink217&&sender==self.shield' in choose
assert 'cancelLink?[self linkInactive218]:[self deferLink218]' in choose
assert 'if(!cancelLink&&![self valid])' in choose
assert 'if(cancelLink)[self beginLinkCancel220]' in choose
assert 'if(self.tap.kind==WCGLink217)[self beginLinkCancel220]' in dismiss
assert '[self choose:self.shield]' in dismiss and 'self.closing||[self deferLink218]' in dismiss
assert 'if(![self owned]||self.delivered||!self.closing)return;' in finish
assert 'if(!self.linkCancelling220)return;' in finish
# The two browser operations must keep all their original checks.
cancel,other=finish.split('}else{',1)
assert 'self.tap.kind==WCGLink217&&role==WCGCallCancel652' in cancel
assert 'button=[self linkCancelButton220];' in cancel
for word in ('[self valid]','callLive652(', 'linkSource217(', 'self.tap.page','self.tap.base',
             'sendActionsForControlEvents:', 'openURL:', 'dispatch_after(', 'setHidden:'):
    assert word not in cancel+resolve,word
for word in ('button=[self.commands objectForKey:@(role)]','![self valid]','![self validButton:button role:role]',
             'self.tap.page.presentedViewController','self.host.presentedViewController!=self'):
    assert word in other,word
assert menu.count('sendActionsForControlEvents:')==1
assert finish.index('self.delivered=YES;')<finish.index('sendActionsForControlEvents:')
for word in ('sheet.windowScene==scene','sheet.rootViewController==host','host.presentedViewController==self',
             'panel.window==sheet&&!panel.hidden&&isWithin(panel,host.viewIfLoaded)',
             '[self.masks objectForKey:panel]', 'mounted&&active&&[self validButton:original role:WCGCallCancel652]',
             'linkCommands217(panel,0,&budget,parts)&&parts.count==3',
             'parts[@(WCGSafari217)]&&parts[@(WCGWechat217)]',
             'candidate!=[self.commands objectForKey:@(WCGSafari217)]',
             'candidate!=[self.commands objectForKey:@(WCGWechat217)]',
             '[self validButton:candidate role:WCGCallCancel652]',
             'if(![menu owned]||menu.delivered||!menu.linkCancelling220)return;'):
    assert word in resolve,word
assert resolve.count('dispatch_async(')==1 and resolve.index('linkCancelRetried220=YES')<resolve.index('dispatch_async(')
assert 'if(!(menu.linkCancelling220&&!window.hidden)&&![menu parkLink218]' in src
assert 'else if(menu.linkCancelWaiting220)[menu finish:WCGCallCancel652];' in src

code=r"""
#include <assert.h>
#include "WCDLinkPolicy218.h"
int main(void){
    for(int f=0;f<32;f++){
        const int result=linkCancelDecision220(f&1,f&2,f&4,f&8,f&16);
        if(!(f&1))assert(result==LinkCancelStop220);
        else if(!(f&2))assert(result==LinkCancelWait220);
        else if(f&4)assert(result==LinkCancelOriginal220);
        else if(f&8)assert(result==LinkCancelRebound220);
        else if(f&16)assert(result==LinkCancelReturn220);
        else assert(result==LinkCancelLayout220);
    }
    assert(linkAttached219(1,1,1,1,0,0,0));
    assert(!linkAttached219(1,1,1,1,1,0,0));
    // Four switcher cycles survive even without a usable chat snapshot.
    for(int i=0;i<4;i++){
        assert(linkDecision218(1,0,0,0,0,1,0,1)==LinkWait218);
        assert(linkDecision218(1,0,0,1,0,1,0,1)==LinkKeep218);
    }
    // Once Cancel is in flight, no queued or repeated activation can present.
    for(int f=0;f<64;f++){
        assert(linkDecision218(1,1,f&1,f&2,f&4,f&8,f&16,f&32)==LinkLeave218);
        assert(linkDecision218(1,0,1,f&2,f&4,f&8,f&16,f&32)==LinkLeave218);
    }
    assert(linkCancelDecision220(1,1,1,0,0)==LinkCancelOriginal220);
    assert(linkCancelDecision220(1,1,0,0,0)==LinkCancelLayout220);
    assert(linkCancelDecision220(1,0,0,0,1)==LinkCancelWait220);
    assert(linkCancelDecision220(1,1,0,1,1)==LinkCancelRebound220);
    assert(linkCancelDecision220(1,1,0,0,1)==LinkCancelReturn220);
    assert(linkCancelDecision220(0,1,1,1,1)==LinkCancelStop220);
}
"""
with tempfile.TemporaryDirectory() as d:
    test=Path(d)/'cancel'
    subprocess.run(['cc','-Wall','-Wextra','-Werror','-std=c11','-O2','-I',root,
                    '-x','c','-','-o',test],input=code,text=True,check=True)
    subprocess.run([test],check=True)
print('PASS 32 cancel decisions, 128 closing/delivered activation checks, original/recreated Cancel, ownership and one dispatch site.')
if len(sys.argv)>1:
    assert len(sys.argv)==2
    lines=Path(sys.argv[1]).read_text().splitlines()
    assert lines[0].strip()=='WCDGlass117 0.5.219 diagnostic'
    assert 'link218 below=0 above=3 paused=4 kept=4 reopened=0 invalid=0' in lines
    assert 'link217 matches=5 popovers=3 joined=0 closed=1 fallback=4' in lines
    assert any(line.startswith('callMenu652 ') and 'phase=changed sheet=WCActionSheet' in line for line in lines)
    print('219 device evidence: 4 pauses, 4 retained, 0 reopened, 0 invalid. Last phase changed (specific predicate unavailable).')
