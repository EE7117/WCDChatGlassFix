"""UIKit owns the menu. Check two-column reuse and native Location on the 255 and 257 traces."""
from pathlib import Path
import re, sys

root=Path(__file__).resolve().parents[1]
menu=(root/'WCDPlusScreen253.inc').read_text()
native=(root/'WCDPlusNative252.inc').read_text()
all_code=''.join((root/name).read_text() for name in
                  ('WCDPlusScreen253.inc','WCDPlusNative252.inc','WCDPlusLayout250.inc','WCDAttachment249.inc','Tweak.m'))
for token in ('plusCompact256','WCDCompact256','WCDPlusDeck256','WCDPlusPad256','紧凑玻璃菜单','attachment255 live='):
    assert token not in all_code,token
assert not (root/'WCDCompact256.inc').exists()
for token in ('plusPageLayout254','plusDidLayout254','plusExpand254','layoutIfNeeded','setNeedsLayout',
              'setFrame:', 'setBounds:', 'CASpringAnimation','CADisplayLink','CATransition',
              'plusWidth253','plusPin255','plusCounter255','CGAffineTransformScale','CGAffineTransformMakeScale',
              'showsHorizontalScrollIndicator','showsVerticalScrollIndicator','preferredContentSize','UIView animate'):
    assert token not in menu+native,token
assert 'layoutSubviews' not in menu and '_UIContextMenuListView' not in native
assert native.count('install(cls,@selector(layoutSubviews)')==1
assert 'Class cls=NSClassFromString(@"InputToolViewBar");' in native
assert not re.search(r'\.(frame|center|bounds)\s*=(?!=)',menu)
assert 'button.menu=menu;' in native and 'button.showsMenuAsPrimaryAction=YES;' in native
for token in ('plusTrack253','updateVisibleMenuWithBlock:','plusTravel257','plusShift257','plusDwell253','plusDispatch253',
              'anchorMenu:', 'self.root254','plusOffset254','UIAction *location=', 'menu.transform','self.parked'):
    assert token not in all_code,token
assert 'screen.revision!=revision' in menu and 'if(self.queued)return;' in menu
assert 'CGAffineTransformEqualToTransform(view.transform,t))return NO;' in menu
assert 'CGAffineTransformEqualToTransform(view.transform,prior.CGAffineTransformValue)' in menu
assert 'return CGAffineTransformIsIdentity(view.transform)||' in menu
assert 'view.transform=CGAffineTransformIdentity;' in menu
assert 'plusRestoreRow258(content);' in menu and 'objc_setAssociatedObject(view,&plusTranslation258,nil,' in menu
assert 'install(cls,@selector(didMoveToWindow)' in menu and menu.count('install(')==1
callback=menu[menu.index('static void plusWindow258('):menu.index('@implementation WCDPlusScreen253')]
assert callback.count('plusContentWindow258(content,cmd);')==1
assert callback.index('plusContentWindow258(content,cmd);')<callback.index('if(!NSThread.isMainThread)')
assert 'if(screen)[screen schedule];' in callback and 'alignVisible' not in callback
assert 'base?[plusScreens253 objectForKey:base]:nil' in callback
assert 'subviews.reverseObjectEnumerator' in menu and 'if(![self active])return;' in menu
assert '[plusScreens253 setObject:self forKey:base];' in menu and '[screen begin];' in native
assert 'weakToWeakObjectsMapTable' in menu and 'weak) WCDPlusBinding252 *binding' in menu
assert 'if(!location&&![self.levels containsObject:titles])return;' in menu
assert menu.count('plusTranslate258(')==3 and 'CGAffineTransformMakeTranslation(dx,0)' in menu
assert 'UIMenu menuWithTitle:name image:icon identifier:nil options:0 children:@[send,share]' in native
assert 'choice:WCGSendPlace663' in native and 'choice:WCGSharePlace663' in native
assert 'if(choice!=WCGCallUnknown652)' in native and 'plusLocationSheet252(sheet,binding.tool)' in native
assert 'self.used=YES;' in native
print('PASS native Location submenu, scope, generation, deferred attach, reuse and no layout feedback')
if len(sys.argv)>1:
    trace=Path(sys.argv[1]).read_text()
    assert 'WCDGlass117 0.5.255 diagnostic' in trace and 'attachment253 fits=0' in trace
    nodes={}
    for i,parent,kind,x,y,w,h in re.findall(
        r'(?m)^(\d+) parent=(\d+) depth=\d+ (\w+) rect=\{\{([\d.]+), ([\d.]+)\}, \{([\d.]+), ([\d.]+)\}\}',trace):
        nodes[int(i)]=(int(parent),kind,*map(lambda a:round(float(a),3),(x,y,w,h)))
    container=nodes[187]
    assert container[1]=='_UIContextMenuView' and container[3:]==(650,250,272)
    assert nodes[191][:2]==(189,'UICollectionView') and nodes[191][4]==250
    rows=[item for item in nodes.values() if item[:2]==(191,'_UIContextMenuCell')]
    assert [row[3:] for row in rows]==[(660+42*i,250,42) for i in range(6)]
    assert round(nodes[195][2]-container[2])==24 and round(nodes[197][2]-container[2])==64
    print('PASS 255 trace, native menu and six original row coordinates')
if len(sys.argv)>2:
    trace=Path(sys.argv[2]).read_text()
    assert 'WCDGlass117 0.5.257 diagnostic' in trace
    assert 'attachment257 matched=16 centered=6 aligned=0 hold=1 tap=16' in trace
    assert 'menus=21' in trace
    def box(i,kind):
        m=re.search(r'(?m)^'+str(i)+r' parent=\d+ depth=\d+ '+kind+r' rect=\{\{([\d.]+), ([\d.]+)\}, \{([\d.]+), ([\d.]+)\}\}',trace)
        assert m,kind
        return tuple(map(float,m.groups()))
    plate=box(190,'_UIContextMenuView')
    assert plate==(171,650,250,272)
    icons=[box(i,'UIImageView') for i in range(197,223,5)]
    labels=[box(i,'UILabel') for i in range(199,225,5)]
    assert max(r[0] for r in icons)-min(r[0] for r in icons)==14.5
    assert all(row[2]==32 for row in icons)
    # 257 made each pair symmetric. Recover its text advance from the margins.
    glyphs=[plate[2]-(im[0]-plate[0])-(text[0]-plate[0]) for im,text in zip(icons,labels)]
    assert glyphs==[29,29,29,29,58,29]
    print('PASS 257 trace, 6 rows, 14.5pt prior icon drift, 29pt and 58pt titles')
else:
    glyphs=[29,29,29,29,58,29]

# Run the shipping measurement and ownership logic against plain C view stubs.
# No device, UIKit rendering or system animation is simulated here.
from tempfile import TemporaryDirectory
import subprocess
source=r'''
#include <stdio.h>
#include <math.h>
#include <assert.h>
#include <stdbool.h>
typedef bool BOOL;
#define YES true
#define NO false
typedef double CGFloat;
typedef struct { double x,y; } CGAffineTransform;
static const CGAffineTransform CGAffineTransformIdentity={0,0};
static CGAffineTransform CGAffineTransformMakeTranslation(double x,double y){return (CGAffineTransform){x,y};}
static bool CGAffineTransformEqualToTransform(CGAffineTransform a,CGAffineTransform b){return a.x==b.x&&a.y==b.y;}
static bool CGAffineTransformIsIdentity(CGAffineTransform t){return CGAffineTransformEqualToTransform(t,CGAffineTransformIdentity);}
typedef struct { CGAffineTransform CGAffineTransformValue; } NSValue;
typedef struct {
    struct {double x;} center;
    struct {struct {double width;} size;} bounds;
    struct {struct {double x;} anchorPoint;} layer;
    CGAffineTransform transform;
    NSValue prior;
    bool hasPrior;
} UIView;
#define objc_getAssociatedObject(v,k) ((v)->hasPrior?&(v)->prior:NULL)
#define objc_setAssociatedObject(v,k,t,policy) do{(v)->prior.CGAffineTransformValue=(t);(v)->hasPrior=true;}while(0)
'''
source+=menu[menu.index('typedef struct { CGFloat icon,text;'):menu.index('static UIView *plusChild253')]
body=menu[menu.index('static CGFloat plusLeft258'):menu.index('static void plusRestoreRow258')]
source+=body.replace('view.','view->').replace('prior.CGAffineTransformValue','prior->CGAffineTransformValue').replace('[NSValue valueWithCGAffineTransform:t]','t')
source+='static const double glyphs[]={'+','.join(map(str,glyphs))+'};\n'
source+=r'''
int main(void){
    WCDPlusColumns258 columns;
    UIView icon={.center.x=40,.bounds.size.width=32,.layer.anchorPoint.x=.5};
    UIView stack={.center.x=143,.bounds.size.width=158,.layer.anchorPoint.x=.5};
    int checks=0;
    for(int generation=0;generation<50;generation++){
        const double longest=generation%2?87:58;
        assert(plusColumns258(250,32,longest,&columns));
        for(int row=0;row<6;row++){
            const double text=glyphs[row];
            for(int stage=0;stage<4;stage++){
                if(stage==2)stack.transform=CGAffineTransformIdentity;
                if(stage==0)icon.transform=CGAffineTransformIdentity;
                const double ix=plusLeft258(&icon)+16, tx=plusLeft258(&stack)+text*.5;
                bool wroteIcon=plusTranslate258(&icon,columns.icon-ix);
                bool wroteText=plusTranslate258(&stack,columns.text-tx);
                assert(wroteIcon==(stage==0));
                if(stage==2)assert(wroteText);
                if(stage==1||stage==3)assert(!wroteText);
                assert(ix+icon.transform.x==columns.icon);
                assert(tx+stack.transform.x==columns.text);
                assert(icon.transform.y==0&&stack.transform.y==0);
                checks++;
            }
        }
    }
    stack.transform=CGAffineTransformMakeTranslation(-14,7);
    assert(!plusTranslate258(&stack,42));
    assert(stack.transform.x==-14&&stack.transform.y==7);
    printf("PASS %d foreground reuse and reset checks with alternating longest titles, preserved third-party transforms.\n",checks);
}
'''
with TemporaryDirectory() as d:
    binary=Path(d)/'menu_reuse258'
    subprocess.run(['cc','-std=c11','-Wall','-Werror','-O2','-x','c','-','-lm','-o',binary],input=source,text=True,check=True)
    subprocess.run([str(binary)],check=True)
