"""Check early ownership, input safety, placement and optional 311 diagnostics."""
import re
import sys
from pathlib import Path

base=Path(__file__).resolve().parents[1]
source=(base/'WCDMultiForward310.inc').read_text()
bar=(base/'WCDMultiSelect307.inc').read_text()
fixture=(base/'tests/TitleSimulator/MultiHost.inc').read_text()
ui=(base/'tests/TitleSimulator/TitleUI.m').read_text()
for callback in ('forwardDown312:', 'forwardAbort312:', 'forward310:'):
    for target in ('addTarget:state','removeTarget:self'):
        assert target+' action:@selector('+callback+')' in bar
down=source.split('static void multiForwardDown312(',1)[1].split('\n}',1)[0]
assert 'mfSource312(state,button,YES)' in down
assert not any(x in down for x in ['sendActions','performPrimaryAction',' present]'])
assert 'if(self.armed312||self.sheet.hidden)return;' in source
assert 'if(self.armed312){mfEarly312++;return;}' in source
assert 'CGRectGetMaxY(base.bounds)-CGRectGetMinY(group)' in source
assert 'CGFloat bottom=top-10;' in source
assert 'v.alpha=0;' in source and 'view.alpha=[saved[3] doubleValue]' in source
assert 'if(menu.interrupted312' in source
assert 'if(hidden)multiForwardWillHide312(window);' in (base/'Tweak.m').read_text()
assert 'mfFind312(current,index+1)' in source and 'current.epoch311!=epoch' in source
assert 'if(pass==7)w.silent312=YES' in fixture
assert 'if(weak.cancelOnly311)[weak finish:MFCancel310];' in source
finish=source.split('- (void)finish:(WCDForwardMode310)mode {',1)[1].split('\n}',1)[0]
assert finish.index('[self.anchor.contextMenuInteraction dismissMenu]') < finish.index('[self control311:mode]')
assert 'sheet.hidden||sheet.rootViewController.presentedViewController' in source
assert 'performWithoutAnimation:deliver' in source and 'else deliver();' in source
assert 'multiForward312 down=' in source and 'releaseMs=' in source
assert 'geometry312 pass=' in ui and 'mf312-hidden' in ui and 'masked312' in ui
assert 'hideAndShow' in fixture and 'instant312' in fixture
for path in sys.argv[1:]:
    rows=Path(path).read_text().splitlines()
    assert '0.5.311 diagnostic' in rows[0]
    counters=dict(re.findall(r'(\w+)=(\w+)', next(x for x in rows if x.startswith('multiForward310 '))))
    assert counters['taps']==counters['matched']==counters['opened']==counters['retired']
    assert counters['fallback']==counters['stale']=='0'
    assert (counters['opened'],counters['cancel']) in [('13','13'),('33','32')]
    found=0
    for i,row in enumerate(rows):
        if ' MMMultiSelectToolView rect=' not in row:continue
        panel=rows[i+1]
        assert 'parent='+row.split()[0]+' ' in panel and ' UIView rect=' in panel
        x,y,w,h=map(float,re.findall(r'[0-9.]+',panel.split('rect=')[1].split(' bounds=')[0]))
        assert (x,w,h)==(16,338,58) and abs(y-861-1/3)<.01
        found+=1
    assert found==2
    print('311 openings',counters['opened'],'cancellations',counters['cancel'],'toolbar top',round(y,2))
print('PASS forward touch source, lifecycle, two paint guards and toolbar anchor')
