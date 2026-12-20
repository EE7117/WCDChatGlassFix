"""276 crash exclusion, refresh ownership, paired motion and historical crash evidence.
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
assert 'WCDGlass117 0.5.277 diagnostic' in main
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
# The tap-specific clock has been retired; the shared curve is tested in location277.
assert 'plusTapExit276' not in s+tap and 'plusRevealTime276' not in s+tap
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
c+='''
int main(void){
    for(unsigned k=0;k<=3;k++)for(unsigned j=0;j<=3;j++)
    for(unsigned a=0;a<8;a++)for(unsigned b=0;b<8;b++){
        assert(profileTwin276(k,a,.25,2,j,b,.25,2.010)==((k&1)&&k==j&&a==b));
        assert(!profileTwin276(k,a,.25,2,j,b,.25,2.05));
        assert(!profileTwin276(k,a,.25,2,j,b,.30,2));
        assert(!profileTwin276(k,a,.25,2,j,b,NAN,2));
    }

}
'''
with TemporaryDirectory() as tmp:
    exe=Path(tmp)/'continuity'
    subprocess.run(['cc','-std=c11','-Wall','-Werror','-x','c','-','-lm','-o',exe],input=c,text=True,check=True)
    subprocess.run([exe],check=True)

print('PASS 276 scoped refresh, crash exclusion and 1024 animation pairs')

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
