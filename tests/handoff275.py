"""275 refresh gates, tap vs dwell, and retained native submenu across scene changes."""
from pathlib import Path
from tempfile import TemporaryDirectory
import subprocess, sys, re
root=Path(__file__).resolve().parents[1]
def read(name):return (root/name).read_text()
main=read('Tweak.m')
loc=read('WCDPlusLocation259.inc')
screen=read('WCDPlusScreen253.inc')
tap=read('WCDPlusTap275.inc')
bind=read('WCDPlusNative252.inc')
glyph=read('WCDProfileGlyph273.inc')
motion=read('WCDProfileMotion275.inc')
refresh=read('WCDProfileRefresh274.inc')
assert 'WCDGlass117 0.5.276 diagnostic' in main
assert 'profileGlyph275 armed=' in main and 'location275 taps=' in read('WCDAttachment249.inc')
assert 'profileWatch275(state,page)' in read('WCDBarButtons242.inc')
for token in ['state.glyphFirst276=pair.firstObject','state.glyphSecond276=pair.lastObject',
              'CACurrentMediaTime()+.15','live.glyphBusy276=YES','epoch!=live.transitionEpoch',
              'live.nav.topViewController!=current','live.bar.topItem!=item',
              'NSProcessInfoThermalStateSerious','profileStop275(live)']:
    assert token in refresh,token
for token in ['UIUpdateLink','beforeCATransactionCommit','glyphLink275','layoutIfNeeded','setNeedsLayout','addSubview:', 'CADisplayLink','removeAllAnimations',
              'setSharesBackground:', 'emptyBackgroundSet513(', 'dispatch_after(', 'snapshotView']:
    assert token not in glyph+refresh+motion,token
assert 'if(!bit||(bits&bit)' in motion and 'children.count>2' in motion
assert 'layer!=plate.layer' in glyph and 'a.depth!=b.depth' in glyph
assert 'control.highlighted||control.tracking' in glyph
assert 'fades[0].kind!=fades[1].kind' in glyph
assert 'CAKeyframeAnimation.class' in motion and 'CASpringAnimation.class' in glyph

# Read-only observation within the existing sendEvent boundary. UIKit retains
# the real release, submenu, accessibility and selection.
entry=main.index('if(inspect)@try{plusLocationEvent275(window,touch);')
end=main.index('if(observe184&&',entry)
assert main[entry:end].count('prior)(window,sel,event);')==1
for token in ('touch==screen.contact275','row==screen.pressedRow275','touch.phase!=UITouchPhaseEnded',
              'UITouchTypeDirect','UIAccessibilityIsVoiceOverRunning()','UIAccessibilityIsReduceMotionEnabled()',
              'plusOrigin275(screen,row)','plusPlay275(tap,back,back,row,row,tap.arrival274)',
              'top.superview!=page.superview','top.superview!=[screen activeMenu274]','enter.removedOnCompletion=YES'):
    assert token in tap,token
assert not re.search(r'\.(?:alpha|hidden|frame|bounds|transform|opacity)\s*=(?!=)',tap)
adoption=loc.split('if(adopting){',1)[1].split('return tap;',1)[0]
assert 'tap.awaiting275=NO' in adoption and 'plusLease259' in adoption
assert 'plusPlay275(' not in adoption and 'finish]' not in adoption
assert 'parents.count==1' in loc and 'tap.tapRow275==source' in loc
assert 'delay.integerValue==400' in screen and '[screen.provisional275 finish]' in screen
assert 'if(!self.paused275||self.retired||note.object!=self.base.windowScene)' in bind
suspend=bind.split('- (void)invalidate:(NSNotification *)note{',1)[1].split('- (void)activate275:',1)[0]
assert suspend.index('self.paused275=YES')<suspend.index('[screen.handoff syncBackdrop]')<suspend.index('plusEndLocation259(self)')
assert 'screen.generation==self.generation&&[screen attached275]' in suspend
assert 'return !self.retired&&!self.paused275&&self.generation==generation' in bind
assert '[screen active]&&[screen attached275]' in bind and 'plusHeader259(list,self.locationName)==header' in screen
assert 'UISceneDidDisconnectNotification' in bind and 'UISceneDidActivateNotification' in bind
assert 'plusLost275++;' in bind and '[self invalidate:note]' in bind

def func(source,fn):
    a=source.index('static BOOL '+fn+'(')
    return source[a:source.index('\n}',a)+2]+'\n'
c='#include <assert.h>\n#include <math.h>\n#include <stdbool.h>\n#define BOOL bool\n#define YES true\n#define NO false\n'
c+=func(glyph,'profileRange273')+func(motion,'profileCurve275')+func(tap,'plusShortTap275')
c+=r'''
int main(void){
    double x[129]={0},y[129]={0},b[129]={0};
    for(int n=2;n<=128;n++){
        for(int i=0;i<n;i++){
            x[i]=i/(n-1.0);y[i]=x[i]-1;b[i]=12*(1-x[i]);
        }
        assert(profileCurve275(x,n,.265,0,0));
        assert(profileCurve275(y,n,.265,0,1));
        assert(profileCurve275(b,n,.265,1,0));
        assert(!profileCurve275(x,n,.265,0,1));
        assert(!profileCurve275(b,n,.265,0,0));
        assert(!profileCurve275(x,n,.7,0,0));
        x[n/2]=NAN;
        assert(!profileCurve275(x,n,.265,0,0));
    }
    double bounce[]={0,.7,.5,1};
    assert(!profileCurve275(bounce,4,.22,0,0));
    assert(!profileCurve275(bounce,0,.22,0,0));
    assert(!profileCurve275(x,129,.25,0,0));
    for(int ms=0;ms<=500;ms++)for(int dx=-15;dx<=15;dx++)for(int dy=-15;dy<=15;dy++)
        assert(plusShortTap275(ms/1000.0,dx,dy)==(ms<=320&&dx*dx+dy*dy<=100));
    assert(!plusShortTap275(-.1,0,0));
    assert(!plusShortTap275(.1,NAN,0));
}
'''
with TemporaryDirectory() as tmp:
    exe=Path(tmp)/'tap'
    subprocess.run(['cc','-std=c11','-Wall','-Werror','-x','c','-','-lm','-o',exe],input=c,text=True,check=True)
    subprocess.run([exe],check=True)
print('PASS sampled curves of 2..128 points, 481461 tap samples, menu adoption, scene and refresh scope')
if len(sys.argv)>1:
    menu,profile,chat,back=[Path(x).read_text() for x in sys.argv[1:]]
    for log in menu,profile,chat,back:assert log.startswith('WCDGlass117 0.5.274 diagnostic')
    assert 'refresh=18 checks=15 pairs=0 blur=0' in profile and 'probes=48 verified=4' in profile
    assert 'location274 direct=12' in chat and 'location274 direct=25' in menu
    assert 'location260 collapsed=28 restored=28' in back
    def visibility(log):
        return re.findall(r'(?m)^\d+ parent=200 depth=4 _UIContextMenuListView rect=.*?hidden=(\d)',log)
    assert visibility(menu)==['1','0'] and visibility(back)==['0','0']
    assert '_UIContextMenuSubmenuTitleView rect=' in back
    print('PASS supplied 274 UI traces: outgoing page hidden while open, visible after background return')
