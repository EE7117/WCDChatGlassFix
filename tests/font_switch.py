"""Font and reply integration. Compile the actual state and direction branches without UIKit."""
import subprocess
import tempfile
from pathlib import Path

root = Path(__file__).resolve().parents[1]
fonts = (root / 'WCDFonts.inc').read_text()
glass = (root / 'Tweak.m').read_text()

def function(source, signature):
    start = source.index('static ' + signature)
    return source[start:source.index('\n}', start)+2]

assert glass.count('fontLoad180(NSUserDefaults.standardUserDefaults);') == 1
assert glass.count('__attribute__((constructor))') == 1
for forbidden in ('Gesture', 'Launcher', 'numberOfTouches', 'UIWindowDidBecomeKeyNotification',
                  '__attribute__((constructor))', 'G_master', 'On176(', 'MWSetEnabled179'):
    assert forbidden not in fonts, forbidden
for token in ['@"WCFontSwitch"', '@"selection.plist"', 'record[@"file"]', 'faces.firstObject',
              'WCDGlass117.FontEnabled', 'WCFontSwitch.dylib', 'NSClassFromString(@"WCFSSelection")',
              'selection.variants.countLimit = 192', 'UIFontDescriptorTraitMonoSpace', '@"emoji"',
              '@"symbol"', '@"icon"', 'NSFileCoordinator', 'NSDataWritingAtomic',
              'WCD117FSFontDepth', 'fontEnabled180()', 'WCD117FSRestoreSystemFont',
              '启用自定义字体', '从文件导入字体', '字体诊断', '恢复系统字体', '当前效果预览']:
    assert token in fonts, token
assert '@[@(FontRow180),@(-1),@(-2)]' in glass
assert 'items insertObject:@(FontRow180)' in glass
assert 'WCDGlassSettings176Font *fonts=[WCDGlassSettings176Font new]' in glass
assert 'if(fontDeferred180)' in fonts and 'fontDeferred180=YES;' in fonts
assert fonts.index('if(fontLegacy180)return;',fonts.index('static void fontLoad180')) < fonts.rindex('WCD117FSInitializeFontStore();')
assert fonts.index('WCD117FSWriteManifest(directory, @{@"file":') < fonts.index('WCD117FSPublishSelection(font, nil)')
assert 'WCD117FSRestoreSystemFont' not in function(fonts,'void fontReset180(')
assert fonts.count('method_setImplementation(') == 1
assert fonts.count('WCD117FSInstallTypography();') == 1
gate = function(fonts,'void fontActivate180(')
gate = gate.replace('static dispatch_once_t once;', 'static int once;').replace(
    'dispatch_once(&once,^{ WCD117FSInstallTypography(); });','if(!once){++count;once=1;}').replace(
    '[NSUserDefaults.standardUserDefaults setBool:enabled forKey:fontSwitchKey180];','saved=enabled;')
fixture = r"""
#include <stdatomic.h>
#include <stdbool.h>
#include <math.h>
#include <assert.h>
typedef bool BOOL;
#define NO false
#define YES true
typedef double CGFloat;
typedef struct {struct { double x,y; } origin; struct { double width,height; } size;} CGRect;
#define CGRectGetMinX(t) (t).origin.x
#define CGRectGetMaxX(t) ((t).origin.x+(t).size.width)
#define CGRectGetMidX(t) ((t).origin.x+(t).size.width*.5)
#define CGRectGetMinY(t) (t).origin.y
static int count=0;
static BOOL saved, ready, fontLegacy180;
static atomic_bool fontActive180;
static atomic_uint WCD182Revision;
static unsigned readerRefreshes;
static void WCD183RefreshReaders(void){readerRefreshes++;}
static BOOL WCD182RetryPending=YES, registered;
static void WCD182RegisterFont(BOOL state){registered=state;}
static BOOL fontReady180(void){return ready&&!fontLegacy180;}
""" + gate + function(glass,'BOOL goodRect(') + function(glass,'BOOL messageWholePaint610(') + function(glass,'BOOL messageIncomingSide614(') + r"""
int main(void){
    fontActivate180(YES,NO);
    assert(!fontActive180&&!registered&&!saved&&!count&&WCD182RetryPending);
    ready=YES; fontLegacy180=YES;
    fontActivate180(YES,YES);
    assert(!fontActive180&&!registered&&!saved&&!count&&WCD182RetryPending);
    fontLegacy180=NO;
    fontActivate180(YES,NO);
    assert(fontActive180&&registered&&!saved&&count==1&&WCD182Revision==1);
    for(unsigned int i=0;i<1000;i++){
        fontActivate180(NO,YES);
        assert(ready&&!fontActive180&&!registered&&!saved&&!WCD182RetryPending);
        fontActivate180(YES,YES);
        assert(ready&&fontActive180&&registered&&saved&&count==1&&WCD182Revision==3+i*2);
    }
    ready=NO;
    fontActivate180(YES,YES);
    assert(!fontActive180&&!saved&&count==1&&readerRefreshes==2001);

    // Reproduce a narrow outgoing text reply and a wider reference, then mirror it.
    CGRect row={{0,0},{440,98}}, reply={{329,5},{45,42}}, plate={{329,5},{50,42}};
    CGRect ref={{256,51},{118,35}}, none={{0,0},{0,0}};
    assert(!messageIncomingSide614(reply,plate,row));
    assert(!messageIncomingSide614(ref,none,row));
    reply.origin.x=66;plate.origin.x=61;ref.origin.x=66;
    assert(messageIncomingSide614(reply,plate,row));
    assert(messageIncomingSide614(ref,none,row));
    reply.size.width=308;plate.size.width=313;
    assert(messageIncomingSide614(reply,plate,row));
    plate.origin.x=66;
    assert(!messageIncomingSide614(reply,plate,row));
}
"""
with tempfile.TemporaryDirectory() as temp:
    binary = Path(temp) / 'font_reply'
    subprocess.run(['cc','-std=c11','-Wall','-Wextra','-Werror','-O2','-x','c','-','-o',str(binary)],
                   input=fixture,text=True,check=True)
    subprocess.run([str(binary)],check=True)
print('PASS font routing, 1000 pause/resume cycles, no font gestures, six reply alignment checks.')
