"""276 crash exclusion, refresh ownership, paired motion and tap clock.
Optional: 275 menu trace, LoadControl log and llvm-objdump --macho -d of its dylib.
"""
from pathlib import Path
from tempfile import TemporaryDirectory
import re, subprocess, sys

root=Path(__file__).resolve().parents[1]
def read(name):return (root/name).read_text()
main=read('Tweak.m')
q=read('WCDProfileRefresh274.inc')
g=read('WCDProfileGlyph273.inc')
m=read('WCDProfileMotion275.inc')
s=read('WCDPlusLocation259.inc')
tap=read('WCDPlusTap275.inc')
flow=read('.github/workflows/build.yml')
assert 'WCDGlass117 0.5.276 diagnostic' in main
for key in ('UIUpdateLink','setRequiresContinuousUpdates:','glyphLink275','beforeCATransactionCommit'):
    assert key not in main+q+g+m+read('WCDBarButtons242.inc') and key in flow
assert q.count('dispatch_async(')==1
assert 'profileForeground273(' not in main and q.count('profileForeground273(')==1
assert q.index('dispatch_async(')<q.index('transitionCoordinator')<q.index('profileForeground273(')
assert q.index('epoch!=live.transitionEpoch')<q.index('live.glyphPending274=nil;')
for guard in ('live.bar.window!=window','live.nav.topViewController!=current',
              'live.bar.topItem!=item','live.transitioning||visualBarLayout518',
              'live.glyphBusy276=YES','@finally{live.glyphBusy276=NO;}'):
    assert guard in q
assert 'state.glyphFirst276==pair.firstObject&&state.glyphSecond276==pair.lastObject' in g
assert main.count('profileStop275(state);')==2
assert 'if(renewal&&!profileMatch276(fades[0],fades[1]))' in g
assert 'extra[i].count>=4' in g and 'if(!found)return;' in g
assert 'tap.foldEnd=tap.arrival274+plusTapExit276' in tap
assert 'enter.beginTime=[top.layer convertTime:start fromLayer:nil]' in tap
assert 'enter.fillMode=kCAFillModeBackwards;enter.removedOnCompletion=YES' in tap
assert 'enter.duration=plusTapRise276' in tap and 'plusRevealTime276(tap.arrival274,' in tap
assert 'fade.duration=effect.direct276?plusTapExit276:plusExitDuration273' in s
assert 'if(effect.direct276)' in s and 'out.duration=plusTapFold276;' in s
adopt=s.split('if(adopting){',1)[1].split('return tap;',1)[0]
assert 'tap.revealPage275==front.superview' in adopt
assert 'removeAnimationForKey:plusReveal275' in adopt and 'tap.revealPage275=nil' in adopt
assert adopt.index('tap.awaiting275=NO')<adopt.index('plusLease259')<adopt.index('observed>=tap.foldEnd')<adopt.index('[tap syncBackdrop]')
assert s.index('self.backs=nil;')<s.index('removeAnimationForKey:plusExit274')
assert 'if(!NSThread.isMainThread||!self.backs)return;' in s

def function(t,name):
    start=t.index(name)
    return t[start:t.index('\n}',start)+2]+'\n'
c='''#include <assert.h>
#include <math.h>
typedef int BOOL;
typedef double CFTimeInterval;
enum { WCDAlpha275=1 };
'''
c+=function(g,'static BOOL profilePaired273(')+function(g,'static BOOL profileTwin276(')
c+=s[s.index('static const CFTimeInterval plusTapExit276'):s.index('static double plusStartClock274')]
c+='''
int main(void){
    for(unsigned k=0;k<=3;k++)for(unsigned j=0;j<=3;j++)
    for(unsigned a=0;a<8;a++)for(unsigned b=0;b<8;b++){
        assert(profileTwin276(k,a,.25,2,j,b,.25,2.010)==((k&1)&&k==j&&a==b));
        assert(!profileTwin276(k,a,.25,2,j,b,.25,2.05));
        assert(!profileTwin276(k,a,.25,2,j,b,.30,2));
        assert(!profileTwin276(k,a,.25,2,j,b,NAN,2));
    }
    assert(plusTapEnter276>0 && plusTapEnter276<plusTapExit276);
    assert(plusTapExit276<plusTapEnter276+plusTapRise276);
    assert(plusTapFold276>=plusTapExit276 && plusTapFold276<=.10);
    assert(plusTapExit276<.064);
    assert(!plusRevealTime276(0,1)&&!plusRevealTime276(NAN,1)&&!plusRevealTime276(1,NAN));
    for(int i=-10;i<2000;i++){
        double now=10+i*.0001;
        double start=plusRevealTime276(10,now);
        if(now<10||now>=10+plusTapEnter276+plusTapRise276)assert(!start);
        else assert(fabs(start-(10+plusTapEnter276))<1e-8);
    }
}
'''
with TemporaryDirectory() as tmp:
    exe=Path(tmp)/'continuity'
    subprocess.run(['cc','-std=c11','-Wall','-Werror','-x','c','-','-lm','-o',exe],input=c,text=True,check=True)
    subprocess.run([exe],check=True)

# Approximate the additive curves at 60/120 Hz, varying the frame phase.
# This is not a measurement of live UIKit or its backdrop compositor.
def duration(name):
    return float(re.search(name+'=([.0-9]+);',s)[1])
def ease(time,a,b,c,d):
    def value(t,p,q):return 3*p*t*(1-t)**2+3*q*t*t*(1-t)+t**3
    lo,hi=0.,1.
    for _ in range(24):
        x=(lo+hi)*.5
        if value(x,a,c)<time:lo=x
        else:hi=x
    return value(x,b,d)
enter,rise,fade,fold=map(duration,('plusTapEnter276','plusTapRise276','plusTapExit276','plusTapFold276'))
curve=list(map(float,re.search(r'out.timingFunction=.*?functionWithControlPoints:([.0-9 :]+)\];',s.split('if(effect.direct276){')[1])[1].replace(':',' ').split()))
for hz in (60,120):
    for phase in range(20):
        for n in range(13):
            t=(n+phase/20)/hz
            old=1-ease(t/fade,0,0,.58,1)
            new=ease((t-enter)/rise,0,0,.58,1)
            assert old+new>.19
            if new>.01:
                # Longest distance from the first row to the lower edge
                # with 275's 272pt parent and 166pt destination.
                scale=1-(1-.066)*ease(t/fold,*curve)
                assert 29+243*scale<166
            if new>.65:assert old<.001
print('PASS 276 scoped refresh, 1024 animation pairs, 2010 attachment times, 60/120 Hz curve model')

if len(sys.argv)>1:
    menu,crash,asm=(Path(p).read_text() for p in sys.argv[1:])
    assert menu.startswith('WCDGlass117 0.5.275 diagnostic')
    assert 'location275 taps=4 adopted=4 aborted=0 reveals=4' in menu and 'hideMs=75.8' in menu
    assert 'signal=SIGTRAP' in crash and 'culprit=WCDGlass117-0.5.275-50580653717-1' in crash
    slides=set()
    frames=re.findall(r'^\d+ +WCDGlass117.*? (0x[0-9a-f]+) (\w+) \+ (\d+)',crash,re.M)
    assert [row[1] for row in frames]==['nativeReveal264','prepareDeclared265','nativeStage265','barLayout']
    target='setRequiresContinuousUpdates:'
    for addr,name,offset in frames:
        symbol=int(re.search(r'^_'+name+r':\n +([0-9a-f]+):',asm,re.M)[1],16)
        resume=symbol+int(offset)
        slides.add(int(addr,16)-resume)
        call=re.search(f'^ +{resume-4:x}:.*',asm,re.M)[0]
        assert target in call,call
        target=name
    assert len(slides)==1
    print('PASS 275 trace and four call sites checked against the exact arm64 release')
