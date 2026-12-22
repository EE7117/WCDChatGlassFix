"""Exercise actual non-secure red-envelope keyboard policies and optional UI-only traces."""
from pathlib import Path
import os, re, subprocess, sys, tempfile
root = Path(__file__).resolve().parents[1]
pad = (root/'WCDEnvelopePad336.inc').read_text()
main = (root/'Tweak.m').read_text()
for item in ('field.isFirstResponder','!field.secureTextEntry','field.window==root.window',
             'isWithin(field,root)','WCRedEnvelopesMakeRedEnvelopesViewController',
             'On176(G_wallet_red)','UIAccessibilityIsReduceTransparencyEnabled',
             'field.inputView?:field.inputViewController.viewIfLoaded','glass.userInteractionEnabled=NO',
             'wcgGlassStyle548(YES)','belowSubview:layers[first]','_glass.owner=nil',
             'if(note.object==_field)[self restore]','if(_action)return;',
             'if(record&&objc_getAssociatedObject(record.page,&AmountPadKey336)==record)',
             'if(step==PadReuse338','[self align];padReused338++'):
    assert item in pad, item
assert 'amountBind336(page,nil,nil)' in main and 'counts==1?count:nil' in main
for bad in ('field.text','button.title','sendActions','addTarget:', 'currentTitle',
            'reloadInputViews','UIRemoteKeyboard','UITextEffectsWindow','substitute',
            'setInputView:', 'setSecureTextEntry:', 'hitTest:', 'CADisplayLink', 'NSTimer',
            'dispatch_after', 'connectedScenes', 'sharedApplication.windows', 'method_setImplementation'):
    assert bad not in pad,bad
assert 'pad.window.windowScene' not in pad.split('@finally')[0]
c = r'''
#include <math.h>
#include <assert.h>
#include <stdbool.h>
typedef bool BOOL;
typedef double CGFloat;
typedef struct{double x,y;} CGPoint;
typedef struct{double width,height;} CGSize;
typedef struct{CGPoint origin;CGSize size;} CGRect;
#define NO false
#define YES true
#define CGRectMake(x,y,w,h) ((CGRect){{x,y},{w,h}})
#define CGRectGetMidX(v) ((v).origin.x+(v).size.width/2)
#define CGRectGetMidY(v) ((v).origin.y+(v).size.height/2)
#define CGRectGetMinX(v) ((v).origin.x)
#define CGRectGetMaxX(v) ((v).origin.x+(v).size.width)
#define CGRectGetMaxY(v) ((v).origin.y+(v).size.height)
'''
def function(s, name):
    start = re.search(r'^static \w+ '+name+r'\([^;\n]+\)\s*\{',s,re.M).start()
    return s[start:s.index('\n}',start)+2]+'\n'
c += function(main,'goodRect')
c += re.search(r'typedef enum \{ PadRelease338, .*? \} PadStep338;',pad).group()+'\n'
for name in ('amountFieldFrame336','countFieldFrame338','padFrame336','padSlot336','padGridValid338','padStep338'):
    c += function(pad,name)
c += r'''
int main(void){
    CGRect row=CGRectMake(0,0,408,56);
    CGRect amount=CGRectMake(93,0,299,56),count=CGRectMake(276,0,92,56);
    assert(amountFieldFrame336(amount,row)&&!countFieldFrame338(amount,row));
    assert(!amountFieldFrame336(count,row)&&countFieldFrame338(count,row));
    assert(!countFieldFrame338(CGRectMake(316,0,92,56),row));
    assert(!countFieldFrame338(CGRectMake(0,0,92,56),row));
    assert(!countFieldFrame338(CGRectMake(276,0,NAN,56),row));
    for(int w=320;w<=720;w++){
        CGSize pad={w,266};
        double step=(w-8)/4.;
        assert(padFrame336(pad,w)&&!padFrame336(pad,w-5));
        for(int mode=0; mode<3; mode++){
            unsigned bits=0,n=0;
            bool wide=false,tall=false;
            for(int y=0;y<4;y++)for(int x=0;x<4;x++){
                if((x==3&&y>=2)||(y==3&&(x==1||(x==2&&mode))))continue;
                int rows=(x==3&&y==1)?3:1, cols=(x==0&&y==3)?(mode==2?3:2):1;
                unsigned b=padSlot336(CGRectMake(8+step*x,8+56*y,cols*step-8,rows*56-8),pad);
                assert(b&&!(b&bits));bits|=b;wide|=b==0x7000;tall|=b==0x8880;n++;
            }
            assert(padGridValid338(bits,n,tall,wide,mode!=0));
            assert(padGridValid338(bits,n,tall,wide,false)==(mode==0));
            assert(!padGridValid338(bits,n,false,wide,true));
            assert(!padGridValid338(bits&~1u,n,tall,wide,true));
        }
    }
    assert(!padSlot336(CGRectMake(8,8,100,48),((CGSize){NAN,266})));
    assert(!padGridValid338(0xffff,16,false,false,false));
    for(int state=0;state<32;state++){
        bool active=state&1,present=state&2,same=state&4,sized=state&8,intact=state&16;
        PadStep338 step=padStep338(active,present,same,sized,intact);
        if(!active)assert(step==PadRelease338);
        else if(present&&sized)assert(step==(same&&intact?PadReuse338:PadBuild338));
        else assert(step==(same&&intact?PadWait338:PadRelease338));
    }
    for(int cycle=0;cycle<1000;cycle++){
        assert(padStep338(1,1,0,1,0)==PadBuild338);
        assert(padStep338(1,0,1,0,1)==PadWait338);
        assert(padStep338(1,1,1,0,1)==PadWait338);
        assert(padStep338(1,1,1,1,1)==PadReuse338);
        assert(padStep338(1,1,0,1,1)==PadBuild338);
        assert(padStep338(0,1,1,1,1)==PadRelease338);
    }
}
'''
with tempfile.TemporaryDirectory() as d:
    exe = str(Path(d)/'envelope338')
    subprocess.run([os.environ.get('CC','cc'),'-std=c11','-Wall','-Werror','-x','c','-','-lm','-o',exe],
                   input=c,text=True,check=True)
    subprocess.run([exe],check=True)
for path in sys.argv[1:]:
    trace=Path(path).read_text()
    assert 'chatClass=WCRedEnvelopesMakeRedEnvelopesViewController ' in trace
    assert 'WCUITextField rect={{292, 151}, {92, 56}}' in trace
    assert 'WCUITextField rect={{109, 246}, {299, 56}}' in trace
    assert '_UIRemoteKeyboardPlaceholderView rect={{0, 690}, {440, 266}}' in trace
    if trace.startswith('WCDGlass117 0.5.337 diagnostic'):
        assert 'amount336 pads=2 keys=24 unavailable=10 restored=2' in trace
        assert re.search(r'WCUITextField rect=\{\{109, 246\}.*(?:\n.*){0,12}\n\d+ parent=\d+ depth=\d+ UIFieldEditor rect=\{\{109, 246\}',trace)
print('PASS 338 amount/count, grid variants, transient layout, switching and release, device layouts',len(sys.argv)-1)
