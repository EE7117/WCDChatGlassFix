"""Backing ownership and optional geometry audit of the six pre-fix diagnostics."""
from pathlib import Path
import re
import sys

repo = Path(__file__).resolve().parents[1]
code = (repo/'WCDPageBase323.inc').read_text()
main = (repo/'Tweak.m').read_text()
media = (repo/'WCDHistoryBase314.inc').read_text()
host = (repo/'tests/TitleSimulator/BaseHost323.inc').read_text()
for token in ('baseList323(table);', 'baseSearchShell323(bar);', 'baseNavigation323(page,self);',
              'baseSearch323(page,table);', 'baseSearch323(historyPage313(table),table);',
              'traitCollectionWithUserInterfaceLevel:level', 'pair.count==2&&[current isEqual:pair[1]]'):
    assert token in main, token
for token in ('FTSMsgScopeViewController','FTSHomeViewController','FTSDetailResultViewController',
              'FTSSearchCell','MMTableSectionHeaderView','MsgBrowserTabController',
              'MMNavigationBarSoftEdgeEffectView','CAGradientLayer.class','unsigned budget=96',
              'cell.selected||cell.highlighted', 'isChat(owner)', 'On176(G_global_background)'):
    assert token in code, token
for token in ('baseBrowser323(root)', 'historyDate323(s,item)', 'image.userInteractionEnabled',
              'caption.hidden','item.subviews.count!=2','[entry restore323]', 'restoreSources(_images)',
              'base323 outer=', 'image.layer.opacity<.98'):
    assert token in media, token
for token in ('method_setImplementation','class_addMethod','dispatch_after','CADisplayLink','NSTimer',
              'addSubview:', 'layoutIfNeeded', '.visibleCells', '.frame=', '.image=', '.mask=', '.effect='):
    assert token not in code + media, token
for token in ('sample314(', 'fixtureBase323(', 'fixtureDate323(', 'setHighlighted:YES',
              'restorePageBases176()', 'baseDates323==count', 'plate.layer.mask==mask', 'paintListBase586(list)'):
    assert token in host, token

def check(folder):
    # Work on the first window only. Never print, store or require user text.
    seen = set()
    for f in Path(folder).glob('*.txt'):
        log = f.read_text()
        assert log.startswith('WCDGlass117 0.5.322 diagnostic')
        page = re.search(r'chatClass=(\S+)',log).group(1)
        rows = {}
        for line in log.split('WINDOW 1 ',1)[1].split('WINDOW 2',1)[0].splitlines():
            m = re.match(r'(\d+) parent=(\d+) depth=\d+ (\S+) rect=(.*?) bounds=.*?hidden=0 alpha=([0-9.]+).*? bg=([0-9.]+)',line)
            if not m: continue
            i,p,name,rect,a,b = m.groups()
            if int(i) in rows: break
            if float(a)>.02:
                rows[int(i)] = (int(p),name,tuple(map(float,re.findall(r'-?[0-9.]+',rect))),float(b))
        def ids(name):
            return [i for i,r in rows.items() if r[1]==name]
        if page.startswith('FTS'):
            scope = page=='FTSMsgScopeViewController'
            bar = rows[ids('WCSearchBar' if scope else 'WCWebSearchBar')[0]]
            _,y,w,h = bar[2]
            assert any(p==bar[0] and k=='UIView' and b==1 and rect[:3]==(0,0,w) and
                       0<=rect[3]-y-h<=32 for p,k,rect,b in rows.values())
            if scope:
                assert ids('FTSMsgScopeView')
                assert any(p in ids('MMTableView') and k=='UIView' and b==1 and r[2]==w and
                           2<=r[3]<=16 for p,k,r,b in rows.values())
            else:
                assert any(rows[i][3]==1 for i in ids('FTSSearchCell'))
        else:
            assert 'page=MsgBrowserTabController' in log
            assert any(rows[i][3]==1 and rows[i][2][1]==0 and rows[i][2][3]>500 for i in ids('UIView'))
            if ids('IntelligentMsgBrowseView'):
                assert any(rows[i][0] in ids('MMTableView') and 18<=rows[i][2][3]<=56 and
                    [(r[1],r[2]==rows[i][2]) for r in rows.values() if r[0]==i]==
                    [('UIImageView',True),('MMUILabel',False)] for i in ids('UIView'))
            else:
                assert ids('MMTableSectionHeaderView') and ids('MMNavigationBarSoftEdgeEffectView')
        seen.add(page)
    assert len(seen)==6
    print('323 geometry:', ', '.join(sorted(seen)))

if len(sys.argv)>1: check(sys.argv[1])
print('323: scoped page, header, date image, gradient and restore checks passed')
