"""Check guarded mounting, dispatch and restoration in the production sources."""
from pathlib import Path
import subprocess, tempfile
base = Path(__file__).resolve().parents[1]
main = (base / 'Tweak.m').read_text()
tiles = (base / 'WCDPublish299.inc').read_text()
card = (base / 'WCDContact299.inc').read_text()
press = (base / 'WCDBubblePress.inc').read_text()
with tempfile.TemporaryDirectory() as temp:
    exe = Path(temp) / 'cards'
    subprocess.run(['cc','-std=c11','-Wall','-Wextra','-Werror',str(base/'tests/publish299.c'),'-lm','-o',str(exe)], check=True)
    subprocess.run([exe], check=True)

assert main.index('if(publishPair299(') < main.index('WCGSettingsGroup530 *group=albumCard630(')
assert 'if(!hasTiles)state.publishTiles299=nil' in main
assert 'nativeSurface246(' in tiles and 'nativeBind246(t.glass,button)' in tiles
assert 'nativeBind246(_glass,nil)' in tiles and 'belowSubview:b]' in tiles
assert 'UIAlertControllerStyleActionSheet' in tiles and 'UIAlertActionStyleCancel' in tiles
assert 'hint.touch==touch' in tiles and 'hint.base.windowScene!=scene' in tiles
assert 'publishRelease299(sheet);' in main and 'presentationControllerDidDismiss:' in tiles
assert tiles.count('sendActionsForControlEvents:') == 1
send = tiles.split('- (void)send:',1)[1].split('- (void)finish:',1)[0]
matches = tiles.split('- (BOOL)matches300 {',1)[1].split('- (void)send:',1)[0]
for guard in ('publishLive299','publishScan300','now.buttons[i]!=','now.route!=WCDSystem300',
              'now.header!=_header','_window.windowScene!=_hint.base.windowScene'):
    assert guard in matches
for guard in ('_retired||_sent', '_sent=YES', '[self matches300]', 'isWithin(b,_panel)', 'b.window!=_window'):
    assert send.index(guard)<send.index('sendActionsForControlEvents:')
assert 'UIControlEventTouchUpInside' not in tiles
assert 'wcdPublishRoute300(' in tiles and 'view.layer.mask==old.lastObject' in tiles
assert 'hint.secret=tile.secret' in tiles and 'end.secret!=hint.secret' in tiles
assert 'label isDescendantOfView:buttons[j]' in tiles and 'CGRectContainsPoint(rects[j],mid)' in tiles
assert 'objc_getAssociatedObject(w,&PublishWindow300)!=hint' in tiles
assert 'publishRetry300(sheet,hint)' in tiles and 'active.updating' in tiles
assert 'nativeBind246(face,b)' in tiles and 'nativeBind246(face,nil)' in tiles
assert 'scan.route==WCDInPlace300' in tiles and 'WCDPrivate300' in tiles
assert 'publishStage300' in tiles and 'publish300 windows=' in tiles
with tempfile.TemporaryDirectory() as temp:
    exe = Path(temp) / 'publish'
    subprocess.run(['cc','-std=c11','-Wall','-Wextra','-Werror',str(base/'tests/publish300.c'),'-lm','-o',str(exe)], check=True)
    subprocess.run([exe], check=True)
assert 'v.layer.mask==saved.lastObject' in tiles
assert 'WCGMessageContact299+1' in main and 'surface.kind>WCGMessageContact299' in main
assert 'contactFooter299(v)' in card and 'wcdContact299(' in card
assert 'messageAwayFromAvatar608' in card and 'contactNodes299(root,nodes,5' in card
assert 'contactInk299 removeFromSuperlayer' in press and 'wcdInside299(' in press
assert 'inspect||WCD184Held.contactInk299' in main and 'ink.masksToBounds=YES' in press
for token in ('addGestureRecognizer:', 'method_setImplementation','hitTest:', 'removeAllAnimations','CADisplayLink'):
    assert token not in card+tiles+press
print('PASS original action ownership, lifecycle and contact-press isolation')

# Both teardown sites must preserve presentation through a temporary switch.
snapshot = main.split('static void clearSheetPrepareSnapshot557(UIWindowScene *scene){')[1].split('\n}',1)[0]
assert snapshot.index('if([publish park301])continue;') < snapshot.index('callRelease652(window)')
assert 'if(![publish defer301])publishRelease299(sheet);' in main
for args in ('nil,NO', 'n.object,NO', 'scene,YES'):
    assert main.count('publishScene301('+args+');') == 1
observe = tiles.split('static BOOL publishObserve299(UIWindow *sheet){')[1]
assert observe.index('[active defer301]') < observe.index('sheet.hidden||!active.panel')
life = tiles.split('- (BOOL)owned301 {')[1].split('- (void)send:',1)[0]
for guard in ('publishScan300(panel,_hint)', 'now.header!=_header', 'publishLive299(_hint)',
              'w.windowScene!=_scene301', '_host!=w.rootViewController', 'publishWake301(',
              'menu->_life301.epoch!=epoch', 'publishDecision301(', '[self present301:YES]'):
    assert guard in life
for action in ('sendActionsForControlEvents:', '[self send:', '[self finish:', 'dispatch_after('):
    assert action not in life
assert 'animated:!resuming' in tiles and 'weak.presentation301==presentation' in tiles
assert 'publishInvalidate301(&_life301)' in tiles and 'publish301 parked=' in tiles
print('PASS publish301 suspension guards, revalidation and no replay')
