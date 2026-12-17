"""Exercise the logged search geometry, font startup gates and Flutter resource contract."""
import json
from pathlib import Path
import re
import subprocess
import tempfile

root = Path(__file__).resolve().parents[1]
main = (root / 'Tweak.m').read_text()
fonts = (root / 'WCDFonts.inc').read_text()
assets = (root / 'WCDFontRender.inc').read_text()
views = (root / 'WCDPreferences.inc').read_text()


def function(source, signature):
    start = source.index('static ' + signature)
    return source[start:source.index('\n}', start)+2]


header = views.split('@implementation WCDSettingsSearchHeader182', 1)[1].split('@end', 1)[0]
assert header.index('[self addSubview:_capsule]') < header.index('[self addSubview:_field]')
assert 'preferenceSearchFrame182(self.bounds)' in header
assert '_capsule.frame=rect' in header and '_field.frame=rect' in header
assert 'CGRectInset' not in header and 'UISearchBar' not in header
assert 'icon.userInteractionEnabled=NO' in header
assert 'UIControlEventEditingChanged' in main.split('WCDSettingsSearchHeader182 *header=',1)[1].split('}',1)[0]
assert 'textFieldShouldReturn:' in main and 'filterChanged182:' in main
assert 'field.text stringByTrimmingCharactersInSet:' in main
assert 'self.matches=items;' in main
assert 'dispatch_once' not in function(fonts, 'void WCD117FSInitializeFontStore')
assert 'UIApplicationProtectedDataDidBecomeAvailable' in main
startup = main.split('__attribute__((constructor)) static void start',1)[1]
assert startup.index('fontLoad180(') < startup.index('setup();')
for event in ['UIApplicationDidFinishLaunchingNotification','UIApplicationDidBecomeActiveNotification',
              'UISceneWillEnterForegroundNotification','UIWindowDidBecomeKeyNotification',
              'UIApplicationProtectedDataDidBecomeAvailable']:
    scope = startup.split('addObserverForName:'+event,1)[1].split('}];',1)[0]
    assert 'WCD182RecoverFont(' in scope, event
assert 'fontActivate180(YES,NO);' in function(fonts,'void WCD182RecoverFont')
assert 'WCD182Importing' in fonts and 'WCD182RetryPending=NO' in function(fonts,'void fontActivate180')
assert 'objc_getAssociatedObject(window,&WCD182WindowRevision)' in fonts
assert 'WCD182InstallAttachment(cls)' in fonts
assert function(fonts,'void WCD182InstallAttachment').count('original(view,selector);') == 1
assert 'layoutSubviews' not in fonts and 'layoutSubviews' not in assets
assert all(k in fonts for k in ['field.markedTextRange','field.secureTextEntry','view.isFirstResponder'])
assert 'setAttributedPlaceholder:' in fonts
assert 'kCTFontManagerScopeProcess' in assets and 'kCTFontManagerScopePersistent' not in assets
assert 'WCD182OwnedFontURL' in assets
assert function(assets,'void WCD182InstallAssets').count('original(bundle,selector,name,extension)') == 1
assert 'hasSuffix:@"flutter_assets"' in assets and '[source hasPrefix:app]' in assets
assert 'NSClassFromString(@"FlutterViewController")' in assets
assert 'WCD182ResolvingAssets=NO' in assets and 'WCD182ResolvingAssets=YES' in assets
assert 'return mapped?:path;' in assets
assert 'if(!complete)[fm removeItemAtPath:root' in assets
assert 'WCD182FontReport()' in main and 'WCD182FontReport()' in fonts

program = r"""
#include <assert.h>
#include <stdbool.h>
#include <math.h>
typedef bool BOOL;
typedef double CGFloat;
typedef struct {struct {double x,y;} origin;struct {double width,height;} size;} CGRect;
#define CGRectZero ((CGRect){{0,0},{0,0}})
#define CGRectMake(x,y,w,h) ((CGRect){{(x),(y)},{(w),(h)}})
#define CGRectGetMinX(r) ((r).origin.x)
#define CGRectGetMidY(r) ((r).origin.y+(r).size.height*.5)
#define MIN fmin
""" + function(views,'CGRect preferenceSearchFrame182') + function(fonts,'BOOL WCD182CanRetry') + r"""
int main(void){
    double test[]={0,440,320,393,440,956,440,0,28,NAN,INFINITY};
    for(unsigned i=0;i<sizeof(test)/sizeof(test[0]);i++){
        CGRect r=preferenceSearchFrame182(CGRectMake(0,0,test[i],60));
        if(!isfinite(test[i])||test[i]<=28){assert(!r.size.width&&!r.size.height);continue;}
        assert(r.origin.x==14 && r.origin.x+r.size.width==test[i]-14);
        assert(r.origin.y==7 && r.size.height==46);
        if(test[i]==440)assert(r.size.width==412);
    }
    for(int width=300;width<=1366;++width){
        CGRect r=preferenceSearchFrame182(CGRectMake(10,9,width,60));
        assert(r.origin.x+r.size.width*.5==10+width*.5);
        assert(r.origin.y+r.size.height*.5==39);
    }
    for(unsigned i=0;i<32;i++)for(unsigned tries=0;tries<=5;tries++){
        bool unlocked=i&1,legacy=i&2,working=i&4,pending=i&8,active=i&16;
        bool retry=WCD182CanRetry(unlocked,legacy,working,pending,active,tries);
        if(legacy||working||active||!pending)assert(!retry);
        else if(unlocked)assert(retry);
        else assert(retry==(tries<3));
    }
}
"""
with tempfile.TemporaryDirectory() as tmp:
    binary = Path(tmp) / 'geometry'
    subprocess.run(['cc','-std=c11','-Wall','-Wextra','-Werror','-x','c','-','-lm','-o',str(binary)],
                   input=program, text=True, check=True)
    subprocess.run([str(binary)], check=True)

# The iOS code uses NSBundle + NSFileManager. Exercise its directory layout
# on a local fixture, using the actual family inventory and a separate source.
aliases = re.findall(r'@"([^"]+)"',function(assets,'NSArray<NSString *> *WCD182TextFamilies'))
assert len(aliases)==len(set(aliases))
assert set(['.AppleSystemUIFont','CupertinoSystemText','PingFang SC','WeChatSans'])<=set(aliases)
assert not any('icon' in x.lower() or 'symbol' in x.lower() for x in aliases)
assert 'if(![families containsObject:family])[output addObject:entry]' in assets
assert 'target=[result stringByAppendingPathComponent:manifest]' in assets
assert 'writeToFile:target options:NSDataWritingAtomic' in assets
with tempfile.TemporaryDirectory() as tmp:
    base=Path(tmp)
    source=base/'App.framework/flutter_assets'
    view=base/'Runtime/flutter_assets'
    (source/'packages/icons').mkdir(parents=True)
    view.mkdir(parents=True)
    (source/'packages/icons/file').write_bytes(b'icon font')
    (base/'font.ttf').write_bytes(b'font fixture')
    icons={'family':'packages/icons/IconFont','fonts':[{'asset':'packages/icons/file','weight':400}]}
    original=json.dumps([icons,{'family':'PingFang SC','fonts':[{'asset':'old'}]}])
    (source/'FontManifest.json').write_text(original)
    (view/'packages').symlink_to(source/'packages')
    (view/'WCDGlass117-Text.ttf').symlink_to(base/'font.ttf')
    (view/'FontManifest.json').write_text(json.dumps([icons]+[
        {'family':name,'fonts':[{'asset':'WCDGlass117-Text.ttf'}]} for name in aliases]))
    parsed=json.loads((view/'FontManifest.json').read_text())
    assert parsed[0]==icons
    for i,entry in enumerate(parsed):
        resolved=view/entry['fonts'][0]['asset']
        assert resolved.read_bytes()==(b'font fixture' if i else b'icon font')
    assert (source/'FontManifest.json').read_text()==original
print('PASS search bounds (0 -> 440 -> rotation), 192 retry cases, renderer guards and Flutter fixture.')
