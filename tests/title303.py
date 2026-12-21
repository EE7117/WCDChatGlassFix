"""Regression guards. Optional: four 302 nav reports in order, then one chat report."""
from pathlib import Path
import re
import sys

root = Path(__file__).resolve().parents[1]
main = (root/'Tweak.m').read_text()
titles = (root/'WCDTitle288.inc').read_text()
route = (root/'WCDTitleRoute303.inc').read_text()
card = (root/'WCDContact299.inc').read_text()

assert 'titleInstall303();' in main
for token in ('WCCustomNavigationBar','MMPageSheetNavigationBar','MMUINavigationBar',
              'messageOwnMethod613(cls,sel)','@encode(CGPoint)','!titleQueryBar303',
              'titleMenu303(','UIContextMenuInteraction.class','titleVisible288(',
              'titleInside288(','titleOwnsPoint303(','titleOverlap303++','p.clipsToBounds',
              'titleQueryBar303=NULL','receiver hitTest:local withEvent:event'):
    assert token in route, token
assert route.count('prior)(bar,sel,point,event)') == 1
assert route.index('prior)(bar,sel,point,event)') < route.index('return titleResolve303(bar,point,event,hit)')
for token in ('UIWindow.class', 'sendActions', 'sendEvent:', 'dispatch_after(', 'addGestureRecognizer:',
              'addTarget:', 'NSTimer', 'CADisplayLink', '[bar hitTest:', '[hit hitTest:'):
    assert token not in route, token
assert 'UIControl.class' in route and 'UIScrollView.class' in route
assert 'titleRetainsTouch303(anchor)' in titles and 'titleMenuProvider' in titles
assert 'setHighlighted:pressed' in titles and 'nativeBacking246(' in titles
assert 'titleNarrowDirect303++' in titles and 'titleControlDown303++' in titles
assert 'title303 routed=' in main and 'contact303 detached=' in main
start = main.index('static void messageGlassInstall608(void){')
install = main[start:main.index('messageInstallFooterColor613(footer)', start)]
for token in ('ShareCardMessageCellView', 'messageObserveRowWindow624(card,cellClass)',
              'messageObserveLayout612(card,cellClass,@selector(layoutSubviews),NO)',
              'messageObserveLayout612(card,cellClass,@selector(didMoveToWindow),NO)'):
    assert token in install, token
for token in ('!cell.window&&!earlyCard', 'earlyCard=kind==WCGMessageContact299',
              'role==WCGMessageContact299&&entering','!card&&!messagePayment613(kind)',
              '!card&&objc_getAssociatedObject(cell,&MessageGlassKey608)'):
    assert token in main, token
for token in ('contactFooter299(v)', 'messageAwayFromAvatar608', 'if(!verified)return nil',
              'messageWholePaint610(f,body)', 'YYAsyncImageView', 'ShareCardMessageCellView'):
    assert token in card, token
print('PASS title303 native routing and contact entry guards')
if len(sys.argv)>1:
    assert len(sys.argv)==6
    pages=['BaseMsgContentViewController','NewContactsViewController','FindFriendEntry',
           'AddContactToChatRoomViewController']
    for path,page,w,h in zip(sys.argv[1:5],pages,[51,125,124,93],[38,38,38,36]):
        log=Path(path).read_text()
        assert page in log and 'title290 bar=0 local=1 caption=0' in log
        assert 'WCCustomNavigationBar rect=' in log and 'MMTitleView rect=' in log
        assert re.search(r'WCDTitleSurface289 rect=.*?bounds=\{\{0, 0\}, \{'+str(w)+', '+str(h)+r'\}\}', log)
    log=Path(sys.argv[5]).read_text()
    assert 'contact299 cards=1 rows=1' in log
    probe=log.split('messageProbe610 row=ShareCardMessageCellView')[1].splitlines()
    assert 'backed=1' in probe[0] and '275, 89' in probe[1] and '280, 89' in probe[2]
    print('PASS 302 input fixtures only: four title geometries and one personal card')
