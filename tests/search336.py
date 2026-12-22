"""Run the production geometry and lifetime policies. Optional UI-only diagnostics."""
from pathlib import Path
import re,os,subprocess,tempfile,sys

root=Path(__file__).resolve().parents[1]
def read(name):return (root/name).read_text()
main=read('Tweak.m')
source=read('WCDDirectory336.inc')
menu=read('WCDMultiForward310.inc')
base=read('WCDSearchBase336.inc')
field=read('WCDSearchFields336.inc')
pad=read('WCDEnvelopePad336.inc')

def extract(s,name):
    start=re.search(r'^static \w+ '+name+r'\([^;\n]+\)\s*\{',s,re.M).start()
    return s[start:s.index('\n}',start)+2]+'\n'

for check in ('directorySide285(items,YES)','directoryNavHeld639(page)','touch.phase!=UITouchPhaseEnded',
              'navBar.topItem!=page.navigationItem','menu.directory336=YES','mfFind312(menu,0)',
              'old.buttons&&old.sheet&&!old.sheet.hidden'):
    assert check in source,check
assert 'if(!directory)return mfRole310(title)' in menu
assert '个人信息与权限管理' in menu and 'directory?buttons.count!=2:buttons.count!=3' in menu
assert 'mode==MFPrivacy336&&now.firstObject==self.buttons.firstObject' in menu
assert 'self.cancelOnly311=YES;self.choice=MFUnknown310' in menu
assert menu.count('sendActionsForControlEvents:')==1
assert 'if(headerOnly)categoryHeader336(page,root,bar);' in main
assert 'if(!owner){\n        if(historyRebind336(search,search.searchBar))return;' in main
assert 'if(live&&live.searchBar==bar&&historyRebind336(live,bar))return;' in main
assert 'settle(context.isCancelled)' in main and 'historyRebind336(search,leavingBar)' in main
for token in ('搜索设置项名称','state.lockField336=YES','roomSearchFieldSync545','historyCancelSync313',
              'work.state==state','readerSearchActionSync334','UITextFieldTextDidEndEditingNotification'):
    assert token in field
for token in ('@"MMUIView"','@"UIVisualEffectView"','suppress(blur,state.muted)','sharedPageBase586',
              'blur.contentView.subviews.count','restoreSources(_muted)','rgb176(0x191919)'):
    assert token in base
for token in ('field.isFirstResponder','field.secureTextEntry','field.inputView','wcgGlassStyle548(YES)',
              'glass.userInteractionEnabled=NO','G_wallet_red','slots!=0xffff','UIAccessibilityIsReduceTransparencyEnabled'):
    assert token in pad
for bad in ('sendActions','addTarget:', 'setTitle:', 'CADisplayLink','NSTimer','keyboardWindow',
            'inputView=', 'field.text', 'key.title', 'secureTextEntry=', 'reloadInputViews','hitTest:',
            'UIWindow alloc','evaluateJavaScript','drawViewHierarchy','snapshotViewAfterScreenUpdates'):
    assert bad not in source+base+pad+field,bad

code=r"""
#include <math.h>
#include <stdbool.h>
#include <assert.h>
typedef double CGFloat;
typedef bool BOOL;
typedef struct{CGFloat x,y;} CGPoint;
typedef struct{CGFloat width,height;} CGSize;
typedef struct{CGPoint origin;CGSize size;} CGRect;
#define CGRectMake(x,y,w,h) ((CGRect){{x,y},{w,h}})
#define CGRectGetMinX(v) ((v).origin.x)
#define CGRectGetMinY(v) ((v).origin.y)
#define CGRectGetMidX(v) ((v).origin.x+(v).size.width/2)
#define CGRectGetMidY(v) ((v).origin.y+(v).size.height/2)
#define CGRectGetMaxX(v) ((v).origin.x+(v).size.width)
#define CGRectGetMaxY(v) ((v).origin.y+(v).size.height)
#define MAX fmax
#define MIN fmin
#define CGRectNull CGRectMake(INFINITY,INFINITY,0,0)
"""
for src,names in ((main,['goodRect']),(menu,['directoryAnchor336']),(field,['holdHistory336']),
                  (base,['headerFrame336','headerNeutral336']),(pad,['amountFieldFrame336','padFrame336','padSlot336'])):
    for name in names:code+=extract(src,name)
code+=r"""
int main(void){
    CGRect screen=CGRectMake(0,0,440,956),safe=CGRectMake(0,62,440,860);
    for(int i=0;i<64;i++){
        assert(holdHistory336(i&1,i&2,i&4,i&8,i&16,i&32)==((i&15)==15&&(i&48)));
    }
    for(int origin=-100;origin<=100;origin+=5){
        CGRect base=CGRectMake(origin,origin,440,956);
        CGRect r=directoryAnchor336(CGRectMake(372+origin,62+origin,48,44),base,screen,safe);
        assert(CGRectGetMidX(r)==396&&CGRectGetMidY(r)==84);
    }
    assert(!goodRect(directoryAnchor336(CGRectMake(0,0,48,44),screen,screen,safe)));
    assert(!goodRect(directoryAnchor336(CGRectMake(350,690,48,44),screen,screen,safe)));
    assert(!goodRect(directoryAnchor336(CGRectMake(350,62,48,44),screen,CGRectMake(0,0,320,600),safe)));
    assert(!goodRect(directoryAnchor336(CGRectMake(NAN,62,48,44),screen,screen,safe)));
    assert(headerFrame336(CGRectMake(0,0,440,210.667),screen,210.667));
    assert(headerFrame336(CGRectMake(0,0,440,112.333),screen,112.333));
    assert(!headerFrame336(screen,screen,112.333));
    assert(!headerFrame336(CGRectMake(8,0,424,210.667),screen,210.667));
    assert(headerNeutral336(.137,.137,.145,1,1)&&headerNeutral336(.95,.96,.98,1,0));
    assert(!headerNeutral336(.07,.8,.33,1,1)&&!headerNeutral336(.1,.1,.1,.1,1));
    CGRect row=CGRectMake(0,0,408,56);
    assert(amountFieldFrame336(CGRectMake(93,0,299,56),row));
    assert(!amountFieldFrame336(CGRectMake(276,0,92,56),row));
    for(int w=320;w<=520;w+=4){
        CGSize pad={w,266};double step=(w-8)/4.;
        assert(padFrame336(pad,w)&&!padFrame336(pad,w+20));
        unsigned result=0;
        for(int i=0;i<4;i++)for(int j=0;j<4;j++){
            if((i>1&&j==3)||(i==3&&j==1))continue;
            int tall=i==1&&j==3,wide=i==3&&j==0;
            CGRect key=CGRectMake(8+step*j,8+56*i,step*(1+wide)-8,tall?160:48);
            unsigned bits=padSlot336(key,pad);
            assert(bits&&!(result&bits));result|=bits;
        }
        assert(result==65535);
        assert(!padSlot336(CGRectMake(0,0,w,266),pad));
        assert(!padSlot336(CGRectMake(0,0,40,30),pad));
    }
}
"""
with tempfile.TemporaryDirectory() as d:
    exe=Path(d)/'search336'
    subprocess.run([os.environ.get("CC","cc"),'-std=c11','-Wall','-Werror','-x','c','-','-lm','-o',str(exe)],input=code,text=True,check=True)
    subprocess.run([str(exe)],check=True)
for f in sys.argv[1:]:
    data=Path(f).read_text()
    if 'chatClass=MyFavoritesViewController ' in data:
        assert ' FavSearchBar rect=' in data and ' FavSearchTopFilterView rect=' in data
        assert re.search(r'\b(\d+) parent=\d+ depth=\d+ MMUIView rect=\{\{0, 0\}, \{440, 210\.66.*\n\d+ parent=\1 depth=\d+ UIVisualEffectView rect=\{\{0, 0\}, \{440, 210\.66',data)
    elif 'chatClass=WCRedEnvelopesMakeRedEnvelopesViewController ' in data:
        assert ' WCUITextField rect={{109, 246}, {299, 56}}' in data
        assert ' _UIRemoteKeyboardPlaceholderView rect={{0, 690}, {440, 266}}' in data
    else: raise AssertionError('unrecognized layout')
print('PASS 336 directory, interactive return, header palette, red-envelope grid and optional layouts')
