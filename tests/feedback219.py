"""Checks paired with anonymized 218 counts. Never reads the recording or message content."""
from pathlib import Path
import sys
root=Path(__file__).resolve().parents[1]
main=(root/'Tweak.m').read_text()
link=(root/'WCDLinkPopover217.inc').read_text()
menu=main.split('@implementation WCGCallMenu652')[1].split('@end')[0]
hold=menu.split('- (BOOL)linkAttached219 {')[1].split('- (BOOL)linkSourceValid218')[0]
assert 'viewWindow.windowScene==scene' in hold
assert 'host.presentedViewController==self' in hold and 'presenter==host' in hold
assert 'viewWindow.windowScene&&viewWindow.windowScene!=scene' in hold
assert all(t not in hold for t in ('linkSource217(', 'linkCommands217(', '[self valid]', 'self.shield.superview', '[self restore:'))
reopen=menu.split('- (BOOL)linkSourceValid218 {')[1].split('- (void)awaitLinkLayout219')[0]
assert 'if(![self valid]' in reopen and 'parts.count!=3' in reopen
assert '[self.commands objectForKey:key]!=parts[key]' in reopen
resume=menu.split('- (void)resumeLink218:')[1].split('- (void)scheduleLink218:')[0]
assert resume.index('BOOL attached=')<resume.index('BOOL valid=!attached&&detached&&[self linkSourceValid218]')
assert 'callObserve652(self.sheet)' in resume and 'self.panel.accessibilityElementsHidden=YES' in resume
assert 'restore:' not in resume.split('if(choice==LinkKeep218){')[1].split('}else{')[0]
assert 'if(![self valid]||![self validButton:button role:role]' in menu
assert 'link219 systemWindow=' in link
print('PASS retained popover, same-scene window, exact original callbacks.')
if len(sys.argv)>1:
    assert len(sys.argv)==2
    lines=Path(sys.argv[1]).read_text().splitlines()
    assert lines[0].strip()=='WCDGlass117 0.5.218 diagnostic'
    assert 'link217 matches=4 popovers=3 joined=0 closed=1 fallback=3' in lines
    assert 'link218 below=0 above=3 paused=3 kept=0 reopened=0 invalid=3' in lines
    row=next(x for x in lines if x.startswith('callMenu652 '))
    assert 'phase=link-source-changed' in row and 'anchor={{289, 503}, {32, 42}}' in row
    assert any('MMTableView rect={{0, 0}, {440, 956}}' in x for x in lines)
    assert any('adjusted={108, 0, 126, 0}' in x for x in lines)
    print('218 device export confirmed: 3 pauses, 3 invalidations. Last anchor upper gap 395, lower gap 285.')
