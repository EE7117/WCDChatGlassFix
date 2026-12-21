"""Guard that service glass lives inside the native card and follows reuse."""
from pathlib import Path
import re, sys, subprocess, tempfile
root=Path(__file__).resolve().parents[1]
main=(root/'Tweak.m').read_text()
body=(root/'WCDServiceCard301.inc').read_text()
def function(signature):
    start=main.index(signature)
    return main[start:main.index('\n}',start)]
kind=function('static WCGMessagePlateKind608 messageKindForName661(')
install=function('static void messageGlassInstall608(void){')
for name in ['ReaderMessageCellView','ImageReaderMessageCellView']:
    assert '@"'+name+'"' in kind and '@"'+name+'"' in body and '@"'+name+'"' in install
assert '!settingsSpec592(page)' in function('static UITableView *messageChatTable608(UITableViewCell *cell){')
select=function('static NSArray<WCGMessageCandidate608 *> *messageSelect608(')
assert select.index('return card?@[card]:@[];')<select.index('messageBody609(')
for guard in ('On176(G_bubble_article)','serviceBacking301(', 'serviceCover301(', 'serviceTitle301(',
              'if(plate)return nil','if(cover)return nil','candidate.anchor=plate','candidate.plate=plate',
              'candidate.artwork=@[cover]', 'old.anchor==v', 'v.layer.mask', 'addressBookNeutral558(v)'):
    assert guard in body
for token in ('UIWindow','contentOffset','UIKeyboard','dispatch_after','CADisplayLink',
              'layoutIfNeeded','addGestureRecognizer','setContentInset','setContentOffset','WCPay','TemplateMsg'):
    assert token not in body
place=function('static void messagePlaceSurface608(')
assert 'local=candidate.service301' in place and 'anchor.bounds:' in place
assert '[anchor insertSubview:surface.glass atIndex:0]' in place
assert 'UIViewAutoresizingFlexibleWidth|UIViewAutoresizingFlexibleHeight' in place
assert 'clip.recordCorners216=@(view.layer.maskedCorners)' in main and 'layer.maskedCorners==applied' in main
assert 'service301 rows=' in main and 'glass.userInteractionEnabled=NO' in main
assert '[clip restore]' in function('static void messageRestoreSurfaces608(NSArray<WCGMessageSurface608 *> *surfaces){')
assert 'messageClearCell608((UITableViewCell *)view)' in main
with tempfile.TemporaryDirectory() as tmp:
    exe=Path(tmp)/'service'
    subprocess.run(['cc','-std=c11','-Werror','-Wall','-Wextra',str(root/'tests/service301.c'),'-lm','-o',str(exe)],check=True)
    subprocess.run([exe],check=True)
if len(sys.argv)>1:
    data=Path(sys.argv[1]).read_text()
    assert 'chatClass=BaseMsgContentViewController' in data
    for name in ('ReaderMessageCellView','ImageReaderMessageCellView'):
        block=re.search(r'messageProbe610 row='+name+r' .*backed=0\n((?:  class=.*\n)+)',data)[1]
        assert 'class=UIView ' in block and 'class=MMWebImageView ' in block and 'class=RichTextView ' in block
    print('PASS diagnostic classes and previously unbacked reader rows')
print('PASS service301 mounting, reversible corners, reuse and no keyboard observers')
