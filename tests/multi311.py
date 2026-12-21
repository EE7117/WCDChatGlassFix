"""UI regression constraints and optional 310 counter snapshots. No message content."""
from pathlib import Path
import sys
import re
base=Path(__file__).resolve().parents[1]
source=(base/'WCDMultiForward310.inc').read_text()
main=(base/'Tweak.m').read_text()
ui=(base/'tests/TitleSimulator/TitleUI.m').read_text()
fixture=(base/'tests/TitleSimulator/MultiHost.inc').read_text()
assert 'initWithFrame:CGRectZero' not in source
assert 'convertRect:' not in source.split('- (CGRect)sourceRect {',1)[1].split('\n}',1)[0]
assert 'self.base.safeAreaInsets' in source and 'CGRectGetMidX(safe)' in source
assert 'CGRectGetMidY(safe)-h*.5' in source and 'CGRectGetMidX(safe)-w*.5' in source
assert 'view.layer.mask==saved[1]' in source and 'view.layer.mask=saved[0]' in source
assert '[root addSubview:self.shield]' in source and '[self.sheet addSubview:self.shield]' not in source
assert 'root.layer.mask=' not in source and 'panel.layer.mask=self.prior311' in fixture
assert 'multiForwardWake311((UIWindowScene *)scene);' in main and 'multiForwardWake311(n.object);' in main
assert 'menu.epoch311' in source and 'self.epoch311++' in source
assert 'self.cancelOnly311=YES;self.choice=MFUnknown310' in source
assert '[self finish:MFCancel310]' in source.split('- (void)wake311 {',1)[1].split('\n}',1)[0]
assert 'mode!=MFCancel310&&now[mode-1]!=self.buttons[mode-1]' in source
assert 'now[2]==self.buttons[0]||now[2]==self.buttons[1]' in source
assert 'if(self.cancelOnly311)mode=MFCancel310;' in source
assert 'mfRole310(caption)==MFCancel310' in source
assert 'self.attempt311>=sizeof(delays)' in source
assert 'if(!control||!event){[self retry311:mode];return;}' in source
assert 'CGRectUnion(option.frame,other.frame)' in ui and 'fabs(dx)' in ui and 'fabs(dy)' in ui
assert 'multiForwardWake311(w.windowScene)' in fixture and 'prior311' in fixture
assert 'mf311-unrelated' in ui and 'v[@"rebound"]' in ui
for i,name in enumerate(sys.argv[1:]):
    data=Path(name).read_text().splitlines()
    assert '0.5.310 diagnostic' in data[0]
    row=next(x for x in data if x.startswith("multiForward310 "))
    fields=dict(re.findall(r'(\w+)=(\w+)',row))
    assert fields['taps']==fields['matched']==fields['opened']==fields['retired']
    assert fields['fallback']=='0'
    assert (fields['opened'],fields['cancel'],fields['stale'],fields['phase']) in [
        ('9','7','0','menu'), ('14','10','2','changed')]
    print('310 report',i+1,'opened',fields['opened'],'cancel',fields['cancel'],'stale',fields['stale'])
print('PASS forward menu geometry, cancel recovery and scene isolation')
