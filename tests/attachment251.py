"""Favorites and location regression. Optional inputs are 250 grid and popover logs."""
from pathlib import Path
import re
import sys

root=Path(__file__).resolve().parents[1]
main=(root/'Tweak.m').read_text()
menu=(root/'WCDAttachment249.inc').read_text()
prefs=(root/'WCDPlusLayout250.inc').read_text()
menu+=(root/'WCDPlusNative252.inc').read_text()
assert 'WCDGlass117 0.5.320 diagnostic' in main
assert 'attachmentTouch663' not in main
assert 'menuWatchSheet251(base,tap);' in main and 'tap.rowRect663=row;' in main
assert menu.count('plusLocation251(')==1 and 'On176(G_actions_location)' in menu
select=menu[menu.index('- (void)select:'):menu.index('- (UIAction *)action:')]
order=['liveCommand249:index','if(!control||!owner)','plusLocationName252(self.titles[index])',
       'plusLocation251(binding.chat,base,rect)', '[control sendAction:', 'plusVisibleSheet252(scene)',
       'tap.choiceSheet252=sheet','tap.choice252=choice']
assert [select.index(s) for s in order]==sorted(select.index(s) for s in order)
assert 'plusLocation251' not in menu[:menu.index('- (void)select:')]
for token in ('UISwitch *toggle','cell.editingAccessoryView=toggle','只显示常用功能',
              'path.row-1','from.row-1','to.row-1','if(!from.row||!to.row',
              'plusSaved250(group,@"hidden").count>0','custom&&plusOnly251(group)',
              'plusOnly251(NO)','plusOnly251(YES)','self.only251[s]=@(sender.on)',
              'if(hidden.count+1<order.count)','if(only&&(![known containsObject:name]'):
    assert token in prefs,token
for token in ('self.generation++','old.button==button','plusKey252','plusOffscreen252','[old detach]',
              'if(self.retired)return;', 'plusOwner249(panel)!=owner','[binding current:self.generation]',
              'UISceneWillDeactivateNotification','[self.rows containsObject:@(index)]',
              'plusRows250(self.titles) isEqualToArray:self.rows','WCGSendPlace663','WCGSharePlace663'):
    assert token in menu,token
assert 'dismissViewController' not in menu and 'UITableViewController' not in menu
assert not any(x in menu for x in ('scheduledTimer','CADisplayLink','dispatch_after(','setHidden:'))
print('PASS scope, invalidation, location routing and favorites switches')
if len(sys.argv)>1:
    assert len(sys.argv)==3
    for i,f in enumerate(sys.argv[1:]):
        trace=Path(f).read_text()
        assert 'WCDGlass117 0.5.250 diagnostic' in trace
        ma=re.search(r'attachment250 visibilityHook=1 enabled=1 shows=(\d+) releases=(\d+) grids=(\d+) popovers=(\d+)',trace)
        shows,releases,grids,opens=map(int,ma.groups())
        assert shows==0 and releases-grids==4 and grids==opens
        assert ('chatClass=WCDPlusMenu249' in trace)==bool(i)
        assert ('SelectAttachmentView rect={{0, 682}' in trace)==(not i)
        if i:assert 'UITableView rect={{152, 447}, {278, 424}}' in trace
    print('PASS 250 paired traces, 4 releases without immediate grid in both, 278x424 table in successful sample')
