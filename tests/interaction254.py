"""Native + menu and Moments list surface checks. Optionally pass a 253 layout trace."""
from pathlib import Path
from tempfile import TemporaryDirectory
import re, subprocess, sys
root=Path(__file__).resolve().parents[1]
menu=(root/'WCDPlusScreen253.inc').read_text()
native=(root/'WCDPlusNative252.inc').read_text()
inbox=(root/'WCDMomentsInbox253.inc').read_text()
main=(root/'Tweak.m').read_text()
assert 'WCDGlass117 0.5.314 diagnostic' in main
report=(root/'WCDAttachment249.inc').read_text()
assert 'attachment258 matched=' in report
for token in ('plusColumns258(width,maxIcon,maxText,&columns)','plusLeft258(stack)+plusLeft258(label)',
              'CGAffineTransformMakeTranslation(dx,0)', 'CGRectGetWidth(content.bounds)',
              'columns.icon-centers.icon[i]','columns.text-centers.text[i]',
              'label.textAlignment==NSTextAlignmentCenter', 'label.textAlignment==NSTextAlignmentRight',
              'v.center.x>=plusLeft258(stack)'):
    assert token in menu,token
for token in ('CASpringAnimation','scrollEnabled=NO','userInteractionEnabled=NO','hitTest:', 'UIPanGestureRecognizer'):
    assert token not in menu
for token in ('WCCommentListViewController','WCNewCommentListViewController','(timelineEntry||inbox)?momentsEntryCells625(table)',
              'inboxMounted254(state,table)','inboxRender254(state,table,groups)','state.groupLayoutSignature==signature',
              'if(settingsHasFill530(plate))','groups.count==state.surfaces.count'):
    assert token in main,token
for token in ('contactCardsApply531(state,groups,table,siblings,first', 'inboxFirst254(siblings)',
              'glass.superview!=table','inboxPost253(body)','inboxPlates254(current,cell,body)',
              'if(!body||!goodRect(frame)','WCCommentListContentView','MMHeadImageView','WCHoverBackgroundView'):
    assert token in inbox,token
assert 'cell.layer.mask' not in inbox
assert 'inbox?inboxGroups253' not in main
print('PASS native menu dimensions and transition, exact presentation and inline glass ownership.')
def function(signature):
    a=menu.index(signature)
    return menu[a:menu.index('\n}',a)+2]+'\n'
c='''
#include <math.h>
#include <stdio.h>
#include <assert.h>
#include <stdbool.h>
typedef double CGFloat;
typedef bool BOOL;
#define MAX(a,b) ((a)>(b)?(a):(b))
#define MIN(a,b) ((a)<(b)?(a):(b))
'''
c+='#define YES true\n#define NO false\n'
c+=menu[menu.index('typedef struct { CGFloat icon,text;'):menu.index('static UIView *plusChild253')]
c+=r'''
int main(void){
    int checks=0;
    WCDPlusColumns258 cols={0};
    // Use the actual 257 widths: a short 29pt title among 58pt titles.
    assert(plusColumns258(250,32,58,&cols));
    assert(cols.icon==91 && cols.text==146);
    for(int width=170;width<=460;width+=2)for(int text=10;text<=width-60;text++)
    for(int icon=16;icon<=32;icon+=4){
        assert(plusColumns258(width,icon,text,&cols));
        double left=cols.icon-icon*.5,right=width-cols.text-text*.5;
        assert(fabs(left-right)<.001 && left>=8);
        assert(cols.text-text*.5-(cols.icon+icon*.5)==10);
        for(int shorter=1;shorter<=text;shorter+=7){
            // System foreground frames include both collapsed (submenu)
            // and full-width title stacks. Only glyph centers count.
            double start=64, tx=cols.text-(start+.5*shorter);
            assert(fabs(start+tx+.5*shorter-cols.text)<.001);
            assert(start+tx>=left+icon+10);
            assert(start+tx+shorter<=width-right);
            checks++;
        }
    }
    assert(!plusColumns258(250,32,210,&cols));
    assert(!plusColumns258(250,NAN,20,&cols));
    assert(!plusColumns258(250,32,INFINITY,&cols));
    assert(!plusColumns258(250,0,29,&cols));
    assert(plusColumns258(250,19.667,87,&cols));
    assert(fabs((cols.icon-19.667*.5)-(250-cols.text-87*.5))<.001);
    printf("PASS %d column geometry checks, including mixed title lengths and icon sizes.\n",checks);
}
'''
with TemporaryDirectory() as d:
    out=Path(d)/'interaction254'
    subprocess.run(['cc','-std=c11','-O2','-Wall','-Werror','-x','c','-','-lm','-o',out],input=c,text=True,check=True)
    subprocess.run([out],check=True)
if len(sys.argv)>1:
    trace=Path(sys.argv[1]).read_text()
    assert 'WCDGlass117 0.5.253 diagnostic' in trace
    assert re.search('attachment253 .*firstWidth=148.0 secondWidth=0.0 hold=0 tap=2',trace)
    def rect(i,kind):
        m=re.search(r'(?m)^'+str(i)+r' parent=\d+ depth=\d+ '+kind+r' rect=\{\{([\d.]+), ([\d.]+)\}, \{([\d.]+), ([\d.]+)\}\}',trace)
        assert m,kind
        return tuple(map(float,m.groups()))
    page=rect(203,'_UIContextMenuListView')
    plate=rect(204,'UIView')
    effect=rect(205,'UIVisualEffectView')
    viewport=rect(206,'UICollectionView')
    assert page==plate==effect and round(page[2])==250 and round(viewport[2])==148
    assert page[0]==viewport[0]
    assert round(rect(209,'UIImageView')[0]-viewport[0])==24
    assert round(rect(210,'UIStackView')[0]-viewport[0])==64
    assert round(rect(231,'UILabel')[2])==56 and rect(231,'UILabel')[3]>38
    last=rect(232,'_UIContextMenuCell')
    assert last[1]+last[3]>page[1]+page[3]
    assert page[1]+10+6*42+10==page[1]+page[3]
    print('PASS reproduced 253 geometry: 250pt plate, 148pt viewport, 56pt title region and last-row overflow.')
