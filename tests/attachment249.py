"""Chat + without a third-party overlay. Optional argument: a local open-grid trace."""
import re
import subprocess
import sys
import tempfile
from pathlib import Path

root = Path(__file__).resolve().parents[1]
src = (root / 'Tweak.m').read_text()
menu = (root / 'WCDAttachment249.inc').read_text()
assert 'WCDGlass117 0.5.303 diagnostic' in src
assert src.count('#import "WCDAttachment249.inc"') == 1
assert src.count('attachmentInstall250();') == 2
assert src.count('attachmentStop249(self);') == src.count('attachmentReport249(out);') == 1
menu += (root/'WCDPlusNative252.inc').read_text()
for token in ['WXChat', 'WeChatX', 'UIWindow alloc', 'sendActionsForControlEvents:',
              'performSelector:', 'addGestureRecognizer:', 'snapshotView', 'scheduledTimer',
              'animateWithDuration:', 'hitTest:', '[panel setHidden:', 'removeFromSuperview', 'addSubview:']:
    assert token not in menu, token
for token in ['MMInputToolView','setAttachmentViewVisible:', "plusSignature249(class_getInstanceMethod(tool.class,visible),'v','B')",
              'SelectAttachmentViewController','SelectAttachmentView','attachmentButton','AttachmentButton',
              'MMScrollView','On176(G_actions_plus)','UISceneActivationStateForegroundActive','plusAllowed249(self.chat,tool)',
              'owner.viewIfLoaded!=panel','plusOwner249(panel)!=owner','plusPanel252(tool)!=panel',
              'UISceneWillDeactivateNotification','UIControlEventTouchUpInside',
              'buttons.count!=count','control.enabled&&control.userInteractionEnabled',
              'viewForAttachmentAtIndex:', 'button.tag!=18000+i','plusSlot249(button.tag,count,&seen)',
              'plusTitle249(c,owner)','button.menu==self.menu']:
    assert token in menu,token
assert menu.count('addTarget:')==menu.count('removeTarget:')==1
assert menu.count('action:plusToggle252() forControlEvents:UIControlEventTouchUpInside')==2
assert menu.count('sendAction:')==2 and menu.count('[control sendAction:')==1
assert menu.count('plusBarLayout252(bar,cmd);')==1
select=menu[menu.index('- (void)select:'):menu.index('- (UIAction *)action:')]
order=['plusClaim252(', 'self.used=YES;', 'liveCommand249:index', 'if(!control||!owner)', '[control sendAction:']
assert [select.index(key) for key in order]==sorted(select.index(key) for key in order)
assert 'sendAction:' not in menu[menu.index('- (void)detach{'):]
print('PASS native button, isolated toggle, source controls and one-shot action validation')

def function(text, name):
    begin = text.index(name)
    return text[begin:text.index('\n}', begin)+2]

# Execute the actual slot, selection and popover sizing predicates.
code = r"""
#include <assert.h>
#include <stdint.h>
#include <math.h>
#include <stdbool.h>
#include <stdio.h>
typedef long NSInteger;
typedef unsigned long NSUInteger;
typedef bool BOOL;
typedef double CGFloat;
typedef struct {CGFloat x,y;} CGPoint;
typedef struct {CGFloat width,height;} CGSize;
typedef struct {CGPoint origin; CGSize size;} CGRect;
#define YES true
#define NO false
#define MIN(a,b) fmin((a),(b))
#define CGRectGetMidX(r) ((r).origin.x+(r).size.width*.5)
#define CGRectGetMidY(r) ((r).origin.y+(r).size.height*.5)
#define CGRectGetMinY(r) ((r).origin.y)
#define CGSizeZero ((CGSize){0,0})
#define CGSizeMake(w,h) ((CGSize){w,h})
#define CGPointMake(x,y) ((CGPoint){x,y})
static bool CGRectContainsPoint(CGRect r,CGPoint p){
    return p.x>=r.origin.x&&p.y>=r.origin.y&&p.x<r.origin.x+r.size.width&&p.y<r.origin.y+r.size.height;
}
"""
code += function(menu,'enum { WCDPlusLimit249=') + '\n' + function(menu,'static BOOL plusCanChoose249(')
code += '\n'+function(src,'static BOOL goodRect(CGRect r) {')+'\n'+function(src,'static CGSize attachmentSize662(')
code += r"""
int main(void) {
    uint64_t seen = 0;
    assert(!plusSlot249(18000,0,&seen) && !plusSlot249(18000,33,&seen));
    assert(!plusSlot249(INT64_MIN,16,&seen) && !plusSlot249(INT64_MAX,16,&seen));
    for(unsigned n=1;n<=32;n++) {
        seen=0;
        assert(!plusSlot249(17999,n,&seen) && !plusSlot249(18000+n,n,&seen));
        for(unsigned i=n;i>0;i--) {
            assert(plusSlot249(17999+i,n,&seen));
            assert(!plusSlot249(17999+i,n,&seen));
        }
        assert(seen==((UINT64_C(1)<<n)-1));
        for(int i=-1;i<=(int)n;i++)for(unsigned flags=0;flags<8;flags++){
            bool valid=plusCanChoose249(flags&1,flags&2,i,n,flags&4);
            assert(valid==(flags==0 && i>=0 && i<(int)n));
        }
    }
    CGRect safe={{0,62},{440,860}},button={{380,622},{48,48}};
    CGSize size=attachmentSize662(safe,button,(CGSize){254,408},408);
    assert(size.width==278 && size.height==424);
    for(int y=20;y<960;y++){
        button.origin.y=y;
        size=attachmentSize662(safe,button,(CGSize){254,408},408);
        if(size.width)assert(size.height<=424 && size.height<=y-62-32);
    }
    puts("PASS compiled 1-32 item bindings, duplicate and invalid slots, disabled/cancel/repeat gates, 940 anchor positions");
}
"""
with tempfile.TemporaryDirectory() as tmp:
    exe = Path(tmp) / 'plus'
    subprocess.run(['cc','-std=c11','-Wall','-Werror','-x','c','-','-lm','-o',exe],
                   input=code,text=True,check=True)
    subprocess.run([str(exe)],check=True)

if len(sys.argv)>1:
    trace = Path(sys.argv[1]).read_text()
    assert 'attachmentMenu662 probes=0 popovers=0' in trace
    nodes = {int(i):(int(p),name) for i,p,name in re.findall(
        r'^(\d+) parent=(\d+) depth=\d+ (\S+) rect=',trace,re.M)}
    def ancestors(i):
        for _ in range(28):
            if i not in nodes:break
            i, name=nodes[i]
            yield name
    panel=next(i for i,(_,n) in nodes.items() if n=='SelectAttachmentView' and any(p==i for p,_ in nodes.values()))
    assert list(ancestors(panel))[:2]==['SelectAttachmentView','MMInputToolView']
    scroll=next(i for i,(_,n) in nodes.items() if n=='MMScrollView' and
                'SelectAttachmentView' in list(ancestors(i))[:6])
    buttons=[i for i,t in nodes.items() if t==(scroll,'AttachmentButton')]
    assert len(buttons)==16 and all((i,'MMUILabel') in nodes.values() for i in buttons)
    print('PASS open-grid trace, 16 native button views with labels, no previous menu probe')
