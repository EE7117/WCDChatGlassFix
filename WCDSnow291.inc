#import <CoreMotion/CoreMotion.h>
#import <AVFoundation/AVSampleBufferDisplayLayer.h>
#import "WCDSnowPhysics.h"
#import "WCDSnowFlight292.h"
#import "WCDSnowLayout.inc"
#import "WCDSnowRenderer.inc"

static NSString *const wsKey291=@"WCDGlass117.Snow.v1";
static WSConfig wsOptions291;

static WSConfig wsLoad291(void){
    WSConfig c=wsDefaults();
    NSDictionary *stored=[NSUserDefaults.standardUserDefaults dictionaryForKey:wsKey291];
    NSString *keys[]={@"enabled",@"accumulate",@"gravity",@"shake",@"speed",@"density",@"thickness",@"sensitivity"};
    bool *flags[]={&c.enabled,&c.accumulate,&c.gravity,&c.shake};
    double *values[]={&c.speed,&c.density,&c.thickness,&c.sensitivity};
    for(int i=0;i<8;i++){
        NSNumber *v=stored[keys[i]];
        if(![v isKindOfClass:NSNumber.class]||!isfinite(v.doubleValue))continue;
        if(i<4)*flags[i]=v.boolValue;
        else *values[i-4]=wsClamp(v.doubleValue,i==6?2:i==7?.2:.25,i==6?20:3);
    }
    // Old Snow.v1 dictionaries have no weather key and remain snow.
    NSNumber *mode=stored[@"weather"];
    if([mode isKindOfClass:NSNumber.class]&&
       (mode.doubleValue==WS297_RAIN||mode.doubleValue==WS297_MIXED))c.weather=mode.intValue;
    return c;
}

@class WCDSnowManager291;
@interface WCDSnowTick291 : NSObject
@property(nonatomic,weak) WCDSnowManager291 *owner;
@end
@interface WCDSnowManager291 : NSObject {
@public
    NSMutableArray<WCDSnowOverlay291 *> *_overlays;
    CMMotionManager *_motion;
    CADisplayLink *_link;
    NSInteger _fps;
@private
    double _last,_pressureUntil;
    int _slow;
@public
    unsigned long _ticks,_late,_navTicks,_navLate;
    double _navPeak;
    double _spent,_peak;
    BOOL _pending;
}
- (void)sync;
- (void)tick:(CADisplayLink *)link;
@end
@implementation WCDSnowTick291
- (void)tick:(CADisplayLink *)link {
    WCDSnowManager291 *owner=self.owner;
    if(owner)[owner tick:link]; else [link invalidate];
}
@end

// Only the existing full-screen media viewer qualifies. Look for a visible
// video output, never the media URL, item, playback controls or a chat cell.
static BOOL wsVideoLayer295(CALayer *layer,CALayer *root,int depth,int *budget){
    if(depth>14||*budget<=0)return NO;
    --*budget;
    if(layer.hidden||layer.opacity<.02)return NO;
    if([layer isKindOfClass:AVPlayerLayer.class]||[layer isKindOfClass:AVSampleBufferDisplayLayer.class]){
        if([layer isKindOfClass:AVPlayerLayer.class]&&!((AVPlayerLayer *)layer).readyForDisplay)return NO;
        CGRect r=[layer convertRect:layer.bounds toLayer:root];
        return wsMovie295(root.bounds.size.width,root.bounds.size.height,wsBox295(r,root.bounds));
    }
    for(CALayer *l in layer.sublayers.reverseObjectEnumerator){
        if(*budget<=0)break;
        if(wsVideoLayer295(l,root,depth+1,budget))return YES;
    }
    return NO;
}

static BOOL wsVideo295(WCDSnowOverlay291 *overlay,UIViewController *root,
                       UIViewController *top,double now){
    if(!overlay->_movie&&now<overlay->_nextVideo)return NO;
    UIViewController *p=root.presentedViewController?:top.presentedViewController?:top?:root;
    for(int i=0;i<6;i++){
        UIViewController *next=p.presentedViewController;
        if(!next&&[p isKindOfClass:UINavigationController.class])next=((UINavigationController *)p).topViewController;
        if(!next&&[p isKindOfClass:UITabBarController.class])next=((UITabBarController *)p).selectedViewController;
        if(!next||next==p)break;
        p=next;
    }
    if(p==overlay->_videoPage&&now<overlay->_nextVideo)return overlay->_movie;
    overlay->_videoPage=p;
    overlay->_nextVideo=now+.25;
    UIView *view=p.viewIfLoaded;
    if(![NSStringFromClass(p.class) isEqualToString:@"MMImagePreviewBrowserController"]||
       view.window!=overlay.window||view.hidden||view.alpha<.95)return NO;
    CGRect r=[view convertRect:view.bounds toView:overlay];
    CGRect shown=CGRectIntersection(r,overlay.bounds);
    if(shown.size.width<.94*overlay.bounds.size.width||shown.size.height<.94*overlay.bounds.size.height)return NO;
    int budget=128;
    return wsVideoLayer295(view.layer,view.layer,0,&budget);
}


static WCDSnowManager291 *wsManager291;

@implementation WCDSnowManager291
- (instancetype)init {
    if((self=[super init])){
        _overlays=[NSMutableArray array];
        for(NSString *name in @[UIApplicationDidBecomeActiveNotification,UIApplicationWillResignActiveNotification,
            UIApplicationDidEnterBackgroundNotification, UISceneDidActivateNotification, UISceneWillDeactivateNotification,
            UISceneDidDisconnectNotification, UIWindowDidBecomeKeyNotification, UIWindowDidBecomeHiddenNotification,
            UIWindowDidBecomeVisibleNotification, UIAccessibilityReduceMotionStatusDidChangeNotification,
            UIKeyboardWillChangeFrameNotification,
            NSProcessInfoPowerStateDidChangeNotification,NSProcessInfoThermalStateDidChangeNotification,wsGeometryChanged291,wsHostChanged291])
            [NSNotificationCenter.defaultCenter addObserver:self selector:@selector(event:) name:name object:nil];
    }
    return self;
}
- (void)stop {
    for(WCDSnowOverlay291 *v in _overlays)v->_resetFlights=YES;
    [_motion stopDeviceMotionUpdates]; _motion=nil;
    [_link invalidate]; _link=nil; _last=0; _fps=0; _slow=0;
}
- (void)dealloc {
    [NSNotificationCenter.defaultCenter removeObserver:self];
    [_link invalidate]; [_motion stopDeviceMotionUpdates];
}
- (void)event:(NSNotification *)note {
    if(!NSThread.isMainThread){
        dispatch_async(dispatch_get_main_queue(),^{[self event:note];});return;
    }
    if([note.name isEqualToString:UIApplicationWillResignActiveNotification]||
       [note.name isEqualToString:UIApplicationDidEnterBackgroundNotification]){
        [self stop];return;
    }
    if([note.name isEqualToString:UISceneWillDeactivateNotification]){
        BOOL another=NO;
        for(WCDSnowOverlay291 *v in _overlays)
            if(v.window.windowScene&&v.window.windowScene!=note.object&&
               v.window.windowScene.activationState==UISceneActivationStateForegroundActive)another=YES;
        if(!another)[self stop];
        return;
    }
    if([note.name isEqualToString:UIKeyboardWillChangeFrameNotification]){
        double end=CACurrentMediaTime()+wsClamp([note.userInfo[UIKeyboardAnimationDurationUserInfoKey] doubleValue],0,1)+.05;
        for(WCDSnowOverlay291 *v in _overlays){
            v->_keyboardUntil=end;
            v->_nextDiscovery=end;
        }
        return;
    }
    if([note.name isEqualToString:wsGeometryChanged291]){
        for(WCDSnowOverlay291 *v in _overlays)if(v.superview==note.object){
            v->_items=nil; v->_nextDiscovery=0;
        }
    }
    if(_pending)return;
    _pending=YES;
    __weak typeof(self) weak=self;
    dispatch_async(dispatch_get_main_queue(),^{
        WCDSnowManager291 *owner=weak;
        if(owner){owner->_pending=NO; [owner sync];}
    });
}
- (void)rate:(double)now {
    NSProcessInfo *p=NSProcessInfo.processInfo;
    NSInteger rate=(p.lowPowerModeEnabled||p.thermalState>=NSProcessInfoThermalStateSerious||now<_pressureUntil)?30:60;
    if(rate!=_fps){
        _fps=rate;
        _link.preferredFramesPerSecond=rate;
        _last=0; _slow=0;
    }
}
- (void)sync {
    UIApplication *app=UIApplication.sharedApplication;
    BOOL enabled=wsOptions291.enabled&&On176(G_master)&&!UIAccessibilityIsReduceMotionEnabled();
    NSMutableArray *remaining=[_overlays mutableCopy];
    if(enabled)for(UIScene *scene in app.connectedScenes){
        if(![scene isKindOfClass:UIWindowScene.class])continue;
        UIWindow *base=nil;
        for(UIWindow *w in ((UIWindowScene *)scene).windows){
            if(w.hidden||w.alpha<.01||w.windowLevel!=UIWindowLevelNormal||!w.rootViewController.viewIfLoaded)continue;
            if(!base||w.isKeyWindow||(!base.rootViewController.viewIfLoaded.window&&w.rootViewController.viewIfLoaded.window))base=w;
            if(w.isKeyWindow)break;
        }
        UIView *root=base.rootViewController.viewIfLoaded;
        if(!root||base.windowScene!=scene)continue;
        WCDSnowOverlay291 *view=nil;
        // One world per base window, independent of its current presentation.
        for(WCDSnowOverlay291 *v in remaining)if(v->_baseWindow==base){view=v; break;}
        if(view)[remaining removeObjectIdenticalTo:view];
        else if(scene.activationState==UISceneActivationStateForegroundActive){
            UIViewController *front=wsFront313(base,base.rootViewController,[wsNavigation292 objectForKey:base]);
            root=wsHost316(base,front)?:root;
            view=[[WCDSnowOverlay291 alloc]initWithFrame:root.bounds];
            if(!view)continue;
            [_overlays addObject:view]; [root addSubview:view];
        }
        if(view){
            view->_baseWindow=base;
            [view applyWeather:wsOptions291];
            view->_nextDiscovery=0;
        }
    }
    for(WCDSnowOverlay291 *v in remaining){
        v->_baseWindow=nil;
        [v removeFromSuperview];
        [_overlays removeObjectIdenticalTo:v];
    }
    BOOL active=NO;
    for(WCDSnowOverlay291 *v in _overlays){
        UIWindow *base=v->_baseWindow;
        if(!base.windowScene||base.windowScene.activationState!=UISceneActivationStateForegroundActive)continue;
        if(!v.window){
            UIViewController *front=wsFront313(base,base.rootViewController,[wsNavigation292 objectForKey:base]);
            [UIView performWithoutAnimation:^{[v follow316:front moving:NO];}];
        }
        if(v.window==base)active=YES;
    }
    if(!active||app.applicationState!=UIApplicationStateActive){[self stop];return;}
    if(!_link){
        WCDSnowTick291 *proxy=[WCDSnowTick291 new]; proxy.owner=self;
        _link=[CADisplayLink displayLinkWithTarget:proxy selector:@selector(tick:)];
        [self rate:CACurrentMediaTime()];
        [_link addToRunLoop:NSRunLoop.mainRunLoop forMode:NSRunLoopCommonModes];
    }else [self rate:CACurrentMediaTime()];
    if(!wsOptions291.gravity){
        [_motion stopDeviceMotionUpdates]; _motion=nil;
    }else if(!_motion){
        _motion=[CMMotionManager new];
        if(_motion.deviceMotionAvailable){
            _motion.deviceMotionUpdateInterval=1./30;
            [_motion startDeviceMotionUpdates];
        }
    }
}
- (void)tick:(CADisplayLink *)link {
    if(link!=_link)return;
    double now=link.timestamp,begin=CACurrentMediaTime();
    double dt=_last>0?now-_last:1./_fps;
    _last=now;
    _ticks++;
    BOOL late=dt>1.55/MAX(1,_fps),navigating=NO;
    if(late)_late++;
    if(_fps==60){
        _slow=dt>.025?_slow+2:MAX(0,_slow-1);
        if(_slow>=12){_pressureUntil=now+12;[self rate:now];}
    }else if(_pressureUntil>0&&now>=_pressureUntil){_pressureUntil=0; [self rate:now];}
    CMDeviceMotion *sample=_motion.deviceMotion;
    CMAcceleration g={0},a={0};
    if(sample){g=sample.gravity; a=sample.userAcceleration;}
    double shake=sqrt(a.x*a.x+a.y*a.y+a.z*a.z);
    [CATransaction begin]; [CATransaction setDisableActions:YES];
    for(WCDSnowOverlay291 *view in _overlays){
        UIWindow *base=view->_baseWindow;
        UIWindowScene *scene=base.windowScene;
        if(!base||!scene){[self event:nil];continue;}
        if(scene.activationState!=UISceneActivationStateForegroundActive||base.hidden)continue;
        // Observe existing UIKit transitions outside the host layout callback.
        // Never enlist in or change a coordinator or its gestures.
        UINavigationController *nav=[wsNavigation292 objectForKey:base];
        UIViewController *root=base.rootViewController;
        UIViewController *front=wsFront313(base,root,nav);
        id<UIViewControllerTransitionCoordinator> context=nav.transitionCoordinator;
        if(!context.isAnimated&&front!=nav.topViewController)context=front.transitionCoordinator;
        if(!context.isAnimated)context=root.transitionCoordinator;
        if(!context.isAnimated)context=nil;
        if(context){_navTicks++;navigating=YES;}
        if(![view follow316:front moving:context!=nil])continue;
        [view transition:context page:front];
        if(context)view->_nextVideo=0;
        BOOL movie=!context&&wsVideo295(view,root,nav.topViewController,now);
        if(movie!=view->_movie)[view videoCover:movie];
        if(movie){view->_videoSkips++;continue;}
        // The canvas stays in app content, below alerts and the keyboard.
        int turns=0;
        switch(scene.interfaceOrientation){
            case UIInterfaceOrientationLandscapeLeft:turns=1;break;
            case UIInterfaceOrientationLandscapeRight:turns=3;break;
            case UIInterfaceOrientationPortraitUpsideDown:turns=2;break;
            default:break;
        }
        double x=wsLateral(g.x,g.y,g.z,turns);
        // Under frame pressure cut only transient glints. Keep the same
        // rain population, real impacts, water mass and motion clock.
        view->_world->conserve=(_fps<=30||late||_slow>2);
        [view render:now elapsed:dt gravity:x shake:shake];
    }
    [CATransaction commit];
    double elapsed=(CACurrentMediaTime()-begin)*1000;
    if(navigating){_navLate+=late;_navPeak=fmax(_navPeak,elapsed);}
    _spent+=elapsed; _peak=fmax(_peak,elapsed);
}
@end

static void wsApply291(void){
    if(wsOptions291.enabled&&On176(G_master)){
        if(!wsManager291)wsManager291=[WCDSnowManager291 new];
        [wsManager291 sync];
    }else{
        [wsManager291 sync]; wsManager291=nil;
    }
}
static void wsBootstrap291(void){wsOptions291=wsLoad291(); wsApply291();}
static void wsSave291(WSConfig c){
    WSConfig old=wsOptions291;
    wsOptions291=c;
    [NSUserDefaults.standardUserDefaults setObject:@{@"enabled":@(c.enabled),@"accumulate":@(c.accumulate),
        @"gravity":@(c.gravity),@"shake":@(c.shake),@"speed":@(c.speed),@"density":@(c.density),
        @"thickness":@(c.thickness),@"sensitivity":@(c.sensitivity),@"weather":@(c.weather)} forKey:wsKey291];
    if(!wsManager291||c.enabled!=old.enabled||c.gravity!=old.gravity){
        wsApply291();
    }else for(WCDSnowOverlay291 *v in wsManager291->_overlays){
        [v applyWeather:c];
        if(c.accumulate!=old.accumulate)v->_nextDiscovery=0;
    }
}
static void wsReport291(NSMutableString *out){
    NSUInteger count=0,faces=0,upper=0;
    unsigned long moves316=0,modal316=0,device316=0,attached316=0;
    unsigned long plans=0,checks=0,flying=0,pauses=0;
    unsigned long hits=0,loads=0,input=0,side=0,tool=0;
    unsigned long swaps=0,resumed=0,grouped=0,bound=0,inputSnow=0,sideSnow=0;
    unsigned long saved325=0,restored325=0,rebuilt325=0;
    unsigned long early327=0,probes327=0,rejoins327=0;
    unsigned long dock328=0,twins328=0,wake328=0;
    unsigned long menus329=0,covers329=0,returns329=0;
    unsigned long direct=0,strip=0,tier=0,attached=0,video=0,skipped=0;
    unsigned long land[WS296_EMOJI]={0},emoji=0,boards=0,boardHits=0;
    unsigned long rain=0,flakes=0,beads=0,rainHits=0,drips=0;
    unsigned long splashes=0,active=0,limited=0;
    double boardRadius=0;
    if(wsManager291)for(WCDSnowOverlay291 *v in wsManager291->_overlays){
        moves316+=v->_moves316;
        attached316+=v.window!=nil;
        modal316+=v.window&&v.superview!=v.window.rootViewController.viewIfLoaded;
        for(int j=0;j<WSN_COUNT;j++){
            WSParticle *p=&v->_world->particles[j];
            if(!p->active)continue;
            count++;
            if(j<WSN_FLAKES){if(p->type==WSN_RAIN)rain++;else flakes++;}
        }
        rainHits+=v->_world->rainHits;drips+=v->_world->runoff;
        splashes+=v->_world->splashes;limited+=v->_world->mergedSpray;
        for(int j=0;j<WSN_SURFACES;j++){
            WSSurface *s=&v->_world->surfaces[j];
            faces+=s->visible;upper+=s->visible&&s->interior;
            WCDSnowSurface291 *face=[v faceAt:j];
            int role=face.role;
            bound+=role==WS293_INPUT||role==WS293_SIDE;
            grouped+=face.grouped;
            direct+=face.method==1;strip+=face.method==2;tier+=face.method==3;
            if(face.part>=1&&face.part<=WS296_EMOJI)land[face.part-1]+=s->contacts;
            attached+=[v locallyAttached:j];
            if(!s->visible)continue;
            if(face.anchor&&[wsDeviceRims316 objectForKey:face.anchor])device316++;
            beads+=s->water.count;active+=s->water.active;
            emoji+=face.part==WS296_EMOJI;
            if(role==WS296_BOARD){boards++;boardRadius=s->radius;boardHits+=s->contacts;}
            inputSnow+=role==WS293_INPUT&&s->loaded;
            sideSnow+=role==WS293_SIDE&&s->loaded;
            loads+=s->loaded;
            input+=role==WS293_INPUT;side+=role==WS293_SIDE;tool+=role==WS293_TOOL;
        }
        swaps+=v->_swaps;resumed+=v->_resumed;
        saved325+=v->_saved325;restored325+=v->_restored325;rebuilt325+=v->_rebuilt325;
        early327+=v->_early327;probes327+=v->_probes327;rejoins327+=v->_rejoins327;
        dock328+=v->_dock328;twins328+=v->_twins328;wake328+=v->_wake328;
        menus329+=v->_menus329;covers329+=v->_covers329;returns329+=v->_returns329;
        video+=v->_videoEntries;skipped+=v->_videoSkips;
        hits+=v->_world->hits;
        plans+=v->_plans;flying+=v->_flying;checks+=v->_checks;pauses+=v->_pauses;
    }
    [out appendFormat:@"snow291 enabled=%d scenes=%lu surfaces=%lu particles=%lu targetFPS=%ld motion=%d\n",
        wsOptions291.enabled,(unsigned long)(wsManager291?wsManager291->_overlays.count:0),
        (unsigned long)faces,(unsigned long)count,(long)(wsManager291?wsManager291->_fps:0),
        wsManager291&&wsManager291->_motion.deviceMotionActive];
    WCDSnowManager291 *m=wsManager291;
    if(m)[out appendFormat:@"snow292 extra=%lu checks=%lu ticks=%lu late=%lu transitions=%lu navTicks=%lu plans=%lu samples=%lu avgMs=%.3f peakMs=%.3f\n",
        (unsigned long)upper,checks,m->_ticks,m->_late,pauses,m->_navTicks,plans,flying,
        m->_spent/MAX(1,m->_ticks),m->_peak];
    if(m)[out appendFormat:@"snow293 hits=%lu contacted=%lu input=%lu sides=%lu tools=%lu navLate=%lu navPeakMs=%.3f\n",
        hits,loads,input,side,tool,m->_navLate,m->_navPeak];
    if(m)[out appendFormat:@"snow294 swaps=%lu resumed=%lu grouped=%lu bound=%lu inputSnow=%lu sideSnow=%lu\n",
        swaps,resumed,grouped,bound,inputSnow,sideSnow];
    if(m)[out appendFormat:@"snow295 direct=%lu strip=%lu tier=%lu local=%lu inputHits=%lu leftHits=%lu rightHits=%lu video=%lu skipped=%lu\n",
        direct,strip,tier,attached,land[0],land[1],land[2],video,skipped];
    if(m)[out appendFormat:@"snow296 emoji=%lu emojiHits=%lu boards=%lu boardRadius=%.2f boardHits=%lu\n",
        emoji,land[WS296_EMOJI-1],boards,boardRadius,boardHits];
    [out appendFormat:@"weather297 mode=%d rain=%lu snow=%lu beads=%lu rainHits=%lu drips=%lu\n",
        wsOptions291.weather,rain,flakes,beads,rainHits,drips];
    [out appendFormat:@"snow313 pages=%lu excluded=%lu\n",wsPages313,wsCovered313];
    [out appendFormat:@"return325 saved=%lu restored=%lu rebuilt=%lu\n",saved325,restored325,rebuilt325];
    [out appendFormat:@"snow327 early=%lu probes=%lu joins=%lu\n",early327,probes327,rejoins327];
    [out appendFormat:@"snow328 dock=%lu replica=%lu wake=%lu\n",dock328,twins328,wake328];
    [out appendFormat:@"snow329 menus=%lu covers=%lu projected=%lu\n",menus329,covers329,returns329];
    [out appendFormat:@"snow316 attached=%lu modal=%lu moves=%lu device=%lu\n",attached316,modal316,moves316,device316];
    [out appendFormat:@"rain298 bursts=%lu active=%lu limited=%lu\n",splashes,active,limited];
}
