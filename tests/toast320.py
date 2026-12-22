"""Guard against treating a late rounded backing plate as a content mask."""
from pathlib import Path
import re,sys

root=Path(__file__).resolve().parents[1]
src=(root/'WCDToast318.inc').read_text()
plate=src[src.index('static UIView *toastPlate320('):src.index('static void toastRestore318(')]
for x in ('plate.superview!=v','plate.class!=UIView.class','plate.subviews.count',
          'plate.gestureRecognizers.count','plate.isAccessibilityElement','plate.layer.contents',
          'plate.backgroundColor=UIColor.clearColor','plate.opaque=NO','s.plateColor320=color',
          'plate.backgroundColor=s.plateColor320','[plate.backgroundColor isEqual:UIColor.clearColor]'):
    assert x in plate,x
for x in ('.mask=', '.alpha=', '.hidden=', 'removeFromSuperview', 'dispatch_after','install('):
    assert x not in plate,x
for x in ('toastRestorePlate320(s);','toastPaintPlate320(s,plate);','child==pill||child==plate||child.layer.mask',
          'child==plate&&[child.layer.mask isKindOfClass:CAShapeLayer.class]',
          'toastState318(host).pill!=live','toast320 plates='):
    assert x in src,x
ui=root/'tests/TitleSimulator'
assert 'testToastPlate320' in (ui/'run.py').read_text()
assert 'XCTAssertLessThan(delta,22)' in (ui/'TitleUI.m').read_text()
assert 'plate.layer.mask=replacement' in (ui/'ToastPlate320.inc').read_text()
for name in sys.argv[1:]:
    log=Path(name).read_text()
    assert log.startswith('WCDGlass117 0.5.319 diagnostic')
    assert re.search(r'^toast318 .*live=1 mount=[1-9].*skip=0 errors=0',log,re.M)
    host=re.search(r'^(\d+) parent=\d+ depth=4 MMToastView rect=(.*?) bounds=.*?bg=0.00 ',log,re.M)
    assert host
    children=re.findall(r'^\d+ parent='+host[1]+r' depth=5 (.+)$',log[host.end():],re.M)
    assert any('UIView rect='+host[2]+' bounds=' in l and 'bg=1.00 opaque=1 clips=1' in l
               and 'mask=CAShapeLayer' in l for l in children)
    assert all(any(l.startswith(c+' rect=') for l in children)
               for c in ('UIImageView','MMUILabel','WCDToast318'))
print('PASS plate ownership and mask order, matched traces:',len(sys.argv)-1)
