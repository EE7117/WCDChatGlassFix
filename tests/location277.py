"""One native-title transition for a short tap and a hover.
Optional arguments: the two 276 diagnostics, then the two 60 Hz recordings
(hover first). Only aggregate frame metrics are read; no media is saved.
"""
from pathlib import Path
from tempfile import TemporaryDirectory
import subprocess, sys, re
root=Path(__file__).resolve().parents[1]
def read(name):return (root/name).read_text()
tap=read('WCDPlusTap275.inc')
screen=read('WCDPlusScreen253.inc')
loc=read('WCDPlusLocation259.inc')
report=read('WCDAttachment249.inc')
workflow=read('.github/workflows/build.yml')
assert 'WCDGlass117 0.5.314 diagnostic' in read('Tweak.m')
assert 'location277 shared=' in report and 'location277 shared=' in workflow
for removed in ('WCD.location275.firstFrame','provisional275','direct276','plusFirstFrame275',
                'plusTapExit276','plusTapFold276','plusRevealTime276','awaiting275','tapRow275'):
    assert removed not in loc+tap+screen,removed
for token in ('CAAnimation','plusPlay275','plusStart259','syncBackdrop','addAnimation:',
              'dispatch_', 'schedule]', 'sendAction:', 'removeAnimation', 'layoutIfNeeded'):
    assert token not in tap,token
assert screen.count('plusStart259(')==1 and screen.count('[self startLocation277:')==2
assert loc.count('plusPlay275(')==3 and 'plusContract261(page,source,header)' in loc
assert not any(k in loc for k in ('releasedRow277','releasedAt277','touch.phase','UITouch','plusTap'))
entry=screen.split('- (void)startLocation277:',1)[1].split('\n}',1)[0]
assert entry.index('plusStart259(')<entry.index('self.handoff=effect')<entry.index('self.releasedRow277')
assert 'if(self.handoff.backs)return;' in entry and 'screen.handoff!=live' in entry
assert entry.count('dispatch_after(')==1 and 'screen.revision' not in entry
assert 'if([screen active]&&[screen attached275])' in entry and 'live.concealed.count' in entry
assert 'plusStartClock274(began,observed)' in loc and 'effect.arrival274=now;' in loc
assert 'out.duration=plusCollapseDuration261' in loc and 'fade.duration=plusExitDuration273;' in loc
assert 'plusCollapseDuration261=.20;' in loc and 'plusExitDuration273=.075;' in loc
assert 'functionWithControlPoints:.34 :0 :.26 :1' in loc
assert 'plusChild253(back,@"UIVisualEffectView")' in loc and '[self conceal:back];' in loc
guard=loc.split('- (void)guardFold277:',2)[2].split('\n}',1)[0]
for k in ('self.backs.count!=1','now>=self.foldEnd','page==top','back.superview!=page',
          'back.window!=top.window','![source isDescendantOfView:back]', 'back.clipsToBounds',
          'objc_getAssociatedObject(page.layer,&plusMotion261)!=self',
          'objc_getAssociatedObject(back.layer,&plusMotion261)','page.layer.presentationLayer',
          'UIAccessibilityIsReduceMotionEnabled()', 'UIAccessibilityIsVoiceOverRunning()',
          'plusContract261(back,source,self.header)', 'key:plusOut259 at:self.arrival274'):
    assert k in guard,k
assert guard.index('[self play:fold')<guard.index('[page.layer removeAnimationForKey:plusOut259]')
assert not any(k in guard for k in ('[top.layer','[self.front','layer.mask','layoutIfNeeded','snapshot'))
assert 'objc_getAssociatedObject(layer,&plusMotion261)!=self' in loc

def function(start):
    a=loc.index(start)
    return loc[a:loc.index('\n}',a)+2]+'\n'
c='''#include <assert.h>
#include <math.h>
typedef int BOOL;
typedef double CFTimeInterval;
'''
c+=re.search(r'static const CFTimeInterval plusExitDuration273=.*?;',loc)[0]+'\n'
c+=function('static BOOL plusStalled277')+function('static double plusStartClock274')
c+='''
int main(void) {
    double invalid[]={NAN,INFINITY,-INFINITY};
    for(int i=0;i<3;i++){
        double v=invalid[i];
        assert(!plusStalled277(v,.02,.97,.97,1));
        assert(!plusStalled277(.044,v,.97,.97,1));
        assert(!plusStalled277(.044,.02,v,.97,1));
        assert(!plusStalled277(.044,.02,.97,v,1));
        assert(!plusStalled277(.044,.02,.97,.97,v));
    }
    for(int p=0;p<=2000;p++){
        double age=p/10000.;
        // Tap and dwell have the same title clock, even with an arbitrarily
        // early release, a late label or a missed native attachment time.
        double start=plusStartClock274(9,9+age);
        assert(start==9 && plusStartClock274(0,9+age)==9+age);
        assert(plusStalled277(age,.016,.97,.97,1)==(age>=1./30 && age<.075));
        assert(!plusStalled277(age,.010,.97,.97,1));
        assert(!plusStalled277(age,.016,.78,.78,1));
        assert(!plusStalled277(age,.016,.97,.97,.35));
        assert(!plusStalled277(age,.016,.95,1,1));
        assert(!plusStalled277(age,.016,1.1,1.1,1));
    }
}
'''
with TemporaryDirectory() as tmp:
    exe=Path(tmp)/'location'
    subprocess.run(['cc','-std=c11','-Wall','-Werror','-x','c','-','-lm','-o',exe],input=c,text=True,check=True)
    subprocess.run([exe],check=True)

# Model the outgoing additive curve at 60 and 120 Hz, including frame phase.
# The measured 97% background scale must not trigger fallback for a normal
# dwell fold, and neither gesture may postpone the deadline on reattachment.
def ease(t,ax,ay,bx,by):
    def point(u,a,b):return 3*a*u*(1-u)**2+3*b*u*u*(1-u)+u**3
    lo,hi=0,1
    for _ in range(24):
        u=(lo+hi)*.5
        if point(u,ax,bx)<t:lo=u
        else:hi=u
    return point(u,ay,by)
for hz in (60,120):
    for phase in range(20):
        for n in range(14):
            age=(n+phase/20)/hz
            x=1-(1-.066)*ease(age/.2,.34,0,.26,1)
            opacity=1-ease(age/.075,0,0,.58,1)
            if age>=1/30:assert x<.94 and opacity<.85
            if age>=.075:assert opacity<.001
print('PASS one native title clock, 2001 delays, 60/120 Hz fold, conditional wrapper transfer and cleanup')
if len(sys.argv)>1:
    a,b=(Path(f).read_text() for f in sys.argv[1:3])
    assert all(t.startswith('WCDGlass117 0.5.276 diagnostic') for t in (a,b))
    assert 'location275 taps=6 adopted=6 aborted=0 reveals=6' in a
    assert 'location275 taps=9 adopted=9 aborted=0 reveals=9' in b
    assert 'directHideMs=58.8' in b and 'location260 collapsed=12 restored=12' in b
    print('PASS 276 supplied menu counters')
if len(sys.argv)>3:
    import numpy as np
    for path,frame,expect in zip(sys.argv[3:],(110,57),(4,12)):
        # Compare the band below the native 166pt submenu against its
        # fully clear appearance; no text recognition or disk captures.
        data=subprocess.check_output(['ffmpeg','-v','error','-i',path,'-vf',
            'fps=60,crop=478:270:610:2480,format=gray','-f','rawvideo','-'])
        clip=np.frombuffer(data,dtype=np.uint8).reshape(-1,270,478)[frame:frame+17].astype(float)
        delta=np.abs(clip-clip[-1]).mean(axis=(1,2))
        clear=int(np.flatnonzero(delta<5)[0])
        assert abs(clear-expect)<=1,(clear,expect)
        print('276 lower band clears after',clear,'frames')
