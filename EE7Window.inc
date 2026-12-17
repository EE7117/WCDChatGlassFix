// EE7浮窗 for WCDGlass117. Based on the paired-window implementation at
// WCDMiniWindow 1.0.6 (44a8b58). Included in Tweak.m; no second initializer.
#import <UIKit/UIKit.h>
#import <QuartzCore/QuartzCore.h>
#import <objc/runtime.h>
#import <objc/message.h>
#import "MiniGeometry.h"

static NSString *const MWVersion=@"1.0.8";
static NSString *const MWEnabledKey179=@"WCDGlass117.EE7WindowEnabled";
static NSString *const MWLabel179=@"EE7浮窗";
static BOOL MWEnabled179,MWLegacy179,MWInstalled179;
static BOOL homeMiniInstall179(Class mini);
static void MWLoadPreference179(NSUserDefaults *defaults){
    id raw=[defaults objectForKey:MWEnabledKey179];
    MWLegacy179=NSClassFromString(@"WCDMWSession")&&NSClassFromString(@"WCDMWWindow");
    MWEnabled179=!MWLegacy179&&(![raw isKindOfClass:NSNumber.class]||[raw boolValue]);
}
static char MWSessionKey,MWRouteKey;
static Class MWMiniNavigation;
static NSString *MWName(id object){
    return object?NSStringFromClass([object class]):@"-";
}
static BOOL MWKind(id object,NSString *name){
    Class type=NSClassFromString(name);
    return type&&[object isKindOfClass:type];
}
// Inspect a handful of app identity getters on WA containers only at
// launch/float boundaries. No KVC, view loading, URL, title or account logs.
@interface WCD117MWIdentity190 : NSObject
@property(nonatomic,copy) NSString *appID,*appAccount;
@property(nonatomic) BOOL ambiguous;
@property(nonatomic,weak) id entry191;
@property(nonatomic) CFTimeInterval tapped191;
@end
@implementation WCD117MWIdentity190
@end

static NSUInteger MWMatched190,MWLater190,MWNoKey190,MWCovers190,MWResumes190,MWDeferred190;
static id MWRead190(id owner,NSString *key){
    if(!owner)return nil;
    @try{
        if([owner isKindOfClass:NSDictionary.class])return [(NSDictionary *)owner objectForKey:key];
        Class cls=object_getClass(owner);
        if(!cls||class_isMetaClass(cls)||![NSStringFromClass(cls) hasPrefix:@"WA"])return nil;
        SEL sel=NSSelectorFromString(key);
        Method m=class_getInstanceMethod(cls,sel);
        if(!m||method_getNumberOfArguments(m)!=2)return nil;
        char ret[16]={0};method_getReturnType(m,ret,sizeof(ret));
        if(ret[0]!='@'||ret[1]=='?')return nil;
        return ((id(*)(id,SEL))objc_msgSend)(owner,sel);
    }@catch(__unused NSException *error){return nil;}
}
static void MWCollect190(WCD117MWIdentity190 *key,id info){
    if(!info||key.ambiguous)return;
    for(NSString *name in @[@"appId",@"appID",@"appid",@"m_nsAppId",@"m_nsAppID",@"m_appId",@"m_appID",
        @"appBrandAppId",@"appBrandAppID",@"appBrandID",@"appBrandId",@"appUserName",@"appUsername",
        @"m_nsAppUserName",@"m_nsAppUsername",@"m_nsUsrName",@"userName",@"username"]){
        NSString *raw=MWRead190(info,name);
        if(![raw isKindOfClass:NSString.class]||raw.length>64||raw.length<12)continue;
        NSString *value=raw.lowercaseString;
        MWKeyType190 type=MWKeyKind190(value.UTF8String,value.length);
        if(type==MWUnknown190)continue;
        NSString *prior=type==MWAppID190?key.appID:key.appAccount;
        if(prior&&![prior isEqualToString:value]){key.ambiguous=YES;return;}
        if(type==MWAppID190)key.appID=value;else key.appAccount=value;
    }
}
static void MWFromAppInfo191(WCD117MWIdentity190 *key,id owner);
static WCD117MWIdentity190 *MWIdentify190(UINavigationController *nav){
    if(!nav||![nav isKindOfClass:MWMiniNavigation])return nil;
    WCD117MWIdentity190 *key=[WCD117MWIdentity190 new];
    @try{
        UIViewController *top=nav.topViewController,*first=nav.viewControllers.firstObject;
        NSArray *owners=top?(first&&first!=top?@[nav,top,first]:@[nav,top]):@[nav];
        for(id owner in owners)MWCollect190(key,owner);
        if(!key.appID&&!key.ambiguous){
            for(id owner in owners){
                MWFromAppInfo191(key,owner);
                if(key.appID||key.ambiguous)break;
                for(NSString *path in @[@"appConfig",@"appBrandConfig",@"launchInfo",@"launchParams",
                    @"launchOptions",@"waApp",@"appContext",@"appInstance",@"app",@"m_oAppConfig",@"m_oLaunchParams"]){
                    id info=MWRead190(owner,path);
                    if(!info||info==owner)continue;
                    MWCollect190(key,info);
                    if(!key.appID&&!key.ambiguous)MWFromAppInfo191(key,info);
                    if(key.appID||key.ambiguous)break;
                }
                if(key.appID||key.ambiguous)break;
            }
        }
    }@catch(__unused NSException *error){return nil;}
    return (key.appID||key.appAccount||key.entry191||key.ambiguous)?key:nil;
}
static BOOL MWConflict191(WCD117MWIdentity190 *a,WCD117MWIdentity190 *b);
static BOOL MWMatches190(UINavigationController *nav,WCD117MWIdentity190 *a,
                         UINavigationController *other,WCD117MWIdentity190 *b){
    if(a.entry191&&a.entry191==b.entry191&&!MWConflict191(a,b))return YES;
    return MWSameApp190(nav&&nav==other,a.ambiguous||b.ambiguous,
        a.appID&&b.appID,[a.appID isEqualToString:b.appID],
        a.appAccount&&b.appAccount,[a.appAccount isEqualToString:b.appAccount]);
}

static MWLoader MWLoadingPage(UIViewController *page){
    MWLoader loader=MWLoaderForName(MWName(page).UTF8String);
    if(loader!=MWNotLoader)return loader;
    if(MWKind(page,@"WAGameCircleProgressLoadingViewController"))return MWGameLoader;
    return MWKind(page,@"WACircleProgressLoadingViewController")?MWWebLoader:MWNotLoader;
}
static BOOL MWOnlyWide(UIInterfaceOrientationMask mask){
    return (mask&UIInterfaceOrientationMaskLandscape)&&!(mask&UIInterfaceOrientationMaskPortrait);
}
static MWBox MWBoxFrom(CGRect r){
    return (MWBox){r.origin.x,r.origin.y,r.size.width,r.size.height};
}
static CGRect MWRect(MWBox b){return CGRectMake(b.x,b.y,b.w,b.h);}
static BOOL MWSame(CGAffineTransform a,CGAffineTransform b){
    return fabs(a.a-b.a)<.00001&&fabs(a.d-b.d)<.00001&&
           fabs(a.b-b.b)<.00001&&fabs(a.c-b.c)<.00001&&
           fabs(a.tx-b.tx)<.01&&fabs(a.ty-b.ty)<.01;
}
static BOOL MWInside(UIView *part,UIView *owner){
    return part&&owner&&(part==owner||[part isDescendantOfView:owner]);
}
static BOOL MWShown(UIView *view){
    return view&&!view.hidden&&view.alpha>.05&&view.window;
}
static BOOL MWEligible(UINavigationController *nav){
    UIViewController *top=nav.topViewController;
    return MWKind(nav,@"WAUINavigationController")&&
        (MWKind(top,@"WAGameViewController")||MWKind(top,@"WAWebViewController"));
}
static BOOL MWActive(UIWindow *window){
    return window&&window.isKeyWindow&&!window.hidden&&window.windowLevel==UIWindowLevelNormal&&
        window.windowScene.activationState==UISceneActivationStateForegroundActive;
}
// The 190 trace shows the same concrete cell in Recent and My Mini
// Programs. Read only an app-scoped object, never a title, image or index.
static char MWPendingKey191;
static NSUInteger MWEntries191,MWKeys191,MWMoved191,MWVacantCount191,MWHeld191,MWPushes191;
static WCD117MWIdentity190 *MWMerge191(WCD117MWIdentity190 *a,WCD117MWIdentity190 *b){
    if(!a)return b;
    if(!b)return a;
    WCD117MWIdentity190 *key=[WCD117MWIdentity190 new];
    key.ambiguous=MWConflict191(a,b);
    key.appID=b.appID?:a.appID;
    key.appAccount=b.appAccount?:a.appAccount;
    key.entry191=a.entry191?:b.entry191;
    return key;
}
static BOOL MWConflict191(WCD117MWIdentity190 *a,WCD117MWIdentity190 *b){
    return a.ambiguous||b.ambiguous||
        (a.appID&&b.appID&&![a.appID isEqualToString:b.appID])||
        (a.appAccount&&b.appAccount&&![a.appAccount isEqualToString:b.appAccount]);
}
static void MWFromAppInfo191(WCD117MWIdentity190 *key,id owner){
    if(!owner||key.ambiguous)return;
    for(NSString *field in @[@"appInfo",@"weAppInfo",@"appBrandInfo",@"appBrandContact",
            @"m_oAppInfo",@"m_oWeAppInfo",@"m_oAppBrandInfo",@"miniProgramInfo"]){
        id info=MWRead190(owner,field);
        if(!info||info==owner)continue;
        MWCollect190(key,info);
        NSString *kind=MWName(info);
        if(!key.entry191&&[kind hasPrefix:@"WA"]&&
            ([kind hasSuffix:@"AppInfo"]||[kind hasSuffix:@"AppBrandInfo"]||
             [kind hasSuffix:@"AppBrandContact"]))key.entry191=info;
        if(key.ambiguous||key.appID)return;
    }
}
// Called by the existing window observer before UIKit handles touch-up.
// No selection delegate interception, touch cancellation or additional hook.
static void MWEntryTouch191(UIWindow *window,UITouch *touch){
    if(!MWEnabled179||!MWInstalled179||!window)return;
    if(!touch||touch.phase==UITouchPhaseBegan||touch.phase==UITouchPhaseCancelled){
        if(objc_getAssociatedObject(window,&MWPendingKey191))
            objc_setAssociatedObject(window,&MWPendingKey191,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
        return;
    }
    if(touch.phase!=UITouchPhaseEnded||!touch.view||!window.isKeyWindow||
       touch.tapCount!=1||touch.window!=window||!MWKind(window,@"iConsoleWindow"))return;
    UIView *node=touch.view;
    for(int i=0;node&&i<10;i++,node=node.superview){
        if([node isKindOfClass:UITableView.class]||[node isKindOfClass:UITableViewCell.class])return;
        if(![node isKindOfClass:UICollectionView.class])continue;
        UICollectionView *list=(UICollectionView *)node;
        if(list.dragging||list.decelerating||list.hidden)return;
        UIView *parent=list.superview;
        for(int j=0;parent&&j<6;j++,parent=parent.superview){
            if(MWKind(parent,@"WAMainFrameTaskBarSectionWeAppView")||
               MWKind(parent,@"WAMainFrameTaskBarSectionMyWeAppView"))break;
        }
        if(!parent||(!MWKind(parent,@"WAMainFrameTaskBarSectionWeAppView")&&
           !MWKind(parent,@"WAMainFrameTaskBarSectionMyWeAppView")))return;
        CGPoint p=[touch locationInView:list];
        NSIndexPath *index=[list indexPathForItemAtPoint:p];
        UICollectionViewCell *cell=index?[list cellForItemAtIndexPath:index]:nil;
        if(!MWKind(cell,@"WAMainFrameTaskBarSectionWeAppCell")||cell.window!=window||
           cell.hidden||!CGRectContainsPoint(cell.frame,p)||
           (touch.view!=list&&!MWInside(touch.view,cell)))return;
        MWEntries191++;
        WCD117MWIdentity190 *key=[WCD117MWIdentity190 new];
        MWCollect190(key,cell);
        MWFromAppInfo191(key,cell);
        if(!key.appID&&!key.ambiguous){
            for(NSString *path in @[@"viewModel",@"item",@"model",@"cellData",@"dataItem",@"weApp"]){
                id model=MWRead190(cell,path);
                if(!model||model==cell)continue;
                MWCollect190(key,model);MWFromAppInfo191(key,model);
                if(key.appID||key.ambiguous)break;
            }
        }
        if(key.ambiguous||(!key.appID&&!key.appAccount&&!key.entry191))return;
        key.tapped191=CACurrentMediaTime();
        objc_setAssociatedObject(window,&MWPendingKey191,key,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
        MWKeys191++;
        return;
    }
}
static WCD117MWIdentity190 *MWTakeEntry191(UIWindow *base,BOOL initial,BOOL attached){
    WCD117MWIdentity190 *key=objc_getAssociatedObject(base,&MWPendingKey191);
    if(!key)return nil;
    objc_setAssociatedObject(base,&MWPendingKey191,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    return MWEntryValid191(CACurrentMediaTime()-key.tapped191,MWActive(base),initial,attached)?key:nil;
}

static UIView *MWCapsule(UIView *view,NSInteger depth,NSUInteger *budget){
    if(!depth||!*budget||!MWShown(view))return nil;
    (*budget)--;
    if(MWKind(view,@"WALiquidGlassCapsuleView"))return view;
    for(UIView *sub in view.subviews){
        if(!*budget)break;
        UIView *match=MWCapsule(sub,depth-1,budget);
        if(match)return match;
    }
    return nil;
}
static UIView *MWCover(UIView *root){
    for(UIView *v in root.subviews)
        if(MWKind(v,@"WASystemCoverView")&&MWShown(v))return v;
    return nil;
}
static BOOL MWMenu(UIView *root){
    for(UIView *v in root.subviews){
        if(MWShown(v)&&(MWKind(v,@"WAMenuScrollActionSheet")||
            MWKind(v,@"MMScrollActionSheetContainerView")||MWKind(v,@"MMActionSheetScrollView")))return YES;
    }
    return NO;
}
static BOOL MWMoving(UINavigationController *nav){
    UIViewController *top=nav.topViewController;
    return !nav||nav.presentedViewController||nav.isBeingDismissed||nav.isBeingPresented||
        nav.transitionCoordinator||top.isBeingDismissed||top.isMovingFromParentViewController||
        top.presentedViewController||top.transitionCoordinator;
}
// Share the validated UIKit factory across our own controls. Never
// apply a configuration to a button supplied by WeChat.
static UIButtonConfiguration *nativeStyle246(void){
    if(UIAccessibilityIsReduceTransparencyEnabled())return nil;
    SEL make=NSSelectorFromString(@"glassButtonConfiguration");
    Method factory=class_getClassMethod(UIButtonConfiguration.class,make);
    if(!factory||method_getNumberOfArguments(factory)!=2)return nil;
    char type[16]={0};method_getReturnType(factory,type,sizeof(type));
    if(type[0]!='@')return nil;
    @try{
        UIButtonConfiguration *style=((id(*)(id,SEL))objc_msgSend)(UIButtonConfiguration.class,make);
        return [style isKindOfClass:UIButtonConfiguration.class]?style:nil;
    }@catch(__unused NSException *e){return nil;}
}
static UIButton *MWGlassEntry242(void){
    @try{
        UIButtonConfiguration *style=nativeStyle246();
        if(!style)return nil;
        style.buttonSize=UIButtonConfigurationSizeSmall;
        style.cornerStyle=UIButtonConfigurationCornerStyleCapsule;
        style.contentInsets=NSDirectionalEdgeInsetsMake(0,2,0,2);
        style.baseForegroundColor=UIColor.labelColor;
        style.attributedTitle=[[NSAttributedString alloc] initWithString:MWLabel179
            attributes:@{NSFontAttributeName:[UIFont systemFontOfSize:13 weight:UIFontWeightSemibold]}];
        return [UIButton buttonWithConfiguration:style primaryAction:nil];
    }@catch(__unused NSException *e){return nil;}
}
static BOOL MWEnableGlass242(UIVisualEffect *effect){
    if(![effect isKindOfClass:NSClassFromString(@"UIGlassEffect")])return NO;
    SEL setter=NSSelectorFromString(@"setInteractive:");
    Method set=class_getInstanceMethod(effect.class,setter);
    if(!set||method_getNumberOfArguments(set)!=3)return NO;
    char ret[16]={0},arg[16]={0};
    method_getReturnType(set,ret,sizeof(ret));method_getArgumentType(set,2,arg,sizeof(arg));
    if(ret[0]!='v'||(arg[0]!='B'&&arg[0]!='c'))return NO;
    @try{
        ((void(*)(id,SEL,BOOL))objc_msgSend)(effect,setter,YES);
        return YES;
    }@catch(__unused NSException *e){return NO;}
}
static UIView *MWMaterial(BOOL toolbar){
    UIVisualEffect *effect=nil;
    if(!UIAccessibilityIsReduceTransparencyEnabled()){
        Class cls=NSClassFromString(@"UIGlassEffect");
        SEL factory=NSSelectorFromString(@"effectWithStyle:");
        Method m=cls?class_getClassMethod(cls,factory):NULL;
        if(m&&method_getNumberOfArguments(m)==3){
            char ret[12]={0},arg[12]={0};
            method_getReturnType(m,ret,sizeof(ret));method_getArgumentType(m,2,arg,sizeof(arg));
            if(ret[0]=='@'&&(arg[0]=='q'||arg[0]=='Q')){
                @try{
                    id result=((id(*)(id,SEL,NSInteger))objc_msgSend)(cls,factory,0);
                    if([result isKindOfClass:UIVisualEffect.class])effect=result;
                }@catch(__unused NSException *exception){}
            }
        }
        if(!effect)effect=[UIBlurEffect effectWithStyle:UIBlurEffectStyleSystemChromeMaterial];
    }
    // An interactive effect is useful only when the real controls below
    // are descendants of its contentView. A passive sibling never gets it.
    BOOL live=toolbar&&MWEnableGlass242(effect);
    UIView *material=effect?[[UIVisualEffectView alloc] initWithEffect:effect]:[UIView new];
    if(!effect)material.backgroundColor=UIColor.secondarySystemBackgroundColor;
    material.clipsToBounds=YES;
    material.layer.cornerCurve=kCACornerCurveContinuous;
    material.userInteractionEnabled=live;
    material.isAccessibilityElement=NO;
    material.accessibilityElementsHidden=!live;
    return material;
}
static UIButton *MWButton(NSString *symbol,NSString *label,id target,SEL action){
    UIButton *button=[UIButton buttonWithType:UIButtonTypeSystem];
    button.tintColor=UIColor.labelColor;
    button.accessibilityLabel=label;
    button.exclusiveTouch=YES;
    UIImageSymbolConfiguration *config=[UIImageSymbolConfiguration configurationWithPointSize:16 weight:UIImageSymbolWeightSemibold];
    UIImage *image=[UIImage systemImageNamed:symbol withConfiguration:config];
    if(image)[button setImage:image forState:UIControlStateNormal];
    else{button.titleLabel.font=[UIFont systemFontOfSize:12];[button setTitle:label forState:UIControlStateNormal];}
    [button addTarget:target action:action forControlEvents:UIControlEventTouchUpInside];
    return button;
}
static void MWQuiet(void (^changes)(void)){
    [CATransaction begin];[CATransaction setDisableActions:YES];
    @try{[UIView performWithoutAnimation:changes];}
    @finally{[CATransaction commit];}
}

// A scene retains independent presenters until the corresponding minis
// close. A chat push cannot own or dispose either window.
@class WCD117MWSession;
static NSHashTable<WCD117MWSession *> *MWSessions179;
static char MWSceneKey;
@class WCD117MWWindow;
static void MWWindowLayout(WCD117MWWindow *window,BOOL resized);
static void MWRefreshMain(UIWindow *base);
@interface WCD117MWWindow : UIWindow
@property(nonatomic,weak) UIWindow *base;
@property(nonatomic,weak) UINavigationController *mini;
@property(nonatomic,weak) UIView *tools;
@property(nonatomic,weak) UIView *content;
@property(nonatomic) MWMode mode;
@property(nonatomic) BOOL finishing,started,wideFloating,loaderWide,raisePending;
@property(nonatomic) int slot;
@property(nonatomic,strong) WCD117MWIdentity190 *identity190;
@property(nonatomic) BOOL retiring190,pushed191;
@property(nonatomic) MWBox footprint,placementArea;
@property(nonatomic) MWLoader loader;
@property(nonatomic) CGSize previousViewport;
@property(nonatomic) UIEdgeInsets previousInsets;
- (void)endIfClosed;
- (void)endSession;
@end
@interface WCD117MWPresenter : UIViewController
@property(nonatomic,weak) WCD117MWWindow *deck;
@end
static WCD117MWWindow *MWPeer(WCD117MWWindow *deck);
static BOOL MWPeerFullscreen(WCD117MWWindow *deck){
    WCD117MWWindow *peer=MWPeer(deck);
    return peer&&!peer.hidden&&peer.mode==MWFull;
}
@implementation WCD117MWPresenter
- (void)loadView{
    UIView *view=[UIView new];view.backgroundColor=UIColor.clearColor;
    view.opaque=NO;self.view=view;
}
- (UIInterfaceOrientationMask)supportedInterfaceOrientations{
    if(self.deck.wideFloating&&!MWPeerFullscreen(self.deck))return UIInterfaceOrientationMaskPortrait;
    return UIInterfaceOrientationMaskAllButUpsideDown;
}
- (void)viewDidAppear:(BOOL)animated{
    [super viewDidAppear:animated];
    [self.deck endIfClosed];
}
@end

// All registry changes happen on the main thread. Keep display order
// separate from identity, so closing either slot cannot renumber the other.
static NSMutableArray<WCD117MWWindow *> *MWDecks(UIWindowScene *scene){
    return scene?objc_getAssociatedObject(scene,&MWSceneKey):nil;
}
static WCD117MWWindow *MWPeer(WCD117MWWindow *deck){
    NSArray<WCD117MWWindow *> *decks=MWDecks(deck.windowScene);
    if(decks.count!=2)return nil;
    WCD117MWWindow *other=decks.firstObject==deck?decks.lastObject:
        decks.lastObject==deck?decks.firstObject:nil;
    return other.finishing?nil:other;
}
static BOOL MWHasSheet(WCD117MWWindow *deck){
    UINavigationController *nav=deck.mini;
    return nav.presentedViewController||nav.topViewController.presentedViewController;
}
static void MWRaise(WCD117MWWindow *deck){
    WCD117MWWindow *peer=MWPeer(deck);
    if(!peer||deck.finishing||peer.mode==MWFull||deck.windowLevel>peer.windowLevel)return;
    // Floating focus changes visual order only. Chat keeps its keyboard.
    deck.windowLevel=UIWindowLevelNormal+.75;
    peer.windowLevel=UIWindowLevelNormal+.5;
}
@implementation WCD117MWWindow
// Defer reordering until UIKit has finished hit testing. Recheck the pair
// so a stale callback cannot overtake a new full-screen mini or picker.
- (void)queueRaiseForTouch:(BOOL)touch{
    if(self.raisePending||self.windowLevel>UIWindowLevelNormal+.5)return;
    WCD117MWWindow *other=MWPeer(self);
    if(!other||other.mode==MWFull||MWHasSheet(other))return;
    self.raisePending=YES;
    __weak WCD117MWWindow *weak=self,*previous=other;
    dispatch_async(dispatch_get_main_queue(),^{
        WCD117MWWindow *deck=weak,*peer=previous;
        deck.raisePending=NO;
        if(!deck||!peer||deck.hidden||deck.finishing||deck.mode==MWFull||
           deck.alpha<.01||peer!=MWPeer(deck)||peer.mode==MWFull||MWHasSheet(peer)||
           (!touch&&!MWHasSheet(deck)))return;
        MWRaise(deck);
    });
}
- (void)layoutSubviews{
    [super layoutSubviews];
    if(self.finishing||self.mode==MWFull)return;
    if(self.windowLevel<=UIWindowLevelNormal+.5&&MWHasSheet(self))
        [self queueRaiseForTouch:NO];
    BOOL resized=!CGSizeEqualToSize(self.previousViewport,self.bounds.size)||
        !UIEdgeInsetsEqualToEdgeInsets(self.previousInsets,self.safeAreaInsets);
    self.previousViewport=self.bounds.size;
    self.previousInsets=self.safeAreaInsets;
    MWWindowLayout(self,resized);
}
- (void)willRemoveSubview:(UIView *)subview{
    [super willRemoveSubview:subview];
    if(self.started&&!self.finishing&&MWKind(subview,@"UITransitionView"))[self endIfClosed];
}
// Do not take key status from chat. A genuine presented controller may
// request it itself for its native controls, just as in full-screen mode.
- (BOOL)canBecomeKeyWindow{return (self.mode==MWFull||self.pushed191||MWHasSheet(self))&&[super canBecomeKeyWindow];}
// The share picker is presented at window size, outside the scaled game.
// Keep UIKit's actual hit (including a cell's descendants) so it remains in
// the original scroll view's gesture chain for the whole touch sequence.
- (MWHitRegion)regionForHit:(UIView *)hit atPoint:(CGPoint)point{
    if(!hit||hit==self)return MWBackdrop;
    UIView *branch=hit;
    while(branch&&branch.superview!=self)branch=branch.superview;
    if(!branch)return MWBackdrop;
    UIView *bar=self.tools,*content=self.content;
    if(branch==bar)
        return MWShown(bar)&&MWContains(MWBoxFrom(bar.frame),point.x,point.y)?MWTools:MWBackdrop;
    if(branch==content){
        if(!MWShown(content))return MWBackdrop;
        CGPoint local=[content convertPoint:point fromView:self];
        return MWContains(MWBoxFrom(content.bounds),local.x,local.y)?MWCanvasHit:MWBackdrop;
    }
    // WeChat also attaches custom sheets directly to the window. Only
    // siblings above the game count. Our clear presenter stays pass-through.
    if(!content||content.superview!=self)return MWBackdrop;
    for(UIView *layer in self.subviews.reverseObjectEnumerator){
        if(layer==content)break;
        if(layer==branch)return MWOverlay;
    }
    return MWBackdrop;
}
- (BOOL)hasVisibleSheet{
    UINavigationController *nav=self.mini;
    UIViewController *sheet=nav.presentedViewController?:nav.topViewController.presentedViewController;
    UIView *panel=sheet.viewIfLoaded;
    return panel.window==self&&MWShown(panel)&&!MWInside(panel,self.content);
}
- (UIView *)hitTest:(CGPoint)point withEvent:(UIEvent *)event{
    if(self.finishing||self.hidden||self.alpha<.01)return nil;
    UIView *hit=[super hitTest:point withEvent:event];
    if(self.mode==MWFull)return hit;
    MWHitRegion region=[self regionForHit:hit atPoint:point];
    BOOL modal=[self hasVisibleSheet];
    // An asynchronous picker can appear on the lower deck before the
    // queued level change. Give UIKit that window's original responder.
    if(!modal&&region!=MWOverlay&&self.windowLevel>UIWindowLevelNormal+.5){
        WCD117MWWindow *peer=MWPeer(self);
        if(peer&&peer.mode!=MWFull&&!peer.hidden&&peer.alpha>.05&&[peer hasVisibleSheet])return nil;
    }
    // During a sheet transition UIKit can temporarily disable its controls.
    // Never forward that gap to the game, the drag handle or the chat list.
    MWHitRoute route=MWRouteHit(self.mode,region,modal);
    if(route==MWNativeHit&&hit&&event&&event.type==UIEventTypeTouches)
        [self queueRaiseForTouch:YES];
    switch(route){
        case MWNativeHit:return hit;
        case MWBlockHit:return self;
        case MWPassHit:return nil;
    }
}
- (void)endIfClosed{
    if(!self.started||self.finishing)return;
    __weak WCD117MWWindow *weak=self;
    dispatch_async(dispatch_get_main_queue(),^{
        WCD117MWWindow *deck=weak;
        if(!deck||deck.finishing||!deck.started)return;
        UIViewController *root=deck.rootViewController;
        if(root.presentedViewController||deck.mini.presentingViewController)return;
        [deck endSession];
    });
}
- (void)endSession{
    if(self.finishing)return;
    self.finishing=YES;self.identity190=nil;
    UIWindowScene *scene=self.windowScene;
    UIWindow *base=self.base;
    if(self.isKeyWindow&&base&&base.windowScene==scene&&!base.hidden)[base makeKeyWindow];
    self.hidden=YES;
    self.rootViewController=nil;
    if(scene.activationState==UISceneActivationStateForegroundActive)MWRefreshMain(base);
    [NSNotificationCenter.defaultCenter removeObserver:self];
    NSMutableArray<WCD117MWWindow *> *decks=MWDecks(scene);
    [decks removeObjectIdenticalTo:self];
    if(scene&&decks&&!decks.count)
        objc_setAssociatedObject(scene,&MWSceneKey,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    else if(decks.count==1)
        decks.firstObject.windowLevel=UIWindowLevelNormal+.5;
}
- (void)disconnected:(NSNotification *)note{[self endSession];}
@end

// The real home controller remains installed and visible in the original
// window. Let it (and any installed glass provider) perform its normal layout.
static BOOL MWRefreshTable(UIView *v,NSUInteger depth,NSUInteger *budget){
    if(!depth||!*budget||!MWShown(v))return NO;
    (*budget)--;
    if(MWKind(v,@"MainFrameTableView")){
        [v.superview setNeedsLayout];
        [v setNeedsLayout];
        return YES;
    }
    if([v isKindOfClass:UITableView.class]||[v isKindOfClass:UICollectionView.class])return NO;
    for(UIView *sub in v.subviews){
        if(!*budget)break;
        if(MWRefreshTable(sub,depth-1,budget))return YES;
    }
    return NO;
}
static void MWRefreshMain(UIWindow *base){
    if(!base||base.hidden||!base.isKeyWindow)return;
    UIViewController *page=base.rootViewController;
    for(int depth=0;page&&depth<12;depth++){
        UIViewController *next=page.presentedViewController;
        if(!next&&[page isKindOfClass:UITabBarController.class])next=((UITabBarController *)page).selectedViewController;
        if(!next&&[page isKindOfClass:UINavigationController.class])next=((UINavigationController *)page).topViewController;
        if(!next||next==page)break;
        page=next;
    }
    UIView *view=page.viewIfLoaded;
    if(view.window!=base)return;
    [view setNeedsLayout];
    [page.navigationController.navigationBar setNeedsLayout];
    NSUInteger budget=80;
    MWRefreshTable(view,12,&budget);
}

// Full-screen recovery can run before iOS has restored landscape. Until
// the scene catches up, center the unchanged board on an opaque backdrop.
// This view also consumes taps in the margins, never passing them to chat.
@interface WCD117MWFitBackground : UIView
@property(nonatomic,weak) UIView *host,*panel;
@property(nonatomic) CGSize canvas;
@property(nonatomic) int turn;
@property(nonatomic) CGAffineTransform applied;
@property(nonatomic) UIViewAutoresizing hostMask,panelMask;
@property(nonatomic) BOOL changing;
- (void)updateFit;
- (void)finish;
@end
@implementation WCD117MWFitBackground
- (void)finish{
    UIView *host=self.host,*panel=self.panel;
    self.host=nil;
    if(host&&panel.superview==host){
        if(MWSame(host.transform,self.applied))host.transform=CGAffineTransformIdentity;
        host.autoresizingMask=self.hostMask;panel.autoresizingMask=self.panelMask;
    }
    [self removeFromSuperview];
}
- (void)layoutSubviews{[super layoutSubviews];[self updateFit];}
- (void)updateFit{
    UIView *host=self.host,*panel=self.panel;
    UIView *display=self.superview;
    if(!display||!host||self.changing)return;
    if(host.superview!=display||panel.superview!=host){[self finish];return;}
    CGSize size=self.canvas;
    if(!MWValid(MWBoxFrom(display.bounds))||size.width<180||size.height<180)return;
    self.changing=YES;
    @try{
        MWQuiet(^{
            if(!CGSizeEqualToSize(host.bounds.size,size))host.bounds=(CGRect){host.bounds.origin,size};
            if(CGAffineTransformIsIdentity(panel.transform)&&!CGRectEqualToRect(panel.frame,host.bounds))
                panel.frame=host.bounds;
            if(CGSizeEqualToSize(display.bounds.size,size)){
                host.transform=CGAffineTransformIdentity;
                host.center=CGPointMake(CGRectGetMidX(display.bounds),CGRectGetMidY(display.bounds));
                [self finish];
                return;
            }
            MWMatrix m=MWFullProjection(MWBoxFrom(display.bounds),size.width,size.height,
                host.layer.anchorPoint.x,host.layer.anchorPoint.y,
                host.layer.position.x,host.layer.position.y,self.turn);
            self.applied=CGAffineTransformMake(m.a,m.b,m.c,m.d,m.tx,m.ty);
            if(!MWSame(host.transform,self.applied))host.transform=self.applied;
        });
    }@finally{self.changing=NO;}
}
@end

@interface WCD117MWStrip : UIView
@property(nonatomic,strong) UIView *material;
@property(nonatomic,strong) UIButton *minus,*zoom,*full,*pill;
@property(nonatomic,strong) UIView *grip;
@end
@implementation WCD117MWStrip
- (void)layoutSubviews{
    [super layoutSubviews];
    CGFloat w=CGRectGetWidth(self.bounds),h=CGRectGetHeight(self.bounds);
    self.material.frame=self.bounds;self.material.layer.cornerRadius=h/2;
    self.pill.frame=self.bounds;
    self.minus.frame=CGRectMake(0,0,44,h);
    self.zoom.frame=CGRectMake(w-88,0,44,h);
    self.full.frame=CGRectMake(w-44,0,44,h);
    self.grip.frame=CGRectMake(44,0,MAX(0,w-132),h);
    CGFloat gw=MIN(34,MAX(0,w-140));
    self.grip.subviews.firstObject.frame=CGRectMake((w-132-gw)/2,h/2-2,gw,4);
}
@end

@interface WCD117MWSession : NSObject
@property(nonatomic,weak) UINavigationController *nav;
@property(nonatomic,weak) WCD117MWWindow *window;
@property(nonatomic,weak) UIView *capsule,*transitionHost;
@property(nonatomic,weak) UIViewController *owner,*manualWidePage,*requestedWidePage;
@property(nonatomic) BOOL pendingOrientation,startQueued;
@property(nonatomic) BOOL covered190,ownsContext190;
@property(nonatomic,weak) UIViewController *page191;
@property(nonatomic,weak) UIView *pageView191,*renderer191;
@property(nonatomic,weak) WCD117MWWindow *emptyPeer191;
@property(nonatomic) BOOL hadPage191,game191,hadRenderer191;
@property(nonatomic,weak) UIViewController *boardPage;
@property(nonatomic,copy) NSString *canvasSource;
@property(nonatomic) NSUInteger launchToken;
@property(nonatomic) UIViewAutoresizing hostMask,panelMask;
@property(nonatomic) BOOL pinningCanvas;
@property(nonatomic,strong) WCD117MWFitBackground *fitBackground;
@property(nonatomic,copy) NSString *route;
@property(nonatomic,strong) UIButton *entry;
@property(nonatomic,strong) WCD117MWStrip *strip;
@property(nonatomic,strong) UIView *rim;
@property(nonatomic,strong) UILabel *notice;
@property(nonatomic) MWMode mode;
@property(nonatomic) CGSize originalSize,wideSize;
@property(nonatomic) UIInterfaceOrientation gameDirection;
@property(nonatomic,copy) NSString *rotationNote;
@property(nonatomic) CGPoint dragStart;
@property(nonatomic) CGRect keyboard;
@property(nonatomic) BOOL suspended,keyboardPill,dragging,manualDrop;
@property(nonatomic) NSUInteger dragCount;
@property(nonatomic) BOOL busy,visible,watching,canResize;
@property(nonatomic) BOOL hostClips,hostHidden,hostAX,pendingExit;
@property(nonatomic) CGFloat hostRadius;
@property(nonatomic) CACornerMask hostCorners;
@property(nonatomic,copy) CALayerCornerCurve hostCurve;
@property(nonatomic) CGAffineTransform previous,applied;
@property(nonatomic) int zoom;
@property(nonatomic) double normalX,normalY,pillX,pillY;
@property(nonatomic) NSUInteger opens,restores,verifierFailures;
@property(nonatomic,copy) NSString *last;
- (void)sync;
- (void)leave:(NSString *)reason;
- (void)restore:(NSString *)reason;
- (void)arrange;
- (void)attachEntry;
- (void)start;
- (void)startReady;
- (void)considerOrientation;
- (BOOL)preserveCover190;
- (BOOL)intact;
- (NSString *)checkFailure;
- (void)tip:(NSString *)text;
- (void)reopen;
@end

// 0.5.190 can leave a well-formed presentation with no content. The
// navigation view itself is still attached, so -intact alone is insufficient.
static BOOL MWLivePage191(WCD117MWWindow *deck){
    UINavigationController *nav=deck.mini;
    UIViewController *page=nav.topViewController;
    UIView *content=page.viewIfLoaded;
    return deck&&MWEligible(nav)&&page.navigationController==nav&&content.window==deck&&
        !content.hidden&&MWInside(content,nav.viewIfLoaded)&&MWValid(MWBoxFrom(content.bounds));
}
static UIView *MWRenderer191(UIView *view,int depth,int *remaining){
    if(!view||depth<=0||*remaining<=0)return nil;
    --*remaining;
    if(MWKind(view,@"MBViewContainer"))return view;
    for(UIView *child in view.subviews){
        if(*remaining<=0)break;
        UIView *found=MWRenderer191(child,depth-1,remaining);
        if(found)return found;
    }
    return nil;
}
static void MWRemember191(WCD117MWSession *s){
    WCD117MWWindow *deck=s.window;
    if(!deck||deck.mini!=s.nav||!MWLivePage191(deck))return;
    UIViewController *page=s.nav.topViewController;
    s.page191=page;s.pageView191=page.viewIfLoaded;
    s.hadPage191=YES;
    s.game191=MWKind(page,@"WAGameViewController");
    int remaining=36;
    s.renderer191=s.game191?MWRenderer191(s.pageView191,5,&remaining):nil;
    if(s.renderer191)s.hadRenderer191=YES;
}
static BOOL MWEmptyHost191(WCD117MWSession *s){
    WCD117MWWindow *deck=s.window;
    UINavigationController *nav=s.nav;
    UIView *root=nav.viewIfLoaded;
    if(!s.hadPage191||!deck||![s intact]||root.window!=deck||
       nav.topViewController.viewIfLoaded.window==deck||s.pageView191.window==deck||
       s.renderer191.window==deck||s.capsule.window==deck||MWCover(root))return NO;
    // Inspect only the immediate navigation container seen in the log.
    // A transient page, even a hidden one, prevents removal.
    if(root.subviews.count>24)return NO;
    BOOL empty=NO;
    for(UIView *v in root.subviews){
        if(!MWKind(v,@"UINavigationTransitionView"))continue;
        if(v.subviews.count||v.layer.animationKeys.count||empty)return NO;
        empty=YES;
    }
    return empty;
}
static BOOL MWBlocked191(WCD117MWSession *s){
    WCD117MWWindow *w=s.window;
    return !s||!w||w.finishing||w.retiring190||w.hidden||s.suspended||s.busy||
        s.covered190||w.pushed191||s.dragging||s.pendingExit||s.owner.isBeingDismissed||
        MWMoving(s.nav)||MWMenu(s.nav.viewIfLoaded)||MWHasSheet(w)||[w hasVisibleSheet];
}
static void MWSlotLabel191(WCD117MWSession *s){
    WCD117MWStrip *bar=s.strip;
    NSString *name=[NSString stringWithFormat:@"%@ %d",s.game191?@"小游戏":@"小程序",s.window.slot];
    bar.pill.accessibilityLabel=[@"展开" stringByAppendingString:name];
    [bar.pill setTitle:[@"  " stringByAppendingString:name] forState:UIControlStateNormal];
}
// WeChat may transfer the *same* game page/session into its new navigation
// controller before presenting it. Never take that page back by hand.
// Only the EE7-owned, now empty shell is released, after the replacement
// has passed projection and ownership checks in its own window.
static void MWReconcile191(WCD117MWSession *s,BOOL confirm){
    WCD117MWWindow *current=s.window,*prior=MWPeer(current);
    if(!MWEnabled179||!current||!prior||!prior.mini||!current.started||!prior.started||
       current!=MWDecks(current.windowScene).lastObject||
       current.mode!=MWFloat||prior.mode==MWFull||current.base!=prior.base||
       current.windowScene!=prior.windowScene||current.windowScene.activationState!=UISceneActivationStateForegroundActive||
       current.mini==prior.mini||current.mini!=s.nav||![s intact]||
       current.tools!=s.strip||s.strip.window!=current||!MWLivePage191(current))return;
    WCD117MWSession *old=objc_getAssociatedObject(prior.mini,&MWSessionKey);
    if(!old||old.window!=prior||old.strip.window!=prior||old.nav!=prior.mini||!old.hadPage191||
       prior.tools!=old.strip||old.game191!=s.game191||!s.hadPage191||![old intact])return;
    BOOL busy=MWBlocked191(old)||MWBlocked191(s);
    BOOL empty=!busy&&MWEmptyHost191(old);
    if(!confirm){s.emptyPeer191=empty?prior:nil;return;}
    BOOL stable=s.emptyPeer191==prior;
    s.emptyPeer191=nil;
    if(!empty||[s checkFailure])return;
    // Retain a genuine, functioning renderer for a game whose original
    // host included MBViewContainer. A loading cover alone is insufficient.
    if(old.hadRenderer191&&s.game191&&s.renderer191.window!=current){
        MWRemember191(s);
        if(s.renderer191.window!=current){MWHeld191++;return;}
    }
    BOOL moved=old.page191==s.nav.topViewController||old.pageView191.window==current||
        old.renderer191.window==current;
    BOOL same=MWMatches190(current.mini,current.identity190,prior.mini,prior.identity190);
    BOOL conflict=MWConflict191(current.identity190,prior.identity190);
    NSArray *stack=old.nav.viewControllers;
    // The old navigation can retain its single page controller even when
    // both its view and the game's rendering container have left the window.
    BOOL abandoned=!stack.count||(stack.count==1&&stack.firstObject==old.page191&&
        !old.page191.viewIfLoaded.window&&!old.renderer191.window&&!old.capsule.window);
    MWDisposition191 action=MWDispositionFor191([old intact]&&[s intact],MWLivePage191(current),
        busy,MWLivePage191(prior),empty,moved,same,conflict,abandoned,stable);
    if(action==MWKeep191){MWHeld191++;return;}
    int slot=prior.slot;
    int zoom=old.zoom;
    double x=old.normalX,y=old.normalY;
    if(action==MWAdopt191)current.identity190=MWMerge191(prior.identity190,current.identity190);
    prior.retiring190=YES;
    [old leave:@"vacated-host"];
    [prior endSession];
    if(current.finishing||s.window!=current||![s intact])return;
    if(action==MWAdopt191){
        current.slot=slot;s.zoom=zoom;s.normalX=x;s.normalY=y;
        MWSlotLabel191(s);MWMoved191++;s.last=@"content-moved";
        [s arrange];
    }else MWVacantCount191++;
}

// Retry only on a real page/renderer attachment after a slow launch.
// A late callback for a previous opening cannot touch the current session.
static void MWRecheck191(WCD117MWSession *s){
    if(!s||s.busy||s.mode!=MWFloat||!s.hadPage191||!MWPeer(s.window)||
       MWDecks(s.window.windowScene).lastObject!=s.window)return;
    MWReconcile191(s,NO);
    if(!s.emptyPeer191)return;
    __weak WCD117MWSession *weak=s;
    NSUInteger generation=s.opens;
    dispatch_async(dispatch_get_main_queue(),^{
        WCD117MWSession *live=weak;
        if(live&&live.opens==generation&&live.mode==MWFloat&&live.emptyPeer191)
            MWReconcile191(live,YES);
    });
}
static void MWWindowReport191(NSMutableString *out,UIWindowScene *scene){
    if(!NSThread.isMainThread||!scene)return;
    for(WCD117MWWindow *deck in [MWDecks(scene) copy]){
        if(!deck.mini||deck.finishing)continue;
        WCD117MWSession *s=objc_getAssociatedObject(deck.mini,&MWSessionKey);
        [out appendFormat:@"EE7Slot191 slot=%d mode=%d stack=%lu live=%d prior=%d canvas=%d empty=%d sheet=%d child=%d key=%d\n",
            deck.slot,(int)deck.mode,(unsigned long)deck.mini.viewControllers.count,
            MWLivePage191(deck),s.hadPage191,s.renderer191.window==deck,MWEmptyHost191(s),
            MWHasSheet(deck),deck.pushed191,deck.identity190!=nil&&!deck.identity190.ambiguous];
    }
}
// Display order and slot are not app identity. A full, covered, detached
// or cross-scene window cannot be reused as a second mini's destination.
static WCD117MWSession *MWFind190(UIWindow *base,UINavigationController *nav,
                                  WCD117MWIdentity190 *identity,WCD117MWWindow *exclude){
    if(!base.windowScene||!nav||!MWEnabled179)return nil;
    for(WCD117MWWindow *deck in [MWDecks(base.windowScene) copy]){
        if(deck==exclude||deck.mode==MWFull||!deck.mini)continue;
        WCD117MWSession *candidate=objc_getAssociatedObject(deck.mini,&MWSessionKey);
        BOOL owned=candidate.window==deck&&deck.mini==candidate.nav&&deck.started&&[candidate intact];
        BOOL attached=candidate.strip.window==deck&&candidate.transitionHost==deck.content&&
            (MWLivePage191(deck)||MWHasSheet(deck)||deck.pushed191);
        if(nav!=deck.mini&&nav.topViewController&&nav.topViewController==candidate.page191)continue;
        // A loader can become identifiable later than the first float tap.
        if(owned&&attached&&identity&&!deck.identity190&&!MWMoving(deck.mini))
            deck.identity190=MWIdentify190(deck.mini);
        BOOL same=MWMatches190(nav,identity,deck.mini,deck.identity190);
        if(MWReuseCandidate190(deck.mode,deck.base==base&&base.windowScene==deck.windowScene,
           owned,attached,deck.finishing||deck.hidden||deck.retiring190||candidate.suspended,
           MWEnabled179,same))return candidate;
    }
    return nil;
}
static BOOL MWFocus190(WCD117MWSession *s){
    WCD117MWWindow *deck=s.window;
    if(!s||!deck||deck.finishing||deck.mode==MWFull||deck.retiring190||![s intact])return NO;
    WCD117MWWindow *peer=MWPeer(deck);
    if(peer&&(peer.mode==MWFull||MWHasSheet(peer)))return NO;
    MWRaise(deck);
    if(!s.busy&&!deck.pushed191&&!MWMoving(s.nav)&&!MWHasSheet(deck)&&![s preserveCover190]){
        if(s.mode==MWPill)[s reopen];
        else [s arrange];
    }
    s.last=@"reuse-active";
    return YES;
}
// A loader can reveal its app ID only after content is ready. Only the
// plugin's *new*, still full-screen presenter may close its redundant
// presentation, after the user taps EE7. Never dismiss a WeChat-owned
// presenter, an older mini, a share sheet or a checkout.
static BOOL MWReturnToExisting190(WCD117MWSession *s){
    UINavigationController *nav=s.nav;
    UIWindow *window=nav.viewIfLoaded.window;
    if(![window isKindOfClass:WCD117MWWindow.class])return NO;
    WCD117MWWindow *deck=(WCD117MWWindow *)window;
    if(deck.retiring190)return YES;
    if(deck.mini!=nav||deck.finishing||deck.mode!=MWFull||!deck.started||deck.hidden||
       deck.windowScene.activationState!=UISceneActivationStateForegroundActive||
       !s.visible||!MWEligible(nav)||MWMoving(nav)||MWMenu(nav.viewIfLoaded))return NO;
    WCD117MWIdentity190 *identity=MWIdentify190(nav);
    deck.identity190=MWMerge191(deck.identity190,identity);
    if(!deck.identity190||deck.identity190.ambiguous){MWNoKey190++;return NO;}
    WCD117MWSession *existing=MWFind190(deck.base,nav,deck.identity190,deck);
    if(!existing)return NO;
    WCD117MWPresenter *presenter=(WCD117MWPresenter *)deck.rootViewController;
    if(![presenter isKindOfClass:WCD117MWPresenter.class]||presenter.deck!=deck||
       presenter.presentedViewController!=nav||nav.presentingViewController!=presenter||
       presenter.isBeingDismissed||deck.base.hidden||deck.windowScene!=existing.window.windowScene||
       existing.busy||existing.window.pushed191||MWMoving(existing.nav)||MWHasSheet(existing.window)){
        MWDeferred190++;
        [s tip:@"已有小窗正在使用，请先完成当前操作"];return YES;
    }
    deck.retiring190=YES;
    __weak WCD117MWSession *prior=existing;
    __weak WCD117MWWindow *weakDeck=deck;
    [presenter dismissViewControllerAnimated:NO completion:^{
        WCD117MWWindow *closing=weakDeck;
        if(closing&&!closing.finishing&&closing.rootViewController.presentedViewController){
            closing.retiring190=NO;return;
        }
        if(closing&&!closing.finishing)[closing endSession];
        if(MWFocus190(prior))MWLater190++;
    }];
    return YES;
}

@implementation WCD117MWSession
- (instancetype)init{
    if((self=[super init])){
        _normalX=_pillX=1;_normalY=.10;_pillY=.32;_last=@"ready";
    }
    return self;
}
- (void)dealloc{
    [NSNotificationCenter.defaultCenter removeObserver:self];
    [_entry removeFromSuperview];[_strip removeFromSuperview];[_rim removeFromSuperview];[_notice removeFromSuperview];
    // Normal teardown happens before a dismissal. Recover if a different
    // container discards the navigation object without its lifecycle calls.
    [_fitBackground finish];
    UIView *host=_transitionHost;
    if(_pinningCanvas&&host){
        host.autoresizingMask=_hostMask;
        if(host.subviews.count==1)host.subviews.firstObject.autoresizingMask=_panelMask;
    }
    if(_mode!=MWFull&&host){
        if(MWSame(host.transform,_applied))host.transform=_previous;
        host.hidden=_hostHidden;
        host.clipsToBounds=_hostClips;host.layer.cornerRadius=_hostRadius;
        host.layer.cornerCurve=_hostCurve;host.layer.maskedCorners=_hostCorners;
        host.accessibilityViewIsModal=_hostAX;
    }
}
- (void)watch:(BOOL)on{
    if(on==self.watching)return;
    self.watching=on;
    NSNotificationCenter *nc=NSNotificationCenter.defaultCenter;
    if(!on){[nc removeObserver:self];return;}
    UIWindowScene *scene=self.window.windowScene;
    [nc addObserver:self selector:@selector(sceneClosed:) name:UISceneDidDisconnectNotification object:scene];
    [nc addObserver:self selector:@selector(pause:) name:UISceneWillDeactivateNotification object:scene];
    [nc addObserver:self selector:@selector(resume:) name:UISceneDidActivateNotification object:scene];
    [nc addObserver:self selector:@selector(keyboardChanged:) name:UIKeyboardWillChangeFrameNotification object:nil];
    [nc addObserver:self selector:@selector(keyboardChanged:) name:UIKeyboardWillHideNotification object:nil];
    [nc addObserver:self selector:@selector(memory:) name:UIApplicationDidReceiveMemoryWarningNotification object:nil];
}
- (void)sceneClosed:(NSNotification *)note{[self leave:@"scene-closed"];}
- (void)pause:(NSNotification *)note{
    if(self.mode==MWFull||self.window.finishing)return;
    self.suspended=YES;
    self.window.alpha=0;
    self.keyboard=CGRectZero;
}
- (void)resume:(NSNotification *)note{
    if(!self.suspended||self.window.finishing||self.mode==MWFull)return;
    self.suspended=NO;
    if(self.keyboardPill&&self.mode==MWPill&&!MWHasSheet(self.window)){self.keyboardPill=NO;self.mode=MWFloat;}
    self.window.alpha=1;
    [self sync];[self arrange];
    MWRefreshMain(self.window.base);
}
- (void)memory:(NSNotification *)note{
    if(!self.busy&&!self.suspended&&self.mode==MWFloat&&![self preserveCover190]&&!self.window.pushed191)[self collapse];
}
- (void)keyboardChanged:(NSNotification *)note{
    if(!NSThread.isMainThread||self.busy||self.mode==MWFull||self.suspended)return;
    if([self preserveCover190]){
        if([note.name isEqualToString:UIKeyboardWillHideNotification])self.keyboard=CGRectZero;
        return;
    }
    UIWindow *w=self.window;
    NSValue *value=note.userInfo[UIKeyboardFrameEndUserInfoKey];
    CGRect r=CGRectZero;
    if(value&&![note.name isEqualToString:UIKeyboardWillHideNotification]){
        CGRect screenRect=value.CGRectValue;
        r=[w convertRect:screenRect fromCoordinateSpace:w.windowScene.screen.coordinateSpace];
        if(CGRectIsNull(CGRectIntersection(w.bounds,r)))r=CGRectZero;
    }
    self.keyboard=r;
    if(self.window.pushed191&&self.mode==MWFloat&&!CGRectIsEmpty(r)){
        // Never auto-collapse an active native form simply because the
        // keyboard leaves too little space for a valid scaled canvas.
        MWLayout fit=[self plan];
        if(!MWValid(fit.outer)){self.keyboard=CGRectZero;return;}
    }
    if(self.keyboardPill&&self.mode==MWPill&&CGRectIsEmpty(r)){
        self.keyboardPill=NO;self.mode=MWFloat;
    }
    [self arrange];
}
// Entry is a sibling of the cover, leaving both native capsule actions intact.
- (void)attachEntry{
    if(!MWEnabled179){self.entry.hidden=YES;return;}
    UIView *root=self.nav.viewIfLoaded;
    UIView *cover=MWCover(root);
    UIView *cap=self.capsule;
    if(!MWShown(cap)||!MWInside(cap,cover)){
        NSUInteger budget=32;
        cap=MWCapsule(cover,5,&budget);self.capsule=cap;
    }
    if(!cover||!MWShown(cap)||MWMenu(root)||self.nav.presentedViewController||
       self.mode!=MWFull||!self.visible||!MWEligible(self.nav)){
        self.entry.hidden=YES;return;
    }
    CGRect r=[cap convertRect:cap.bounds toView:root];
    if(!MWValid(MWBoxFrom(r))||r.size.width<58||r.size.height<22||r.size.height>60||
       r.origin.x<60||!CGRectIntersectsRect(root.bounds,r)){self.entry.hidden=YES;return;}
    CGFloat width=MIN(68,CGRectGetMinX(r)-7-MAX(4,root.safeAreaInsets.left));
    if(width<48){self.entry.hidden=YES;return;}
    if(!self.entry){
        UIButton *native=MWGlassEntry242();
        UIButton *entry=native?:[UIButton buttonWithType:UIButtonTypeSystem];
        entry.frame=CGRectMake(0,0,width,44);
        [entry addTarget:self action:@selector(start) forControlEvents:UIControlEventTouchUpInside];
        entry.exclusiveTouch=YES;
        entry.accessibilityLabel=MWLabel179;
        entry.titleLabel.adjustsFontSizeToFitWidth=YES;
        entry.titleLabel.minimumScaleFactor=.78;
        entry.accessibilityHint=@"轻点进入小窗，长按查看小窗诊断";
        if(!native){
            [entry setTitle:MWLabel179 forState:UIControlStateNormal];
            entry.titleLabel.font=[UIFont systemFontOfSize:13 weight:UIFontWeightSemibold];
            [entry setTitleColor:UIColor.labelColor forState:UIControlStateNormal];
            UIView *glass=MWMaterial(NO);
            glass.frame=CGRectMake(0,6,width,32);glass.autoresizingMask=UIViewAutoresizingFlexibleWidth|UIViewAutoresizingFlexibleHeight;
            glass.layer.cornerRadius=16;
            [entry insertSubview:glass atIndex:0];
        }
        UILongPressGestureRecognizer *press=[[UILongPressGestureRecognizer alloc] initWithTarget:self action:@selector(diagnose:)];
        [entry addGestureRecognizer:press];
        self.entry=entry;
    }
    if(self.entry.superview!=root)[root insertSubview:self.entry aboveSubview:cover];
    CGFloat buttonY=CGRectGetMidY(r)-22;
    if(root.bounds.size.height>root.bounds.size.width)
        buttonY=MAX(buttonY,root.safeAreaInsets.top);
    CGRect frame=CGRectMake(CGRectGetMinX(r)-width-7,buttonY,width,44);
    if(!CGRectEqualToRect(self.entry.frame,frame))self.entry.frame=frame;
    if(self.entry.hidden)self.entry.hidden=NO;
}
- (void)tip:(NSString *)message{
    UIView *root=self.nav.viewIfLoaded;
    if(!root.window)return;
    [self.notice removeFromSuperview];
    UILabel *info=[UILabel new];
    info.font=[UIFont systemFontOfSize:14 weight:UIFontWeightMedium];
    info.text=message;info.textColor=UIColor.labelColor;info.backgroundColor=UIColor.secondarySystemBackgroundColor;
    info.userInteractionEnabled=NO;info.numberOfLines=2;info.textAlignment=NSTextAlignmentCenter;
    CGFloat width=MIN(310,root.bounds.size.width-30);
    info.frame=CGRectMake((root.bounds.size.width-width)*.5,root.safeAreaInsets.top+72,width,56);
    info.layer.cornerRadius=16;info.clipsToBounds=YES;self.notice=info;
    [root addSubview:info];
    UIAccessibilityPostNotification(UIAccessibilityAnnouncementNotification,message);
    [UIView animateWithDuration:.20 delay:2.4 options:UIViewAnimationOptionAllowUserInteraction animations:^{
        info.alpha=0;
    } completion:^(__unused BOOL finished){[info removeFromSuperview];}];
}
- (void)diagnose:(UILongPressGestureRecognizer *)press{
    if(!MWEnabled179||press.state!=UIGestureRecognizerStateBegan||self.mode!=MWFull||MWMoving(self.nav))return;
    UIView *root=self.nav.viewIfLoaded;
    UIViewController *owner=self.nav.presentingViewController;
    WCD117MWWindow *deck=[root.window isKindOfClass:WCD117MWWindow.class]?(WCD117MWWindow *)root.window:nil;
    NSString *message=[NSString stringWithFormat:
        @"WCDGlass117 · EE7浮窗 %@\n%@ / %@\n窗口 %.0f × %.0f · %@\n承载 %@ · %@\n主窗口 %@ · 拖动 %lu\n路径 %@ · 方向 %@\n画面 %@ %.0f × %.0f\n进入 %lu · 恢复 %lu · 检查失败 %lu\n最近 %@",
        MWVersion,MWName(self.nav.topViewController),MWName(root.superview),
        root.window.bounds.size.width,root.window.bounds.size.height,self.capsule?@"有胶囊":@"无胶囊",
        MWName(owner),MWName(root.window),
        MWName(deck.base?:root.window),(unsigned long)self.dragCount,self.route?:@"待启动",self.rotationNote?:@"跟随微信",
        self.canvasSource?:@"自动",self.originalSize.width?:root.bounds.size.width,self.originalSize.height?:root.bounds.size.height,
        (unsigned long)self.opens,(unsigned long)self.restores,(unsigned long)self.verifierFailures,self.last];
    if(deck)message=[message stringByAppendingFormat:@"\n当前窗口 %d · 已用 %lu/2",deck.slot,
        (unsigned long)MWDecks(deck.windowScene).count];
    UIAlertController *alert=[UIAlertController alertControllerWithTitle:@"EE7浮窗诊断" message:message preferredStyle:UIAlertControllerStyleAlert];
    UIViewController *game=self.nav.topViewController;
    if(deck&&MWKind(game,@"WAGameViewController")&&root.bounds.size.height>root.bounds.size.width){
        __weak WCD117MWSession *weak=self;
        NSString *title=self.manualWidePage==game?@"恢复自动方向":@"下次按横屏缩小";
        [alert addAction:[UIAlertAction actionWithTitle:title style:UIAlertActionStyleDefault handler:^(__unused UIAlertAction *action){
            WCD117MWSession *session=weak;
            if(!session||session.nav.topViewController!=game)return;
            session.manualWidePage=session.manualWidePage==game?nil:game;
            [session tip:session.manualWidePage?@"再点「EE7浮窗」将按横屏缩小":@"已恢复自动方向"];
        }]];
    }
    [alert addAction:[UIAlertAction actionWithTitle:@"知道了" style:UIAlertActionStyleCancel handler:nil]];
    [self.nav.topViewController presentViewController:alert animated:YES completion:nil];
}
// Query the live container, without touching GL resources or changing
// individual views. The loader and game can have different orientations.
- (MWGameViews)gameViews:(UIView *)root{
    MWGameViews result={0};
    if(!root.window)return result;
    CGSize bounds=root.window.bounds.size;
    for(UIView *parent in root.subviews){
        if(!MWShown(parent))continue;
        for(UIView *view in parent.subviews){
            if(MWKind(view,@"JITRuntimeTouchReceiverView"))result.touchReceiver=true;
            if(!MWKind(view,@"MBViewContainer"))continue;
            CGRect frame=view.frame;
            if(!MWShown(view)&&CGRectIntersectsRect(parent.bounds,frame))continue;
            MWRecordSurface(&result,MWBoxFrom(frame),bounds.width,bounds.height);
            if(!MWShown(view)||frame.size.width<180||frame.size.height<180)continue;
            for(UIView *surface in view.subviews){
                if(!MWKind(surface,@"MBGLView")||!MWShown(surface))continue;
                CGSize size=surface.bounds.size;
                if(size.width>size.height*1.1&&size.height>=180)result.wide=true;
                if([surface.layer isKindOfClass:CAMetalLayer.class]){
                    CGSize pixels=((CAMetalLayer *)surface.layer).drawableSize;
                    if(pixels.width>pixels.height*1.1&&pixels.height>=180)result.wide=true;
                }
            }
        }
    }
    return result;
}
- (BOOL)needsWideCanvas{
    UIViewController *game=self.nav.topViewController;
    if(!MWKind(game,@"WAGameViewController"))return NO;
    if(self.manualWidePage==game){self.canvasSource=@"手动横屏";return YES;}
    if(self.boardPage==game)return YES;
    UIWindow *current=self.nav.viewIfLoaded.window;
    if(![current isKindOfClass:WCD117MWWindow.class])return NO;
    WCD117MWWindow *deck=(WCD117MWWindow *)current;
    UIInterfaceOrientationMask page=game.supportedInterfaceOrientations;
    UIInterfaceOrientationMask navigation=self.nav.supportedInterfaceOrientations;
    MWGameViews surfaces=[self gameViews:game.viewIfLoaded];
    if(MWOnlyWide(page)||MWOnlyWide(navigation))self.canvasSource=@"游戏方向";
    else if(surfaces.wide)self.canvasSource=@"横向画布";
    else if(deck.loaderWide)self.canvasSource=@"加载页方向";
    else if((page&UIInterfaceOrientationMaskLandscape)&&
            UIInterfaceOrientationIsLandscape(game.preferredInterfaceOrientationForPresentation))
        self.canvasSource=@"游戏首选方向";
    else if(MWBoardPattern(surfaces))self.canvasSource=@"横向棋桌";
    else{self.canvasSource=@"跟随界面";return NO;}
    self.boardPage=game;
    return YES;
}
- (UIInterfaceOrientation)wideDirection{
    UIViewController *game=self.nav.topViewController;
    UIInterfaceOrientationMask supported=game.supportedInterfaceOrientations;
    UIInterfaceOrientation preferred=game.preferredInterfaceOrientationForPresentation;
    if(UIInterfaceOrientationIsLandscape(preferred)&&(supported&(1UL<<preferred)))return preferred;
    return (supported&UIInterfaceOrientationMaskLandscapeRight)&&!(supported&UIInterfaceOrientationMaskLandscapeLeft)
        ?UIInterfaceOrientationLandscapeRight:UIInterfaceOrientationLandscapeLeft;
}
// The actual mini and its toolbar must be siblings of the SAME window.
// Never insert a detached copy of the presenting page underneath a modal.
- (NSString *)prepare{
    UINavigationController *nav=self.nav;
    UIView *panel=nav.viewIfLoaded,*host=panel.superview;
    if(!self.visible||!MWEligible(nav)||MWMoving(nav)||MWMenu(panel))return @"busy";
    UIWindow *win=panel.window;
    if(![win isKindOfClass:WCD117MWWindow.class])return objc_getAssociatedObject(nav,&MWRouteKey)?:@"unrouted";
    WCD117MWWindow *deck=(WCD117MWWindow *)win;
    UIViewController *owner=nav.presentingViewController;
    if(deck.finishing||win.hidden||win.windowScene.activationState!=UISceneActivationStateForegroundActive||
       !owner||owner!=deck.rootViewController||owner.presentedViewController!=nav||owner.isBeingDismissed||
       deck.mini!=nav||!deck.base||deck.base.hidden||deck.base.windowScene!=win.windowScene)return @"presenter";
    BOOL fitted=host&&self.fitBackground.host==host&&MWSame(host.transform,self.fitBackground.applied);
    // No dependency on a private transition class or exact screen origin.
    // A still-animating presentation is left alone until its completion.
    if(!host||host.superview!=deck||host.subviews.count!=1||host.subviews.firstObject!=panel||
       (!CGAffineTransformIsIdentity(host.transform)&&!fitted)||!CGAffineTransformIsIdentity(panel.transform)||
       !MWValid(MWBoxFrom(host.bounds))||!MWValid(MWBoxFrom(panel.bounds))||
       !MWShown(host)||!host.userInteractionEnabled||!panel.userInteractionEnabled||!MWShown(panel))
        return @"unsupported-host";
    MWBox canvas=MWCanvas(host.bounds.size.width,host.bounds.size.height,[self needsWideCanvas]);
    if(!MWValid(canvas))return @"canvas";
    if(fitted)[self.fitBackground finish];
    self.fitBackground=nil;
    self.window=deck;self.transitionHost=host;self.owner=owner;
    self.originalSize=MWRect(canvas).size;
    self.hostMask=host.autoresizingMask;self.panelMask=panel.autoresizingMask;
    if(!fitted)self.gameDirection=win.windowScene.interfaceOrientation;
    self.wideSize=(UIDevice.currentDevice.userInterfaceIdiom==UIUserInterfaceIdiomPhone&&
                   self.originalSize.width>self.originalSize.height)?self.originalSize:CGSizeZero;
    if(self.wideSize.width&&!UIInterfaceOrientationIsLandscape(self.gameDirection))
        self.gameDirection=[self wideDirection];
    self.rotationNote=nil;
    self.previous=host.transform;self.applied=host.transform;self.hostRadius=host.layer.cornerRadius;
    self.hostCorners=host.layer.maskedCorners;self.hostClips=host.clipsToBounds;
    self.hostHidden=host.hidden;self.hostCurve=host.layer.cornerCurve;self.hostAX=host.accessibilityViewIsModal;
    return nil;
}
- (BOOL)intact{
    UINavigationController *nav=self.nav;
    WCD117MWWindow *w=self.window;
    UIView *host=self.transitionHost;
    return self.visible&&nav&&w&&w.base&&host&&!w.finishing&&w.mini==nav&&
        w.base.windowScene==w.windowScene&&self.owner==w.rootViewController&&
        self.owner.presentedViewController==nav&&nav.presentingViewController==self.owner&&
        nav.viewIfLoaded.superview==host&&host.superview==w&&!nav.isBeingDismissed;
}
- (void)createStrip{
    WCD117MWStrip *bar=[WCD117MWStrip new];
    bar.layer.shadowColor=UIColor.blackColor.CGColor;bar.layer.shadowOpacity=.14;
    bar.layer.shadowRadius=8;bar.layer.shadowOffset=CGSizeMake(0,3);
    bar.material=MWMaterial(YES);[bar addSubview:bar.material];
    bar.minus=MWButton(@"minus",@"收起",self,@selector(collapse));
    bar.zoom=MWButton(@"plus.magnifyingglass",@"切换大小",self,@selector(resizeMini));
    bar.full=MWButton(@"arrow.up.left.and.arrow.down.right",@"恢复全屏",self,@selector(fullscreen));
    bar.pill=MWButton(MWKind(self.nav.topViewController,@"WAGameViewController")?@"gamecontroller.fill":@"square.grid.2x2.fill",
                      @"展开小窗",self,@selector(reopen));
    NSString *kind=MWKind(self.nav.topViewController,@"WAGameViewController")?@"小游戏":@"小程序";
    NSString *title=[NSString stringWithFormat:@"%@ %d",kind,self.window.slot];
    [bar.pill setTitle:[@"  " stringByAppendingString:title] forState:UIControlStateNormal];
    bar.pill.accessibilityLabel=[@"展开" stringByAppendingString:title];
    bar.pill.titleLabel.font=[UIFont systemFontOfSize:14 weight:UIFontWeightSemibold];
    bar.pill.accessibilityHint=@"轻点展开，长按恢复全屏";
    bar.grip=[UIView new];
    UIView *line=[UIView new];line.backgroundColor=UIColor.tertiaryLabelColor;
    line.layer.cornerRadius=2;line.userInteractionEnabled=NO;
    [bar.grip addSubview:line];
    UIView *owner=bar;
    if(bar.material.userInteractionEnabled&&[bar.material isKindOfClass:UIVisualEffectView.class])
        owner=((UIVisualEffectView *)bar.material).contentView;
    for(UIView *control in @[bar.minus,bar.grip,bar.zoom,bar.full,bar.pill])[owner addSubview:control];
    UIPanGestureRecognizer *pan=[[UIPanGestureRecognizer alloc] initWithTarget:self action:@selector(move:)];
    pan.maximumNumberOfTouches=1;
    pan.cancelsTouchesInView=YES;
    pan.delaysTouchesEnded=YES;
    [bar addGestureRecognizer:pan];
    UILongPressGestureRecognizer *longPress=[[UILongPressGestureRecognizer alloc] initWithTarget:self action:@selector(escape:)];
    [bar.pill addGestureRecognizer:longPress];
    self.strip=bar;
    UIView *rim=[UIView new];
    rim.userInteractionEnabled=NO;rim.accessibilityElementsHidden=YES;
    rim.layer.cornerRadius=17;rim.layer.cornerCurve=kCACornerCurveContinuous;
    rim.backgroundColor=UIColor.secondarySystemBackgroundColor;
    rim.layer.borderWidth=1;rim.layer.borderColor=[UIColor.whiteColor colorWithAlphaComponent:.52].CGColor;
    rim.layer.shadowColor=UIColor.blackColor.CGColor;rim.layer.shadowOffset=CGSizeMake(0,6);
    rim.layer.shadowOpacity=.17;rim.layer.shadowRadius=14;
    self.rim=rim;
    [self.transitionHost.superview insertSubview:rim belowSubview:self.transitionHost];
    [self.window insertSubview:bar aboveSubview:self.transitionHost];
    self.window.tools=bar;
    self.window.content=self.transitionHost;
}
- (MWBox)available{
    UIWindow *w=self.window;
    UIEdgeInsets insets=w.safeAreaInsets;
    insets.top+=8;insets.bottom+=10;insets.left+=12;insets.right+=12;
    CGRect area=UIEdgeInsetsInsetRect(w.bounds,insets);
    if(!CGRectIsEmpty(self.keyboard)&&CGRectIntersectsRect(area,self.keyboard)&&
       self.keyboard.size.width>w.bounds.size.width*.65)
        area.size.height=MIN(area.size.height,MAX(44,CGRectGetMinY(self.keyboard)-12-area.origin.y));
    return MWBoxFrom(area);
}
- (MWLayout)plan{
    BOOL pill=self.mode==MWPill;
    return MWPlan([self available],self.originalSize.width,self.originalSize.height,self.mode,
                  self.zoom,pill?self.pillX:self.normalX,pill?self.pillY:self.normalY);
}
// Run collision checks only at rest. While a finger is down the strip
// follows it directly. Rotation and keyboard callbacks arrive separately
// per window, so never compare frames from different coordinate spaces.
- (MWLayout)place:(MWLayout)layout inArea:(MWBox)area{
    WCD117MWWindow *deck=self.window;
    BOOL manual=self.manualDrop;
    self.manualDrop=NO;
    if(self.dragging)return layout;
    MWBox last=deck.footprint;
    if(!manual&&deck.mode==self.mode&&last.w==layout.outer.w&&last.h==layout.outer.h&&
       CGRectEqualToRect(MWRect(deck.placementArea),MWRect(area)))return layout;
    WCD117MWWindow *peer=MWPeer(deck);
    if(!peer||peer.mode==MWFull||!CGRectEqualToRect(MWRect(peer.placementArea),MWRect(area)))return layout;
    MWBox adjusted=MWPlace(area,layout.outer,self.mode,peer.footprint,manual);
    if(adjusted.x==layout.outer.x&&adjusted.y==layout.outer.y)return layout;
    double x=MWFraction(adjusted.x,area.x,area.w-adjusted.w);
    double y=MWFraction(adjusted.y,area.y,area.h-adjusted.h);
    if(self.mode==MWPill){self.pillX=x;self.pillY=y;}
    else{self.normalX=x;self.normalY=y;}
    return [self plan];
}
- (void)apply:(MWLayout)layout{
    BOOL pill=self.mode==MWPill;
    self.window.mode=self.mode;
    self.window.footprint=layout.outer;
    WCD117MWStrip *bar=self.strip;
    CGRect tools=MWRect(layout.tools);
    if(!CGRectEqualToRect(bar.frame,tools))bar.frame=tools;
    bar.minus.hidden=bar.full.hidden=bar.grip.hidden=pill;
    bar.pill.hidden=!pill;
    bar.zoom.hidden=pill;
    bar.zoom.enabled=self.canResize;
    self.rim.hidden=pill;
    UIView *host=self.transitionHost;
    host.accessibilityViewIsModal=NO;
    if(pill){
        // Keep the game in its existing hierarchy; do not send gameplay,
        // pause, or background commands. A hidden renderer can still suspend.
        host.hidden=YES;
        return;
    }
    CGRect box=MWRect(layout.content);
    self.rim.frame=CGRectInset(box,-3,-3);
    CGFloat scale=layout.scale;
    CGPoint anchor=host.layer.anchorPoint;
    CGPoint pivot=host.layer.position;
    MWOffset shift=MWTranslation(layout.content,anchor.x,anchor.y,pivot.x,pivot.y);
    self.applied=CGAffineTransformMake(scale,0,0,scale,shift.tx,shift.ty);
    host.clipsToBounds=YES;
    host.layer.cornerCurve=kCACornerCurveContinuous;
    host.layer.maskedCorners=kCALayerMinXMinYCorner|kCALayerMaxXMinYCorner|kCALayerMinXMaxYCorner|kCALayerMaxXMaxYCorner;
    host.layer.cornerRadius=14/scale;
    if(!MWSame(host.transform,self.applied))host.transform=self.applied;
    if(host.hidden)host.hidden=NO;
}
// Never sample another window or guess whether a point in a game is
// interactive. A noninteractive region or keyboard is not a failed launch.
- (NSString *)checkFailure{
    WCD117MWWindow *w=self.window;
    MWLayout layout=[self plan];
    if(![self intact]||self.strip.window!=w||w.content!=self.transitionHost)return @"window-changed";
    if(!MWValid(layout.outer))return @"no-room";
    if(self.mode==MWFloat){
        CGRect actual=[self.transitionHost convertRect:self.transitionHost.bounds toView:w];
        if(!MWProjectable(actual.origin.x,actual.origin.y,actual.size.width,actual.size.height,layout.content))return @"projection";
    }
    return nil;
}
// On a phone, all windows in a scene share the interface orientation.
// Keep the original landscape canvas in our own presentation branch while
// the chat window takes portrait geometry. Never resize the GL surface.
- (void)fitCanvas:(CGSize)size{
    UIView *host=self.transitionHost,*panel=self.nav.viewIfLoaded;
    if(!host||!panel||panel.superview!=host||host.subviews.count!=1||
       !CGAffineTransformIsIdentity(panel.transform)||size.width<=0||size.height<=0)return;
    if(!CGSizeEqualToSize(host.bounds.size,size)){
        CGRect bounds=host.bounds;bounds.size=size;host.bounds=bounds;
    }
    if(!CGRectEqualToRect(panel.frame,host.bounds))panel.frame=host.bounds;
}
- (void)requestDirection:(UIInterfaceOrientation)direction onDeck:(WCD117MWWindow *)deck floating:(BOOL)floating{
    UIWindowScene *scene=deck.windowScene;
    if(!scene||deck.finishing||!self.visible||deck.mini!=self.nav||
       scene.activationState!=UISceneActivationStateForegroundActive||
       (floating?!deck.base.isKeyWindow:!deck.isKeyWindow))return;
    // Check the APIs individually for SDK-only cross builds that lack
    // the Darwin compiler-rt availability helper.
    Class pref=NSClassFromString(@"UIWindowSceneGeometryPreferencesIOS");
    if(pref&&[pref instancesRespondToSelector:@selector(initWithInterfaceOrientations:)]&&
       [scene respondsToSelector:@selector(requestGeometryUpdateWithPreferences:errorHandler:)]&&
       [self.nav respondsToSelector:@selector(setNeedsUpdateOfSupportedInterfaceOrientations)]&&
       [deck.base.rootViewController respondsToSelector:@selector(setNeedsUpdateOfSupportedInterfaceOrientations)]){
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wunguarded-availability-new"
        [self.nav setNeedsUpdateOfSupportedInterfaceOrientations];
        [deck.rootViewController setNeedsUpdateOfSupportedInterfaceOrientations];
        [deck.base.rootViewController setNeedsUpdateOfSupportedInterfaceOrientations];
        if(direction==UIInterfaceOrientationUnknown)return;
        UIInterfaceOrientationMask mask=(UIInterfaceOrientationMask)(1UL<<direction);
        if(mask&(1UL<<scene.interfaceOrientation))return;
        UIWindowSceneGeometryPreferencesIOS *preference=[[pref alloc]
            initWithInterfaceOrientations:mask];
        __weak WCD117MWSession *weak=self;
        NSUInteger generation=self.opens;
        if(floating)self.rotationNote=@"已请求竖屏";
        [scene requestGeometryUpdateWithPreferences:preference errorHandler:^(NSError *error){
            dispatch_async(dispatch_get_main_queue(),^{
                WCD117MWSession *session=weak;
                if(!session||session.opens!=generation||floating!=(session.mode!=MWFull))return;
                session.rotationNote=[NSString stringWithFormat:@"%@请求未获允许 (%ld)",
                    floating?@"竖屏":@"全屏",(long)error.code];
            });
        }];
#pragma clang diagnostic pop
    }else self.rotationNote=@"系统自动决定";
}
- (void)askForGeometry:(BOOL)floating{
    if(!self.wideSize.width)return;
    [self requestDirection:floating?UIInterfaceOrientationPortrait:self.gameDirection onDeck:self.window floating:floating];
}
// Keep a real landscape coordinate system while the phone is portrait.
// Rotate the entire native stage only for full screen. The floating layout
// uses a separate, unrotated scale and does not move the WeChat window.
- (void)installFitOn:(WCD117MWWindow *)deck host:(UIView *)host panel:(UIView *)panel{
    if(!host||host.superview!=deck||panel.superview!=host||host.subviews.count!=1||
       !CGAffineTransformIsIdentity(host.transform)||!CGAffineTransformIsIdentity(panel.transform)||
       self.fitBackground.host||self.wideSize.width<=self.wideSize.height)return;
    WCD117MWFitBackground *fit=[[WCD117MWFitBackground alloc] initWithFrame:deck.bounds];
    fit.autoresizingMask=UIViewAutoresizingFlexibleWidth|UIViewAutoresizingFlexibleHeight;
    fit.backgroundColor=UIColor.blackColor;
    fit.host=host;fit.panel=panel;fit.canvas=self.wideSize;
    fit.turn=self.gameDirection==UIInterfaceOrientationLandscapeLeft?-1:1;
    fit.hostMask=self.hostMask;fit.panelMask=self.panelMask;
    host.autoresizingMask=UIViewAutoresizingNone;
    panel.autoresizingMask=UIViewAutoresizingNone;
    self.fitBackground=fit;
    [deck insertSubview:fit belowSubview:host];
    [fit updateFit];
}
- (void)fitIfStillPortrait:(WCD117MWWindow *)deck{
    if(!self.visible||self.busy||self.mode!=MWFull||self.fitBackground.host||!deck.isKeyWindow||
       deck.finishing||deck.mini!=self.nav||self.nav.topViewController!=self.requestedWidePage||
       deck.bounds.size.width>=deck.bounds.size.height||MWMoving(self.nav))return;
    UIView *panel=self.nav.viewIfLoaded,*host=panel.superview;
    if(!host||host.superview!=deck)return;
    self.hostMask=host.autoresizingMask;self.panelMask=panel.autoresizingMask;
    self.busy=YES;
    @try{MWQuiet(^{[self installFitOn:deck host:host panel:panel];});}
    @finally{self.busy=NO;}
    [self sync];
}
- (void)considerOrientation{
    UIViewController *page=self.nav.topViewController;
    UIWindow *window=self.nav.viewIfLoaded.window;
    if(!self.visible||self.pendingOrientation||self.suspended||self.startQueued||
       ![window isKindOfClass:WCD117MWWindow.class]||
       UIDevice.currentDevice.userInterfaceIdiom!=UIUserInterfaceIdiomPhone||
       !MWKind(page,@"WAGameViewController")||self.manualWidePage==page||
       window.bounds.size.width>=window.bounds.size.height)return;
    WCD117MWWindow *deck=(WCD117MWWindow *)window;
    if(self.mode==MWFull?(!deck.isKeyWindow||self.fitBackground.host!=nil):deck.wideFloating)return;
    self.pendingOrientation=YES;
    __weak WCD117MWSession *weak=self;
    NSUInteger token=self.launchToken;
    dispatch_async(dispatch_get_main_queue(),^{
        WCD117MWSession *s=weak;
        s.pendingOrientation=NO;
        if(!s.visible||s.busy||s.suspended||s.startQueued||token!=s.launchToken||
           s.nav.topViewController!=page||s.nav.viewIfLoaded.window!=window||deck.finishing||
           MWMoving(s.nav)||window.bounds.size.width>=window.bounds.size.height||
           s.manualWidePage==page||![s needsWideCanvas])return;
        MWBox wide=MWCanvas(window.bounds.size.width,window.bounds.size.height,true);
        if(!MWValid(wide))return;
        if(s.mode!=MWFull){
            // A user can float a game before its first GL surface is ready.
            if(![s intact]||deck.wideFloating||!s.pinningCanvas)return;
            s.originalSize=s.wideSize=MWRect(wide).size;
            s.gameDirection=[s wideDirection];
            deck.wideFloating=YES;
            [s arrange];[s askForGeometry:YES];
            return;
        }
        if(!window.isKeyWindow)return;
        if(s.requestedWidePage==page){
            [s fitIfStillPortrait:deck];return;
        }
        s.requestedWidePage=page;
        s.originalSize=s.wideSize=MWRect(wide).size;
        s.gameDirection=[s wideDirection];
        [s requestDirection:s.gameDirection onDeck:deck floating:NO];
        dispatch_async(dispatch_get_main_queue(),^{
            WCD117MWSession *current=weak;
            if(current.launchToken==token&&current.nav.topViewController==page)
                [current fitIfStillPortrait:deck];
        });
    });
}
// A presentation covers the mini, but does not close it. Keep the live
// presenter, slot and projection while UIKit temporarily detaches a view.
// The presented page remains wholly owned by WeChat/UIKit (including auth).
- (BOOL)preserveCover190 {
    WCD117MWWindow *deck=self.window;
    UINavigationController *nav=self.nav;
    if(!nav||!deck||self.mode==MWFull||deck.finishing||nav.isBeingDismissed||self.owner.isBeingDismissed)return NO;
    BOOL sheet=MWHasSheet(deck);
    // A native checkout can be pushed in the mini's own navigation
    // stack. Keep that controller and its keyboard in their original window.
    UIViewController *page=self.page191;
    BOOL other=page&&nav.topViewController&&page!=nav.topViewController&&!MWEligible(nav);
    BOOL pushed=MWKeepPushed191(self.mode,nav.viewIfLoaded.window==deck,
        other&&page.navigationController==nav&&[nav.viewControllers containsObject:page],
        other,nav.isBeingDismissed);
    if(deck.pushed191!=pushed){
        deck.pushed191=pushed;
        if(pushed)MWPushes191++;
        else if(!sheet&&deck.isKeyWindow&&deck.base.windowScene==deck.windowScene&&!deck.base.hidden&&
           deck.windowScene.activationState==UISceneActivationStateForegroundActive)[deck.base makeKeyWindow];
    }
    if(!sheet&&!self.covered190)return NO;
    BOOL owned=deck.mini==nav&&self.owner==deck.rootViewController&&
        deck.rootViewController.presentedViewController==nav&&nav.presentingViewController==self.owner;
    if(MWKeepCover190(self.mode,owned,nav.isBeingDismissed,sheet)){
        if(!self.covered190){
            self.covered190=YES;MWCovers190++;
            self.dragging=NO;self.manualDrop=NO;
            if(self.mode==MWFloat)self.strip.hidden=YES;
            [deck queueRaiseForTouch:NO];
        }
        return YES;
    }
    if(!self.covered190)return NO;
    if(!owned)return NO;
    // Dismissal can end between two callbacks. Do not resume geometry
    // while the original hierarchy is still being reattached.
    if(nav.viewIfLoaded.window!=deck){
        if(nav.transitionCoordinator||!nav.viewIfLoaded.window)return YES;
        return NO;
    }
    self.covered190=NO;
    self.strip.hidden=NO;
    if(!deck.pushed191&&deck.isKeyWindow&&!deck.base.hidden&&deck.base.windowScene==deck.windowScene&&
       deck.windowScene.activationState==UISceneActivationStateForegroundActive)[deck.base makeKeyWindow];
    MWResumes190++;
    self.last=@"presentation-returned";
    return NO;
}

- (void)arrange{
    if(self.busy||self.mode==MWFull||self.suspended||[self preserveCover190])return;
    if(![self intact]){[self restore:@"host-changed"];return;}
    if(!self.pinningCanvas)self.originalSize=self.transitionHost.bounds.size;
    // The saved logical canvas must not follow transient chat dimensions.
    MWLayout layout=[self plan];
    if(!MWValid(layout.outer)&&self.mode==MWFloat){
        self.keyboardPill=!CGRectIsEmpty(self.keyboard);
        self.pillX=MWDropX(MWPill,self.normalX,true);self.pillY=self.normalY;
        self.mode=MWPill;layout=[self plan];
    }
    if(!MWValid(layout.outer)){
        if(self.nav.transitionCoordinator)return;
        [self restore:@"no-room"];return;
    }
    MWBox space=[self available];
    layout=[self place:layout inArea:space];
    self.window.placementArea=space;
    MWLayout first=MWPlan(space,self.originalSize.width,self.originalSize.height,MWFloat,0,0,0);
    MWLayout last=MWPlan(space,self.originalSize.width,self.originalSize.height,MWFloat,2,0,0);
    self.canResize=last.scale-first.scale>.001;
    self.busy=YES;
    @try{MWQuiet(^{
        if(self.pinningCanvas){
            [self fitCanvas:self.originalSize];
            if(self.window.wideFloating&&self.window.bounds.size.width<self.window.bounds.size.height)
                self.rotationNote=@"微信竖屏 · 小窗横屏";
        }
        [self apply:layout];
    });}
    @finally{self.busy=NO;}
    if(self.pendingExit)[self restore:@"interrupted-layout"];
}
// Controls and recovery
- (void)checkWindow{
    if(self.mode==MWFull||self.busy||self.suspended||self.nav.transitionCoordinator||[self preserveCover190])return;
    NSString *failure=[self checkFailure];
    if(failure){
        self.verifierFailures++;
        [self restore:failure];
        [self tip:[NSString stringWithFormat:@"小窗已恢复全屏（%@）",failure]];
    }
}
- (void)start{
    if(!MWEnabled179||self.busy||self.startQueued||self.mode!=MWFull||!self.entry.window)return;
    // Honor a tap made on the first visible capsule during a navigation
    // animation. Retry only at that transition's end and on the same page.
    UINavigationController *nav=self.nav;
    UIViewController *page=nav.topViewController;
    id<UIViewControllerTransitionCoordinator> coordinator=nav.transitionCoordinator?:page.transitionCoordinator;
    if(coordinator&&!nav.isBeingDismissed&&!nav.presentedViewController&&!page.presentedViewController&&
       !page.isMovingFromParentViewController&&!MWMenu(nav.viewIfLoaded)){
        __weak WCD117MWSession *weak=self;
        NSUInteger token=self.launchToken;
        self.startQueued=YES;
        BOOL queued=[coordinator animateAlongsideTransition:nil completion:^(id<UIViewControllerTransitionCoordinatorContext> ctx){
            BOOL cancelled=ctx.isCancelled;
            dispatch_async(dispatch_get_main_queue(),^{
                WCD117MWSession *s=weak;
                if(!MWEnabled179||!s.startQueued||s.launchToken!=token)return;
                s.startQueued=NO;
                if(s.visible&&!cancelled&&s.nav.topViewController==page&&s.entry.window&&!s.entry.hidden)
                    [s startReady];
            });
        }];
        if(queued)return;
        self.startQueued=NO;
    }
    [self startReady];
}
- (void)startReady{
    if(!MWEnabled179||self.busy||self.mode!=MWFull||!self.entry.window)return;
    if(MWReturnToExisting190(self))return;
    NSString *reason=[self prepare];
    if(reason){
        self.last=reason;
        if([reason isEqualToString:@"limit"]){
            [self tip:@"已开两个小窗，请先关闭其中一个"];return;
        }
        [self tip:[reason isEqualToString:@"busy"]?@"请关闭菜单，等页面稳定后再试":[NSString stringWithFormat:@"小窗未启动（%@），长按查看诊断",reason]];
        return;
    }
    self.busy=YES;
    self.mode=MWFloat;
    self.entry.hidden=YES;
    WCD117MWWindow *deck=self.window;
    if(self.opens==0&&deck.slot==2){self.normalX=0;self.normalY=.9;}
    @try{
        [self createStrip];
        // Let presentations requesting the current context stay inside the
        // mini. Never override a payment controller's own presentation style.
        self.ownsContext190=!self.nav.definesPresentationContext;
        if(self.ownsContext190)self.nav.definesPresentationContext=YES;
        deck.wideFloating=self.wideSize.width>0;
        if(MWKind(self.nav.topViewController,@"WAGameViewController")||deck.wideFloating){
            self.pinningCanvas=YES;
            self.transitionHost.autoresizingMask=UIViewAutoresizingNone;
            self.nav.viewIfLoaded.autoresizingMask=UIViewAutoresizingNone;
        }
        deck.mode=MWFloat;
        if(deck.isKeyWindow)[deck.base makeKeyWindow];
        MWRefreshMain(deck.base);
    }@finally{self.busy=NO;}
    if(self.pendingExit||![self intact]||!deck.base.isKeyWindow){
        [self restore:@"activation-failed"];
        [self tip:@"无法安全显示上一级，已恢复全屏"];return;
    }
    self.last=@"scene-float";
    MWRemember191(self);
    MWReconcile191(self,NO);
    [self watch:YES];[self arrange];
    if(self.mode==MWFull)return;
    self.opens++;
    NSUInteger generation=self.opens;
    __weak WCD117MWSession *weak=self;
    dispatch_async(dispatch_get_main_queue(),^{
        WCD117MWSession *s=weak;
        if(s.mode!=MWFull&&!s.busy&&!s.suspended&&generation==s.opens){
            [s arrange];[s checkWindow];
            if(s.mode!=MWFull){
                MWReconcile191(s,YES);
                MWRefreshMain(s.window.base);
                [s askForGeometry:YES];
            }
        }
    });
}
- (void)restore:(NSString *)reason{
    if(self.mode==MWFull)return;
    if(self.busy){self.pendingExit=YES;return;}
    self.pendingExit=NO;
    self.busy=YES;
    self.covered190=NO;
    if(self.ownsContext190&&self.nav.definesPresentationContext)self.nav.definesPresentationContext=NO;
    self.ownsContext190=NO;
    [self watch:NO];
    self.mode=MWFull;
    self.last=reason;self.restores++;
    WCD117MWWindow *deck=self.window;
    deck.mode=MWFull;
    deck.pushed191=NO;
    self.hadPage191=NO;self.hadRenderer191=NO;self.page191=nil;self.pageView191=nil;self.renderer191=nil;self.emptyPeer191=nil;
    deck.footprint=(MWBox){0};
    self.dragging=NO;self.manualDrop=NO;
    deck.wideFloating=NO;
    deck.alpha=1;
    deck.tools=nil;deck.content=nil;
    self.suspended=NO;
    @try{
        MWQuiet(^{
            UIView *host=self.transitionHost;
            // If UIKit already took over the transform for a native
            // transition, do not overwrite its new geometry.
            BOOL controlled=MWSame(host.transform,self.applied);
            UIView *panel=self.nav.viewIfLoaded;
            UIWindow *display=deck;
            if(controlled)host.transform=self.previous;
            if(self.pinningCanvas){
                self.pinningCanvas=NO;
                if(controlled&&host.superview==display&&panel.superview==host&&self.visible&&
                   !self.nav.isBeingDismissed&&!deck.finishing&&self.wideSize.width>0&&!CGSizeEqualToSize(display.bounds.size,self.wideSize)){
                    [self installFitOn:deck host:host panel:panel];
                }else{
                    host.autoresizingMask=self.hostMask;
                    if(panel.superview==host)panel.autoresizingMask=self.panelMask;
                    if(controlled&&host.superview==display){
                        [self fitCanvas:display.bounds.size];
                        host.center=CGPointMake(CGRectGetMidX(display.bounds),CGRectGetMidY(display.bounds));
                    }
                }
            }
            host.hidden=self.hostHidden;
            host.layer.cornerRadius=self.hostRadius;host.layer.maskedCorners=self.hostCorners;
            host.layer.cornerCurve=self.hostCurve;
            host.clipsToBounds=self.hostClips;
            host.accessibilityViewIsModal=self.hostAX;
            [self.strip removeFromSuperview];[self.rim removeFromSuperview];
            self.strip=nil;self.rim=nil;
        });
        if(!deck.finishing&&self.visible&&!self.nav.isBeingDismissed){
            MWRaise(deck);
            deck.hidden=NO;
            if(deck.base.isKeyWindow&&deck.windowScene.activationState==UISceneActivationStateForegroundActive)
                [deck makeKeyWindow];
            if(![reason isEqualToString:@"activation-failed"])[self askForGeometry:NO];
        }
    }@finally{
        self.transitionHost=nil;self.owner=nil;self.window=nil;
        self.keyboard=CGRectZero;self.keyboardPill=NO;self.busy=NO;
    }
    if(self.visible)[self attachEntry];
}
- (void)fullscreen{if(![self preserveCover190])[self restore:@"fullscreen"];}
- (void)escape:(UILongPressGestureRecognizer *)gesture{
    if(gesture.state==UIGestureRecognizerStateBegan&&![self preserveCover190])[self restore:@"pill-fullscreen"];
}
- (void)collapse{
    if(self.mode!=MWFloat||self.busy||[self preserveCover190]||self.window.pushed191)return;
    self.pillX=MWDropX(MWPill,self.normalX,true);
    self.pillY=MWFraction(self.strip.frame.origin.y,[self available].y,[self available].h-44);
    self.mode=MWPill;self.last=@"pill";
    [self arrange];[self checkWindow];
}
- (void)reopen{
    if(self.mode!=MWPill||self.busy||[self preserveCover190])return;
    if(self.keyboardPill&&!CGRectIsEmpty(self.keyboard)){
        MWLayout preview=MWPlan([self available],self.originalSize.width,self.originalSize.height,
            MWFloat,self.zoom,self.pillX,self.pillY);
        if(!MWValid(preview.outer)){
            UIAccessibilityPostNotification(UIAccessibilityAnnouncementNotification,@"请先收起键盘");
            return;
        }
    }
    self.keyboardPill=NO;
    self.normalX=self.pillX;self.normalY=self.pillY;
    self.mode=MWFloat;self.last=@"reopened";
    [self arrange];[self checkWindow];
    if(self.mode==MWPill)UIAccessibilityPostNotification(UIAccessibilityAnnouncementNotification,@"可用空间不足");
}
- (void)resizeMini{
    if(self.busy||self.mode!=MWFloat||!self.canResize||[self preserveCover190])return;
    MWLayout current=[self plan];
    for(int i=0;i<3;i++){
        self.zoom=(self.zoom+1)%3;
        MWLayout next=[self plan];
        if(fabs(next.scale-current.scale)>.001)break;
    }
    [self arrange];[self checkWindow];
}
- (void)move:(UIPanGestureRecognizer *)gesture{
    if(self.busy||self.mode==MWFull||gesture.view!=self.strip||[self preserveCover190])return;
    self.dragging=gesture.state==UIGestureRecognizerStateBegan||gesture.state==UIGestureRecognizerStateChanged;
    if(gesture.state==UIGestureRecognizerStateBegan)self.dragStart=self.strip.frame.origin;
    CGPoint offset=[gesture translationInView:self.window];
    if(!isfinite(offset.x)||!isfinite(offset.y))return;
    MWBox area=[self available],box=[self plan].outer;
    if(gesture.state==UIGestureRecognizerStateCancelled||gesture.state==UIGestureRecognizerStateFailed)offset=CGPointZero;
    double x=MWFraction(self.dragStart.x+offset.x,area.x,area.w-box.w);
    double y=MWFraction(self.dragStart.y+offset.y,area.y,area.h-box.h);
    self.manualDrop=!self.dragging;
    if(gesture.state==UIGestureRecognizerStateEnded){
        self.dragCount++;
        // An expanded window can stay anywhere. Only the compact pill docks.
        x=MWDropX(self.mode,x,true);
    }
    if(self.mode==MWPill){self.pillX=x;self.pillY=y;}
    else{self.normalX=x;self.normalY=y;}
    [self arrange];
}
- (void)sync{
    if(self.busy||!self.visible||!NSThread.isMainThread)return;
    if(self.mode==MWFull){
        self.busy=YES;
        @try{
            if(self.fitBackground.host&&self.boardPage&&self.nav.topViewController!=self.boardPage)
                [self.fitBackground finish];
            [self.fitBackground updateFit];
            if(!self.fitBackground.host)self.fitBackground=nil;
            [self attachEntry];
        }
        @finally{self.busy=NO;}
        return;
    }
    BOOL returning=self.covered190;
    if(self.suspended||[self preserveCover190])return;
    if(![self intact]||self.strip.window!=self.window){
        [self restore:@"native-layout"];return;
    }
    if(returning||!MWSame(self.transitionHost.transform,self.applied)||
       !CGSizeEqualToSize(self.originalSize,self.transitionHost.bounds.size)||
       (self.pinningCanvas&&!CGSizeEqualToSize(self.nav.viewIfLoaded.bounds.size,self.originalSize)))[self arrange];
}
- (void)leave:(NSString *)reason{
    self.visible=NO;
    self.launchToken++;self.startQueued=NO;
    self.requestedWidePage=nil;self.manualWidePage=nil;self.boardPage=nil;
    [self.fitBackground finish];self.fitBackground=nil;
    [self restore:reason];
    [self.entry removeFromSuperview];[self.notice removeFromSuperview];
    self.notice=nil;self.capsule=nil;
}
@end

static void MWWindowLayout(WCD117MWWindow *window,BOOL resized){
    WCD117MWSession *session=objc_getAssociatedObject(window.mini,&MWSessionKey);
    BOOL returning=session.covered190;
    if(session.window!=window||session.busy||session.suspended||!session.visible||[session preserveCover190])return;
    if(!resized&&!returning){
        // UIKit can recenter the host without resizing the deck at the
        // end of a rotation. Repair just that projection, not the main UI.
        if(session.mode!=MWFloat||![session intact])return;
        CGRect actual=[session.transitionHost convertRect:session.transitionHost.bounds toView:window];
        if(MWProjectable(actual.origin.x,actual.origin.y,actual.size.width,actual.size.height,
                         [session plan].content))return;
    }
    [session arrange];
    if(resized)MWRefreshMain(window.base);
}

// Route at the original presentation boundary. Once UIKit has presented a
// mini, moving its view alone cannot change who owns the presentation.
typedef void (^MWCompletion)(void);
typedef void (*MWPresentIMP)(UIViewController *,SEL,UIViewController *,BOOL,MWCompletion);
static UIWindow *MWSourceWindow(UIViewController *source){
    // A launch may be requested from a child before its view is attached.
    // Stay inside that controller's own scene whenever one is known.
    UIViewController *node=source;
    for(int depth=0;node&&depth<12;depth++){
        UIWindow *w=node.viewIfLoaded.window;
        if(w)return w;
        node=node.parentViewController?:node.presentingViewController;
    }
    UIWindow *unique=nil;
    for(UIScene *scene in UIApplication.sharedApplication.connectedScenes){
        if(![scene isKindOfClass:UIWindowScene.class])continue;
        for(UIWindow *w in ((UIWindowScene *)scene).windows){
            if(!MWActive(w)||!MWKind(w,@"iConsoleWindow"))continue;
            if(unique)return nil;
            unique=w;
        }
    }
    return unique;
}
static BOOL MWPassThrough(UINavigationController *nav,NSString *why){
    objc_setAssociatedObject(nav,&MWRouteKey,why,OBJC_ASSOCIATION_COPY_NONATOMIC);
    return NO;
}
static BOOL MWPresentMini(UIViewController *source,UIViewController *target,BOOL animated,MWCompletion completion){
    if(!NSThread.isMainThread||!MWEnabled179||
       [source isKindOfClass:WCD117MWPresenter.class]||[source isKindOfClass:MWMiniNavigation])return NO;
    UINavigationController *nav=(UINavigationController *)target;
    UIViewController *first=nav.viewControllers.firstObject;
    MWLoader loader=MWLoadingPage(nav.topViewController);
    if(loader==MWNotLoader)loader=MWLoadingPage(first);
    BOOL initial=loader!=MWNotLoader||MWEligible(nav)||MWKind(first,@"WAGameViewController")||
        MWKind(first,@"WAWebViewController")||[MWName(first) hasPrefix:@"WALaunch"]||
        [MWName(first) hasPrefix:@"WALoading"]||[MWName(first) hasPrefix:@"WAAppLaunch"]||
        [MWName(first) hasPrefix:@"WASplash"];
    BOOL attached=nav.presentingViewController||nav.parentViewController||nav.viewIfLoaded.window;
    if(source.isBeingDismissed||source.isMovingFromParentViewController)
        return MWPassThrough(nav,@"source-moving");
    UIWindow *base=MWSourceWindow(source);
    UIWindowScene *scene=base.windowScene;
    if(!scene||[base isKindOfClass:WCD117MWWindow.class]||!MWValid(MWBoxFrom(base.bounds)))
        return MWPassThrough(nav,@"source-window");
    for(WCD117MWWindow *old in [MWDecks(scene) copy]){
        if(old.started&&!old.finishing&&!old.mini.presentingViewController&&
           !old.rootViewController.presentedViewController)[old endSession];
    }
    NSMutableArray<WCD117MWWindow *> *decks=MWDecks(scene);
    // Match before testing capacity, including a re-open when both slots
    // are occupied. Never merge two different apps merely by class or name.
    BOOL startup=initial||!nav.topViewController;
    WCD117MWIdentity190 *identity=MWMerge191(MWTakeEntry191(base,startup,attached),startup?MWIdentify190(nav):nil);
    if(decks.count&&MWActive(base)&&!nav.isBeingDismissed&&(!attached||[nav.viewIfLoaded.window isKindOfClass:WCD117MWWindow.class])){
        WCD117MWSession *match=MWFind190(base,nav,identity,nil);
        if(match&&(!attached||match.nav==nav)){
            if(MWFocus190(match))MWMatched190++;else MWDeferred190++;
            if(completion)dispatch_async(dispatch_get_main_queue(),completion);
            return YES;
        }
    }
    WCD117MWWindow *other=decks.firstObject;
    BOOL ready=other.started&&!other.finishing&&!other.hidden&&other.base==base&&
        other.mini&&other.mini!=nav&&other.mini.presentingViewController==other.rootViewController&&
        other.rootViewController.presentedViewController==other.mini&&other.tools.window==other&&
        !MWMoving(other.mini)&&!MWMenu(other.mini.viewIfLoaded);
    int slot=MWFreeSlot(decks.count,other.slot,other.mode,ready);
    if(!MWCanRoute([nav isKindOfClass:MWMiniNavigation],!nav.topViewController,initial,
                   attached,MWActive(base),!slot)){
        NSString *why=attached?@"attached":decks.count>=2?@"limit":!slot?@"occupied":!MWActive(base)?@"inactive":
            [@"startup-" stringByAppendingString:MWName(first)];
        return MWPassThrough(nav,why);
    }
    WCD117MWWindow *deck=[[WCD117MWWindow alloc] initWithWindowScene:scene];
    if(!deck)return MWPassThrough(nav,@"no-window");
    deck.base=base;deck.mini=nav;deck.slot=slot;deck.identity190=identity;
    deck.loader=loader;
    deck.frame=scene.coordinateSpace.bounds;
    deck.backgroundColor=UIColor.clearColor;
    deck.opaque=NO;
    deck.windowLevel=other?UIWindowLevelNormal+.75:UIWindowLevelNormal+.5;
    WCD117MWPresenter *holder=[WCD117MWPresenter new];holder.deck=deck;
    deck.rootViewController=holder;
    if(!decks){
        decks=[NSMutableArray arrayWithCapacity:2];
        objc_setAssociatedObject(scene,&MWSceneKey,decks,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    }
    [decks addObject:deck];
    [NSNotificationCenter.defaultCenter addObserver:deck selector:@selector(disconnected:)
        name:UISceneDidDisconnectNotification object:scene];
    deck.hidden=NO;
    if(holder.view.window!=deck||deck.finishing||base.windowScene!=scene){
        [deck endSession];return MWPassThrough(nav,@"no-presenter");
    }
    // Never perform two presentations or fire the completion twice. Retain
    // WeChat's controller, delegate, transition style and close actions.
    [deck makeKeyWindow];
    if(!deck.isKeyWindow){[deck endSession];return MWPassThrough(nav,@"key-window");}
    if(loader==MWGameLoader){
        UIViewController *loading=MWLoadingPage(nav.topViewController)==MWGameLoader?nav.topViewController:first;
        deck.loaderWide=MWOnlyWide(loading.supportedInterfaceOrientations);
    }
    objc_setAssociatedObject(nav,&MWRouteKey,nil,OBJC_ASSOCIATION_COPY_NONATOMIC);
    [holder presentViewController:nav animated:animated completion:completion];
    deck.started=YES;
    [deck endIfClosed];
    return YES;
}

static void MWInstallPresenter(Class type){
    static char installed;
    if(!type||![type isSubclassOfClass:UIViewController.class]||type==WCD117MWPresenter.class||
       objc_getAssociatedObject(type,&installed))return;
    if(type!=UIViewController.class&&
       ([[NSBundle bundleForClass:type].bundleIdentifier hasPrefix:@"com.apple."]||
        [NSBundle bundleForClass:type]==[NSBundle bundleForClass:UIViewController.class]))return;
    SEL sel=@selector(presentViewController:animated:completion:);
    Method m=class_getInstanceMethod(type,sel);
    if(!m||method_getNumberOfArguments(m)!=5)return;
    char ret[12]={0},obj[12]={0},flag[12]={0},block[12]={0};
    method_getReturnType(m,ret,sizeof(ret));
    method_getArgumentType(m,2,obj,sizeof(obj));
    method_getArgumentType(m,3,flag,sizeof(flag));
    method_getArgumentType(m,4,block,sizeof(block));
    if(ret[0]!='v'||obj[0]!='@'||(flag[0]!='B'&&flag[0]!='c')||block[0]!='@')return;
    MWPresentIMP previous=(MWPresentIMP)method_getImplementation(m);
    if(!previous)return;
    // If our superclass already handles the inherited implementation,
    // avoid adding another wrapper to each concrete chat page.
    for(Class parent=class_getSuperclass(type);parent;parent=class_getSuperclass(parent)){
        if(class_getInstanceMethod(parent,sel)!=m)break;
        if(objc_getAssociatedObject(parent,&installed))return;
    }
    IMP next=imp_implementationWithBlock(^(UIViewController *from,UIViewController *to,BOOL animated,MWCompletion done){
        if(!MWEnabled179||![to isKindOfClass:MWMiniNavigation]||!MWPresentMini(from,to,animated,done))
            previous(from,sel,to,animated,done);
    });
    if(!next)return;
    if(!class_addMethod(type,sel,next,method_getTypeEncoding(m))){
        if(m==class_getInstanceMethod(class_getSuperclass(type),sel)||
           m!=class_getInstanceMethod(type,sel)||method_getImplementation(m)!=(IMP)previous){
            imp_removeBlock(next);return;
        }
        method_setImplementation(m,next);
    }
    objc_setAssociatedObject(type,&installed,@YES,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
}
static void MWInstallSources(void){
    // A mini can originate from a private launcher instead of the home
    // controller. Cover the common inherited method once, fast-forwarding
    // every non-WA destination. Also cover app overrides that captured an
    // earlier implementation before this plugin was installed.
    MWInstallPresenter(UIViewController.class);
    for(NSString *name in @[@"MMUIViewController",@"MMUINavigationController",@"MMTabBarController",
          @"MainFrameNavigationController",@"NewMainFrameViewController",@"MainFrameViewController",
          @"BaseMsgContentViewController",@"NewContactsViewController",@"FindFriendEntryViewController",
          @"MoreViewController"]){
        MWInstallPresenter(NSClassFromString(name));
    }
    for(UIScene *scene in UIApplication.sharedApplication.connectedScenes){
        if(![scene isKindOfClass:UIWindowScene.class])continue;
        for(UIWindow *window in ((UIWindowScene *)scene).windows){
            if(!MWActive(window))continue;
            UIViewController *page=window.rootViewController;
            for(int i=0;page&&i<12;i++){
                MWInstallPresenter(page.class);
                if(page.presentedViewController)page=page.presentedViewController;
                else if([page isKindOfClass:UITabBarController.class])page=((UITabBarController *)page).selectedViewController;
                else if([page isKindOfClass:UINavigationController.class])page=((UINavigationController *)page).topViewController;
                else break;
            }
        }
    }
}

// Lifecycle hooks are local to the mini, its capsule and its own menu.
static WCD117MWSession *MWExisting(UINavigationController *nav){
    return objc_getAssociatedObject(nav,&MWSessionKey);
}
static void (*MWLayoutNav)(UINavigationController *,SEL);
static void (*MWCapsuleLayout)(UIView *,SEL);
static void (*MWMenuMoved)(UIView *,SEL);
static void (*MWContainerMoved)(UIView *,SEL);
static void (*MWGameAppeared)(UIViewController *,SEL,BOOL);
static void (*MWWebAppeared)(UIViewController *,SEL,BOOL);
static WCD117MWSession *MWBind(UINavigationController *nav){
    WCD117MWSession *session=MWExisting(nav);
    if(!session){
        session=[WCD117MWSession new];session.nav=nav;
        if(!MWSessions179)MWSessions179=[NSHashTable weakObjectsHashTable];
        [MWSessions179 addObject:session];
        objc_setAssociatedObject(nav,&MWSessionKey,session,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    }
    UIWindow *current=nav.viewIfLoaded.window;
    if([current isKindOfClass:WCD117MWWindow.class]){
        MWLoader loader=((WCD117MWWindow *)current).loader;
        session.route=loader==MWGameLoader?@"独立窗口·游戏加载":loader==MWWebLoader?@"独立窗口·小程序加载":@"独立窗口";
    }else{
        session.route=@"微信原窗口";
        MWInstallPresenter(nav.presentingViewController.class);
    }
    session.visible=YES;
    return session;
}
// The host already observes all three navigation appearance callbacks.
// Keep previously routed decks alive until WeChat closes them normally.
static BOOL MWTracks179(UINavigationController *nav){
    return MWInstalled179&&(MWEnabled179||[nav.viewIfLoaded.window isKindOfClass:WCD117MWWindow.class]);
}
static void MWAppeared(UINavigationController *nav){
    if(!NSThread.isMainThread||!MWTracks179(nav)||!MWEligible(nav))return;
    WCD117MWSession *s=MWBind(nav);
    [s sync];[s considerOrientation];
}
// A WA loader is replaced inside the existing navigation controller. The
// navigation controller itself need not get another appearance callback.
static void MWContentReady(UIViewController *page){
    if(!NSThread.isMainThread)return;
    UINavigationController *nav=page.navigationController;
    if(!MWEligible(nav)||nav.topViewController!=page||nav.isBeingDismissed||
       ![nav.viewIfLoaded.window isKindOfClass:WCD117MWWindow.class])return;
    WCD117MWSession *session=MWBind(nav);
    if(session.mode!=MWFull&&session.window.mini==nav){
        MWRemember191(session);
        MWRecheck191(session);
    }
    [session sync];
    [session considerOrientation];
}
static void MWGameReady(UIViewController *page,SEL action,BOOL animated){
    MWGameAppeared(page,action,animated);
    MWContentReady(page);
}
static void MWWebReady(UIViewController *page,SEL action,BOOL animated){
    MWWebAppeared(page,action,animated);
    MWContentReady(page);
}
static void MWContainerJoined(UIView *container,SEL action){
    MWContainerMoved(container,action);
    if(!NSThread.isMainThread||![container.window isKindOfClass:WCD117MWWindow.class])return;
    WCD117MWWindow *deck=(WCD117MWWindow *)container.window;
    if(deck.finishing)return;
    WCD117MWSession *s=MWExisting(deck.mini);
    if(s.visible&&s.mode==MWFloat&&s.game191&&s.renderer191.window!=deck&&MWInside(container,s.pageView191)){
        s.renderer191=container;s.hadRenderer191=YES;
        MWRecheck191(s);
    }
    if(!deck.wideFloating&&s.visible)[s considerOrientation];
}
static void MWObserveDeparture(UINavigationController *nav,NSString *reason){
    WCD117MWSession *session=MWExisting(nav);
    if(!session)return;
    if([session preserveCover190])return;
    BOOL linked=session.window&&nav.viewIfLoaded.window==session.window&&[session intact];
    if(MWKeepFloat(session.mode,linked,nav.isBeingDismissed,
                   nav.presentedViewController||nav.topViewController.presentedViewController))return;
    [session leave:reason];
}
static void MWLeaving(UINavigationController *nav){
    if(MWInstalled179&&NSThread.isMainThread)MWObserveDeparture(nav,@"leaving");
}
static WCD117MWWindow *MWLeft(UINavigationController *nav){
    if(!MWInstalled179||!NSThread.isMainThread)return nil;
    UIViewController *presenter=nav.presentingViewController;
    WCD117MWWindow *deck=[presenter isKindOfClass:WCD117MWPresenter.class]?((WCD117MWPresenter *)presenter).deck:nil;
    MWObserveDeparture(nav,@"left");
    return deck;
}
static void MWNavLayout(UINavigationController *nav,SEL action){
    MWLayoutNav(nav,action);
    if(!NSThread.isMainThread||!MWTracks179(nav))return;
    WCD117MWSession *session=MWExisting(nav);
    // Some cold launches finish assembling the stack after viewDidAppear.
    if(!session&&nav.viewIfLoaded.window&&!nav.isBeingDismissed&&MWEligible(nav)){
        session=MWBind(nav);
        [session considerOrientation];
    }
    [session sync];
}
static WCD117MWSession *MWFromView(UIView *view){
    UIResponder *node=view;
    for(NSUInteger i=0;node&&i<14;i++,node=node.nextResponder)
        if(MWKind(node,@"WAUINavigationController"))return MWExisting((UINavigationController *)node);
    return nil;
}
static void MWCapLayout(UIView *view,SEL action){
    MWCapsuleLayout(view,action);
    if(!NSThread.isMainThread||!view.window||
       (!MWEnabled179&&![view.window isKindOfClass:WCD117MWWindow.class]))return;
    WCD117MWSession *s=MWFromView(view);
    if(!s&&[view.window isKindOfClass:WCD117MWWindow.class]){
        UINavigationController *nav=((WCD117MWWindow *)view.window).mini;
        if(MWEligible(nav)&&!nav.isBeingDismissed&&MWInside(view,nav.viewIfLoaded))s=MWBind(nav);
    }
    if(s&&s.mode==MWFull&&s.visible&&!s.busy){
        [s sync];[s considerOrientation];
    }
}
static void MWMenuChange(UIView *view,SEL action){
    MWMenuMoved(view,action);
    if(!NSThread.isMainThread)return;
    static char key;
    WCD117MWSession *s=view.window?MWFromView(view):nil;
    if(s){
        objc_setAssociatedObject(view,&key,s,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
        // Menu content attached to a live mini already inherits its
        // projection. Window-level sheets keep UIKit's own touch chain.
        if(s.mode!=MWFull&&![s preserveCover190]&&![s intact])[s restore:@"menu-host-changed"];
        s.entry.hidden=YES;
    }else{
        WCD117MWSession *previous=objc_getAssociatedObject(view,&key);
        if(!previous)return;
        objc_setAssociatedObject(view,&key,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
        __weak WCD117MWSession *weak=previous;
        dispatch_async(dispatch_get_main_queue(),^{[weak sync];});
    }
}
static BOOL MWHook(Class type,SEL sel,BOOL animated,IMP replacement,IMP *prior){
    if(*prior)return YES;
    if(!type)return NO;
    Method m=class_getInstanceMethod(type,sel);
    if(!m||method_getNumberOfArguments(m)!=(animated?3u:2u))return NO;
    char ret[16]={0},arg[16]={0};
    method_getReturnType(m,ret,sizeof(ret));
    if(strcmp(ret,"v"))return NO;
    if(animated){
        method_getArgumentType(m,2,arg,sizeof(arg));
        if(strcmp(arg,"B")&&strcmp(arg,"c"))return NO;
    }
    *prior=method_getImplementation(m);
    if(!*prior||*prior==replacement){*prior=NULL;return NO;}
    if(class_addMethod(type,sel,replacement,method_getTypeEncoding(m)))return YES;
    // Never replace the implementation on an inherited superclass.
    Method own=class_getInstanceMethod(type,sel);
    if(!own||own==class_getInstanceMethod(class_getSuperclass(type),sel)){*prior=NULL;return NO;}
    *prior=method_setImplementation(own,replacement);
    return YES;
}
// When chat rotates, the size of the pinned game controller does not.
// Pass its real logical size to the mini only. The scene, chat window
// and every other controller keep receiving UIKit's original size.
typedef void (*MWSizeChangeIMP)(UINavigationController *,SEL,CGSize,id<UIViewControllerTransitionCoordinator>);
static MWSizeChangeIMP MWOriginalSizeChange;
static void MWSizeChange(UINavigationController *nav,SEL action,CGSize size,
                         id<UIViewControllerTransitionCoordinator> coordinator){
    WCD117MWSession *session=NSThread.isMainThread?MWExisting(nav):nil;
    BOOL pinned=session.visible&&(session.pinningCanvas||session.fitBackground.host)&&
        session.originalSize.width>0&&session.originalSize.height>0&&
        !nav.isBeingDismissed&&MWEligible(nav);
    MWOriginalSizeChange(nav,action,pinned?session.originalSize:size,coordinator);
    if(!pinned){
        if(session.visible&&session.mode==MWFull&&session.requestedWidePage){
            __weak WCD117MWSession *weak=session;
            [coordinator animateAlongsideTransition:nil completion:^(__unused id<UIViewControllerTransitionCoordinatorContext> context){
                [weak considerOrientation];
            }];
        }
        return;
    }
    NSUInteger generation=session.opens;
    __weak WCD117MWSession *weak=session;
    [coordinator animateAlongsideTransition:nil completion:^(__unused id<UIViewControllerTransitionCoordinatorContext> context){
        WCD117MWSession *current=weak;
        if(!current.visible||current.busy||current.suspended||generation!=current.opens)return;
        if(current.mode==MWFull){[current sync];return;}
        [current arrange];
        MWRefreshMain(current.window.base);
    }];
}
static void MWInstallSizeChange(Class type){
    if(MWOriginalSizeChange)return;
    SEL sel=@selector(viewWillTransitionToSize:withTransitionCoordinator:);
    Method method=class_getInstanceMethod(type,sel);
    if(!method||method_getNumberOfArguments(method)!=4)return;
    char result[8]={0},size[48]={0},context[12]={0};
    method_getReturnType(method,result,sizeof(result));
    method_getArgumentType(method,2,size,sizeof(size));
    method_getArgumentType(method,3,context,sizeof(context));
    if(strcmp(result,"v")||strcmp(size,@encode(CGSize))||context[0]!='@')return;
    MWOriginalSizeChange=(MWSizeChangeIMP)method_getImplementation(method);
    if(!MWOriginalSizeChange)return;
    if(class_addMethod(type,sel,(IMP)MWSizeChange,method_getTypeEncoding(method)))return;
    if(method==class_getInstanceMethod(class_getSuperclass(type),sel)||
       method!=class_getInstanceMethod(type,sel)||method_getImplementation(method)!=(IMP)MWOriginalSizeChange){
        MWOriginalSizeChange=NULL;return;
    }
    method_setImplementation(method,(IMP)MWSizeChange);
}

// Allow portrait only while a landscape canvas is floating.
static UIInterfaceOrientationMask (*MWOriginalMask)(UINavigationController *,SEL);
static UIInterfaceOrientationMask MWAllowedMask(UINavigationController *nav,SEL action){
    UIInterfaceOrientationMask mask=MWOriginalMask(nav,action);
    if(!NSThread.isMainThread)return mask;
    WCD117MWSession *session=MWExisting(nav);
    WCD117MWWindow *deck=session.window;
    if(!deck&&MWOnlyWide(mask)&&MWLoadingPage(nav.topViewController)==MWGameLoader){
        UIWindow *window=nav.viewIfLoaded.window;
        if([window isKindOfClass:WCD117MWWindow.class]&&((WCD117MWWindow *)window).mini==nav)
            ((WCD117MWWindow *)window).loaderWide=YES;
    }
    if([deck isKindOfClass:WCD117MWWindow.class]&&deck.mini==nav&&!deck.finishing&&session.mode!=MWFull){
        // Only the full-screen mini should constrain the shared orientation.
        if(MWPeerFullscreen(deck))return UIInterfaceOrientationMaskAllButUpsideDown;
        if(deck.wideFloating)return UIInterfaceOrientationMaskPortrait;
    }
    if(session.visible&&session.mode==MWFull&&
       (session.requestedWidePage==nav.topViewController||session.manualWidePage==nav.topViewController)&&
       MWKind(nav.topViewController,@"WAGameViewController")&&[nav.viewIfLoaded.window isKindOfClass:WCD117MWWindow.class])
        mask|=UIInterfaceOrientationMaskLandscape;
    return mask;
}
static void MWInstallMask(Class type){
    if(MWOriginalMask)return;
    SEL sel=@selector(supportedInterfaceOrientations);
    Method method=class_getInstanceMethod(type,sel);
    if(!method||method_getNumberOfArguments(method)!=2)return;
    char result[12]={0};
    method_getReturnType(method,result,sizeof(result));
    if(strcmp(result,@encode(UIInterfaceOrientationMask)))return;
    MWOriginalMask=(UIInterfaceOrientationMask (*)(UINavigationController *,SEL))method_getImplementation(method);
    if(!MWOriginalMask)return;
    if(class_addMethod(type,sel,(IMP)MWAllowedMask,method_getTypeEncoding(method)))return;
    if(method==class_getInstanceMethod(class_getSuperclass(type),sel)||
       method!=class_getInstanceMethod(type,sel)||method_getImplementation(method)!=(IMP)MWOriginalMask){
        MWOriginalMask=NULL;return;
    }
    method_setImplementation(method,(IMP)MWAllowedMask);
}
static void MWInstall(void){
    if(!NSThread.isMainThread||!MWEnabled179||MWLegacy179)return;
    Class nav=NSClassFromString(@"WAUINavigationController");
    if(!nav||![nav isSubclassOfClass:UINavigationController.class])return;
    if(!MWMiniNavigation)MWMiniNavigation=nav;
    if(!homeMiniInstall179(nav)||
       !MWHook(nav,@selector(viewDidLayoutSubviews),NO,(IMP)MWNavLayout,(IMP *)&MWLayoutNav))return;
    MWInstallMask(nav);
    MWInstallSizeChange(nav);
    Class game=NSClassFromString(@"WAGameViewController");
    Class web=NSClassFromString(@"WAWebViewController");
    Class container=NSClassFromString(@"MBViewContainer");
    if([game isSubclassOfClass:UIViewController.class])
        MWHook(game,@selector(viewDidAppear:),YES,(IMP)MWGameReady,(IMP *)&MWGameAppeared);
    if([web isSubclassOfClass:UIViewController.class])
        MWHook(web,@selector(viewDidAppear:),YES,(IMP)MWWebReady,(IMP *)&MWWebAppeared);
    if([container isSubclassOfClass:UIView.class])
        MWHook(container,@selector(didMoveToWindow),NO,(IMP)MWContainerJoined,(IMP *)&MWContainerMoved);
    Class cap=NSClassFromString(@"WALiquidGlassCapsuleView");
    Class sheet=NSClassFromString(@"WAMenuScrollActionSheet");
    if([cap isSubclassOfClass:UIView.class])MWHook(cap,@selector(layoutSubviews),NO,(IMP)MWCapLayout,(IMP *)&MWCapsuleLayout);
    if([sheet isSubclassOfClass:UIView.class])MWHook(sheet,@selector(didMoveToWindow),NO,(IMP)MWMenuChange,(IMP *)&MWMenuMoved);
    MWInstalled179=YES;
    MWInstallSources();
}

// Stop new presentations immediately. An active game, picker or docked
// window must retain its original presenter, orientation and close path.
// Restoring two full-screen windows at once would steal the chat's focus.
static void MWSetEnabled179(BOOL enabled){
    if(!NSThread.isMainThread||MWLegacy179||enabled==MWEnabled179)return;
    MWEnabled179=enabled;
    [NSUserDefaults.standardUserDefaults setBool:enabled forKey:MWEnabledKey179];
    if(enabled)MWInstall();
    for(WCD117MWSession *session in MWSessions179.allObjects){
        if(!enabled){
            if(session.startQueued){session.launchToken++;session.startQueued=NO;}
            [session.entry removeFromSuperview];session.entry=nil;
            [session.notice removeFromSuperview];session.notice=nil;
        }else if(session.visible&&session.mode==MWFull&&session.nav.viewIfLoaded.window){
            [session sync];
        }
    }
}
