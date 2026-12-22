// Production weather engine and renderer, with deterministic display samples.
// UIKit presents real sibling stacks. The device controls are synthetic.
#import <AVFoundation/AVPlayerLayer.h>
static char WCGSnapshotRadiusKey551;
#import "WCDSnow291.inc"

static double mass325(WSSurface *s){
    double mass=0;
    for(int i=0;i<s->n;i++)mass+=s->height[i]*s->dx;
    return mass;
}
// A real hierarchy, two overlapping pages and a controllable coordinator
// pair. Probe the transition before a normal solver frame is allowed.
@interface SnowPair327 : NSObject
@property(nonatomic,weak) UIViewController *from,*to;
@end
@implementation SnowPair327
- (UIViewController *)viewControllerForKey:(UITransitionContextViewControllerKey)key {
    return [key isEqual:UITransitionContextToViewControllerKey]?self.to:self.from;
}
@end
static CAShapeLayer *snowPath327(UIView *host){
    for(CALayer *layer in host.layer.sublayers){
        if(layer.hidden)continue;
        if([layer isKindOfClass:CAShapeLayer.class]&&((CAShapeLayer *)layer).path)return (id)layer;
        for(CALayer *cap in layer.sublayers)if(!cap.hidden&&[cap isKindOfClass:CAShapeLayer.class]&&
            ((CAShapeLayer *)cap).path)return (id)cap;
    }
    return nil;
}
// The logged dock is outside the page, above a full-size effect and four
// adjacent item views. UIKit's test host supplies both that tree and an
// optional moving, page-owned shell, without using any private UIKit views.
@interface WCLiquidGlassTabBarView : UIView @end
@implementation WCLiquidGlassTabBarView @end
static UIView *snowBar328(UIView *stage,CGRect b,BOOL main){
    UIView *shell=[[WCLiquidGlassTabBarView alloc] initWithFrame:b];
    [stage addSubview:shell];
    UIView *carrier=[[UIView alloc] initWithFrame:shell.bounds];[shell addSubview:carrier];
    UIVisualEffectView *effect=[[UIVisualEffectView alloc] initWithEffect:
        [UIBlurEffect effectWithStyle:UIBlurEffectStyleSystemMaterial]];
    effect.frame=carrier.bounds;effect.clipsToBounds=YES;
    [carrier addSubview:effect];
    if(main)for(int k=0;k<4;k++){
        CGFloat width=b.size.width*.25;
        [carrier addSubview:[[UIView alloc] initWithFrame:CGRectMake(width*k,4,width,b.size.height-8)]];
    }
    return carrier;
}
static unsigned snowDock328(UIView *root){
    UIView *stage=[[UIView alloc] initWithFrame:root.bounds];[root addSubview:stage];
    UIViewController *a=[UIViewController new],*b=[UIViewController new];
    a.title=@"Dock A";b.title=@"Dock B";
    UINavigationController *nav=[[UINavigationController alloc] initWithRootViewController:a];
    nav.view.frame=stage.bounds;[stage addSubview:nav.view];[nav.view layoutIfNeeded];
    if(!a.view.window){a.view.frame=stage.bounds;[nav.view addSubview:a.view];}
    b.view.frame=stage.bounds;[stage addSubview:b.view];
    CGRect bar=CGRectMake(18,stage.bounds.size.height-85,stage.bounds.size.width-110,60);
    UIView *carrier=snowBar328(stage,bar,YES);
    UIView *side=snowBar328(stage,CGRectMake(CGRectGetMaxX(bar)+10,bar.origin.y,60,60),NO);
    UIView *rim=carrier.subviews.firstObject,*button=side.subviews.firstObject;
    WCDSnowOverlay291 *snow=[[WCDSnowOverlay291 alloc] initWithFrame:stage.bounds];
    [stage addSubview:snow];snow->_baseWindow=root.window;
    WSWorld *w=snow->_world;
    wsResize(w,stage.bounds.size.width,stage.bounds.size.height);
    [snow prepareAtlas];[snow transition:nil page:a];[snow updateSurfaces:1];
    unsigned bits=0;
    if([snow faceAt:0].anchor==rim&&[snow faceAt:1].anchor==button&&
       [snow faceAt:0].mount==carrier&&[snow faceAt:1].mount==side)bits|=1;
    wsDeposit(w,w->surfaces,CGRectGetMaxX(bar)-28,19,5);
    wsDeposit(w,w->surfaces+1,CGRectGetMaxX(bar)+40,6,4);[snow placeSnow:1];
    if(snowPath327(carrier)&&snowPath327(side)&&[snow locallyAttached:0]&&[snow locallyAttached:1])bits|=2;
    [snow transition:nil page:b];
    SnowPair327 *pair=[SnowPair327 new];pair.from=b;pair.to=a;
    [snow transition:(id)pair page:a];
    CAShapeLayer *early=snowPath327(carrier),*round=snowPath327(side);
    if(early&&round&&early.superlayer==carrier.layer&&round.superlayer==side.layer&&
       !w->landed&&!snow->_restored325&&!wsDockOwned328(rim,b,stage))bits|=4;
    BOOL follows=early!=nil&&round!=nil;
    for(int i=0;i<48;i++){
        carrier.superview.transform=CGAffineTransformMakeTranslation(-48+i,6);
        side.superview.transform=CGAffineTransformMakeTranslation(i-48,-4);
        [snow transition:(id)pair page:a];
        CGPoint x=[early convertPoint:CGPointZero toLayer:stage.layer];
        CGPoint y=[rim convertPoint:CGPointZero toView:stage];
        if(early!=snowPath327(carrier)||round!=snowPath327(side)||fabs(x.x-y.x)>.01||fabs(x.y-y.y)>.01)follows=NO;
    }
    if(follows&&snow->_probes327==0)bits|=8;
    [snow transition:nil page:b]; // cancelled
    if(!early.superlayer&&!round.superlayer&&!snow->_restored325&&!w->landed)bits|=16;
    carrier.superview.transform=side.superview.transform=CGAffineTransformIdentity;
    UIView *outer=carrier.superview;
    [outer removeFromSuperview];button.hidden=YES;
    for(int i=0;i<12;i++)[snow transition:(id)pair page:a];
    unsigned long probes=snow->_probes327;
    UIView *copy=[[WCLiquidGlassTabBarView alloc] initWithFrame:bar];[a.view addSubview:copy];
    [snow transition:(id)pair page:a];
    CAShapeLayer *twin=snowPath327(copy);
    if(twin&&twin.superlayer==copy.layer&&!snowPath327(carrier)&&!snowPath327(side)&&
       snow->_twins328==1&&probes<=2&&!w->landed)bits|=32;
    [copy removeFromSuperview];[stage addSubview:outer];button.hidden=NO;
    [snow transition:(id)pair page:a];
    if(twin&&twin==snowPath327(carrier)&&!snowPath327(copy)&&snowPath327(side)&&
       snow->_probes327==probes)bits|=64;
    [snow transition:nil page:a];[snow updateSurfaces:2];[snow placeSnow:2];
    if(!twin.superlayer&&snowPath327(carrier)&&snowPath327(side)&&snow->_restored325==2&&
       fabs(w->landed-25)<1e-6&&fabs(mass325(w->surfaces)-19)<1e-6)bits|=128;
    [snow transition:nil page:b];outer.hidden=YES;side.superview.hidden=YES;
    [snow transition:nil page:a];[snow updateSurfaces:3];[snow placeSnow:3];
    BOOL clean=!snowPath327(carrier)&&!snowPath327(side)&&!w->landed;
    outer.hidden=NO;side.superview.hidden=NO;
    [snow updateSurfaces:3.016];[snow placeSnow:3.016];
    if(clean&&snowPath327(carrier)&&snowPath327(side)&&snow->_wake328==1&&
       snow->_restored325==4&&fabs(w->landed-25)<1e-6)bits|=256;
    [snow transition:nil page:b];[snow transition:(id)pair page:a];
    [snow clearSnow];[snow transition:(id)pair page:a];
    if(!snowPath327(carrier)&&!snowPath327(side)&&!w->landed)bits|=512;
    [stage removeFromSuperview];
    return bits;
}

// Actual UIKit hosts, with controllable presentation endpoints. Verify the
// layer during each sample, while the presenter is still partially visible.
@interface MMAnchoredMenuContentViewController : UIViewController @end
@implementation MMAnchoredMenuContentViewController @end
static unsigned snowCover329(UIViewController *home){
    UINavigationController *root=home.navigationController;
    UIWindow *window=home.view.window;
    WCDSnowOverlay291 *snow=[[WCDSnowOverlay291 alloc] initWithFrame:root.view.bounds];
    [root.view addSubview:snow];snow->_baseWindow=window;
    WSWorld *w=snow->_world;
    wsResize(w,root.view.bounds.size.width,root.view.bounds.size.height);
    [snow prepareAtlas];[snow transition:nil page:home];
    UIView *pill=[[UIView alloc] initWithFrame:CGRectMake(18,148,284,42)];
    [home.view addSubview:pill];
    UIView *carrier=snowBar328(root.view,CGRectMake(40,root.view.bounds.size.height-90,290,62),YES);
    UIView *shell=carrier.superview;
    UIView *label=[[UIView alloc] initWithFrame:CGRectMake(100,5,90,34)];
    [root.navigationBar addSubview:label];
    WCDSnowSurface291 *dock=[WCDSnowSurface291 on:carrier.subviews.firstObject rect:CGRectNull shape:WCDSnowCapsule291 radius:0];
    wsDockCarrier328(dock,root.view);
    WCDSnowSurface291 *search=[WCDSnowSurface291 on:pill rect:CGRectNull shape:WCDSnowCapsule291 radius:0];
    search.interior=YES;search.channel325=91;search.mount=pill;
    WCDSnowSurface291 *title=[WCDSnowSurface291 on:label rect:CGRectNull shape:WCDSnowCapsule291 radius:0];
    title.interior=YES;title.channel325=90;
    [snow bind:dock slot:0];[snow bind:search slot:2];[snow bind:title slot:3];
    snow->_nextDiscovery=100;[snow updateSurfaces:1];
    for(int k=0;k<4;k++){
        WSSurface *s=w->surfaces+k;
        if(s->visible)wsDeposit(w,s,s->x+s->width*.5,12,4);
    }
    [snow placeSnow:1];
    CAShapeLayer *a=snowPath327(pill),*b=snowPath327(carrier),*c=snowPath327(snow);
    unsigned bits=a&&b&&c?1:0;
    SnowPair327 *pair=[SnowPair327 new];
    UIViewController *menu=[MMAnchoredMenuContentViewController new];
    menu.view.frame=CGRectMake(174,72,185,256);[window addSubview:menu.view];
    UIViewController *partial=[UIViewController new];
    partial.modalPresentationStyle=UIModalPresentationPopover;
    partial.view.frame=menu.view.frame;[window addSubview:partial.view];
    BOOL kept=YES;
    for(int i=0;i<16;i++){
        UIViewController *popover=i%2?menu:partial;
        pair.from=i%4<2?root:popover;pair.to=i%4<2?popover:root;
        for(int j=0;j<8;j++){
            [snow transition:(id)pair page:home];
            if(snow->_transit||snowPath327(pill)!=a||snowPath327(carrier)!=b||snowPath327(snow)!=c)kept=NO;
        }
        [snow transition:nil page:home];
    }
    if(kept&&snow->_menus329==16&&!snow->_pauses&&!snow->_swaps&&!snow->_saved325)bits|=2;
    [menu.view removeFromSuperview];[partial.view removeFromSuperview];
    UIViewController *other=[UIViewController new];
    other.title=@"Independent";
    UINavigationController *stack=[[UINavigationController alloc] initWithRootViewController:other];
    stack.view.frame=window.bounds;[window addSubview:stack.view];[stack.view layoutIfNeeded];
    if(!other.view.window){other.view.frame=stack.view.bounds;[stack.view addSubview:other.view];}
    pair.from=root;pair.to=stack;
    BOOL covered=YES;
    for(int i=0;i<48;i++){
        CGFloat movement=(47-i)*6;
        stack.view.transform=CGAffineTransformMakeTranslation(i<24?movement:0,i<24?0:movement);
        [snow transition:(id)pair page:i%2?home:other];
        if(!snow->_transit||snowPath327(pill)!=a||snowPath327(carrier)!=b||snowPath327(snow)!=c)covered=NO;
    }
    if(covered&&snow->_covers329==1&&!snow->_saved325)bits|=4;
    [snow transition:nil page:home]; // cancelled before the host changes
    if(snow->_resumed==1&&!snow->_swaps&&fabs(mass325(w->surfaces+2)-12)<1e-6)bits|=8;
    [snow transition:(id)pair page:other];
    BOOL moved=[snow follow316:other moving:NO];
    [snow transition:nil page:other];
    if(moved&&snow.superview==stack.view&&snow->_saved325==3&&!snowPath327(pill)&&
       !snowPath327(carrier)&&!snowPath327(snow)&&!w->landed)bits|=16;
    // On dismissal both endpoints are containers, and the reported front
    // can still be the departing sheet. The target has a different host.
    pair.from=stack;pair.to=root;
    [snow transition:(id)pair page:other];
    CAShapeLayer *back=snowPath327(pill),*bar=snowPath327(carrier);
    if(back&&bar&&back.superlayer==pill.layer&&bar.superlayer==carrier.layer&&!w->landed)bits|=32;
    if(snow->_returns329==3&&snowPath327(root.navigationBar)&&!snow->_restored325)bits|=64;
    [snow transition:nil page:other];
    if(!back.superlayer&&!bar.superlayer&&!snowPath327(pill)&&!snowPath327(carrier)&&!w->landed)bits|=128;
    [snow transition:(id)pair page:home];
    BOOL presented=snowPath327(pill)&&snowPath327(carrier);
    [snow follow316:home moving:NO];[snow transition:nil page:home];
    [snow bind:dock slot:0];[snow bind:search slot:2];[snow bind:title slot:3];
    snow->_nextDiscovery=100;[snow updateSurfaces:2];[snow placeSnow:2];
    if(presented&&snow.superview==root.view&&snowPath327(pill)&&snowPath327(carrier)&&
       snow->_restored325==3&&fabs(w->landed-36)<1e-6)bits|=256;
    [snow clearSnow];[snow removeFromSuperview];
    [stack.view removeFromSuperview];[shell removeFromSuperview];[pill removeFromSuperview];[label removeFromSuperview];
    return bits;
}

static unsigned snowArrival327(UIView *root){
    UIView *stage=[[UIView alloc] initWithFrame:root.bounds];[root addSubview:stage];
    UIViewController *a=[UIViewController new],*b=[UIViewController new];
    a.title=@"Snow A";b.title=@"Snow B";
    a.view.frame=b.view.frame=stage.bounds;
    [stage addSubview:a.view];[stage addSubview:b.view];
    UIScrollView *scroll=[[UIScrollView alloc] initWithFrame:stage.bounds];
    scroll.contentInsetAdjustmentBehavior=UIScrollViewContentInsetAdjustmentNever;
    scroll.contentSize=CGSizeMake(stage.bounds.size.width,1800);
    [a.view addSubview:scroll];
    UIView *rim=[[UIView alloc] initWithFrame:CGRectMake(18,180,290,42)];
    [scroll addSubview:rim];wsSearchRim327(rim);
    WCDSnowOverlay291 *snow=[[WCDSnowOverlay291 alloc] initWithFrame:stage.bounds];
    [stage addSubview:snow];snow->_baseWindow=root.window;
    WSWorld *w=snow->_world;
    wsResize(w,stage.bounds.size.width,stage.bounds.size.height);
    [snow prepareAtlas];
    [snow transition:nil page:a];[snow updateSurfaces:1];
    int slot=-1;
    for(int k=0;k<WSN_SURFACES;k++)if([snow faceAt:k].anchor==rim)slot=k;
    if(slot<0){[stage removeFromSuperview];return 0;}
    wsDeposit(w,w->surfaces+slot,140,15,5);[snow placeSnow:1];
    unsigned bits=([snow locallyAttached:slot]&&snowPath327(rim))?1:0;
    [snow transition:nil page:b];
    SnowPair327 *pair=[SnowPair327 new];pair.from=b;pair.to=a;
    [snow transition:(id)pair page:a];
    CAShapeLayer *first=snowPath327(rim);
    if(first&&first.superlayer==rim.layer&&first.opacity==1&&w->landed==0&&snow->_restored325==0)bits|=2;
    BOOL moves=YES;
    for(int i=0;i<64;i++){
        scroll.contentOffset=CGPointMake(0,i);
        a.view.transform=CGAffineTransformMakeTranslation(i-64,0);
        [snow transition:(id)pair page:a];
        CGPoint x=[first convertPoint:CGPointZero toLayer:stage.layer];
        CGPoint y=[rim convertPoint:CGPointZero toView:stage];
        if(first!=snowPath327(rim)||fabs(x.x-y.x)>.01||fabs(x.y-y.y)>.01)moves=NO;
    }
    if(moves&&snow->_early327==1&&snow->_probes327==0)bits|=4;
    [snow transition:nil page:b]; // cancelled
    if(!snowPath327(rim)&&!first.superlayer&&!w->landed&&!snow->_restored325)bits|=8;
    a.view.transform=CGAffineTransformIdentity;
    rim.frame=CGRectMake(24,165,240,42);
    [snow transition:(id)pair page:a];
    CAShapeLayer *second=snowPath327(rim);
    if(second&&second.bounds.size.width==242&&!w->landed&&snow->_early327==2)bits|=16;
    [snow transition:nil page:a];[snow updateSurfaces:2];[snow placeSnow:2];
    CAShapeLayer *active=snowPath327(rim);
    if(active&&!second.superlayer&&!active.superlayer.animationKeys.count&&snow->_rejoins327==1&&
       fabs(w->landed-15)<1e-6&&snow->_restored325==1)bits|=32;
    scroll.contentOffset=CGPointMake(0,305);[snow updateSurfaces:3];[snow placeSnow:3];
    BOOL away=!snowPath327(rim);
    scroll.contentOffset=CGPointMake(0,0);[snow updateSurfaces:4];[snow placeSnow:4];
    if(away&&snowPath327(rim)==active&&fabs(mass325(w->surfaces+slot)-15)<1e-6)bits|=256;
    [snow transition:nil page:b];[a.view removeFromSuperview];
    UIViewController *fresh=[UIViewController new];fresh.title=a.title;
    fresh.view.frame=stage.bounds;[stage addSubview:fresh.view];
    UIView *other=[[UIView alloc] initWithFrame:rim.frame];[fresh.view addSubview:other];wsSearchRim327(other);
    pair.to=fresh;[snow transition:(id)pair page:fresh];
    if(snowPath327(other)&&!snowPath327(rim)&&snow->_early327==3&&!w->landed)bits|=64;
    WSConfig c=w->config;c.weather=WS297_RAIN;[snow applyWeather:c];
    if(!snowPath327(other)&&!snowPath327(rim)&&!w->landed)bits|=128;
    [stage removeFromSuperview];
    return bits;
}

// Re-enter the same child through fresh controllers, with another page
// using identical input geometry in between. The old UI can disappear
// before the renderer is told about the pop.
static unsigned snowReopen325(void){
    WCDSnowOverlay291 *snow=[[WCDSnowOverlay291 alloc] initWithFrame:CGRectMake(0,0,440,956)];
    WSWorld *w=snow->_world;
    wsResize(w,440,956);
    UIViewController *home=[UIViewController new];
    home.view.frame=snow.bounds;
    UINavigationController *nav=[[UINavigationController alloc] initWithRootViewController:home];
    [nav loadViewIfNeeded];
    [snow transition:nil page:home];
    unsigned bits=0;
    for(int i=0;i<5;i++){
        @autoreleasepool {
            UIViewController *child=[UIViewController new];
            child.title=(i==1||i==3)?@"Second":@"First";
            child.view.frame=snow.bounds;
            [nav pushViewController:child animated:NO];
            [snow transition:nil page:child];
            UIView *input=[[UIView alloc] initWithFrame:CGRectMake(21,680,290,48)];
            [child.view addSubview:input];
            WCDSnowSurface291 *face=[WCDSnowSurface291 on:input rect:CGRectNull shape:WCDSnowCapsule291 radius:0];
            face.part=WS295_MAIN;face.role=WS293_INPUT;face.interior=YES;
            int slot=3+i;
            [snow bind:face slot:slot];
            WSSurface *s=w->surfaces+slot;
            wsGeometry(w,s,21,680,290,24);
            double expected=i==2?16:i==3?6:0;
            if(s->loaded==(expected>0)&&fabs(mass325(s)-expected)<1e-6)bits|=1u<<i;
            if(i<2)wsDeposit(w,s,102,i==0?16:6,6);
            [nav popViewControllerAnimated:NO];
        }
        [snow transition:nil page:home];
        if(i==3){
            WSConfig c=w->config;c.weather=WS297_RAIN;[snow applyWeather:c];
            c.weather=WS297_SNOW;[snow applyWeather:c];
        }
    }
    if(snow->_rebuilt325==2)bits|=32;
    return bits;
}
static unsigned snowReturn325(WCDSnowOverlay291 *snow,UIViewController *home,UIView *rim){
    WSWorld *w=snow->_world;
    unsigned mask=0;
    WSSurface *a=&w->surfaces[0],*b=&w->surfaces[1];
    // First attachment after dismiss, at a new location and width.
    [snow updateSurfaces:CACurrentMediaTime()];
    if(a->visible&&a->loaded&&a->dirty&&a->width==216&&fabs(mass325(a)-16)<1e-6)mask|=1;
    [snow placeSnow:CACurrentMediaTime()];
    if(!a->dirty&&a->loaded&&fabs(w->landed-16)<1e-6)mask|=2;
    // Shared control on a different page must get a separate field.
    UIViewController *other=[UIViewController new];
    other.view.frame=home.view.bounds;
    WCDSnowSurface291 *original=[snow faceAt:0];
    [snow transition:nil page:other];
    [snow bind:original slot:0];
    wsGeometry(w,a,32,212,216,22);
    if(!a->loaded&&mass325(a)==0)mask|=4;
    wsDeposit(w,a,90,4,4);
    [snow transition:nil page:home];
    UIView *wrong=[[UIView alloc] initWithFrame:rim.frame];
    [snow bind:[WCDSnowSurface291 on:wrong rect:CGRectNull shape:WCDSnowCapsule291 radius:0] slot:0];
    if(!a->loaded&&mass325(a)==0)mask|=8;
    // Leave again before the original control is rediscovered, then
    // restore into a different slot. Neither page may gain mass.
    BOOL stable=YES;
    for(int pass=0;pass<40;pass++){
        [snow transition:nil page:other];
        [snow bind:original slot:0];wsGeometry(w,a,32,212,216,22);
        if(!a->loaded||fabs(mass325(a)-4)>1e-6)stable=NO;
        [snow transition:nil page:home];
        [snow bind:original slot:1];wsGeometry(w,b,32,212,216,22);
        if(!b->loaded||fabs(mass325(b)-16)>1e-6)stable=NO;
    }
    if(stable)mask|=16;
    WSConfig c=w->config;c.accumulate=false;
    [snow applyWeather:c];c.accumulate=true;[snow applyWeather:c];
    [snow transition:nil page:other];[snow bind:original slot:0];
    if(!a->loaded&&!b->loaded&&mass325(a)==0&&mass325(b)==0)mask|=32;
    [snow transition:nil page:home];
    [WCDSnowSurface291 setSurfaces:nil forRoot:snow.superview];
    [rim removeFromSuperview];
    return mask;
}

static void installSnowFixture316(UIWindow *w){
    UIViewController *home=[UIViewController new];
    UINavigationController *root=[[UINavigationController alloc] initWithRootViewController:home];
    w.rootViewController=root;w.overrideUserInterfaceStyle=UIUserInterfaceStyleLight;
    [w makeKeyAndVisible];
    home.view.backgroundColor=UIColor.systemBackgroundColor;
    dispatch_async(dispatch_get_main_queue(),^{
        WCDSnowOverlay291 *snow=[[WCDSnowOverlay291 alloc] initWithFrame:root.view.bounds];
        [root.view addSubview:snow];snow->_baseWindow=w;
        WSWorld *world=snow->_world;
        WSConfig cfg=wsDefaults();cfg.enabled=true;cfg.gravity=false;
        wsInit(world,316,cfg);
        UIView *rim=[[UIView alloc] initWithFrame:CGRectMake(42,245,160,44)];
        [home.view addSubview:rim];
        [WCDSnowSurface291 setSurfaces:@[[WCDSnowSurface291 on:rim rect:CGRectNull shape:WCDSnowCapsule291 radius:0]]
                               forRoot:root.view];
        [snow transition:nil page:home];
        [snow render:CACurrentMediaTime() elapsed:WSN_DT gravity:0 shake:0];
        wsDeposit(world,&world->surfaces[0],110,16,5);
        [snow placeSnow:CACurrentMediaTime()];
        double clock=world->time;
        int count=world->count;
        UIViewController *shortPage=[UIViewController new];
        shortPage.view.frame=CGRectMake(0,300,w.bounds.size.width,200);
        [w addSubview:shortPage.view];
        BOOL partial=wsHost316(w,shortPage)==root.view;
        [shortPage.view removeFromSuperview];
        UIViewController *device=[UIViewController new];
        UINavigationController *nav=[[UINavigationController alloc] initWithRootViewController:device];
        nav.modalPresentationStyle=UIModalPresentationFullScreen;
        device.view.backgroundColor=UIColor.systemBackgroundColor;
        UIScrollView *sheet=[[UIScrollView alloc] initWithFrame:device.view.bounds];
        sheet.autoresizingMask=UIViewAutoresizingFlexibleWidth|UIViewAutoresizingFlexibleHeight;
        sheet.contentInsetAdjustmentBehavior=UIScrollViewContentInsetAdjustmentNever;
        [device.view addSubview:sheet];
        UIButton *action=[[UIButton alloc] initWithFrame:CGRectMake(60,290,104,105)];
        [sheet addSubview:action];
        wsDeviceRim316(action,26);
        UIView *logout=[[UIView alloc] initWithFrame:CGRectMake(88,540,176,50)];
        [sheet addSubview:logout];wsDeviceRim316(logout,25);
        [root presentViewController:nav animated:NO completion:^{
            wsRememberNav292(nav,nav.navigationBar);
            UIViewController *page=wsFront313(w,root,nav);
            BOOL full=page==device&&[snow follow316:page moving:NO]&&snow.superview==nav.view;
            [snow transition:nil page:page];
            BOOL contiguous=world->time==clock&&world->count==count&&count>0;
            [snow render:CACurrentMediaTime() elapsed:WSN_DT gravity:0 shake:0];
            BOOL visible=NO;
            for(CALayer *layer in snow.layer.sublayers)
                if(!layer.hidden&&layer.contents&&[layer animationForKey:@"snow.flight"]){visible=YES;break;}
            BOOL touch=!snow.userInteractionEnabled&&snow.accessibilityElementsHidden&&
                [nav.view hitTest:[action convertPoint:CGPointMake(52,52) toView:nav.view] withEvent:nil]==action;
            int hits=0,surfaces=0;
            for(int k=0;k<WSN_SURFACES;k++){
                WSSurface *s=world->surfaces+k;
                UIView *anchor=[snow faceAt:k].anchor;
                if(!s->visible||(anchor!=action&&anchor!=logout))continue;
                surfaces++;
                double x=s->x+.5*s->width;
                WSParticle flake={.x=x,.previousX=x,.previousY=s->y-10,.y=s->y+2,.active=true,
                    .source=-1,.type=WSN_PUFF,.size=4,.mass=16};
                if(wsLand(world,&flake)&&s->loaded&&s->contacts==1&&s->radius==(anchor==action?26:25))hits++;
            }
            [snow placeSnow:CACurrentMediaTime()];
            BOOL tint=NO;
            int paths=0;
            for(CALayer *host in @[snow.layer,action.layer,logout.layer])for(CALayer *box in host.sublayers){
                if(box.hidden)continue;
                for(CALayer *layer in box.sublayers)if([layer isKindOfClass:CAShapeLayer.class]){
                    CAShapeLayer *cap=(id)layer;
                    if(!cap.path||CGPathIsEmpty(cap.path))continue;
                    paths++;
                    const CGFloat *c=CGColorGetComponents(cap.fillColor),*s=CGColorGetComponents(cap.strokeColor);
                    tint=CGColorGetNumberOfComponents(cap.fillColor)==4&&c[0]>.98&&c[2]>=c[0]&&c[3]>.94&&
                         s[0]>.49&&s[2]-s[0]<.21&&cap.lineWidth<.6;
                }
            }
            BOOL caps=surfaces==2&&hits==2&&paths>=2;
            rim.frame=CGRectMake(32,212,216,44);
            [nav dismissViewControllerAnimated:NO completion:^{
                UIViewController *under=wsFront313(w,root,root);
                BOOL back=under==home&&[snow follow316:under moving:NO]&&snow.superview==root.view;
                BOOL clean=YES;
                for(int k=0;k<WSN_SURFACES;k++)
                    if(world->surfaces[k].loaded||[snow faceAt:k].anchor==action)clean=NO;
                UIViewController *another=[UIViewController new];
                another.modalPresentationStyle=UIModalPresentationOverFullScreen;
                another.view.backgroundColor=UIColor.systemBackgroundColor;
                [root presentViewController:another animated:NO completion:^{
                    UIViewController *front=wsFront313(w,root,root);
                    BOOL over=front==another&&[snow follow316:front moving:NO]&&snow.superview==another.view;
                    for(int i=0;i<100;i++)[snow follow316:front moving:NO];
                    [another dismissViewControllerAnimated:NO completion:^{
                        BOOL resumed=[snow follow316:wsFront313(w,root,root) moving:NO]&&snow.superview==root.view;
                        BOOL reuse=contiguous&&world==snow->_world&&count==world->count&&world->time>clock;
                        unsigned returned=snowReturn325(snow,home,rim);
                        UILabel *status=[[UILabel alloc] initWithFrame:CGRectMake(12,170,w.bounds.size.width-24,340)];
                        status.numberOfLines=0;status.accessibilityIdentifier=@"snowStats";
                        status.text=[NSString stringWithFormat:@"full=%d over=%d back=%d caps=%d tint=%d visible=%d touch=%d reuse=%d clean=%d partial=%d moves=%lu hits=%d paths=%d surfaces=%d count=%d",
                            full,over,back&&resumed,caps,tint,visible,touch,reuse,clean,partial,snow->_moves316,hits,paths,surfaces,count];
                        status.text=[status.text stringByAppendingFormat:@" return325=%u",returned];
                        status.text=[status.text stringByAppendingFormat:@" reopen325=%u",snowReopen325()];
                        status.text=[status.text stringByAppendingFormat:@" arrival327=%u",snowArrival327(root.view)];
                        status.text=[status.text stringByAppendingFormat:@" dock328=%u",snowDock328(root.view)];
                        status.text=[status.text stringByAppendingFormat:@" cover329=%u",snowCover329(home)];
                        [home.view addSubview:status];
                    }];
                }];
            }];
        }];
    });
}
