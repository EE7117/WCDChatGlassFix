"""Validate search backing coverage. Optional path is a local directory of 313 reports."""
from pathlib import Path
import re, sys
from collections import Counter

repo=Path(__file__).resolve().parents[1]
read=lambda name:(repo/name).read_text()
code=read('WCDHistoryBase314.inc')
entry=read('WCDHistory313.inc')
main=read('Tweak.m')
assert entry.index('roomSearchFieldSync545(state,bar,field);') < entry.index('historyMountBase314(bar,page.viewIfLoaded);')
assert 'historyBaseClear314(bar)' in entry and 'historyBaseReport314(out)' in entry
assert 'if(i==3)historyListLayout314(tile);' in entry
assert 'historyListLayout314(table);' in main and 'historyForeground314(onlyScene);' in main
for marker in ('sharedPageBase586(traits)','resolvedColorWithTraitCollection:traits','On176(G_global_background)',
               'historyPaint314(s,plate)', 'historyPaint314(s,list)','historyPaint314(s,item)',
               'cell.selected||cell.highlighted', 'v.layer.contents','v.layer.mask','a<.99','>.09',
               'weakToStrongObjectsMapTable','weakToWeakObjectsMapTable','[v.backgroundColor isEqual:pair[1]]',
               'MMTableSectionHeaderView','IntelligentRefreshTableFooterView','UICollectionReusableView.class',
               'EmojiBrowseView','MsgBrowserCell','IntelligenGridImageView','historyBase314 writes='):
    assert marker in code,marker
for key in ('setNeedsLayout','layoutIfNeeded','dispatch_after','NSTimer','CADisplayLink',
            'setBackgroundImage:', 'method_setImplementation','addSubview:','addGestureRecognizer:',
            'hitTest:', 'setImage:', 'sendActions', '.hidden=', '.alpha=', '.frame='):
    assert key not in code,key
assert 'testHistoryBackground314' in read('tests/TitleSimulator/TitleUI.m')
assert 'sample314(' in read('tests/TitleSimulator/HistoryBaseHost314.inc')
if len(sys.argv)>1:
    groups=Counter()
    for f in Path(sys.argv[1]).glob('*.txt'):
        data=f.read_text()
        assert data.startswith('WCDGlass117 0.5.313 diagnostic')
        assert re.search(r'^history313 fields=[1-9]\d* .*errors=0 hooks=3f',data,re.M)
        tree={}
        for line in data.splitlines():
            match=re.match(r'(\d+) parent=(\d+) depth=\d+ (\S+) rect=(.*?) bounds=.*?hidden=(\d) alpha=([0-9.]+).*? bg=([0-9.]+)',line)
            if not match:continue
            n,p,kind,rect,h,a,b=match.groups()
            if n=='1' and tree:break
            if h=='1' or float(a)<.01:continue
            tree[int(n)]=(int(p),kind,[float(x) for x in re.findall(r'-?[0-9.]+',rect)],float(b))
        def items(kind):
            return [n for n,(_,name,_,_) in tree.items() if name==kind]
        def parent(n):return tree[n][0]
        def opaque(n):return tree[n][3]>=.99
        def height(n):return tree[n][2][3]
        def attached(n,kind):
            return [k for k in items(kind) if parent(k)==n]
        def full(n):return abs(tree[n][2][2]-tree[1][2][2])<1
        bar,=items('MMUISearchBar')
        head=parent(bar)
        assert items('WCGlassEffectView') and opaque(head) and full(head) and full(bar)
        assert height(head)>height(bar)
        body=parent(head)
        if items('IntelligentMsgBrowseView'):
            assert tree[body][1]=='MMTableView'
            media,=attached(parent(body),'IntelligentMsgBrowseView')
            table,=attached(media,'MMTableView')
            assert opaque(table) and items('IntelligenGridImageView')
            assert any(opaque(n) and any(full(p) and opaque(p) for p in attached(n,'UIView'))
                       for n in attached(table,'MMTableViewCell'))
            groups['grid']+=1
        elif items('EmojiBrowseView'):
            emoji,=attached(body,'EmojiBrowseView')
            grid,=attached(emoji,'UICollectionView')
            assert opaque(grid) and any(opaque(k) and full(k) for k in attached(grid,'UICollectionReusableView'))
            groups['emoji']+=1
        else:
            table,=attached(body,'MMTableView')
            assert opaque(body) and height(head)-height(bar)==4
            if items('MsgBrowserCell'):
                assert any(opaque(k) and full(k) for header in attached(table,'MMTableSectionHeaderView') for k in attached(header,'UIView'))
                assert any(
                    opaque(k) and full(k) for content in items('UITableViewCellContentView')
                    for wrapper in attached(content,'UIView') for k in attached(wrapper,'UIView'))
                groups['rows']+=1
            else:
                assert any(height(k)>=height(table)*.8 and full(k) and attached(k,'UILabel') for k in attached(table,'UIView'))
                groups['empty']+=1
    assert groups==dict(empty=5,rows=3,grid=1,emoji=1),groups
    print('PASS 313 layout fixtures',dict(groups))
print('PASS scoped results list, empty, media and emoji background wiring')
