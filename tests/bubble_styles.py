"""Exercise selection skin suppression, file and music cards and split bubble geometry."""
from pathlib import Path
import subprocess, tempfile
root = Path(__file__).resolve().parents[1]
main=(root/'Tweak.m').read_text()
press=(root/'WCDBubblePress.inc').read_text()
def function(text, signature):
    i=text.index('static '+signature)
    return text[i:text.index('\n}',i)+2]

window=function(main,'void messageInstallMediaTouch615(')
assert 'if(mediaWindowInstalled193)return;' in window and 'mediaWindowInstalled193=YES' in window
assert window.count('prior)(window,sel,event);')==2 and 'prior)(window,sel,event);\n            return;' in window
assert 'messageInstallMediaTouch615();' not in function(main,'void messageGlassInstall608(')
assert main.count('messageInstallMediaTouch615();')==1 and 'cell.editing' in press
for token in ('addGestureRecognizer:', 'removeAllAnimations', 'CADisplayLink', 'NSTimer', 'sendActionsForControlEvents:',
              'method_setImplementation', 'setUserInteractionEnabled:', 'setDelegate:', 'hitTest:', 'NSValue valueWithNonretainedObject'):
    assert token not in press,token
assert 'messageWholePaint610(' in press and 'messagePayment613(s.kind)' in press
assert 'if(_blank&&_layer.mask==_blank)' in press
assert 'removeObserver:self' in press and 'WCD184Held=nil;' in press
assert 'WCD184ReleaseSurface(item);' in main and 'WCD184EndBubble();' in function(main,'void chatWillDisappear(')
assert 'WCD184Slice(candidate.rect,root.bounds)' in main and 'WCD184Slice(frame,row)' in main
assert 'WCD184Slice(body.frame,root.bounds)' in main
assert 'last.tint!=slice.tint' in main
assert 'AppTingMessageCellView' in function(main,'WCGMessagePlateKind608 messageKindForName661(')
audio=function(main,'WCGMessageCandidate608 *WCD184Audio(')
assert 'TingSharedAudioView' in audio and 'TingSharePlayButton' in audio and 'messageWholePaint610' in audio
assert 'c.footer=fill' in audio and 'c.plate=plate' in audio and 'UIEdgeInsetsZero' in audio
assert 'candidates.firstObject.plate!=held.paints.firstObject.view' in main
assert 'WCD184BubbleEvent(window,touch)' in main and 'WCD184BubbleCheck(window,touch)' in main

program = r"""
#include <math.h>
#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
typedef bool BOOL;
#define YES true
#define NO false
typedef double CGFloat;
typedef struct {double x,y;} CGPoint;
typedef struct {double width,height;} CGSize;
typedef struct {CGPoint origin;CGSize size;} CGRect;
#define CGRectGetMinX(r) ((r).origin.x)
#define CGRectGetMinY(r) ((r).origin.y)
#define CGRectGetMaxX(r) ((r).origin.x+(r).size.width)
#define CGRectGetMaxY(r) ((r).origin.y+(r).size.height)
#define CGRectGetMidX(r) ((r).origin.x+(r).size.width*.5)
#define MIN fmin
#define MAX fmax
#define R(x,y,w,h) ((CGRect){{x,y},{w,h}})
#define CGRectMake R
""" + '\n'.join(function(main,s) for s in (
    'BOOL goodRect(CGRect r) {','BOOL messageWholePaint610(', 'BOOL messageIncomingSide614(',
    'BOOL WCD184Slice(', 'BOOL messageRunAligned610(', 'BOOL messageRunSeam610(')) + r"""
int main(void){
    for(int side=0;side<2;side++){
        double x=side?99:66;
        CGRect f=R(x,20,275,86.3333), row=R(0,0,440,119);
        CGRect image=R(x-(side?0:5),20,280,86.3333);
        assert(messageWholePaint610(image,f));
        assert(messageIncomingSide614(f,image,row)==!side);
        assert(!messageWholePaint610(R(277,36,54,54),f));
        CGRect music=R(x,20,275,88);
        assert(messageWholePaint610(R(x,20,275,88),music));
        assert(messageWholePaint610(R(x-(side?0:5),20,280,88),music));
        assert(!messageWholePaint610(R(x+6,26,76,76),music));
        assert(!messageWholePaint610(R(x+239,52,24,24),music));
    }
    // Real first slice, repeated interior slices and a short final piece.
    for(int side=0;side<2;side++){
        double x=side?145:66;
        CGRect a=R(x,20,229,98), r=R(0,0,440,118);
        assert(WCD184Slice(a,r));
        for(int i=0;i<6;i++){
            double y=CGRectGetMaxY(r);
            CGRect rr=R(0,y,440,i==5?44:88),b=R(x,y,229,i==5?32:88);
            assert(WCD184Slice(b,rr));
            assert(messageRunSeam610(a,r,b,rr));
            assert(!messageRunSeam610(a,r,R(x+6,y,229,88),rr));
            assert(!messageRunSeam610(a,r,R(x,y+5,229,88),rr));
            assert(!messageRunSeam610(a,r,R(x,y,218,88),rr));
            r=rr;a=b;
        }
    }
    assert(!WCD184Slice(R(66,20,229,42),R(0,0,440,74)));
    assert(!WCD184Slice(R(66,0,44,42),R(0,0,440,42)));
    assert(WCD184Slice(R(66,20,302,98),R(0,0,440,118)));
    printf("PASS both bubble sides, file/audio shapes, narrow split messages and independent rows.\n");
}
"""
with tempfile.TemporaryDirectory() as d:
    exe=Path(d)/'run'
    subprocess.run(['cc','-Wall','-Wextra','-Werror','-std=c11','-x','c','-','-lm','-o',str(exe)],input=program,text=True,check=True)
    subprocess.run([str(exe)],check=True)
