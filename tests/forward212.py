"""Run without user data or give three local WeChat view-tree exports in order."""
import itertools
import re
import subprocess
import sys
import tempfile
from pathlib import Path

repo = Path(__file__).resolve().parents[1]
plugin = (repo/'Tweak.m').read_text()
code = (repo/'WCDForward212.inc').read_text()
assert '#import "WCDForward212.inc"' in plugin
assert 'forwardRecord212(page,table)' in plugin.split('static void contentTableFirstLayout564(')[1].split('static void contentTableInstall564')[0]
assert 'forwardInstall212();' in plugin and 'forwardReport212(out);' in plugin
for key in ('G_bubble_record','G_media_photo','G_media_video','G_media_sticker','G_contacts_picker',
            'contactGroupedRowPlate594(cell,YES,40,NO)','ftsBucket198(', 'head&&head.hidden',
            'profileBackdropBehind532','contactDetailsTableFill539','contactCardsClear531',
            'settingsPanelSync592','forwardNoteClear212','clip.apertureOnly631','boardArtwork654',
            'messageThumbnailRadius212','messageRadius610','messageMediaClipViews610',
            'forwardPickerTableOriginal212(table,cmd)','forwardRecordLayoutOriginal212(page,cmd)',
            'forwardSheetWindowOriginal212(sheet,cmd)','glass.userInteractionEnabled=NO'):
    assert key in code,key
for key in ('contactRowPlate531(cell','sendActionsForControlEvents','setDelegate:', 'setDataSource:',
            'addGestureRecognizer:', 'drawViewHierarchy', 'dispatch_after', 'NSTimer',
            '.text;', 'labelText(', 'setContentOffset:', 'performSelector:', 'setContentInset:'):
    assert key not in code,key
# The original attachment cards and this module share the actual constants.
def fn(start):
    s = plugin.index(start)
    return plugin[s:plugin.index('\n}',s)+2]
thumb = fn('static CGFloat messageThumbnailRadius212(')
bucket = fn('static NSRange ftsBucket198(')
c = r"""
#include <stdio.h>
#include <assert.h>
#include "WCDForwardRules212.h"
typedef unsigned long NSUInteger;
typedef struct { NSUInteger location, length; } NSRange;
typedef struct { double width,height; } CGSize;
typedef double CGFloat;
typedef int WCGMessagePlateKind608;
enum {WCGMessageSticker609=3};
#define NSMakeRange(x,y) ((NSRange){(x),(y)})
#define MIN(a,b) ((a)<(b)?(a):(b))
""" + thumb + '\n' + bucket + r"""
int main(void) {
    assert(forwardPreviewSize212(104,102,392,102));
    assert(forwardPreviewSize212(60,136,392,136));
    assert(!forwardPreviewSize212(24,24,392,102));
    assert(!forwardPreviewSize212(440,956,392,102));
    assert(messageThumbnailRadius212(1,(CGSize){104,102})==18);
    assert(messageThumbnailRadius212(2,(CGSize){60,136})==15);
    assert(messageThumbnailRadius212(3,(CGSize){100,100})==15);
    for(unsigned first=0;first<2;first++)for(unsigned n=0;n<=250;n++)
        for(unsigned row=0;row<=n;row++){
            NSRange b=ftsBucket198(row,n,first);
            if(row<first||row>=n){assert(!b.length);continue;}
            assert(b.location<=row&&b.location+b.length>row);
            assert(b.length<=7&&b.location+b.length<=n&&(b.location-first)%7==0);
        }
    long row,prev;
    int carry;
    while(scanf("%ld%d%ld",&row,&carry,&prev)==3)
        printf("%ld\n",forwardStart212(row,carry,prev));
}
"""
cases = []
def check(seq,offset=0):
    start = -1
    for row,carry in enumerate(seq,offset):
        previous = start
        if not carry or row==offset or row-start==7:
            start=row
        cases.append((row,carry,previous,start))
for n in range(1,11):
    for seq in itertools.product([0,1],repeat=n):
        check(seq,1)
check([0]+[1]*500+[0,0]+[1]*18,0)
check([1]*16,350)
cases += [(15,1,-1,15),(2,1,8,2),(3,1,3,3),(17,0,15,17)]
with tempfile.TemporaryDirectory(dir='/tmp') as tmp:
    exe=str(Path(tmp)/'check')
    subprocess.run(['cc','-std=c11','-O2','-I',str(repo),'-x','c','-','-o',exe],
                   input=c,text=True,check=True)
    args=''.join(f'{i} {carry} {prev}\n' for i,carry,prev,_ in cases)
    actual=subprocess.check_output([exe],input=args,text=True)
    assert list(map(int,actual.split()))==[v[-1] for v in cases]
print('native grouping cases',len(cases),'and compiled picker/thumbnail rules passed')

# No texts, identifiers or bitmap samples are read from rows.
def snapshot(path):
    data = Path(path).read_text()
    parts = re.split(r'(?m)^1 parent=0 depth=0 ', data)
    trees=[]
    for part in parts:
        nodes={}
        for line in part.splitlines():
            m = re.match(r'(\d+) parent=(\d+) depth=\d+ (\S+) rect=\{\{(.*?)\}\} .*?hidden=(\d)',line)
            if m:
                i,p,name,r,hidden=m.groups()
                rect=tuple(round(float(f)) for f in re.findall(r'-?\d+(?:\.\d+)?',r))
                nodes[int(i)]=(int(p),name,rect,int(hidden))
        trees.append(nodes)
    return trees
def byname(tree,name):
    return [(i,v) for i,v in tree.items() if v[1]==name]
if len(sys.argv)>1:
    rec,confirm,select=map(snapshot,sys.argv[1:])
    t=max(rec,key=lambda x:len(byname(x,'MMHeadImageView')))
    heads=sorted((r[1],hidden) for _,(parent,_,r,hidden) in byname(t,'MMHeadImageView')
                 if t[parent][1] in ('FavRecordTextNodeView','MsgRecordBaseNodeView'))
    assert [v[1] for v in heads]==[0,1,1,0,0]
    assert byname(t,'AppFileMessageCellView') and byname(t,'AppRecordMessageCellView')
    t=max(confirm,key=lambda x:len(byname(x,'SharePreConfirmContentContainerView')))
    preview=byname(t,'SharePreConfirmContentContainerView')[0][0]
    assert any(p==preview and r[2:]==(104,102) for _,(p,_,r,h) in byname(t,'UIImageView'))
    editor=byname(t,'MMGrowTextView')[0][0]
    for name in ('MMTextView','UIImageView'):
        assert any(p==editor for _,(p,_,r,h) in byname(t,name))
    t=max(select,key=lambda x:len(byname(x,'SessionSelectPageSheetSearchPanelView')))
    panel=byname(t,'SessionSelectPageSheetSearchPanelView')[0][0]
    assert byname(t,'SearchPanelTextField')[0][1][0]==panel and t[panel][2][2:]==(408,40)
    table=byname(t,'SessionSelectPageSheetTableView')[0][0]
    assert t[t[table][0]][1]=='SessionSelectView'
    assert byname(t,'MMPageSheetNavigationBar') and byname(t,'RecentForwardScrollView')
    assert len(byname(t,'SessionSelectListCell'))>=7
    print('3 exports matched: 3+1+1, file, nested record, preview, grow editor, search, recent and sessions')
