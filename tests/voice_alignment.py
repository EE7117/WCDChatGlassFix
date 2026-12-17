"""Check voice alignment on both sides as the waiting panel grows into text."""
from pathlib import Path
import subprocess
import tempfile

s=(Path(__file__).resolve().parents[1] / "Tweak.m").read_text()
def fn(name):
    start=s.index("static BOOL "+name+"(")
    return s[start:s.index("\n}", start)+2]
prefix=r"""
#include <math.h>
#include <stdbool.h>
#include <stdio.h>
#include <assert.h>
typedef double CGFloat;
typedef bool BOOL;
#define YES true
#define NO false
typedef struct {struct {double x,y;} origin;struct {double width,height;} size;} CGRect;
static CGRect make(double x,double y,double w,double h){return (CGRect){{x,y},{w,h}};}
static BOOL goodRect(CGRect a){return a.size.width>0 && a.size.height>0;}
static CGFloat CGRectGetMinX(CGRect a){return a.origin.x;}
static CGFloat CGRectGetMinY(CGRect a){return a.origin.y;}
static CGFloat CGRectGetMaxX(CGRect a){return a.origin.x+a.size.width;}
static CGFloat CGRectGetMaxY(CGRect a){return a.origin.y+a.size.height;}
static CGFloat CGRectGetMidX(CGRect a){return a.origin.x+.5*a.size.width;}
static CGRect CGRectInset(CGRect a,double x,double y){return make(a.origin.x+x,a.origin.y+y,a.size.width-2*x,a.size.height-2*y);}
static BOOL CGRectContainsRect(CGRect a,CGRect b){return CGRectGetMinX(a)<=CGRectGetMinX(b)&&CGRectGetMinY(a)<=CGRectGetMinY(b)&&CGRectGetMaxX(a)>=CGRectGetMaxX(b)&&CGRectGetMaxY(a)>=CGRectGetMaxY(b);}
"""
enum=s.split("typedef NS_ENUM(NSUInteger,WCGMessagePlateKind608){")[1].split("};")[0]
body=prefix+"typedef enum {"+enum+"} WCGMessagePlateKind608;\n"
for name in ("messagePayment613","messageBounds608","messageTextChromeBounds611","messageWholePaint610","messageIncomingSide614","messageBelow608","voicePanelGeometry636"):
    body+=fn(name)+"\n"
body+=r"""
int main(void){
 unsigned passed=0;
 for(int incoming=0;incoming<2;incoming++)for(int length=80;length<=280;length+=4){
   CGRect wave=make(incoming?66:374-length,5,length,42);
   for(int tail=0;tail<=6;tail++){
     CGRect plate=make(wave.origin.x-(incoming?tail:0),5,length+tail,42);
     for(int words=0;words<4;words++){
        double w=words?words*100:49;
        CGRect part=make(incoming?66:374-w,51,w,words?42+22*words:42);
        CGRect row=make(0,0,440,CGRectGetMaxY(part)+4);
        assert(messageIncomingSide614(wave,plate,row)==incoming);
        assert(voicePanelGeometry636(wave,part,row,words>0));
        assert(messageIncomingSide614(part,(CGRect){0},row)==incoming);
        passed++;
     }
   }
 }
 printf("PASS %u alignment/geometry cases\n",passed);
}
"""
with tempfile.TemporaryDirectory() as tmp:
    binary = Path(tmp) / "voices"
    subprocess.run(["cc", "-std=c11", "-Wall", "-Werror", "-x", "c", "-", "-o", str(binary)],
                   input=body, text=True, check=True)
    subprocess.run([str(binary)], check=True)
