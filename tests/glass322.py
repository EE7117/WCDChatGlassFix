"""WCD 322. Guard the loading transition, material choice and settings indices.
Pass the optional 321 trace locally. No user content belongs in the repository.
"""
import re
import sys
from pathlib import Path
root=Path(__file__).resolve().parents[1]
main=(root/'Tweak.m').read_text()
bar=(root/'WCDSnack319.inc').read_text()
toast=(root/'WCDToast318.inc').read_text()

def block(src,sig):
    pos=src.index(sig)
    return src[pos:src.index('\n}',pos)]

assert '@"正在添加"' in bar and '@"正在添加表情"' in bar
assert '正在添加' not in block(toast,'static NSInteger toastKind318(NSString *text){')
paint=block(bar,'static void snackPaint319(')
assert 'BOOL pending=adding||active;' in paint
assert paint.index('if(pending)tick=nil') < paint.index('snackClear319(s,v)') < paint.index('snackSpinner322(s,indicator)') < paint.index('snackImage319(s,tick')
assert 'animate&&!pending&&!sticker' in paint and 'snackTransitions322++' in paint
assert not any(t in bar for t in ('startAnimating','stopAnimating','indicator.hidden=','tick.hidden=','dispatch_after','addTarget:','addGestureRecognizer:'))
assert 'spinner.color=ink.oldInk' in bar and 's.adding322=NO' in bar
assert 'clearBubble322=[clear isKindOfClass:NSNumber.class]&&[clear boolValue]' in main
assert 'prefs176[clearBubbleKey322]=@(sender.on)' in main
assert 'if(self.groupIndex==G_bubble&&s==1)return clearBubble322?1:6;' in main
assert 'path.row?-10-(path.row-1):ClearBubbleRow322' in main
assert 'wcgUIKitMaterial247(bounds,radius,wcgGlassStyle548(YES),nil,YES)' in block(main,'static UIView *clearMaterial322(')
assert 'spare.clear322=old.clear322;' in main and 'spare.clear322!=clearBubble322' in main
assert 'surface.clear322!=clearBubble322' in block(main,'static BOOL chatPlainReady656(')
assert 'surface.clear322?(!surface.tint&&!text.tint)' in block(main,'static BOOL messageVoiceReady623(')
sync=block(main,'static void messageGlassSync608(UITableViewCell *cell){')
assert 'clearBubble322&&!messagePayment613(role)' in sync and 'surface.clear322==clear' in sync
assert '!clearBubble322&&voiceRow' in sync and '!clearBubble322&&candidates.lastObject.quote' in sync
assert 'if(!clear&&!tint)' in sync
new=block(main,'static WCGMessageSurface608 *messageNewSurface608(')
assert new.index('if(payment)') < new.index('clearMaterial322(') < new.index('buildCard661(')
assert 'bubbleMaterial322(bounds,radius,messageNeedsFlat610())' in main
assert 'old.clear322!=clearBubble322' in main and 'run.glass=bubbleMaterial322(' in main
assert 'if(!run.clear322)messageApplyTint608' in main and 'if(!clearBubble322)messageApplyTint608' in main
assert 'UIView *glass=messageMaterial610(bounds,12,flat)' in main # The video time badge is independent.
for key in ['adding','clear']:
    assert 'v[@"'+key+'"] intValue],127' in (root/'tests/TitleSimulator/TitleUI.m').read_text()
for path in sys.argv[1:]:
    trace=Path(path).read_text()
    assert trace.startswith('WCDGlass117 0.5.321 diagnostic')
    counters=dict(re.findall(r'(\w+)=(\d+)',next(s for s in trace.splitlines() if s.startswith("snack319 "))))
    assert counters['seen']==counters['mount']=='3' and counters['other']=='9' and counters['errors']=='0'
    assert re.search(r'MMSnackBarView rect=.*?\{408, 51\}.*?bg=0.00',trace)
    assert re.search(r'MMUIActivityIndicatorView rect=.*?\{27, 27\}.*?hidden=1',trace)
print('PASS loading, clear glass, cache separation, palette and optional device trace',len(sys.argv)-1)
