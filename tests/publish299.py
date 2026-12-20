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
for guard in ('_retired||_sent', '_sent=YES', 'publishLive299', 'isWithin(b,_panel)', 'publishLabel299(b)', 'b.window!=_window'):
    assert send.index(guard)<send.index('sendActionsForControlEvents:')
assert 'UIControlEventTouchUpInside' not in tiles
assert 'wcdPublishMenu299(' in tiles and 'view.layer.mask==old.lastObject' in tiles
assert 'v.layer.mask==saved.lastObject' in tiles
assert 'WCGMessageContact299+1' in main and 'surface.kind>WCGMessageContact299' in main
assert 'contactFooter299(v)' in card and 'wcdContact299(' in card
assert 'messageAwayFromAvatar608' in card and 'contactNodes299(root,nodes,5' in card
assert 'contactInk299 removeFromSuperlayer' in press and 'wcdInside299(' in press
assert 'inspect||WCD184Held.contactInk299' in main and 'ink.masksToBounds=YES' in press
for token in ('addGestureRecognizer:', 'method_setImplementation','hitTest:', 'removeAllAnimations','CADisplayLink'):
    assert token not in card+tiles+press
print('PASS original action ownership, lifecycle and contact-press isolation')
