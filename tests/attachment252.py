"""Menu order, generation and immediate submenu handoff. Optional 251 grid diagnostic."""
from pathlib import Path
from tempfile import TemporaryDirectory
import subprocess
import sys

root=Path(__file__).resolve().parents[1]
src=(root/'Tweak.m').read_text()
helpers=(root/'WCDAttachment249.inc').read_text()
native=(root/'WCDPlusNative252.inc').read_text()
assert helpers.count('#import "WCDPlusNative252.inc"')==1
for item in ['WCDPlusMenu249','WCDPlusRow251','UITableViewController','UIGestureRecognizer','UISlider','UIControlEventTouchDrag',
             'UIPopoverPresentationController','plusAfterRelease250','hideToolView:', 'plusPending250',
             'plusGrid249','setContentMode:', 'dismissViewControllerAnimated:','presentViewController:','dispatch_after(']:
    assert item not in helpers+native,item
for item in ['button.menu=menu','button.showsMenuAsPrimaryAction=YES','UIContextMenuConfigurationElementOrderFixed',
             'elementWithUncachedProvider:', 'completion(commands?:@[])', 'children:@[send,share]',
             'menuWithTitle:@"更多"', 'button.menu!=self.menu', 'self.removed&&tool&&button&&!plusHasToggle252',
             'if(!self.removed)return nil;', 'button.showsMenuAsPrimaryAction=self.oldPrimary',
             'plusMayShare252(self.binding.tool)','plusMayShare252(binding.tool)','@"location_real_time"',
             'window.tag==16800','objc_msgSend)(window,getter)==tool','plusLocationSheet252(weakSheet,weakBinding.tool)']:
    assert item in native,item
assert native.count('sendAction:plusToggle252()')==1
assert native.index('使用微信面板')<native.index('sendAction:plusToggle252()')
assert native.count('objc_msgSend)(tool,visible,NO)')==1 and 'tool,visible,YES' not in native
assert native.count('button.menu=menu;')==1
repair=native[native.index('if(old&&button&&old.button==button'):native.index('[old detach];\n    if(!button')]
assert repair.index('if(!button.menu)')<repair.index('old.generation++')<repair.index('button.menu=old.menu;')
assert '[old reserve];return;' in repair and 'addTarget:' not in repair
assert 'if(self.fixedOrder)' in native and "getOrder),'q',0)" in native
assert "setOrder),'v','q')" in native and 'WCDOrderFixed252 = 2' in native
assert 'if(self.retired||!self.menu||button.menu!=self.menu)return;' in native
assert 'old.tool==tool&&old.removed?old.button:nil' in native
assert 'chat.isMovingFromParentViewController' in native
assert 'if(!button||button.menu||button.showsMenuAsPrimaryAction' in native
assert 'plusRefresh252(self);' in src and 'dirt176[G_actions_plus]' in src
loc=src[src.index('WCGCallRole652 choice=self.tap.choice252;'):src.index('[self openLocation663];return;')]
for item in ['self.tap.choice252=WCGCallUnknown652','choice==WCGSendPlace663||choice==WCGSharePlace663',
             'self.tap.choiceSheet252==self.sheet','CACurrentMediaTime()<=self.tap.deadline',
             'self.tap.current252&&self.tap.current252()', 'self.closing=YES','[self finish:choice]']:
    assert item in loc,item
assert loc.index('choice252=WCGCallUnknown652')<loc.index('[self finish:choice]')
assert 'dispatch_after' not in loc and 'sendActionsForControlEvents' not in loc
assert src.index('if(![self valid]||host.presentedViewController')<src.index('WCGCallRole652 choice=self.tap.choice252;')
print('PASS menu on original +, nested Location, explicit-only stock grid and exact sheet validation')

def function(s,start):
    a=s.index(start)
    return s[a:s.index('\n}',a)+2]
code=r'''
#include <math.h>
#include <stdbool.h>
#include <assert.h>
#include <stdio.h>
#define MIN(a,b) ((a)<(b)?(a):(b))
#define MAX(a,b) ((a)>(b)?(a):(b))
enum {WCDPlusLimit249=32};
typedef double CGFloat;
typedef long NSInteger;
typedef unsigned long NSUInteger;
typedef bool BOOL;
'''
code+=function(helpers,'static BOOL plusCanChoose249(')
for key in ('static NSUInteger plusCapacity252(', 'static NSUInteger plusTake252(', 'static BOOL plusClaim252('):
    code+='\n'+function(native,key)
code+=r'''
int main(void){
    unsigned pages=0,claims=0;
    for(unsigned size=1;size<=32;size++)
      for(unsigned h=0;h<=1100;h+=13)
        for(unsigned font=12;font<=80;font+=4){
            NSUInteger capacity=plusCapacity252(h,font);
            assert(capacity>=4&&capacity<=7);
            NSUInteger offset=0;
            while(offset<size){
                NSUInteger n=plusTake252(size-offset,capacity);
                assert(n>0&&offset+n<=size&&n+(offset+n<size)<=capacity);
                offset+=n;
                pages++;
            }
            assert(offset==size);
        }
    assert(plusCapacity252(NAN,30)==4&&plusCapacity252(900,INFINITY)==4);
    assert(!plusTake252(33,5)&&!plusTake252(11,0)&&!plusTake252(0,5));
    for(unsigned i=1;i<=10000;i++){
        unsigned accepted=0;bool used=false;
        for(unsigned source=i-1;source<=i+1;source++)
            for(unsigned f=0;f<16;f++){
                bool valid=!(f&1),disabled=f&2;
                NSUInteger index=(f&4)?16:3;
                bool ok=plusClaim252(i,source,valid,used,index,16,disabled);
                assert(ok==(source==i&&valid&&!disabled&&!used&&index==3));
                if(ok){accepted++;used=true;}
                claims++;
            }
        assert(accepted==1);
        assert(!plusClaim252(i+1,i,true,false,3,16,false));
        assert(!plusClaim252(i,i,false,false,3,16,false));
        assert(!plusClaim252(i,i,true,false,3,16,true));
    }
    printf("PASS %u page splits and %u action guard cases, including duplicates and stale generations\n",pages,claims);
}
'''
with TemporaryDirectory() as tmp:
    binary=Path(tmp)/'policy'
    subprocess.run(['cc','-Wall','-Werror','-std=c11','-O2','-x','c','-','-lm','-o',binary],input=code,text=True,check=True)
    subprocess.run([str(binary)],check=True)
if len(sys.argv)>1:
    trace=Path(sys.argv[1]).read_text()
    for item in ('WCDGlass117 0.5.251 diagnostic','shows=0 releases=3 grids=3 popovers=3 rows=16',
                 'chatClass=BaseMsgContentViewController','MMUIButton rect={{380, 622}, {48, 48}}',
                 'SelectAttachmentView rect={{0, 682}, {440, 274}}','attachment251 layout=1 hidden=1 edges=2'):
        assert item in trace
    print('PASS prior trace, 3 legacy presentations with stock panel still visible, input + and panel bounds')
