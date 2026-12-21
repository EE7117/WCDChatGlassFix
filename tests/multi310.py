"""Selection menu invariants, optional local verification of the 309 source layout."""
import re
import sys
from pathlib import Path
from tempfile import TemporaryDirectory
from subprocess import run

root = Path(__file__).resolve().parents[1]
menu = (root / "WCDMultiForward310.inc").read_text()
bar = (root / "WCDMultiSelect307.inc").read_text()
src = (root / "Tweak.m").read_text()
assert "item.role==MultiForward307" in bar
for verb in ("addTarget:state", "removeTarget:self"):
    assert verb+" action:@selector(forward310:) forControlEvents:UIControlEventTouchUpInside" in bar
assert "if(multiForwardObserve310(sheet))return;" in src
assert "multiForwardPause310(scene,NO);" in src and "multiForwardPause310(scene,YES);" in src
assert "multiForwardClosed310(window);" in src
for token in ("ordered[role-1]", "callEvent652(b)", "buttons.count!=3", "now[0]==self.buttons[0]",
              "self.sheet.windowScene!=self.scene", "self.sent=YES", "if(old.buttons&&old.sheet&&!old.sheet.hidden){mfRepeat312++;return nil;}",
              "anchor.menu=[UIMenu", "anchor.showsMenuAsPrimaryAction=YES", "animator addCompletion:end",
              "view.accessibilityElementsHidden=[saved[2] boolValue]", "if([weak owned]&&!weak.opened&&!weak.sent&&weak.epoch311==epoch&&!weak.parked311)"):
    assert token in menu, token
assert menu.count('sendActionsForControlEvents:')==1
assert menu.index('self.sent=YES') < menu.index('[control sendActionsForControlEvents:event]')
assert not any(x in menu for x in ('UIWindow alloc', 'sendEvent:', 'sendAction:', 'NSSelectorFromString',
                                   'setHidden:', 'UIApplication.sharedApplication.windows', 'UIAlertController',
                                   'NSTimer', 'CADisplayLink', 'layoutIfNeeded', 'button.menu='))
assert 'testForwardMenu' in (root/'tests/TitleSimulator/TitleUI.m').read_text()
with TemporaryDirectory() as tmp:
    run([sys.executable, "-IB", str(root/'tests/TitleSimulator/run.py'), "--prepare", tmp],check=True)
    assert (Path(tmp)/'WCDMultiForward310.inc').read_text()==menu
for filename in sys.argv[1:]:
    lines=Path(filename).read_text().splitlines()
    assert '0.5.309 diagnostic' in lines[0]
    assert any('count=5 roles=62 skip=0 errors=0' in line for line in lines)
    assert any('multi309 five=3 labelled=3' in line for line in lines)
    hits=0
    for i,line in enumerate(lines):
        if ' MMMultiSelectToolView rect=' not in line or 'hidden=0' not in line:
            continue
        children=[v for v in lines[i+1:i+55] if ' UIButton rect=' in v and ' parent='+line.split()[0]+' ' in v]
        assert len(children)==5
        r=[float(n) for n in re.findall(r'[\d.]+',children[0].split('rect=')[1].split(' bounds=')[0])]
        assert abs(r[0]-16)<.01 and abs(r[1]-861-1/3)<.01 and r[2:]==[85,58]
        hits+=1
    assert hits==2
    print("Checked the two visible toolbar trees in the supplied 309 diagnostic")
print('PASS scoped source, native menu, single dispatch, lifecycle and simulator sources')
