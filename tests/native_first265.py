"""Exercise navigation staging and tab control sizes, optionally with five 264 traces."""
from pathlib import Path
import subprocess
import sys
import tempfile
import re

root = Path(__file__).resolve().parents[1]
main = (root/'Tweak.m').read_text()
early = (root/'WCDNativeEntry264.inc').read_text()
timeline = (root/'WCDNativeGlass239.inc').read_text()
assert 'WCDGlass117 0.5.276 diagnostic' in main
push = main.split('static void pushChat(UINavigationController *self,SEL cmd,UIViewController *vc,BOOL animated) {')[1].split('\n}')[0]
assert push.count('originalPushChat(') == 1
assert push.index('nativeStage265(self.navigationBar,self,vc,YES,NO)') < push.index('originalPushChat(') < push.index('undoStage265(')
assert 'prepared.count&&self.topViewController!=vc' in push
layout = main.split('static void barLayout(UINavigationBar *self, SEL cmd) {')[1].split('\n}')[0]
bound = layout.index('nativeStage265(self,owner,owner.topViewController,NO,YES)')
assert layout.index('visualBarLayout518||visualFinishing') < bound < layout.index('momentsNavSync587(') < layout.rindex('originalBarLayout(self,cmd);')
assert 'pendingButton265(self.topItem)' in layout
assert layout.index('arranging265=self;attachment265=NO;') < layout.rindex('originalBarLayout(self,cmd);') < layout.index('@finally{arranging265=nil;}') < layout.index('nativeStage265(self,nav,nav.topViewController,NO,YES)')
assert 'if(live&&live==arranging265)attachment265=YES;' in main
assert 'BOOL late265=attachment265||before265!=self.topItem;' in layout
assert 'if(late265&&nav&&sides176()&&nav.topViewController.navigationItem==self.topItem)' in layout
assert 'tab=right&&plusPage;' in early and 'mainPageKind(page)!=0' not in early
assert 'originalBackItemWindow(self,cmd);' in main and 'nativeArrival265(navForBar(live).topViewController)' in main
assert main.index('nativeArrival265(page);') < main.index('originalProfileWillAppear526(page,cmd,animated);')
assert 'if(!visualBarLayout518)nativeEntry264(bar,nav,page);\n    if(transition)' in main
assert 'if(objc_getAssociatedObject(item,&GlobalNavBackgroundClaim546))request&=~WCDHidden239;' in timeline
for token in ('!stackClaim265(entry,bar)', 'nativeBind246(r.glass,tabControl)', 'tabReserved265(page,item,record.host)',
              'if(compact&&tabReserved265(home,compact,host))compact=nil;', 'if(compactTab&&!compactBackingPaint633(layer))',
              'if(!control&&right&&cardKind(page))control=tabControl265', 'nativeReport265(state,page,bar,out)'):
    assert token in main, token
for token in ('bar.topItem==item','(!pushing&&!top)', 'host.window==bar.window','!isWithin(host,bar)',
              'if(attached&&!live)return NO','state.reconciling596||state.priming666','visualBarLayout518&&!boundary',
              'nativeReveal264(', 'globalDiscard544(state,entry)', 'state.repairs265++','current&&![items isEqualToArray:',
              'state.items.count+additions>16','!pendingButtonSide265(items)','if(!split&&!emptyBackgroundGet513(button))continue;',
              'control.tracking||control.highlighted','globalExternalBadge544','proof.foreign','proof.legacy!=1',
              'button.buttonGroup.barButtonItems.count>1','PlusCompactLease522Key','if(!repair)[prepared addObject:entry]',
              'NewContactsViewController','NewMainFrameViewController','NewMainFrameRightTopMenuBtn','MMBarButton',
              'tabControl265','!steadyMerged512','WCGAddressBookMoments587','item.customView.class==UIButton.class',
              'mm==1&&plain==items.count-1','nativeFirst265 staged=', 'timeline-system-265','tab-system-265'):
    assert token in early, token
for token in ('transitionCoordinator','animateWith','setNeedsLayout','layoutIfNeeded','emptyBackgroundSet513',
              'CADisplayLink','dispatch_','method_setImplementation','addTarget:', 'sendActions','hitTest:',
              '.transform=', 'addGestureRecognizer:','addSubview:','setCustomView:', 'page.view', 'UIImage'):
    assert token not in early, token

with tempfile.TemporaryDirectory() as tmp:
    exe=Path(tmp)/'first'
    subprocess.run(['cc','-std=c11','-O2','-Wall','-Wextra','-Werror','-I',str(root),'-x','c','-','-lm','-o',str(exe)],
                   check=True,text=True,input=r"""
#include <assert.h>
#include "WCDEntryPolicy264.h"
#include "WCDEntryPolicy265.h"
#include "WCDNativeGlass239.h"
int main(void){
    for(int m=0;m<256;m++){
        int current=m&1,staged=m&2,live=m&4,local=m&8,owned=m&16,hidden=m&32,conflict=m&64,press=m&128;
        unsigned plan=wcdFirst265(current,staged,live,local,owned,hidden,conflict,press);
        int permitted=live?(current&&local):(current||staged);
        if(!permitted||conflict)assert(plan==WCDWait265);
        else if(!hidden||press)assert(plan==(owned?WCDKeep265:WCDWait265));
        else assert(plan==(owned?WCDRepair265:WCDPrepare265));
    }
    assert(wcdExtent265(0,0,1)&&!wcdExtent265(0,0,0));
    assert(!wcdExtent265(NAN,44,1)&&!wcdExtent265(1000,44,1));
    assert(wcdExtent265(48,44,0));
    assert(wcdTab265(1,48,44,27,27)&&wcdTab265(0,48,44,32,32));
    assert(!wcdTab265(0,104,44,32,32)&&!wcdTab265(1,100,44,27,27));
    assert(!wcdTab265(1,48,44,0,0)&&!wcdTab265(0,48,44,32,20));
    assert(!wcdTab265(1,48,44,NAN,27));
    /* The former detached check misses both a wrapped item and an
       incoming item at the outer layout boundary. */
    assert(!wcdEarly264(1,0,0,0,0,0));
    assert(!wcdEarly264(1,0,0,1,1,0));
    assert(wcdFirst265(0,1,0,0,0,1,0,0)==WCDPrepare265);
    assert(wcdFirst265(1,0,1,1,0,1,0,0)==WCDPrepare265);
    for(int cycle=0;cycle<2000;cycle++){
        int owned=0,hidden=1,writes=0,repairs=0;
        for(int pass=0;pass<32;pass++){
            int attached=pass>0 && pass!=10;
            if(pass==7)hidden=1;
            int press=pass==7;
            unsigned plan=wcdFirst265(pass!=0,pass==0,attached,attached,owned,hidden,0,press);
            if(pass==7)assert(plan==WCDKeep265);
            if(plan==WCDPrepare265){writes++;owned=1;hidden=0;}
            if(plan==WCDRepair265){repairs++;hidden=0;}
            if(!press)assert(!hidden);
        }
        assert(owned&&writes==1&&repairs==1);
        WCDChanges239 shared=wcdChanges239(0,WCDHidden239|WCDSeparate239,WCDSeparate239);
        assert(shared.held==WCDSeparate239&&shared.show==WCDSeparate239);
        assert(wcdChanges239(shared.held,0,0).restore==WCDSeparate239);
    }
    return 0;
}
""")
    subprocess.run([str(exe)],check=True)
print('265: 256 entry states and 2000 lifecycle sequences passed, including initial attachment, re-hide, tracking and separate grouping ownership')

if len(sys.argv)>1:
    logs=[Path(path).read_text() for path in sys.argv[1:]]
    pages=['ContactInfoViewController','ContactSettingViewController','NewContactsViewController',
           'WCTimeLineViewController','NewMainFrameViewController']
    assert len(logs)==len(pages)
    for log,page in zip(logs,pages):
        assert log.startswith('WCDGlass117 0.5.264 diagnostic')
        assert 'nativeEntry264 detached=0 ' in log
        assert f'GLOBAL NAVIGATION GLASS enabled=1 page={page} ' in log
        assert 'bar=WCCustomNavigationBar supported=1' in log
        assert 'UIPlatformGlassInteractionView rect=' in log
    profile,child,contacts,moments,home=logs
    assert 'profileNative262 left=1 right=2 unhidden=3 interactive=3 backing=3 local=0 joined264=1' in profile
    assert 'profileNative262 left=1 right=0 unhidden=1 interactive=1 backing=1 local=0' in child
    assert 'UIPlatformGlassInteractionView rect={{316, 62}, {104, 44}}' in profile
    for log,host,inner,old in ((contacts,'MMBarItemCustomView','32','WCDNativeSurface246'),
                               (home,'NewMainFrameRightTopMenuBtn','27','WCGlassEffectView')):
        assert 'result=legacy-tab-plus' in log and 'leased=1 visible=1' in log
        parent=re.search(r'^(\d+) parent=\d+ depth=\d+ '+host+r' rect=\{\{372, 62\}, \{48, 44\}\}',log,re.M)[1]
        assert re.search('parent='+parent+r' depth=\d+ MMBarButton rect=.*bounds=\{\{0, 0\}, \{'+inner+', '+inner+r'\}\}',log)
        assert re.search('parent='+parent+r' depth=\d+ '+old+r' rect=.*tagOwned=1',log)
    assert 'host=NewMainFrameRightTopMenuBtn control=-' in home
    assert moments.count('result=moments-native-platter')==3
    assert 'right item=UIBarButtonItem host=UIButton control=UIButton' in moments
    assert 'right item=MMBarButtonItem host=MMBarItemCustomView control=MMBarButton' in moments
    assert re.search(r'UIPlatformGlassInteractionView rect=.*bounds=\{\{0, 0\}, \{100, 44\}\}',moments)
    print('264 logs: verified five controllers, 104pt joined profile pair, 100pt mixed Moments pair, 32pt Contacts and 27pt Home controls inside leased 48x44 hosts')
