"""Check the release and optionally replay only footer geometry from a local report."""
import re
import sys
from pathlib import Path

root = Path(__file__).resolve().parents[1]
source = (root/'WCDMultiSelect307.inc').read_text()
assert 'multi309 five=' in source and 'MultiCopy309' in source
assert 'trashCount==1' in source
assert 'if(!labelled&&item.role!=MultiDelete307)continue;' in source
assert 'if(item.style)b.configuration=item.style;' in source
assert 'multiOrder309(a.role)' in source
assert 'if(!item.style)continue;' in source
assert 'sendActions' not in source and 'sendAction:' not in source
assert 'testFiveButtonSelection' in (root/'tests/TitleSimulator/TitleUI.m').read_text()
for filename in sys.argv[1:]:
    report=Path(filename).read_text()
    assert 'multi307 hooks=3 split=0 reuse=0 restored=0 shared=0 count=5 roles=0 skip=1' in report
    scans=0
    lines=report.splitlines()
    for i,line in enumerate(lines):
        if ' MMMultiSelectToolView rect=' not in line or ' hidden=0 ' not in line:
            continue
        parent=line.split()[0]
        rects=[]
        blur=False
        for child in lines[i+1:i+25]:
            if f' parent={parent} ' not in child:
                continue
            if ' UIVisualEffectView rect=' in child:
                blur=True
            if ' UIButton rect=' in child and ' hidden=0 ' in child:
                rects.append([float(x) for x in re.findall(r'[\d.]+',child.split('rect=')[1].split(' bounds=')[0])])
        assert blur and len(rects)==5
        for idx,(x,y,w,h) in enumerate(rects):
            assert abs(x+18-(220+(idx-2)*238/3))<.01
            assert abs(y-872-2/3)<.01 and abs(w-36)<.01 and abs(h-36)<.01
        scans+=1
    assert scans>=1
    print('Verified five toolbar buttons and blur in',scans,'visible UI trees')
print('PASS multi309 role, dispatch and five-button fixture checks')
