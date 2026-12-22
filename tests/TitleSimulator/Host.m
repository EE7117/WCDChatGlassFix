// Standalone iOS test application. All title logic comes from the plugin.
#import <UIKit/UIKit.h>
#import <objc/message.h>
#import <objc/runtime.h>
#define title176() YES
#define On176(x) YES
#define supportsGlassOS661() YES
#define wcgSearchStyleSurface573(...) nil
#define nativeHost246(...) nil
#define wcgBuildSearchStyle661(...) nil
#define nativeBacking246(...) nil
static id nativeTracking246;
static void wsRememberButton292(UIButton *button, CGFloat radius);
#import "Functions.inc"
#import "WCDTitle288.inc"
#import "Shell.inc"
#import "WCDTitleRoute303.inc"
#import "MultiHost.inc"
#import "WCDColdChat326.inc"
#import "HistoryHost.inc"
#import "HistoryBaseHost314.inc"
#import "ColdHost326.inc"
#import "InputIconHost315.inc"
#import "SnowHost316.inc"
#import "BannerHost317.inc"
#import "ToastHost318.inc"
#import "SnackHost319.inc"
#import "ToastPlate320.inc"

@interface WCCustomNavigationBar : UINavigationBar @end
@implementation WCCustomNavigationBar @end
#import "HomeHost330.inc"
#import "AppearanceHost331.inc"
#import "VoIPHost333.inc"
#import "PadHost338.inc"
#import "MomentsHost341.inc"
#import "StickerHost340.inc"
@interface MMTitleView : UIView @end
@implementation MMTitleView @end
static int pixelsDuring=-1,pixelsRestored=-1;
@interface Stats : UILabel @end
@implementation Stats
- (NSString *)accessibilityLabel {
    NSMutableString *s=[NSMutableString string];
    titleReport305(s);
    titleReport306(s);
    CGFloat residual=0;
    NSUInteger measured=0;
    for(WCDTitleSurface289 *v in titleAnchors288.keyEnumerator){
        CALayer *visible=v.lift306.layer.presentationLayer;
        if(!visible)continue;
        measured++;
        CGRect a=visible.frame,b=v.bounds;
        residual=MAX(residual,fabs(a.origin.x-b.origin.x)+fabs(a.origin.y-b.origin.y)
            +fabs(a.size.width-b.size.width)+fabs(a.size.height-b.size.height));
    }
    [s appendFormat:@"measured=%lu residual=%.3f ",(unsigned long)measured,residual];
    [s appendFormat:@"bar=%lu caption=%lu narrow=%lu routed=%lu held=%lu",
        (unsigned long)titleBar290,(unsigned long)titlePanel290,
        (unsigned long)titleNarrowDirect303,(unsigned long)titleRouted303,
        (unsigned long)titleProtected303];
    [s appendFormat:@" during=%d restored=%d",pixelsDuring,pixelsRestored];
    return [s stringByReplacingOccurrencesOfString:@"\n" withString:@" "];
}
@end

// Compare actual composited crops at rest, during the press and after release.
// Kept in the fixture only. The plugin itself never snapshots the screen.
static NSData *crop(UIWindow *window){
    const size_t width=164,height=76;
    UIGraphicsImageRendererFormat *format=[UIGraphicsImageRendererFormat defaultFormat];
    format.scale=1;
    format.opaque=YES;
    format.preferredRange=UIGraphicsImageRendererFormatRangeStandard;
    UIGraphicsImageRenderer *renderer=[[UIGraphicsImageRenderer alloc]
        initWithSize:CGSizeMake(width,height) format:format];
    __block BOOL drawn=NO;
    UIImage *image=[renderer imageWithActions:^(UIGraphicsImageRendererContext *ctx){
        CGRect r=window.bounds;
        r.origin=CGPointMake(width*.5-r.size.width*.5,height*.5-r.size.height*.14);
        drawn=[window drawViewHierarchyInRect:r afterScreenUpdates:YES];
    }];
    if(!drawn||!image.CGImage)return nil;
    NSMutableData *pixels=[NSMutableData dataWithLength:width*height];
    CGColorSpaceRef gray=CGColorSpaceCreateDeviceGray();
    CGContextRef context=CGBitmapContextCreate(pixels.mutableBytes,width,height,8,width,gray,kCGImageAlphaNone);
    CGColorSpaceRelease(gray);
    if(!context)return nil;
    CGContextDrawImage(context,CGRectMake(0,0,width,height),image.CGImage);
    CGContextRelease(context);
    return pixels;
}
static int changed(NSData *a,NSData *b){
    if(!a.length||a.length!=b.length)return -1;
    const uint8_t *x=a.bytes,*y=b.bytes;
    int count=0;
    for(NSUInteger i=0;i<a.length;i++)if(abs(x[i]-y[i])>=5)count++;
    return count;
}
@interface TestWindow : UIWindow
@property(nonatomic,strong) NSData *baseline;
@property(nonatomic) BOOL sampled;
@end
@implementation TestWindow
- (void)sendEvent:(UIEvent *)event {
    if(!self.sampled&&event.type==UIEventTypeTouches&&
       event.allTouches.anyObject.phase==UITouchPhaseBegan){
        self.sampled=YES;
        self.baseline=crop(self);
        dispatch_after(dispatch_time(DISPATCH_TIME_NOW,200*NSEC_PER_MSEC),dispatch_get_main_queue(),^{
            pixelsDuring=changed(self.baseline,crop(self));
        });
        dispatch_after(dispatch_time(DISPATCH_TIME_NOW,1700*NSEC_PER_MSEC),dispatch_get_main_queue(),^{
            pixelsRestored=changed(self.baseline,crop(self));
            self.baseline=nil;
        });
    }
    [super sendEvent:event];
    if(event.type==UIEventTypeTouches)titleAfterEvent288(self,event.allTouches.anyObject);
}
@end

static UILabel *caption(CGRect bounds,NSString *text){
    UILabel *label=[[UILabel alloc] initWithFrame:bounds];
    label.text=text;
    label.textAlignment=NSTextAlignmentCenter;
    label.numberOfLines=2;
    label.font=[UIFont systemFontOfSize:15 weight:UIFontWeightMedium];
    return label;
}

static void installTitles(UIView *root){
    // Retain the 304 two-line and wide independent caption in addition
    // to all four geometries in the 305 reports.
    CGSize sizes[]={{124,38},{125,38},{51,38},{94,44},{93,36},{132,36}};
    NSArray *names=@[@"发现",@"通讯录",@"聊",@"聊天\n副标题",@"群成员",@"聊天信息"];
    CGFloat w=root.bounds.size.width,h=root.bounds.size.height;
    for(NSUInteger i=0;i<names.count;i++){
        CGRect frame=CGRectMake(0,h*(.14+i*.125)-27,w,54);
        WCCustomNavigationBar *bar=[[WCCustomNavigationBar alloc] initWithFrame:frame];
        [root addSubview:bar];
        CGFloat width=sizes[i].width,height=sizes[i].height;
        CGRect box=CGRectMake((w-width)/2,(54-height)/2,width,height);
        MMTitleView *slot=[[MMTitleView alloc] initWithFrame:CGRectMake((w-1)/2,9,1,36)];
        [bar addSubview:slot];
        CGRect local=CGRectOffset(box,-slot.frame.origin.x,-slot.frame.origin.y);
        UILabel *label=caption(local,names[i]);
        [slot addSubview:label];
        if(i>=4){
            WCDTitleSurface289 *surface=titleBacking288(local,height/2,slot);
            if(!surface)continue;
            [slot insertSubview:surface belowSubview:label];
            titleCaption290(surface,label,slot);
        }else{
            WCDTextGlass289 *shell=[[WCDTextGlass289 alloc] initWithFrame:box];
            shell.titleAnchor288=label;
            [bar addSubview:shell];
            if(![shell configureRadius:height/2])continue;
            [shell syncMaterial289];
            [shell.contentView addSubview:caption(shell.contentView.bounds,names[i])];
            label.alpha=0;
        }
    }
    Stats *stats=[[Stats alloc] initWithFrame:CGRectMake(12,h*.855,w-24,40)];
    stats.text=@"Title diagnostics";
    stats.isAccessibilityElement=YES;
    stats.accessibilityIdentifier=@"stats";
    [root addSubview:stats];
}

@interface Delegate : UIResponder <UIApplicationDelegate>
@property(nonatomic,strong) UIWindow *window;
@end
@implementation Delegate
- (BOOL)application:(UIApplication *)app didFinishLaunchingWithOptions:(NSDictionary *)options {
    titleInstall303();
    if([NSProcessInfo.processInfo.arguments containsObject:@"-Sticker340"]){
        self.window=[[UIWindow alloc] initWithFrame:UIScreen.mainScreen.bounds];
        fixtureSticker340(self.window);
        return YES;
    }
    if([NSProcessInfo.processInfo.arguments containsObject:@"-Pad338"]){
        self.window=[[UIWindow alloc] initWithFrame:UIScreen.mainScreen.bounds];
        fixturePad338(self.window);
        return YES;
    }
    if([NSProcessInfo.processInfo.arguments containsObject:@"-Calls333"]){
        self.window=[[VoIPMainWindow alloc] initWithFrame:UIScreen.mainScreen.bounds];
        fixtureCalls333(self.window);
        return YES;
    }
    if([NSProcessInfo.processInfo.arguments containsObject:@"-Banner317"]){
        self.window=[[QuickReplyMsgWindow alloc] initWithFrame:UIScreen.mainScreen.bounds];
        installBannerFixture317(self.window);
        return YES;
    }
    self.window=[[TestWindow alloc] initWithFrame:UIScreen.mainScreen.bounds];
    if([NSProcessInfo.processInfo.arguments containsObject:@"-Looks331"]){
        installAppearanceFixture331(self.window);
        return YES;
    }
    if([NSProcessInfo.processInfo.arguments containsObject:@"-Home330"]){
        installHomeFixture330(self.window);
        return YES;
    }
    if([NSProcessInfo.processInfo.arguments containsObject:@"-Cold326"]){
        installColdFixture326(self.window);
        return YES;
    }
    if([NSProcessInfo.processInfo.arguments containsObject:@"-Plate320"]){
        installPlateFixture320(self.window);
        return YES;
    }
    if([NSProcessInfo.processInfo.arguments containsObject:@"-Snack319"]){
        installSnackFixture319(self.window);
        return YES;
    }
    if([NSProcessInfo.processInfo.arguments containsObject:@"-Toast318"]){
        installToastFixture318(self.window);
        return YES;
    }
    if([NSProcessInfo.processInfo.arguments containsObject:@"-Snow316"]){
        installSnowFixture316(self.window);
        return YES;
    }
    if(fixtureInput315()){
        installInputFixture315(self.window);
        return YES;
    }
    if([NSProcessInfo.processInfo.arguments containsObject:@"-History314"]){
        installHistoryBaseFixture314(self.window);
        return YES;
    }
    if([NSProcessInfo.processInfo.arguments containsObject:@"-History313"]){
        installHistoryFixture313(self.window);
        return YES;
    }
    if([NSProcessInfo.processInfo.arguments containsObject:@"-Multi307"]){
        installMultiFixture307(self.window);
        return YES;
    }
    self.window.rootViewController=[UIViewController new];
    [self.window makeKeyAndVisible];
    UIView *root=self.window.rootViewController.view;
    root.backgroundColor=UIColor.systemGroupedBackgroundColor;
    [root layoutIfNeeded];
    installTitles(root);
    return YES;
}
@end
int main(int argc,char **argv){
    @autoreleasepool {return UIApplicationMain(argc,argv,nil,NSStringFromClass(Delegate.class));}
}
