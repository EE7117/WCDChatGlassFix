"""Host-only checks. Optionally provide the 216 link and music UI diagnostics in that order."""
from pathlib import Path
import re
import sys

root=Path(__file__).resolve().parents[1]
main=(root/'Tweak.m').read_text()
link=(root/'WCDLinkPopover217.inc').read_text()
music=(root/'WCDMusic216.inc').read_text()
menu=main[main.index('static char CallTapKey652'):main.index('static void (*originalClearSheetLayout554)')]
observe=menu[menu.index('static void callObserve652(UIWindow *sheet){'):]
window=main[main.index('static void messageInstallMediaTouch615(void){'):]
assert 'WCDLinkSheet216.inc' not in main and 'linkFrames216(' not in main+link
assert window.index('linkTouch217(window,touch)')<window.rindex('prior)(window,sel,event);')
assert 'WCGMenuCount217' in menu and 'menuTaps656[WCGMenuCount217]' in menu
assert 'menuMounts656[WCGMenuCount217]' in menu
assert 'UIModalPresentationPopover' in menu and menu.count('return UIModalPresentationNone;')>=2
assert 'popover.sourceRect=link?self.anchor.bounds' in menu
assert 'popover.permittedArrowDirections=under?' in menu
assert 'tap.linkUnder217=side>0' in link
assert 'CGRectIntersection(viewport,content)' in link
assert '[run.segments containsObject:surface.glass]' in link
assert '[tap.linkPath217 isEqual:[table indexPathForCell:cell]]' in link
assert 'if(!tap.linkPath217||!callLive652(tap))return;' in link
assert 'touch.phase!=UITouchPhaseEnded' in link and 'FavRecordTextNodeView' in link
assert all(k in observe for k in ('commands[@(WCGSafari217)]','commands[@(WCGWechat217)]',
                                 'commands[@(WCGCallCancel652)]','commands.count!=rows.count+1'))
assert observe.index('linkCommands217(panel')<observe.index('[menu maskPaint:panel]')<observe.index('[menu open]')
assert 'if(!kind||parts[@(kind)]||!callEvent652(button))return NO;' in link
assert 'linkKind217(linkTitle217(button))==role' in menu
assert 'if(![self owned]||self.delivered||!self.closing)return;' in menu
assert 'popoverPresentationControllerDidDismissPopover:' in menu
assert 'if(self.tap.kind==WCGLink217&&!self.closing&&[self owned])' in menu
assert 'linkAccessibility217=panel.accessibilityElementsHidden' in menu
assert 'self.panel.accessibilityElementsHidden=self.linkAccessibility217' in menu
assert menu.count('sendActionsForControlEvents:')==1
assert menu.index('self.delivered=YES')<menu.index('sendActionsForControlEvents:')
for token in ('openURL:', 'NSURL', 'UIPasteboard', 'sendActionsForControlEvents:', 'NSTimer',
              'addGestureRecognizer:', 'CADisplayLink', 'dispatch_after', 'drawViewHierarchy'):
    assert token not in link+music,token
tap=link[link.index('static void linkTouch217('):]
assert not any(t in tap for t in ['labelText(','.text;', 'attributedText', 'currentTitle','accessibilityLabel'])
audio=main[main.index('static WCGMessageCandidate608 *WCD184Audio('):main.index('static WCGMessageCandidate608 *messageBody609(')]
assert 'messageViewTone608(v)' not in audio
assert 'musicFill217(' in audio and 'messageWholePaint610(' in audio
assert 'prior.musicWatch217.player' in audio and 'prior.paints.firstObject.view==v' in audio
assert 'c.footer=fill' in audio and 'TingSharedAudioView' in audio
assert 'watch bind:candidate.footer.layer keys:@[@"backgroundColor"]' in music
assert 'watch bind:candidate.plate.layer keys:@[@"mask"]' in music
assert 'watch bind:v keys:@[@"textColor",@"attributedText"]' in music
assert 'watch.item.musicWatch217!=watch' in music and 'if(_queued)return;' in music
assert 'removeObserver:self forKeyPath:key context:&musicObservation217' in music
restore=main[main.index('static void messageRestoreSurfaces608('):main.index('static void messageClearCell608(UITableViewCell *cell){')]
assert restore.index('invalidate]')<restore.index('musicRestore216(item)')<restore.index('[paint restore]')
assert 'containsObject:item])return;' in main[main.index('static void musicRecheck217('):]
print('Popover attachment, command identity, source lifetime, original callback and local music observer checks passed.')
if len(sys.argv)>1:
    assert len(sys.argv)==3
    links,track=(Path(x).read_text() for x in sys.argv[1:])
    assert all('WCDGlass117 0.5.216 diagnostic' in x for x in (links,track))
    assert 'link216 mounts=2 coordinated=0 fallback=0 candidates=2' in links
    assert 'runs=1 joined=2' in links
    assert 'adjusted={171, 0, 126, 0}' in links
    assert 'class=UIView frame={{66, 20}, {303, 98}}' in links
    assert 'class=RichTextView frame={{78, 30}, {279, 88}}' in links
    assert 'bubble184 audio=1/1' in track
    probe=track.split('messageProbe610 row=AppTingMessageCellView',1)[1].split('messageProbe610 row=',1)[0]
    assert 'backed=1' in probe and 'class=TingSharedAudioView' in probe
    assert 'class=TingSharePlayButton' in probe
    assert len(re.findall('class=MMUILabel frame=',probe))==2
    assert 'class=UIImageView frame={{61, 20}, {280, 88}} image=1 stretch=1 fill=0 contents=1 mask=1' in probe
    assert re.findall(r'class=UIView frame=\{\{66, 20\}, \{275, 88\}\} .*?fill=(\d)',probe)==['0','1']
    assert 'class=UIImageView frame={{72, 26}, {76, 76}} image=1 stretch=0' in probe
    print('Two earlier exports checked. Link chooser mounted twice and text run has two fragments.')
    print('Ting music surface present, stretched skin masked, full-size sibling opaque, art and two labels distinct.')
