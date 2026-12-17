"""Local regression tests. Optional arguments: five UI exports, in upload order."""
import re
import subprocess
import sys
import tempfile
from pathlib import Path

root=Path(__file__).resolve().parents[1]
main=(root/'Tweak.m').read_text()
forward=(root/'WCDForward212.inc').read_text()
link=(root/'WCDLinkPopover217.inc').read_text()
music=(root/'WCDMusic216.inc').read_text()

def fn(text,sig):
    i=text.index('static '+sig)
    return text[i:text.index('\n}',i)+2]

# The live implementation, including the old message geometry envelope.
src=r'''
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include "WCDForwardRules212.h"
typedef double CGFloat;
typedef int BOOL;
typedef struct {double x,y;} CGPoint;
typedef struct {double width,height;} CGSize;
typedef struct {CGPoint origin; CGSize size;} CGRect;
#define CGRectMake(x,y,w,h) ((CGRect){{x,y},{w,h}})
#define CGRectGetMinX(a) ((a).origin.x)
#define CGRectGetMinY(a) ((a).origin.y)
#define CGRectGetMaxX(a) (CGRectGetMinX(a)+(a).size.width)
#define CGRectGetMaxY(a) (CGRectGetMinY(a)+(a).size.height)
#define CGRectGetMidX(a) (CGRectGetMinX(a)+(a).size.width/2)
#define CGRectGetMidY(a) (CGRectGetMinY(a)+(a).size.height/2)
#define CGRectInset(a,x1,y1) CGRectMake((a).origin.x+(x1),(a).origin.y+(y1),(a).size.width-2*(x1),(a).size.height-2*(y1))
#define CGRectContainsRect(a,b) (CGRectGetMinX(a)<=CGRectGetMinX(b)&&CGRectGetMinY(a)<=CGRectGetMinY(b)&&CGRectGetMaxX(a)>=CGRectGetMaxX(b)&&CGRectGetMaxY(a)>=CGRectGetMaxY(b))
#define MAX fmax
#define MIN fmin
#define NO 0
#define YES 1
typedef int WCGMessagePlateKind608;
enum { WCGMessageText608=1,WCGMessageTranscript608,WCGMessageQuote608,
    WCGMessageMini608,WCGMessageLocation608,WCGMessageFile608,
    WCGMessageRedPacket609,WCGMessageTransfer609,WCGMessagePicture609,WCGMessageVideo609,WCGMessageSticker609,
    WCGMessageVoice610,WCGMessageRecord610,WCGMessageArticle610,WCGMessageVoIP615,WCGMessageAudio184 };
static CGRect CGRectIntersection(CGRect a,CGRect b){
    double x=fmax(a.origin.x,b.origin.x),y=fmax(a.origin.y,b.origin.y);
    return CGRectMake(x,y,fmin(CGRectGetMaxX(a),CGRectGetMaxX(b))-x,fmin(CGRectGetMaxY(a),CGRectGetMaxY(b))-y);
}
static int messagePayment613(int k){return k==WCGMessageRedPacket609||k==WCGMessageTransfer609;}
'''
for text,signatures in (
    (main,('BOOL goodRect(', 'BOOL messageBounds608(', 'BOOL messageTextChromeBounds611(', 'BOOL messageWholePaint610(')),
    (music,('double musicChannel216(', 'double musicLight216(', 'int musicNeedsInk216(')),
    (music,('BOOL musicFill217(',)),
    (link,('int linkAnchor217(',))):
    for signature in signatures:
        src+='\n'+fn(text,signature)+'\n'
src+=r'''
int main(void){
    double light=musicLight216(233./255,248./255,1);
    double dark=musicLight216(41./255,70./255,95./255);
    assert(musicNeedsInk216(light,1,1,1,1));
    assert(musicNeedsInk216(light,1,1,1,.66));
    assert(!musicNeedsInk216(light,0,0,0,1));
    assert(!musicNeedsInk216(dark,1,1,1,1));
    assert(musicNeedsInk216(dark,.02,.02,.02,1));
    assert(!musicNeedsInk216(light,0,.8,.3,1));
    assert(!musicNeedsInk216(light,1,1,1,0));
    // Article wrapper overflows the row by exactly 10 pt, by design.
    CGRect row=CGRectMake(0,0,440,281), body=CGRectMake(66,20,165,271);
    assert(messageTextChromeBounds611(body,row,WCGMessageArticle610));
    assert(messageWholePaint610(CGRectMake(61,20,170,271),body));
    assert(!messageWholePaint610(CGRectMake(72,26,153,204),body));
    assert(!messageTextChromeBounds611(CGRectMake(66,20,165,276),row,WCGMessageArticle610));
    assert(messageTextChromeBounds611(CGRectMake(66,20,275,88),CGRectMake(0,0,440,144),WCGMessageAudio184));
    assert(!messageWholePaint610(CGRectMake(72,26,76,76),CGRectMake(66,20,275,88)));
    for(int h=74;h<=177;h++){
        assert(recordInner216(275,h,360,h));
        assert(recordInner216(280,h,360,h));
        assert(!recordInner216(48,48,360,h));
        assert(!recordInner216(360,19,360,h));
    }
    assert(recordTailMatches216(0,49,440,902,440,49,956));
    assert(!recordTailMatches216(0,10,440,902,440,49,956));
    assert(!recordTailMatches216(0,49,440,10,440,49,956));
    assert(!recordTailMatches216(0,49,15,3,440,49,956));
    long prev=-1;
    for(long i=0;i<16;i++){
        prev=forwardStart212(i,i!=0,prev);
        assert(prev==(i<7?0:i<14?7:14));
    }
    assert(forwardStart212(16,0,14)==16);
    assert(musicFill217(CGRectMake(66,20,275,88),CGRectMake(66,20,275,88)));
    assert(!musicFill217(CGRectMake(72,26,76,76),CGRectMake(66,20,275,88)));
    assert(!musicFill217(CGRectMake(305,52,24,24),CGRectMake(66,20,275,88)));
    assert(!musicFill217(CGRectMake(61,20,280,88),CGRectMake(66,20,275,88)));
    CGRect portrait=CGRectMake(0,171,440,659),a;
    // The native transcript splits this example across two cell fragments.
    for(int i=0;i<2;i++){
        assert(linkAnchor217(portrait,CGRectMake(66,322,303,152),(CGPoint){156,i?456:364},120,&a)==1);
        assert(a.size.height==152&&a.origin.y==322&&a.origin.x<=156&&CGRectGetMaxX(a)>=156);
    }
    // 217 device: 440x956, table insets 108/126. Both gaps fit.
    // Previous first-fit would put the menu above with just 189pt to spare.
    CGRect logArea=CGRectMake(0,108,440,722);
    CGRect observed=CGRectMake(341,297,32,42);
    assert(linkAnchor217(logArea,observed,(CGPoint){357,318},120,&a)==1);
    assert(a.origin.y==297 && CGRectGetMaxY(a)==339);
    assert(linkAnchor217(logArea,CGRectMake(25,580,122,42),(CGPoint){98,604},120,&a)==-1);
    assert(linkAnchor217(CGRectMake(0,108,440,360),observed,(CGPoint){357,318},120,&a)==-1);
    assert(linkAnchor217(logArea,CGRectMake(55,448,204,42),(CGPoint){124,463},120,&a)==-1);
    assert(linkAnchor217(portrait,CGRectMake(66,174,150,42),(CGPoint){99,193},120,&a)==1);
    assert(linkAnchor217(portrait,CGRectMake(90,780,240,52),(CGPoint){235,805},120,&a)==-1);
    assert(!linkAnchor217(portrait,CGRectMake(66,980,204,44),(CGPoint){100,990},120,&a));
    assert(!linkAnchor217(portrait,body,(CGPoint){NAN,221},120,&a));
    assert(!linkAnchor217(portrait,body,(CGPoint){110,210},0,&a));
    int n=0;
    for(int w=320;w<=768;w+=8)for(int h=48;h<=80;h+=2){
        for(int safe=0;safe<=40;safe+=4)for(int r=0;r<7;r++){
            CGRect area=CGRectMake(0,64,w,380+safe);
            CGRect bubble=CGRectMake(24,64+r*54,w-48,h);
            CGPoint pt={w*.5,bubble.origin.y+24};
            int side=linkAnchor217(area,bubble,pt,120,&a);
            assert(side&&CGRectContainsRect(area,a)&&CGRectContainsRect(bubble,a));
            assert(CGRectGetMinX(a)<=pt.x&&CGRectGetMaxX(a)>=pt.x);
            assert(side<0?CGRectGetMinY(a)-64>=148:CGRectGetMaxY(area)-CGRectGetMaxY(a)>=148);
            double before=CGRectGetMinY(a)-CGRectGetMinY(area);
            double after=CGRectGetMaxY(area)-CGRectGetMaxY(a);
            if(before>=148&&after>=148&&before!=after)assert((side>0)==(after>before));
            n++;
        }
    }
    assert(linkAnchor217(portrait,CGRectMake(30,15,350,904),(CGPoint){185,580},120,&a)==-1);
    assert(a.size.height==2&&CGRectGetMidY(a)==580);
    printf("contrast, share article, tail, nested groups, %d link layouts passed\n",n);
}
'''
with tempfile.TemporaryDirectory(dir='/tmp') as tmp:
    exe=str(Path(tmp)/'check')
    subprocess.run(['cc','-std=c11','-O2','-I',str(root),'-x','c','-','-lm','-o',exe],input=src,text=True,check=True)
    subprocess.run([exe],check=True)

assert 'BizAppImageContentMessageCellView' in fn(main,'WCGMessagePlateKind608 messageKindForName661(')
assert 'NSClassFromString(@"BizAppImageContentMessageCellView")' in main
assert 'musicRestore216(item)' in main and 'musicSync217(surface,candidate,cell)' in main and 'musicApply216(item,candidate)' in music
assert 'NSForegroundColorAttributeName' in music and 'label.attributedText==self.after' in music
assert 'TingSharePlayButton' in main and '[v isDescendantOfView:audio]' in main
assert 'AppStandardContentExternalLoadImageContainerView' in fn(main,'NSArray<UIView *> *messageCardArtwork610(')
assert 'BOOL settings=settingsChromePage598(page)||forwardPage212(page)' in fn(main,'NSString *globalApplyItem544(')
assert 'forwardPage212(page)' in fn(main,'NSUInteger globalFingerprint544(')
assert 'recordResting216(rows[i])' in forward and 'WCHoverBackgroundView' in forward
assert 'v.layer.opacity=0' not in fn(forward,'void forwardCards212(')
assert 'AppNoteMessageCellView' in forward and 'forwardInner216(s,wanted,box,kind)' in forward
assert 'recordTail216(table)' in forward and '[group.plates addObject:tail]' in forward
assert 'callEvent652(button)' in link and 'linkCommands217(panel' in main and 'linkFrames216' not in link
assert 'callObserve652(window)' in fn(main,'void clearSheetLayout554(')
assert '用safari打开' in link and '用微信浏览器打开' in link and '取消' in link
for token in ('sendActionsForControlEvents','addGestureRecognizer','addTarget:','openURL','dispatch_after',
              'NSTimer','presentViewController','setContentOffset:', 'layoutIfNeeded','method_setImplementation'):
    assert token not in music+link,token
print('narrow routing, restoration, lifecycle and native actions checked')

# Parse only structure. Do not serialize text, images or identifiers.
def tree(snapshot):
    nodes={}
    for line in snapshot.splitlines():
        m=re.match(r'(\d+) parent=(\d+) depth=\d+ (\S+) rect=\{\{(.*?)\}\} .*?hidden=(\d).*? bg=([\d.]+)',line)
        if not m:continue
        i,parent,name,rect,h,bg=m.groups()
        if int(i)==1 and nodes:break
        xywh=tuple(round(float(v)) for v in re.findall(r'-?\d+(?:\.\d+)?',rect))
        nodes[int(i)]=(int(parent),name,xywh,int(h),float(bg))
    return nodes
def record(snapshot,expected):
    nodes=tree(snapshot)
    def kids(i):
        return [(k,name,r,h,bg) for k,(p,name,r,h,bg) in nodes.items() if p==i]
    table=next(i for i,v in nodes.items() if v[1]=='MMTableView')
    visible=sorted([(r[1],i) for i,name,r,h,bg in kids(table) if name=='MMTableViewCell' and r[-1]>0])
    assert len(visible)==sum(expected)
    runs=[]
    for y,k in visible:
        children=kids(k)
        plate,_,frame,_,bg=next(v for v in children if v[1]=='UIImageView')
        assert bg==1 and frame==nodes[k][2] and len(kids(plate))==1
        assert kids(plate)[0][1:3]==('WCHoverBackgroundView',frame)
        content=next(i for i,name,*_ in children if name=='UITableViewCellContentView')
        node=next(i for i,name,*_ in kids(content) if name.endswith('NodeView'))
        hidden=next(h for i,name,r,h,_ in kids(node) if name=='MMHeadImageView')
        if not hidden or not runs or runs[-1]==7:runs.append(0)
        runs[-1]+=1
    assert runs==expected
    assert any(name=='UIView' and r[2:]==(440,49) and
               any(b==1 and q[2:]==(440,902) and q[1]==r[1]+49 for _,_,q,_,b in kids(i))
               for i,name,r,h,bg in kids(table))
    assert sum(1 for _,name,r,*_ in nodes.values() if name=='WCGlassEffectView' and r[2]==424)==len(expected)
    assert sum(1 for _,name,r,*_ in nodes.values() if name=='MMBarItemCustomView' and r[2:]==(48,44))==2
    print('export: confirmed resting plates',len(visible),'groups',runs,'and full-width footer')
if len(sys.argv)>1:
    audio,sheet,nested,article,outer=[Path(p).read_text() for p in sys.argv[1:]]
    assert 'bubble184 audio=1/1' in audio and 'class=TingSharedAudioView' in audio
    assert audio.count('class=MMUILabel frame={{156,')>=2 and 'class=TingSharePlayButton' in audio
    assert re.search(r'row=BizAppImageContentMessageCellView .*backed=0',article)
    assert 'class=AppStandardContentExternalLoadImageContainerView' in article
    assert 'class=YYAsyncImageView frame={{61, 20}, {170, 271}}' in article
    assert re.search(r'^right item=.*result=unverified-shared-backing',nested,re.M)
    assert 'AppFileMessageCellView' in outer and 'AppNoteMessageCellView' in nested
    assert all('AppRecordMessageCellView' in t for t in [outer,nested])
    record(outer,[3,1,1])
    record(nested,[4])
    print('live sheet in export:',bool(re.search(r'^WINDOW \d+ WCActionSheet ',sheet,re.M)))
