"""Tap vs dwell and retained native submenu across scene changes.
Optional 274 diagnostics in order: menu, chat, background return.
"""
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
assert 'WCDGlass117 0.5.314 diagnostic' in main
assert 'location275 taps=' in read('WCDAttachment249.inc')

# Read-only observation within the existing sendEvent boundary. UIKit retains
# the real release, submenu, accessibility and selection.
entry=main.index('if(inspect)@try{plusLocationEvent275(window,touch);')
end=main.index('if(observe184&&',entry)
assert main[entry:end].count('prior)(window,sel,event);')==1
for token in ('touch==screen.contact275','row==screen.pressedRow275','touch.phase!=UITouchPhaseEnded',
              'UITouchTypeDirect','UIAccessibilityIsVoiceOverRunning()','UIAccessibilityIsReduceMotionEnabled()',
              'plusOrigin275(screen,row)','screen.releasedRow277=row;', 'screen.releasedAt277=CACurrentMediaTime()'):
    assert token in tap,token
assert not re.search(r'\.(?:alpha|hidden|frame|bounds|transform|opacity)\s*=(?!=)',tap)
assert 'plusPlay275(' not in tap and 'addAnimation:' not in tap and 'schedule]' not in tap
assert 'plusLease259' in loc and 'provisional275' not in loc+screen+tap
assert 'if(self.handoff.backs)return;' in screen and 'plusStart259(source,header,front,parents)' in screen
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
c+=func(tap,'plusShortTap275')
c+=r'''
int main(void){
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
print('PASS 481461 tap samples, read-only tap diagnostics and scene ownership')
if len(sys.argv)>1:
    # Older invocations pass an extra trace after the menu.
    assert len(sys.argv) in (4,5)
    menu,chat,back=(Path(x).read_text() for x in (sys.argv[1],*sys.argv[-2:]))
    for log in menu,chat,back:assert log.startswith('WCDGlass117 0.5.274 diagnostic')
    assert 'location274 direct=12' in chat and 'location274 direct=25' in menu
    assert 'location260 collapsed=28 restored=28' in back
    def visibility(log):
        return re.findall(r'(?m)^\d+ parent=200 depth=4 _UIContextMenuListView rect=.*?hidden=(\d)',log)
    assert visibility(menu)==['1','0'] and visibility(back)==['0','0']
    assert '_UIContextMenuSubmenuTitleView rect=' in back
    print('PASS supplied 274 UI traces: outgoing page hidden while open, visible after background return')
