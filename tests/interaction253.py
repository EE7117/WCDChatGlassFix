"""Scoped native menu layout, location submenu and native Moments notification grouping."""
from pathlib import Path
from tempfile import TemporaryDirectory
import re, subprocess, sys

root=Path(__file__).resolve().parents[1]
main=(root/'Tweak.m').read_text()
inbox=(root/'WCDMomentsInbox253.inc').read_text()
menu=(root/'WCDPlusScreen253.inc').read_text()
attach=(root/'WCDPlusNative252.inc').read_text()
assert 'WCDGlass117 0.5.313 diagnostic' in main
assert 'WCDMomentsInbox253.inc' in main and 'WCDPlusScreen253.inc' in attach
assert '@"WCNewCommentListViewController",@"WCCommentListViewController"};' in main
assert '@"WCSnsDetailTableView",@"WCTableView",@"MMTableView",@"MMTableView"};' in main
assert 'G_moments_post,G_contacts_new,G_moments_post,G_moments_post};' in main
for word in ('MMMultiMenuTableViewCell','WCCommentListContentView','@"itemID"','@"objID"',
             'method_getNumberOfArguments(method)!=2','inboxKeyValid253','CGRectUnion(current.frame,frame)',
             'inboxPlates254(current,cell,body)','group.plates','line.bounds.size.height<=1','groupRoomCard545','addressBookNeutral558'):
    assert word in inbox,word
for word in ('setFrame:', 'addSubview:', 'addGestureRecognizer:', 'NSLog(', 'NSUserDefaults','msgID','contactName',
             'objc_setAssociatedObject','UIPasteboard','.text','reloadData','setContentOffset:','setDelegate:'):
    assert word not in inbox,word
sync=main[main.index('#import "WCDMomentsInbox253.inc"'):main.index('@"momentsInbox253 visible=')]
for x in ['paintPageBase586(page.viewIfLoaded)','paintListBase586(table)','paintListFooter598(table)',
          'inboxRuns253(paths,rows,table,&signature,inboxBodies)','inboxGroups253(table,paths,rows,inboxBodies,inboxRuns)',
          'contactDetailsTableFill539','contactCardsApply531','profileBackdropMount532','syncTableScrollEdge587']:
    assert x in sync,x
assert sync.index('inboxRuns253(')<sync.index('state.groupLayoutSignature==signature')
assert 'plusTrack253' not in main
for token in ('_UIContextMenuContainerView','_UIContextMenuListView','_UIContextMenuCellContentView',
              'binding.generation==self.generation','button.menu==binding.menu','[plusScreens253 objectForKey:base]==self',
              'visible.count>7','[self.levels containsObject:titles]','[titles isEqualToArray:self.secondary]',
              'if(![self active])return;', 'content.window!=self.binding.base', 'alignPage:page'):
    assert token in menu,token
for token in ['sendAction:', 'sendActionsForControlEvents:', 'hitTest:', 'UIWindow alloc','addGestureRecognizer:',
              'CABasicAnimation', 'CADisplayLink', 'NSTimer','method_setImplementation','addSubview:', 'setContentOffset:']:
    assert token not in menu,token
assert '[UIMenu menuWithTitle:name image:icon identifier:nil options:0 children:@[send,share]]' in attach
assert 'screen.secondary=@[send.title,share.title]' in attach and 'screen.levels=levels;' in attach
assert attach.index('if(!NSThread.isMainThread||!plusClaim252(')<attach.index('[control sendAction:')
assert 'updateVisibleMenuWithBlock:' not in menu+attach
assert 'UIMenuElementAttributesKeepsMenuPresented' not in attach
# Only remember the identity of a direct contact. No tracking or actions here.
assert menu.count('UITouch')==1 and '@property(nonatomic,weak) UITouch *contact275;' in menu
tap=(root/'WCDPlusTap275.inc').read_text()
assert 'UIAction *location=' not in attach
for token in ('touchesBegan:', 'touchesEnded:', 'hitTest:', 'sendAction:', 'sendActionsForControlEvents:',
              'UIGestureRecognizer','addTarget:','install(', 'setEnabled:', 'UIAction', 'UIEvent'):
    assert token not in tap,token
print('PASS menu source, location handoff, original controls, page identity, shared surface and background')
def fun(source,sign):
    a=source.index(sign)
    return source[a:source.index('\n}',a)+2]+'\n'
c=r'''
#include <assert.h>
#include <stdio.h>
#include <math.h>
#include <stdbool.h>
typedef bool BOOL;
#define YES true
typedef double CGFloat;
typedef long NSInteger;
typedef unsigned long NSUInteger;
typedef struct {double x,y;} CGPoint;
typedef struct {double width,height;} CGSize;
typedef struct {CGPoint origin;CGSize size;} CGRect;
#define MIN(a,b) ((a)<(b)?(a):(b))
#define MAX(a,b) ((a)>(b)?(a):(b))
#define CGRectZero ((CGRect){{0,0},{0,0}})
static bool goodRect(CGRect r){return isfinite(r.origin.x)&&isfinite(r.origin.y)&&r.size.width>0&&r.size.height>0;}
static CGRect CGRectInset(CGRect r,double x,double y){
    r.origin.x+=x;r.origin.y+=y;r.size.width-=x*2;r.size.height-=y*2;return r;
}
'''
for sig in ('static BOOL inboxJoin253(', 'static CGRect inboxFrame253('):
    c+=fun(inbox,sig)
c+=r'''
int main(void){
    unsigned checks=0;
    assert(inboxJoin253(true,0,0,1,0,.001,200.67,1084));
    assert(!inboxJoin253(false,0,0,1,0,0,200,1084));
    assert(!inboxJoin253(true,1,0,1,0,0,200,1084));
    assert(!inboxJoin253(true,0,0,3,0,0,200,1084));
    assert(!inboxJoin253(true,0,0,1,0,5,200,1084));
    assert(!inboxJoin253(true,0,0,1,0,0,1300,1084));
    assert(!inboxJoin253(true,0,0,1,0,NAN,200,1084));
    CGRect first=inboxFrame253((CGRect){{0,117},{440,100.3333333}});
    CGRect second=inboxFrame253((CGRect){{0,217.3333333},{440,100.3333333}});
    assert(first.origin.x>0&&first.origin.x<13.67&&first.origin.x+first.size.width>426.33);
    assert(fabs(second.origin.y-first.origin.y-first.size.height-8)<1e-6);
    assert(first.origin.y>116&&second.origin.y+second.size.height<317.67);
    for(int w=320;w<=1024;w++)for(int h=44;h<=300;h+=4){
        CGRect frame=inboxFrame253((CGRect){{0,0},{w,h}});
        assert(frame.origin.x>=4&&frame.origin.x<=7&&frame.size.height==h-8);
        assert(frame.size.width+2*frame.origin.x==w);++checks;
    }
    printf("PASS %u inbox layout cases, including 440 pt trace geometry\n",checks);
}
'''
with TemporaryDirectory() as d:
    binary=Path(d)/'interaction253'
    subprocess.run(['cc','-std=c11','-Wall','-Werror','-O2','-x','c','-','-lm','-o',binary],input=c,text=True,check=True)
    subprocess.run([str(binary)],check=True)
if len(sys.argv)>1:
    assert len(sys.argv)==4
    rows,one,two=[Path(name).read_text() for name in sys.argv[1:]]
    for s in (rows,one,two):assert 'WCDGlass117 0.5.252 diagnostic' in s
    assert 'chatClass=WCNewCommentListViewController' in rows
    assert len(re.findall(' WCCommentListContentView rect=',rows))>=2
    assert 'MMMultiMenuTableViewCell rect={{0, 117}' in rows
    assert 'MMTableView rect={{0, 0}, {440, 956}}' in rows
    for s in (one,two):
        assert 'chatClass=_UIContextMenuActionsOnlyViewController' in s
        assert 'failed=0 explicitGrid=0' in s
        assert '_UIContextMenuCellContentView rect=' in s
    assert '_UIContextMenuListView rect=' in one and '{250, 272}' in one
    assert re.search(r'_UIContextMenuListView rect=.*\{250, 166\}',two)
    assert '_UIContextMenuSubmenuTitleView rect=' in two
    print('PASS 252 source traces, notification cells, primary 250x272 and overlapping secondary 250x166')
