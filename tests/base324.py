"""Static scope checks + optional local geometry audit. No UI strings or screenshots."""
from pathlib import Path
import re
import sys

root=Path(__file__).resolve().parents[1]
read=lambda p:(root/p).read_text()
main=read('Tweak.m')
sheet=read('WCDSheet324.inc')
base=read('WCDPageBase323.inc')
picker=read('WCDForward212.inc')
fixture=read('tests/TitleSimulator/BaseHost324.inc')
for value in ('baseReleaseList324(table)', 'historyChrome324(page)', 'if(!hadCanvas)baseSearch323(page,table)',
              'ftsScopeSync324(page)', 'replyTitle324(view.superview)', 'replyTitle324(view);'):
    assert value in main,value
for value in ('baseCanvas324(table)', 'baseStrip324(cell,table)', 'baseWide323(list,hot)',
              'cell.selected||cell.highlighted','profileBackdropBehind532(canvas,table)',
              'baseReleaseList324(', 'NSHashTable weakObjectsHashTable'):
    assert value in base,value
for value in ('MMInputToolView','MMTitleView','MMPageSheetNavigationBar','MMMsgContentNavBar',
              'titleCaption290(', 'titleBacking288(', 'replyFrame324(', 'recentPlate324(',
              'insertSubview:glass atIndex:0', 'updatePlates642:@[plate] protect:YES'):
    assert value in sheet,value
assert 'recentMount324(s.header324,s.panels,kept)' in picker
assert 'settingsPanelSync592(plate,v,plate.frame' not in picker
for value in ('replyTitle324(nav)','recentHeader324(table,header)','recentMount324(header,panels,kept)',
              'ftsScopeSync324(scope)','sample314(shell','baseReleaseList324(table)','[plate hitTest:'):
    assert value in fixture,value
for action in ('setContentOffset:', 'addGestureRecognizer:', 'addTarget:', 'setDelegate:', 'dispatch_after',
               'CADisplayLink','NSTimer','layoutIfNeeded','method_setImplementation','.text=', 'sendActions'):
    assert action not in sheet+base,action

def audit(folder):
    matched=set()
    for p in Path(folder).glob('*.txt'):
        log=p.read_text()
        assert log.startswith('WCDGlass117 0.5.323 diagnostic')
        rows={}
        for line in log.split('WINDOW 1 ',1)[1].split('WINDOW 2',1)[0].splitlines():
            m=re.match(r'(\d+) parent=(\d+) depth=\d+ (\S+) rect=(.*?) bounds=.*?hidden=(\d) alpha=([0-9.]+).*? bg=([0-9.]+)',line)
            if not m:continue
            i,par,name,r,h,a,b=m.groups()
            if int(i) in rows:break
            if h=='0' and float(a)>.02:
                rows[int(i)]=(int(par),name,tuple(map(float,re.findall(r'-?[0-9.]+',r))),float(b))
        def find(kind,parent=None):
            return [k for k,(up,c,_,_) in rows.items() if c==kind and (parent is None or up==parent)]
        up=lambda k:rows[k][0]
        rect=lambda k:rows[k][2]
        kind=lambda k:rows[k][1]
        if find('SessionSelectPageSheetTableView'):
            t=find('SessionSelectPageSheetTableView')[0]
            plate=next(up(v) for v in find('MMUILabel') if up(up(up(v)))==t and find('MMUIButton',up(v)))
            assert len(find('MMUIButton',plate))==2 and rect(plate)==rect(find('WCGlassEffectView',up(plate))[0])
            matched.add('forward')
        elif find('MMPageSheetNavigationBar'):
            bar=find('MMPageSheetNavigationBar')[0]
            slot=find('MMTitleView',bar)[0]
            assert rect(slot)[2]<2 and rect(find('MMUILabel',slot)[0])[2]>25
            assert any(up(up(v))==up(bar) for v in find('MMInputToolView'))
            matched.add('reply')
        elif find('FTSMsgScopeView'):
            bar=find('WCSearchBar')[0]
            field=find('MMTagTextField')[0]
            assert up(up(up(field)))==bar and len(find('MMBarItemCustomView',up(up(field))))==2
            assert any(rows[i][3]==1 and rect(i)==rect(up(field)) for i in find('UIView',up(field)))
            matched.add('scope')
        elif find('FTSSearchCell'):
            cell=find('FTSSearchCell')[0]
            t=up(cell)
            assert rows[cell][3]==1 and rect(cell)[2]==rect(t)[2] and rows[t][3]==0
            assert find('WCGGroupBackdrop546',up(t))
            matched.add('result')
        else:
            hot=find('WeChat.WSNativeHotListTableView')[0]
            shell=up(up(hot))
            assert kind(up(hot))=='WeChat.WSNativeHotListContainerView'
            assert rows[shell][3]==1 and find('WCWebSearchBar',up(shell))
            assert any(rect(i)[3]==rect(shell)[1] and rect(i)[1]==0 for i in find('UIView',up(shell)))
            matched.add('initial')
    assert matched=={'initial','result','scope','forward','reply'}
    print('324 geometry:',sorted(matched))
if len(sys.argv)>1:audit(sys.argv[1])
print('324: shared backing, scoped editor, floating header and chat sheet guards passed')
