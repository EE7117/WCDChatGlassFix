"""Opening glass match and a single title clock. Optional inputs in order:
opening (253), closing (276), both 277 reports, quick clip, settled clip.
No recordings or view dumps are stored in the repository.
"""
from pathlib import Path
from tempfile import TemporaryDirectory
import re, subprocess, sys

root=Path(__file__).resolve().parents[1]
def read(name):return (root/name).read_text()
loc=read('WCDPlusLocation259.inc')
screen=read('WCDPlusScreen253.inc')
main=read('Tweak.m')
assert 'WCDGlass117 0.5.299 diagnostic' in main
assert all('location278 roots=' in read(p) for p in ('WCDAttachment249.inc','.github/workflows/build.yml'))
def function(text,name):
    start=text.index(name)
    return text[start:text.index('\n}',start)+2]+'\n'

# A normal menu without an opening surface continues through the original
# verified page. The new leaf is never a second owner of the fade deadline.
entry=function(screen,'- (void)startLocation277:')
assert entry.index('if(!effect)return;')<entry.index('self.handoff=effect')<entry.index('plusJoinOpening278(')
assert entry.index('plusJoinOpening278(')<entry.index('self.releasedRow277')
assert screen.count('plusJoinOpening278(')==1
join=function(loc,'static void plusJoinOpening278')
assert 'effect.backs.count!=1' in join and 'effect.foldEnd<=effect.arrival274' in join
assert 'objc_getAssociatedObject(page.layer,&plusMotion261)!=effect' in join
assert 'objc_getAssociatedObject(glass.layer,&plusMotion261)' in join
assert 'plusPlay275(effect,glass,NO,effect.source277,effect.header,effect.arrival274)' in join
assert 'plusPlay275(effect,page,back==origin,source,header,now)' in loc
play=function(loc,'static BOOL plusPlay275')
assert 'if(primary)out.delegate=effect;' in play and 'if(primary)fade.delegate=effect;' in play
assert 'at:now]' in play and 'CACurrentMediaTime' not in play
assert 'effect.arrival274=now;' in loc
assert 'objc_getAssociatedObject(layer,&plusMotion261)!=self' in loc
scope=loc[loc.index('static BOOL plusMorphFit278'):loc.index('static WCDPlusHandoff259 *plusStart259')]
for token in ('button.window!=base','base.subviews.count>64','depth<2','pair.count!=2','glass.window!=base',
              'peer.window!=base','if(match){plusMorphAmbiguous278++;return nil;}',
              'UIKit._UIMorphAnimationContainerView','UIKit.MagicMorphView','AnimationKit.MagicMorphLayer'):
    assert token in scope,token
for token in ('dispatch_', 'layoutIfNeeded','addSubview:', 'removeFromSuperview','removeAllAnimations',
              'peer.layer','root.layer','button.layer','CADisplayLink','UIUpdateLink','releasedAt277',
              'CACurrentMediaTime','plusTap','plusMenuMs278','[effect conceal:'):
    assert token not in scope,token
assert not re.search(r'\.(?:hidden|alpha|transform|opacity|frame|bounds)\s*=(?!=)',scope)

# Geometry observed on the device. The menu moves ~8pt at most while
# UIKit applies the 97% parent scale. Reject its 166pt child, a reverse
# transition, adjacent toolbars and unrelated glass at the other edge.
page=(169+1/3,650,250,272)
button=(368,884,48,48)
glass,peer=page,(362,872,12,12)
closed=((380.97,896.97,22.06,22.06),button)
if len(sys.argv)>1:
    def morph(log):
        bottom=Path(log).read_text().split('BOTTOM TREE\n',1)[1].split('bottomCount=',1)[0]
        nodes={}
        for n,parent,level,cls,rect in re.findall(r'(?m)^(\d+) parent=(\d+) depth=(\d+) (\S+) rect=(.*?) bounds=',bottom):
            nodes[int(n)]=int(parent),int(level),cls,tuple(map(float,re.findall(r'[-.\d]+',rect)))
        leaves=[k for k,v in nodes.items() if v[2]=='UIKit.MagicMorphView']
        assert len(leaves)==2 and bottom.count('layer AnimationKit.MagicMorphLayer ')==2
        paths=[]
        for k in leaves:
            path=[]
            for depth in range(7,0,-1):
                parent,level,cls,_=nodes[k]
                assert level==depth
                if depth in (1,4):assert cls=='UIKit._UIMorphAnimationContainerView'
                elif depth!=7:assert 'MorphAnimationContainerView' in cls and cls.endswith('TransformView')
                path.append(k)
                k=parent
            paths.append(path)
        assert paths[0][-3:]==paths[1][-3:] and paths[0][3]!=paths[1][3]
        return tuple(nodes[k][3] for k in leaves),nodes
    (glass,peer),tree=morph(sys.argv[1])
    page=next(v[3] for v in tree.values() if v[2]=='_UIContextMenuListView')
    button=max((v[3] for v in tree.values() if v[2]=='MMUIButton' and v[3][2:]==(48,48)),key=lambda r:r[0])
    closed,_=morph(sys.argv[2])
    print('PASS supplied opening and dismissal view hierarchies')

def rect(r):return 'R('+','.join(map(str,r))+')'
c=r'''
#include <math.h>
#include <assert.h>
typedef int BOOL;
typedef struct { struct {double x,y;} origin; struct {double width,height;} size; } CGRect;
#define NO 0
#define R(x,y,w,h) ((CGRect){{x,y},{w,h}})
#define CGRectGetMidX(r) ((r).origin.x+(r).size.width*.5)
#define CGRectGetMidY(r) ((r).origin.y+(r).size.height*.5)
#define MAX(a,b) fmax(a,b)
'''
c+=function(main,'static BOOL goodRect(CGRect r) {')+function(loc,'static BOOL plusMorphFit278')
c+='int main(void){\n'
for name,value in zip(('p','g','b','s','tiny','full'),(page,glass,button,peer,*closed)):
    c+='CGRect '+name+'='+rect(value)+';\n'
c+='''
    assert(plusMorphFit278(p,g,b,s));
    assert(!plusMorphFit278(p,tiny,b,full));
    assert(!plusMorphFit278(p,g,b,full));
    assert(!plusMorphFit278(p,tiny,b,s));
    assert(!plusMorphFit278(p,s,b,g));
    assert(!plusMorphFit278(p,g,R(24,884,48,48),s));
    assert(!plusMorphFit278(p,R(170,656,250,166),b,s));
    assert(!plusMorphFit278(p,R(10,650,250,272),b,s));
    for(int i=0;i<=300;i++){
        double k=1-i/10000.;
        CGRect parent=R(p.origin.x+250*(1-k),650+272*(1-k),250*k,272*k);
        assert(plusMorphFit278(parent,g,b,s));
        assert(plusMorphFit278(p,parent,b,s));
    }
    double bad[]={0,-1,NAN,INFINITY};
    for(int i=0;i<4;i++){
        CGRect invalid=g;invalid.size.width=bad[i];
        assert(!plusMorphFit278(invalid,g,b,s));
        assert(!plusMorphFit278(p,invalid,b,s));
        assert(!plusMorphFit278(p,g,invalid,s));
        assert(!plusMorphFit278(p,g,b,invalid));
    }
}
'''
with TemporaryDirectory() as tmp:
    exe=Path(tmp)/'match'
    subprocess.run(['cc','-std=c11','-Wall','-Werror','-x','c','-','-lm','-o',exe],input=c,text=True,check=True)
    subprocess.run([exe],check=True)
print('PASS shipping geometry, 602 scale checks, ownership, common clock and reverse transition rejection')

if len(sys.argv)>3:
    counts=[]
    for path in sys.argv[3:5]:
        report=Path(path).read_text()
        assert report.startswith('WCDGlass117 0.5.277 diagnostic')
        metrics=tuple(map(int,re.search(r'location277 shared=(\d+) tap=(\d+) other=6 guarded=0 interrupted=0',report).groups()))
        assert 'location260 collapsed=%d restored=%d'%(metrics[0],metrics[0]) in report
        counts.append(metrics)
    assert sorted(counts)==[(46,40),(47,41)]
    print('PASS 277 cumulative counters, no one-to-one assumption about export order')
if len(sys.argv)>5:
    import numpy as np
    for path,start,expected in zip(sys.argv[5:7],(35,118),(24,4)):
        data=subprocess.check_output(['ffmpeg','-v','error','-i',path,'-vf',
            'fps=60,crop=478:270:610:2480,format=gray','-f','rawvideo','-'])
        band=np.frombuffer(data,dtype=np.uint8).reshape(-1,270,478)[start:start+36].astype(float)
        diffs=np.abs(band-band[-1]).mean(axis=(1,2))
        clear=next(i for i in range(33) if max(diffs[i:i+3])<5)
        assert abs(clear-expected)<=1,(clear,expected)
        print('277 band below submenu clear after',clear,'frames at 60 Hz')
