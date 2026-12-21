"""Check integration. Optionally replay only anonymous layout facts from the 312 archive."""
from pathlib import Path
import collections, re, sys, zipfile

root=Path(__file__).resolve().parents[1]
read=lambda name:(root/name).read_text()
main=read('Tweak.m')
history=read('WCDHistory313.inc')
scope=read('WCDSnowScope313.inc')
layout=read('WCDSnowLayout.inc')
renderer=read('WCDSnowRenderer.inc')
assert main.count('historyInstall313();')==1 and 'historyRefresh313();' in main
assert 'if(bar.class==cls&&historyField313(bar))return;' in main
assert 'if(!window&&bar.class==cls)historyFieldClear313(bar);' in main
assert main.count('wsNoteSearch313(search,YES);')==2 and 'wsNoteSearch313(search,NO);' in main
assert 'historyCancelSync313(bar,field,search);' in main and 'historyCancelClear313(state.roomSearchBar);' in main
for key in ['nativeBind246(record.plate,proxy?:button)','readerSearchActionFrame620','roomSearchFieldSync545',
            'paintSearchShell598','listSearchBaseApply601','commonRoomSearchClear542','historyBrowser313(owner)',
            'historyAncestor313','kCACornerCurveContinuous','historyHooks313&mask','history313 fields=']:
    assert key in history,key
for key in ['addTarget:', 'sendActions','hitTest:', 'addGestureRecognizer','dispatch_after','NSTimer','layoutIfNeeded',
            'button.hidden=', 'button.frame=', 'field.frame=', 'setTitle:', 'setImage:']:
    assert key not in history,key
assert scope.count('weak)')>=2 and 'note.source!=top' in scope
assert 'wsOwns313(glass,page,root)' in layout and 'wsOwns313(button,page,root)' in layout
assert 'wsOtherGlass292(body,root,items' in layout and 'wsOtherGlass292(root,root,items' not in layout
assert 'wsOwns313(face.anchor,_page,root)' in renderer
assert 'wsLeavePage294(_world)' in renderer and 'wsDiscover291(root,_page)' in renderer
assert 'testHistory313' in read('tests/TitleSimulator/TitleUI.m')
if len(sys.argv)>1:
    seen=collections.Counter()
    with zipfile.ZipFile(sys.argv[1]) as z:
        for info in z.infolist():
            if not info.filename.endswith('.txt') or '__MACOSX' in info.filename:continue
            data=z.read(info).decode()
            assert data.startswith('WCDGlass117 0.5.312 diagnostic')
            name=re.search(r'chatClass=(\w+)',data)[1]
            seen[name]+=1
            assert ' MMUISearchBar rect=' in data and ' UISearchBarTextField rect=' in data
            if name=='WCSearchController':
                assert ' UINavigationButton rect=' in data and ' MsgSearchGuideBackgroundButton rect=' in data
                assert 'mounted=15' in data
            elif name.startswith('MsgBrowser'):
                assert name.endswith('ViewController')
            else: assert name=='IntelligentMsgImgBrowseViewController'
            if name=='MsgBrowserEmojiViewController':
                for node in ['EmojiCell','MMEmoticonView','MMWebImageView','EmojiBrowseView']:
                    assert ' '+node+' rect=' in data
            if ' WCC2CMsgImageSquareThumbView rect=' in data:
                assert ' IntelligenGridImageView rect=' in data and ' IntelligentMsgBrowseView rect=' in data
                seen['media-grid']+=1
    assert seen['media-grid'] and seen['WCSearchController']==1 and sum(seen.values())-seen['media-grid']==17
    print(dict(seen))
print('PASS category search, cancel ownership, scoped rounded content and snow-page checks')
