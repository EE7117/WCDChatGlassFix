"""Run isolated title code on iOS 26 with XCUITest. No WeChat binaries or diagnostics."""
import json
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path

here = Path(__file__).resolve().parent
root = here.parents[1]

def prepare(dest):
    src = (root/'Tweak.m').read_text()
    ee7 = (root/'EE7Window.inc').read_text()
    def function(text, signature):
        start = text.index(signature)
        return text[start:text.index('\n}', start)+2]+'\n'
    helpers = function(ee7, 'static UIButtonConfiguration *nativeStyle246(void){')
    for signature in ('static BOOL isWithin(UIView *v, UIView *ancestor) {',
                      'static BOOL wcgArg(Method method, unsigned index, const char *types) {',
                      'static BOOL wcgReturnsObject(Method method) {',
                      'static Method messageOwnMethod613(Class cls,SEL sel){',
                      'static UIView *homeTitleHost(UILabel *label){'):
        helpers += function(src,signature)
    helpers += function(src,'static UIColor *rgb176(uint32_t rgb){')
    shutil.copy(root/'WCDMomentGeometry341.h',dest/'WCDMomentGeometry341.h')
    shutil.copy(here/'MomentsHost341.inc',dest/'MomentsHost341.inc')
    (dest/'ShareClassifier341.inc').write_text(function((root/'WCDMoments341.inc').read_text(),
        'static NSArray<UIView *> *momentShare341('))
    shutil.copy(root/'WCDSticker340.inc',dest/'WCDSticker340.inc')
    shutil.copy(here/'StickerHost340.inc',dest/'StickerHost340.inc')
    shutil.copy(root/'WCDEnvelopePad336.inc',dest/'WCDEnvelopePad336.inc')
    shutil.copy(here/'PadHost338.inc',dest/'PadHost338.inc')
    base=(root/'WCDSearchBase336.inc').read_text()
    (dest/'PadColor338.inc').write_text(function(base,'static BOOL headerNeutral336(')+function(base,'static BOOL headerColor336('))
    shutil.copy(root/'WCDVoIP333.inc',dest/'WCDVoIP333.inc')
    shutil.copy(here/'VoIPHost333.inc',dest/'VoIPHost333.inc')
    (dest/'Functions.inc').write_text(helpers)
    multi = function((root/'WCDPreferences.inc').read_text(), 'static UIButton *nativeBacking246(CGRect bounds,CGFloat radius){')
    for sig in ('static BOOL goodRect(CGRect r) {', 'static BOOL isChat(UIViewController *vc) {',
                'static BOOL install(Class cls, SEL sel, IMP replacement, IMP *original) {',
                'static void badgeInstallLife(Class cls,SEL sel,IMP replacement,IMP *previous) {'):
        multi += function(src,sig)
    multi += 'static char CallMenuKey652,PublishSheet299,ClearSheetSessionKey554;\n'
    multi += 'static BOOL cardOwned(UIView *view){return NO;}\n'
    multi += next(line for line in src.splitlines() if line.startswith('static NSString *labelText(UILabel *l) {'))+'\n'
    multi += function(src,'static UIControlEvents callEvent652(UIButton *button){')
    multi += function(src,'static UIScrollView *callPanel652(UIView *node,NSUInteger depth,NSUInteger *budget){')
    publish = (root/'WCDPublish299.inc').read_text()
    multi += function(publish,'static BOOL publishParts300(UIView *v,')
    multi += function(publish,'static BOOL publishShade301(UIView *panel,')
    (dest/'MultiFunctions.inc').write_text(multi)
    for name in ('WCDMultiGeometry307.h','WCDMultiSelect307.inc','WCDMultiForward310.inc'):
        shutil.copy(root/name,dest/name)
    shutil.copy(here/'MultiHost.inc',dest/'MultiHost.inc')
    shutil.copy(root/'WCDColdChat326.inc',dest/'WCDColdChat326.inc')
    shutil.copy(here/'ColdHost326.inc',dest/'ColdHost326.inc')
    shutil.copy(root/'WCDVoice331.inc',dest/'WCDVoice331.inc')
    shutil.copy(here/'VoiceHost331.inc',dest/'VoiceHost331.inc')
    (dest/'FlightFunctions331.inc').write_text(
        function(src,'static NSUInteger voiceFlightPose624(') +
        function(src,'static CGImageRef readerSourceImage599(') +
        function(src,'static UIImage *messageBackdropImage608('))
    shutil.copy(here/'AppearanceHost331.inc',dest/'AppearanceHost331.inc')
    for name in ('WCDAppearance331.inc','WCDColdAvatar332.inc','WCDSearchPan331.inc'):
        shutil.copy(root/name,dest/name)
    (dest/'RightPan331.inc').write_text(src[src.index('#import "WCDSearchPan331.inc"'):src.index('@interface WCGEdgeBack657')])
    shutil.copy(here/'HomeHost330.inc',dest/'HomeHost330.inc')
    shutil.copy(root/'WCDHomeEdge330.inc',dest/'WCDHomeEdge330.inc')
    (dest/'HomeFunctions330.inc').write_text(
        function(src,'static BOOL named(id v, NSString *part) {') +
        function(src,'static NSInteger mainPageKind(UIViewController *vc) {') +
        next(line for line in src.splitlines() if line.startswith('static NSInteger cardKind(UIViewController *vc){')))
    for name in ('WCDInputIcons315.inc','WCDHistory313.inc','WCDHistoryBase314.inc','WCDPageBase323.inc','WCDSnowScope313.inc','WCDNativeSurface246.inc','WCDPressPolicy246.h'):
        shutil.copy(root/name,dest/name)
    for name in ('WCDSnow291.inc','WCDSnowLayout.inc','WCDSnowSurface.h','WCDSnowRenderer.inc','WCDSnowReturn325.inc','WCDSnowArrival327.inc',
                 'WCDSnowPhysics.h','WCDSnowFlight292.h','WCDRainRenderer297.inc','WCDRain297.h','WCDRainSplash298.h'):
        shutil.copy(root/name,dest/name)
    shutil.copy(root/'WCDInApp317.inc',dest/'WCDInApp317.inc')
    shutil.copy(root/'WCDToast318.inc',dest/'WCDToast318.inc')
    shutil.copy(root/'WCDSnack319.inc',dest/'WCDSnack319.inc')
    shutil.copy(here/'SnackHost319.inc',dest/'SnackHost319.inc')
    shutil.copy(here/'GlassHost322.inc',dest/'GlassHost322.inc')
    bubble = src[src.index('@interface WCGTextMaterial655 :'):src.index('static void textSave655(')]
    for sig in ('static UIView *textTake655(', 'static NSInteger wcgGlassStyle548(BOOL clear){',
                'static BOOL wcgEffectHasStyle566(', 'static void markCardVisual661(',
                'static UIView *clearMaterial322(', 'static UIView *bubbleMaterial322(',
                'static BOOL previewClear322('):
        bubble += function(src,sig)
    (dest/'BubbleFunctions322.inc').write_text(bubble)
    shutil.copy(here/'ToastPlate320.inc',dest/'ToastPlate320.inc')
    shutil.copy(here/'ToastHost318.inc',dest/'ToastHost318.inc')
    shutil.copy(here/'BannerHost317.inc',dest/'BannerHost317.inc')
    shutil.copy(here/'SnowHost316.inc',dest/'SnowHost316.inc')
    shutil.copy(here/'InputIconHost315.inc',dest/'InputIconHost315.inc')
    shutil.copy(here/'HistoryHost.inc',dest/'HistoryHost.inc')
    shutil.copy(here/'HistoryBaseHost314.inc',dest/'HistoryBaseHost314.inc')
    shutil.copy(here/'BaseHost323.inc',dest/'BaseHost323.inc')
    shutil.copy(here/'BaseHost324.inc',dest/'BaseHost324.inc')
    shutil.copy(root/'WCDSheet324.inc',dest/'WCDSheet324.inc')
    history = function(ee7,'static BOOL MWEnableGlass242(UIVisualEffect *effect){')
    history += src[src.index('static void suppress(UIView *view, NSMutableArray<UIView *> *sources) {'):
                   src.index('static NSUInteger foldVisits,')]
    for sig in ('static UIView *remarkChild538(UIView *view,NSString *className){',
                'static UIView *chatInputBar293(UIViewController *chat){',
                'static CGRect readerSearchActionFrame620(CGRect field,CGRect bar,BOOL back){',
                'static BOOL contactHasPlateGlass541(UIView *view,UIView *plate,Class glassClass,NSUInteger depth,NSUInteger *budget){',
                'static UIVisualEffect *wcgUIKitEffect247(NSInteger style,BOOL interactive){',
                'static BOOL wcgTintEffect635(UIVisualEffect *effect,UIColor *tint){',
                'static UIView *wcgUIKitMaterial247(CGRect b,CGFloat radius,NSInteger style,UIColor *tint,BOOL interactive){',
                'static BOOL settingsHasFill530(UIView *view){',
                'static BOOL profileBackdropBehind532(UIView *host,UITableView *table){',
                'static void roomSearchImageRestore621(WCGSettingsCards530 *state){',
                'static void roomSearchFieldSync545(WCGSettingsCards530 *state,UISearchBar *bar,UITextField *field){',
                'static void restorePageBases176(void){',
                'static UIColor *levelBase323(UIColor *source,BOOL dark){',
                'static UIColor *sharedPageBase586(UITraitCollection *traits){',
                'static void paintPageBase586(UIView *view){',
                'static void paintListBase586(UITableView *table){',
                'static UITableView *pageMainTable586(UIView *root){',
                'static void paintSearchShell598(UISearchBar *bar){'):
        history += function(src,sig)
    history += function(src,'static NSMapTable<UIVisualEffectView *,NSNumber *> *wcgRegisteredEffects548(void){')
    history += function(src,'static BOOL cardRealGlass(UIView *v,NSUInteger depth,NSUInteger *budget){')
    history += function(src,'static CGRect searchRim325(')
    history += function(src,'static UIView *searchMount325(')
    (dest/'HistoryFunctions.inc').write_text(history)
    sheet = src[src.index('@interface WCGSettingsPanel592 :'):src.index('#import "WCDSheet324.inc"')]
    sheet += src[src.index('@interface WCGSearchAction619 :'):src.index('static CGRect readerSearchActionFrame620(')]
    sheet += src[src.index('static WCGSearchAction619 *searchActionPlate664('):src.index('static void noticeSearchPrime606(UIViewController *page,BOOL prepareLayout){')]
    extra = ''
    for sig in ('static BOOL addressBookNeutral558(UIView *view){',
                'static BOOL groupRoomNoExistingGlass545(UIView *host,UIView *region,NSUInteger budget){',
                'static BOOL contactCardSameFrame566(CGRect a,CGRect b){',
                'static BOOL ftsExtra334(Class cls){',
                'static BOOL historyChrome324(UIViewController *page){',
                'static BOOL directSearchOwner599(UIViewController *page,UIView *search){',
                'static UIView *groupMemberSearchPlate557(UIView *bar){',
                'static void paintReaderSearchBase604(UIView *root,UIView *search){'):
        extra += function(src,sig)
    (dest/'SheetFunctions324.inc').write_text(extra + sheet +
        function(src,'static void ftsHeader198(UIViewController *page){') +
        function(src,'static void ftsScopeSync324(UIViewController *page){'))
    (dest/'Shell.inc').write_text(src[src.index('@interface WCGGlassSurface : UIView'):
                                      src.index('static WCGGlassSurface *newGlass(')])
    for name in ('WCDTitleLift306.inc','WCDTitleButton305.inc','WCDTitle288.inc','WCDTitlePolicy303.h','WCDTitleRoute303.inc'):
        shutil.copy(root/name,dest/name)
    for name in ('Host.m','TitleUI.m'):
        shutil.copy(here/name,dest/name)
    shutil.copytree(here/'Titles.xcodeproj',dest/'Titles.xcodeproj')

def run(dest):
    devices = json.loads(subprocess.check_output(['xcrun','simctl','list','devices','available','-j']))['devices']
    phones = [(os,dev) for os in sorted(devices,reverse=True) if '.iOS-26-' in os
              for dev in devices[os] if dev['name'].startswith('iPhone ')]
    if not phones:
        raise SystemExit('No available iOS 26 iPhone simulator')
    os,phone = phones[0]
    print('TITLE306_UI',os,phone['name'],flush=True)
    subprocess.run(['xcrun','simctl','bootstatus',phone['udid'],'-b'],check=True,timeout=300)
    print('TITLE306_UI simulator ready',flush=True)
    cmd = ['xcodebuild','test','-project','Titles.xcodeproj','-scheme','Titles',
           '-destination','platform=iOS Simulator,id='+phone['udid'],
           '-derivedDataPath','Derived','-parallel-testing-enabled','NO']
    lines = []
    def record(line):
        lines.append(line)
        if any(token in line for token in ('error:', 'TITLE306_UI', 'Executed ', 'TEST SUCCEEDED',
                                            'Test Case ', 'Test Suite ', 'Testing started', ' t = ', 'CompileC ')):
            print(line[:900],flush=True)
    with subprocess.Popen(cmd,cwd=dest,stdout=subprocess.PIPE,stderr=subprocess.STDOUT,text=True) as result:
        for line in result.stdout:
            record(line.rstrip())
    output = '\n'.join(lines)
    if 'TITLE306_UI drag' not in output:
        for bundle in (dest/'Derived/Logs/Test').glob('*.xcresult'):
            extra = subprocess.run(['xcrun','xcresulttool','get','log','--path',str(bundle),'--type','console'],
                                   stdout=subprocess.PIPE,stderr=subprocess.STDOUT,text=True)
            for line in extra.stdout.splitlines():
                record(line)
    if result.returncode or 'testSticker340' not in output or 'testPad338' not in output or 'testVoIP333' not in output or 'testLooks331' not in output or 'testHomeEdge330' not in output or 'TEST SUCCEEDED' not in output or 'testRealTitleTracking' not in output or 'testMultiSelection' not in output or 'testFiveButtonSelection' not in output or 'testForwardMenu' not in output or 'testHistory313' not in output or 'testHistoryBackground314' not in output or 'testInputIcons315' not in output or 'testCold326' not in output or 'testSnow316' not in output or 'testBanner317' not in output or 'testToast318' not in output or 'testSnack319' not in output or 'testToastPlate320' not in output:
        print('\n'.join(line[:600] for line in lines[-22:]))
        raise SystemExit('Title simulator check did not complete successfully')

if __name__ == '__main__':
    if len(sys.argv)==3 and sys.argv[1]=='--prepare':
        prepare(Path(sys.argv[2]))
    else:
        with tempfile.TemporaryDirectory() as folder:
            prepare(Path(folder))
            run(Path(folder))
