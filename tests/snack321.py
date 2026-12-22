"""Exact sticker acknowledgement and optional validation of the two device traces."""
from pathlib import Path
import re
import sys

root = Path(__file__).resolve().parents[1]
toast = (root / 'WCDToast318.inc').read_text()
bar = (root / 'WCDSnack319.inc').read_text()
done = toast.split('done=[NSSet setWithArray:', 1)[1].split(']];', 1)[0]
labels = set(re.findall(r'@"([^"]+)"', done))
assert {'已添加表情', '已添加到表情', '已收藏'} <= labels
assert labels.isdisjoint({'添加表情', '正在添加表情', '已添加表情包', '添加表情失败'})
assert 'NSInteger result=toastKind318(text);' in bar and '!result||text.length>36' in bar
assert 'if(!toastVisible318(action))action=nil;' in bar
assert 'if(!toastVisible318(arrow))arrow=nil;' in bar
assert 'if(!ink.fill)ink.opaque=node.opaque;' in bar
assert 'stickerFixture321(root)' in (root/'tests/TitleSimulator/SnackHost319.inc').read_text()
assert 'v[@"sticker"] intValue],63' in (root/'tests/TitleSimulator/TitleUI.m').read_text()

seen = []
for path in sys.argv[1:]:
    trace = Path(path).read_text()
    assert trace.startswith('WCDGlass117 0.5.320 diagnostic')
    line = next(l for l in trace.splitlines() if l.startswith('snack319 '))
    counts = {k:int(v) for k,v in re.findall(r'(\w+)=(\d+)', line)}
    assert counts['hooks']==5 and counts['mount']==counts['errors']==counts['wait']==0
    assert counts['other']>0 and counts['loading']==0
    host = re.search(r'MMSnackBarView rect=.+?bounds=\{\{0, 0\}, \{408, 51\}\} .*?alpha=([01]).*?bg=1.00 .*?mask=CAShapeLayer',trace)
    assert host
    if host[1]=='1':
        assert re.search(r'MMUILabel rect=.*?\{317, 19\}.*?hidden=0',trace)
        assert re.search(r'MMUILabel rect=.*?\{0, 0\}.*?hidden=1',trace)
    seen.append((counts['seen'],counts['other'],int(host[1])))
if len(seen)==2:
    assert sorted(seen)==[(1,6,0),(2,12,1)]
print('PASS sticker acknowledgement, hidden actions, optional device traces',seen)
