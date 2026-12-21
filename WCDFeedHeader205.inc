// Only the top navigation strip belongs to this module.
#import "WCDFeedGeometry205.h"
// BEGIN feed owners 237
static int feedPage203(const char *name) {
    if(!name)return 0;
    if(!strcmp(name,"BrandTLFlutterViewController"))return 1;
    if(!strcmp(name,"BSTimelineFlutterViewController"))return 2;
    if(!strcmp(name,"FlutterViewController"))return 3;
    return 0;
}
static int feedList203(int kind){return kind==1||kind==2;}
static int feedKVO204(const char *runtime,const char *parent){
    static const char prefix[]="NSKVONotifying_";
    const size_t n=sizeof(prefix)-1;
    return runtime&&parent&&parent[0]&&strncmp(parent,prefix,n)!=0&&
        strncmp(runtime,prefix,n)==0&&!strcmp(runtime+n,parent);
}
// END feed owners 237
static Class feedClass204(id object){
    Class cls=object_getClass(object);
    if(!cls)return Nil;
    Class base=class_getSuperclass(cls);
    return base&&feedKVO204(class_getName(cls),class_getName(base))?base:cls;
}
static int feedKind203(UIViewController *page){
    return page?feedPage203(class_getName(feedClass204(page))):0;
}
static BOOL feedVisible204(UIView *view,UIWindow *window){
    if(!view||!window||view.window!=window)return NO;
    CGRect rect=inRoot(view,window);
    if(!goodRect(rect))return NO;
    for(UIView *p=view;p;p=p.superview){
        if(p.hidden||p.alpha<.02||p.layer.opacity<.02)return NO;
        if(p.clipsToBounds||p==window){
            rect=CGRectIntersection(rect,inRoot(p,window));
            if(!goodRect(rect))return NO;
        }
        if(p==window)return YES;
    }
    return NO;
}
static BOOL feedWeChat205(Class cls){
    const char *path=cls?class_getImageName(cls):NULL;
    if(!path)return NO;
    const char *tail=strrchr(path,'/');
    return !strcmp(tail?tail+1:path,"WeChat");
}
static char feedKey205;
static unsigned feedParts205(void){
    if(!On176(G_global_top)||!listCardsAllowed592()||flatListMaterials592())return 0;
    return (sides176()?5u:0u)|(title176()?2u:0u);
}

// BEGIN feed placement 205
// Frames are for material only. Never assign these to the underlying controls.
static int feedFrames205(WCDFeedMap205 map,int width,int safe,WCDFeedRect205 *frames){
    if(!frames||width<320||width>600||safe<16||safe>104)return 0;
    WCDFeedRect205 ink[]={map.back,map.title,map.actions};
    if(map.back.y<safe-7||map.back.y>safe+34||map.back.h<1||map.back.h>28)return 0;
    int mid=map.back.y+map.back.h/2;
    // Only rows 3..43 were checked for foreign ink. Never paint beyond them.
    int halfMax=mid-(safe-7);
    if(halfMax>safe+34-mid)halfMax=safe+34-mid;
    if(halfMax<17)return 0;
    for(int i=0;i<3;i++){
        WCDFeedRect205 r=ink[i];
        if(r.x<0||r.x>=width||r.w<1||r.w>width-r.x||r.y<safe-7||r.y>safe+34||r.h<1||r.h>28)return 0;
        int half=i==1?(halfMax<18?halfMax:18):(halfMax<20?halfMax:20);
        int pad=i==1?19:12;
        int x=i?r.x-pad:r.x+(r.w-2*half)/2;
        int w=i?r.w+2*pad:2*half;
        if(!i&&x<2)x=2;
        if(i==2&&x+w>width-2)w=width-2-x;
        if(x<2||x+w>width-2||w<2*half||r.x-x<7||x+w-(r.x+r.w)<7||
           r.y-(mid-half)<5||mid+half-(r.y+r.h)<5||
           (i&&x<frames[i-1].x+frames[i-1].w+5))return 0;
        frames[i]=(WCDFeedRect205){x,mid-half,w,half*2};
    }
    return 1;
}
// END feed placement 205

static CGRect feedRect205(WCDFeedRect205 r){return CGRectMake(r.x,r.y,r.w,r.h);}


#import "WCDFeedContinuity207.h"
static WCDFeedLayout207 feedLayouts207[2][2];

// Never wait on a full-page read to put up the navigation row.
static BOOL feedRead205(UIView *canvas,int safe,int kind,WCDFeedMap205 *out,BOOL *empty){
    *empty=NO;
    int w=(int)lround(canvas.bounds.size.width),h=(int)lround(canvas.bounds.size.height);
    const int top=safe-10,origin=top,band=64;
    if(w<320||w>600||h<w||h>1366||safe<16||safe>104||!feedList203(kind))return NO;
    CGColorSpaceRef rgb=CGColorSpaceCreateDeviceRGB();
    if(!rgb)return NO;
    CGContextRef ctx=CGBitmapContextCreate(NULL,w,band,8,w*4,rgb,kCGImageAlphaPremultipliedLast|kCGBitmapByteOrder32Big);
    CGColorSpaceRelease(rgb);
    if(!ctx)return NO;
    BOOL valid=NO;
    CGContextTranslateCTM(ctx,0,origin+band);
    CGContextScaleCTM(ctx,1,-1);
    CGContextClipToRect(ctx,CGRectMake(0,origin,w,band));
    CGContextClearRect(ctx,CGRectMake(0,origin,w,band));
    UIGraphicsPushContext(ctx);
    @try{
        const unsigned char *data=(const unsigned char *)CGBitmapContextGetData(ctx)+(top-origin)*w*4;
        // A Metal-backed view can yield transparent or flat opaque pixels.
        // Only ask that same view's delegate when the UIKit pass is empty/incomplete.
        BOOL complete=[canvas drawViewHierarchyInRect:canvas.bounds afterScreenUpdates:NO];
        valid=complete&&feedMeasure205(data,w,64,top,safe,kind,out);
        BOOL blank=!valid;
        const unsigned char *first=data+4*(w*4+8);
        for(int y=4;blank&&y<44;y+=2)for(int x=8;x<w;x+=2)
            if(memcmp(first,data+4*(y*w+x),4)){blank=NO;break;}
        *empty=blank||!complete;
        CGFloat scale=canvas.layer.contentsScale;
        SEL draw=@selector(drawLayer:inContext:);
        if(!valid&&(!complete||blank)&&scale>=1&&scale<=4&&canvas.layer.delegate==canvas&&
           [canvas respondsToSelector:draw]&&[canvas methodForSelector:draw]!=[UIView instanceMethodForSelector:draw]){
            // The delegate flips by the bitmap height in physical pixels.
            // Map the top of its full-height image to y=origin+band.
            CGContextClearRect(ctx,CGRectMake(0,origin,w,band));
            CGContextTranslateCTM(ctx,0,h-band/scale);
            CGContextScaleCTM(ctx,1/scale,1/scale);
            [(id<CALayerDelegate>)canvas drawLayer:canvas.layer inContext:ctx];
            valid=feedMeasure205(data,w,64,top,safe,kind,out);
        }
    }@catch(__unused NSException *exception){valid=NO;}
    @finally{
        UIGraphicsPopContext();
        CGContextRelease(ctx);
    }
    return valid;
}

// Material goes underneath a native foreground. The opaque patch covers only
// the verified, flat ink rectangle on the original noninteractive drawing.
// Buttons, touch dispatch, gestures and accessibility stay with the live page.
static UIView *feedChrome205(UIView *canvas,WCDFeedMap205 map,int width,int safe,int kind,unsigned parts){
    WCDFeedRect205 frames[3]={0},ink[]={map.back,map.title,map.actions};
    if(!parts||!feedFrames205(map,width,safe,frames)||!feedList203(kind))return nil;
    int start=frames[0].y;
    UIView *strip=[[UIView alloc]initWithFrame:CGRectMake(0,start,width,frames[0].h)];
    strip.tag=CardTag;strip.userInteractionEnabled=NO;strip.isAccessibilityElement=NO;
    strip.accessibilityElementsHidden=YES;strip.opaque=NO;
    BOOL dark=map.bg[1]<90;
    UIColor *base=[UIColor colorWithRed:map.bg[0]/255. green:map.bg[1]/255. blue:map.bg[2]/255. alpha:1];
    UIColor *text=[UIColor colorWithWhite:dark?.95:.09 alpha:1];
    NSArray<NSString *> *icons=kind==1?@[@"magnifyingglass",@"headphones",@"person"]:@[@"magnifyingglass",@"person"];
    for(int i=0;i<3;i++){
        if(!(parts&(1u<<i)))continue;
        CGRect frame=feedRect205(frames[i]);
        CGRect bounds=(CGRect){CGPointZero,frame.size};
        UIView *slot=[[UIView alloc] initWithFrame:CGRectOffset(frame,0,-start)];
        slot.userInteractionEnabled=NO;slot.accessibilityElementsHidden=YES;
        CGRect local=CGRectOffset(feedRect205(ink[i]),-frame.origin.x,-frame.origin.y);
        UIView *paper=[[UIView alloc]initWithFrame:CGRectInset(local,-3,-3)];
        paper.backgroundColor=base;paper.userInteractionEnabled=NO;
        [slot addSubview:paper];
        UIView *surface=i==1?titleControlBacking303(bounds,frame.size.height/2,canvas):nil;
        if(!surface){
            surface=wcgSearchStyleSurface573(bounds,frame.size.height/2,NULL);
            if(![surface isKindOfClass:UIVisualEffectView.class])
                surface=wcgUIKitSurface548(bounds,frame.size.height/2,wcgGlassStyle548(NO));
            if(![surface isKindOfClass:UIVisualEffectView.class])return nil;
        }
        if(surface.superview||surface.maskView)return nil;
        surface.userInteractionEnabled=NO;surface.accessibilityElementsHidden=YES;
        surface.overrideUserInterfaceStyle=dark?UIUserInterfaceStyleDark:UIUserInterfaceStyleLight;
        [slot addSubview:surface];
        // Keep symbols out of the material's own animated content hierarchy.
        UIView *foreground=[[UIView alloc]initWithFrame:bounds];
        foreground.userInteractionEnabled=NO;foreground.accessibilityElementsHidden=YES;
        [slot addSubview:foreground];
        if(i==1){
            UILabel *label=[[UILabel alloc]initWithFrame:CGRectInset(bounds,6,0)];
            label.textAlignment=NSTextAlignmentCenter;
            label.font=[UIFont systemFontOfSize:16 weight:UIFontWeightSemibold];
            label.text=kind==1?@"公众号":@"服务号";
            label.textColor=text;
            label.minimumScaleFactor=.82;label.adjustsFontSizeToFitWidth=YES;
            label.userInteractionEnabled=NO;label.isAccessibilityElement=NO;
            [foreground addSubview:label];
        }else{
            for(int j=0;j<(i==0?1:(int)icons.count);j++){
                NSString *name=i==0?@"chevron.left":icons[j];
                UIImageSymbolConfiguration *config=[UIImageSymbolConfiguration configurationWithPointSize:i==0?17:16.5
                    weight:i==0?UIImageSymbolWeightSemibold:UIImageSymbolWeightMedium scale:UIImageSymbolScaleMedium];
                UIImage *symbol=[UIImage systemImageNamed:name withConfiguration:config];
                CGFloat x=i==0?CGRectGetMidX(bounds):map.actionCenter[j]-frame.origin.x;
                if(!symbol||x<12||x>frame.size.width-12)return nil;
                UIImageView *glyph=[[UIImageView alloc]initWithFrame:CGRectMake(x-12,CGRectGetMidY(bounds)-12,24,24)];
                glyph.preferredSymbolConfiguration=config;
                glyph.image=symbol;
                glyph.tintColor=text;glyph.contentMode=UIViewContentModeCenter;
                glyph.userInteractionEnabled=NO;glyph.isAccessibilityElement=NO;
                [foreground addSubview:glyph];
            }
        }
        [strip addSubview:slot];
    }
    return strip;
}

// A FlutterView is not evidence by itself. Require the exact WeChat wrapper,
// its own renderer, the active navigation stack, and no visible native bar.
static UIWindow *feedWindow207(UIViewController *owner){
    return owner.viewIfLoaded.window?:owner.navigationController.viewIfLoaded.window;
}
static UIView *feedCanvas205(UIViewController *owner,BOOL preparing){
    UIView *root=owner.viewIfLoaded;
    UIWindow *window=feedWindow207(owner);
    UINavigationController *nav=owner.navigationController;
    if(!root||!window||!nav||!window.windowScene||window.windowScene.activationState!=UISceneActivationStateForegroundActive||
       UIApplication.sharedApplication.applicationState!=UIApplicationStateActive||
       nav.viewIfLoaded.window!=window||!feedList203(feedKind203(owner))||root.subviews.count>24||
       (nav.topViewController!=owner&&[nav.transitionCoordinator viewControllerForKey:UITransitionContextToViewControllerKey]!=owner)||
       (!preparing&&(!nav.navigationBarHidden||feedVisible204(nav.navigationBar,window)||!feedVisible204(root,window)))||
       !contactCardSameFrame566(root.bounds,window.bounds))return nil;
    UIView *found=nil;
    for(UIView *v in root.subviews){
        if(strcmp(class_getName(feedClass204(v)),"FlutterView"))continue;
        if(found||v.window!=root.window||v.hidden||v.alpha<.99||v.layer.opacity<.99||v.layer.mask||
           !CGAffineTransformIsIdentity(v.transform)||!CGPointEqualToPoint(v.bounds.origin,CGPointZero)||
           !contactCardSameFrame566(v.frame,root.bounds)||v.bounds.size.height<=v.bounds.size.width)return nil;
        found=v;
    }
    if(!found)return nil;
    for(UIViewController *child in owner.childViewControllers)
        if(feedKind203(child)==3&&isWithin(found,child.viewIfLoaded)&&child.parentViewController==owner)return found;
    return nil;
}
static BOOL feedIdle205(UIViewController *owner){
    UINavigationController *nav=owner.navigationController;
    UIWindow *window=owner.viewIfLoaded.window;
    return owner&&nav&&window&&nav.topViewController==owner&&nav.visibleViewController==owner&&
        nav.viewControllers.lastObject==owner&&!nav.transitionCoordinator&&!owner.transitionCoordinator&&
        !nav.presentedViewController&&!owner.presentedViewController&&!owner.isBeingDismissed&&
        !owner.isMovingFromParentViewController&&!owner.isMovingToParentViewController&&
        UIApplication.sharedApplication.applicationState==UIApplicationStateActive&&window.windowScene&&
        window.windowScene.activationState==UISceneActivationStateForegroundActive;
}
typedef NS_ENUM(NSInteger,WCDFeedPhase205){
    FeedLayout205,FeedArrive205,FeedVisible205,FeedDepart205,FeedGone205,FeedPhaseCount205
};
@class WCDFeedState205;
static NSHashTable<WCDFeedState205 *> *feedStates205;
@interface WCDFeedState205 : NSObject
@property(nonatomic,weak) UIViewController *owner;
@property(nonatomic,weak) UIView *canvas;
@property(nonatomic,strong) UIView *chrome;
@property(nonatomic,weak) UITouch *startTouch;
@property(nonatomic) CGPoint startPoint;
@property(nonatomic) WCDFeedMap205 map;
@property(nonatomic) CGSize size;
@property(nonatomic) int safe;
@property(nonatomic) unsigned parts;
@property(nonatomic) NSUInteger generation,misses;
@property(nonatomic) BOOL visible,arriving,leaving,busy,queued,keyboard;
@property(nonatomic,copy) NSString *reason;
@property(nonatomic) BOOL verified,blocked,probePending;
@property(nonatomic) UIUserInterfaceStyle style;
@property(nonatomic) NSUInteger failures;
- (void)prime207;
- (void)drop:(NSString *)why;
- (void)phase:(WCDFeedPhase205)phase;
- (void)checkAfter:(NSTimeInterval)delay retry:(BOOL)retry;
@end

static void feedWatch205(void){
    watchFeed205=NO; if(!feedParts205())return;
    for(WCDFeedState205 *s in feedStates205.allObjects)
        if(s.visible&&!s.leaving){watchFeed205=YES;break;}
}
@implementation WCDFeedState205
- (instancetype)init {
    if((self=[super init])){
        NSNotificationCenter *center=NSNotificationCenter.defaultCenter;
        [center addObserver:self selector:@selector(keyboard205:) name:UIKeyboardWillShowNotification object:nil];
        [center addObserver:self selector:@selector(keyboard205:) name:UIKeyboardDidHideNotification object:nil];
        [center addObserver:self selector:@selector(scene205:) name:UISceneWillDeactivateNotification object:nil];
        [center addObserver:self selector:@selector(scene205:) name:UISceneDidActivateNotification object:nil];
    }
    return self;
}
- (void)dealloc {
    [NSNotificationCenter.defaultCenter removeObserver:self];
    [_chrome removeFromSuperview];
}
- (void)cancel {
    _generation++;_queued=NO;_startTouch=nil;
}
- (void)drop:(NSString *)why {
    [self cancel];
    _verified=NO;
    [_chrome removeFromSuperview];_chrome=nil;_canvas=nil;
    _map=(WCDFeedMap205){0};_parts=0;_reason=why;
}
- (void)scene205:(NSNotification *)note {
    if(!NSThread.isMainThread||!note.object||note.object!=_owner.viewIfLoaded.window.windowScene)return;
    if([note.name isEqualToString:UISceneWillDeactivateNotification]){
        _keyboard=NO;[self drop:@"inactive"];
    }else if(!_chrome){[self prime207];[self checkAfter:0 retry:YES];}
}
- (void)keyboard205:(NSNotification *)note {
    if(!NSThread.isMainThread||!_visible||_leaving||!_owner.viewIfLoaded.window)return;
    if([note.name isEqualToString:UIKeyboardWillShowNotification]){
        if(_owner.navigationController.topViewController!=_owner||!feedParts205())return;
        _keyboard=YES;[self drop:@"keyboard"];
    }else if(_keyboard){
        _keyboard=NO;[self checkAfter:.06 retry:YES];
    }
}
- (BOOL)matches:(UIView *)view {
    return view&&_canvas==view&&_chrome&&_parts==feedParts205()&&
        _style==view.traitCollection.userInterfaceStyle&&CGSizeEqualToSize(_size,view.bounds.size)&&_safe==lround(feedWindow207(_owner).safeAreaInsets.top)&&
        (!_chrome.superview||_chrome.superview==view.superview);
}
- (void)attach:(UIView *)view {
    if(!_chrome||!view.superview)return;
    NSArray *siblings=view.superview.subviews;
    NSUInteger pos=[siblings indexOfObjectIdenticalTo:view];
    if(pos==NSNotFound)return;
    if(pos+1>=siblings.count||siblings[pos+1]!=_chrome){
        [view.superview insertSubview:_chrome aboveSubview:view];
    }
}
// The strip stays on its owner's root, including while covered by an article.
// No snapshots, global overlay, touch synthesis or glass view sharing.
- (BOOL)install207:(WCDFeedMap205)map on:(UIView *)view {
    int kind=feedKind203(_owner),safe=(int)lround(feedWindow207(_owner).safeAreaInsets.top);
    int width=(int)lround(view.bounds.size.width);
    unsigned parts=feedParts205();
    if(!view||!feedList203(kind)||!parts||_keyboard||_leaving)return NO;
    if([self matches:view]&&feedAligned207(_map,map)){
        if(memcmp(_map.bg,map.bg,sizeof(map.bg))){
            UIColor *base=[UIColor colorWithRed:map.bg[0]/255. green:map.bg[1]/255. blue:map.bg[2]/255. alpha:1];
            for(UIView *slot in _chrome.subviews)slot.subviews.firstObject.backgroundColor=base;
            memcpy(_map.bg,map.bg,sizeof(map.bg));
        }
        [self attach:view];_reason=@"reused";
        return YES;
    }
    NSUInteger token=_generation;
    UIView *strip=feedChrome205(view,map,width,safe,kind,parts);
    if(token!=_generation||!strip||_leaving||_keyboard||!view.superview||parts!=feedParts205())return NO;
    // Replace atomically. Build and lay out the new glyphs at their final size.
    UIView *old=_chrome;
    _canvas=view;_size=view.bounds.size;_safe=safe;_map=map;_parts=parts;_chrome=strip;
    _style=view.traitCollection.userInterfaceStyle;
    [self attach:view];[strip layoutIfNeeded];[old removeFromSuperview];
    _reason=@"mounted";
    return YES;
}
- (void)prime207 {
    if(_busy||_keyboard||_leaving||(!_visible&&!_arriving)||!feedParts205())return;
    UIView *view=feedCanvas205(_owner,_arriving);
    if(!view)return;
    if([self matches:view]){
        [self attach:view];return;
    }
    if(_chrome)[self drop:@"new-layout"];
    if(_blocked)return;
    int kind=feedKind203(_owner);
    if(!feedList203(kind))return;
    int dark=view.traitCollection.userInterfaceStyle==UIUserInterfaceStyleDark;
    WCDFeedMap205 m={0};
    int source=feedSeed207(&feedLayouts207[kind-1][dark],kind,(int)lround(view.bounds.size.width),
        (int)lround(view.bounds.size.height),(int)lround(feedWindow207(_owner).safeAreaInsets.top),dark,&m);
    if(!source)return;
    _busy=YES;
    @try{
        [UIView performWithoutAnimation:^{
            if([self install207:m on:view]){
                self.reason=source==2?@"cached":@"prepared";
            }
        }];
    }@finally{_busy=NO;}
}
- (BOOL)measure {
    UIView *view=feedCanvas205(_owner,NO);
    if(!view){
        _reason=@"canvas-or-bar";_probePending=YES;
        return NO;
    }
    int safe=(int)lround(view.window.safeAreaInsets.top),kind=feedKind203(_owner);
    WCDFeedMap205 next={0};
    NSUInteger token=_generation;
    BOOL empty=NO;
    BOOL measured=feedRead205(view,safe,kind,&next,&empty);
    if(token!=_generation)return NO;
    if(!feedParts205()||!feedIdle205(_owner)||feedCanvas205(_owner,NO)!=view||_keyboard||!_visible||_leaving)
        return NO;
    if(!measured){
        _misses++;_failures++;_probePending=YES;
        // A flat renderer can still be loading. Never treat it as proof
        // of an attached feed; allow two extra bounded checks before fallback.
        if(empty&&_failures<4&&!_blocked){
            _reason=@"loading";return NO;
        }
        if(_failures==1&&[self matches:view]){
            _reason=@"hold";return NO;
        }
        if(_failures>=2){
            _blocked=YES;_probePending=NO;[self drop:@"no-match"];
        }else _reason=@"no-match";
        return NO;
    }
    if(![self install207:next on:view]){
        if(token==_generation){_blocked=YES;_probePending=NO;[self drop:@"spacing-or-material"];}
        return NO;
    }
    _failures=0;_blocked=NO;_verified=YES;_probePending=NO;
    int dark=_style==UIUserInterfaceStyleDark;
    if((next.bg[1]<90)==dark)
        feedLayouts207[kind-1][dark]=(WCDFeedLayout207){kind,(int)lround(_size.width),(int)lround(_size.height),safe,dark,_map};
    return YES;
}
// Submit only a short strip check after appearance. Allow one ambiguous
// reading during the handoff between native navigation and the renderer.
- (void)checkAfter:(NSTimeInterval)delay retry:(BOOL)retry {
    if(_busy||_queued||!_visible||_leaving||_keyboard||!feedParts205())return;
    _queued=YES;_probePending=YES;
    NSUInteger token=_generation;
    __weak typeof(self) weak=self;
    dispatch_after(dispatch_time(DISPATCH_TIME_NOW,(int64_t)(delay*NSEC_PER_SEC)),dispatch_get_main_queue(),^{
        WCDFeedState205 *s=weak;
        if(!s||token!=s.generation)return;
        s.queued=NO;
        if(!s.visible||s.leaving||s.keyboard||!feedParts205())return;
        if(!feedIdle205(s.owner)){
            if(retry)[s checkAfter:.12 retry:NO];
            else if(!s.verified&&s.chrome){
                s.blocked=YES;[s drop:@"await-idle"];
            }
            return;
        }
        NSUInteger before=s.misses;
        s.busy=YES;
        __block BOOL ok=NO;
        @try{[UIView performWithoutAnimation:^{ok=[s measure];}];}
        @catch(__unused NSException *e){[s drop:@"unavailable"];}
        @finally{s.busy=NO;}
        if(ok)return;
        if(token!=s.generation)return;
        if(s.misses!=before&&[s.reason isEqualToString:@"loading"]&&s.failures<4){
            [s checkAfter:s.failures==1?.14:.28 retry:NO];
        }else if(retry||(s.misses!=before&&[s.reason isEqualToString:@"hold"]&&s.failures==1)){
            [s checkAfter:.14 retry:NO];
        }else if([s.reason isEqualToString:@"canvas-or-bar"]){
            [s drop:@"canvas-or-bar"];
        }
    });
}
- (void)phase:(WCDFeedPhase205)phase {
    if(phase==FeedGone205||phase==FeedDepart205){
        [self cancel];_arriving=NO;_leaving=YES;
        if(phase==FeedGone205){
            _visible=NO;_keyboard=NO;
            // Keep the strip in its original hierarchy for interactive returns.
            if(![_owner.navigationController.viewControllers containsObject:_owner]||!feedParts205())
                [self drop:@"gone"];
        }
        feedWatch205();return;
    }
    if(phase==FeedArrive205||phase==FeedVisible205){
        [self cancel];_leaving=NO;_arriving=phase==FeedArrive205;_visible=!_arriving;
        if(_arriving&&_chrome){_reason=@"retained";}
        _keyboard=NO;_failures=0;feedWatch205();
    }
    if(_busy||_leaving||(!_arriving&&!_visible))return;
    if(!feedParts205()){
        if(_chrome||_queued||phase!=FeedLayout205)[self drop:@"off-or-policy"];
        return;
    }
    if(_keyboard)return;
    BOOL had=_chrome!=nil;
    [self prime207];
    if(phase==FeedVisible205){[self checkAfter:0 retry:YES];return;}
    if(!_visible||_queued)return;
    // Resume a deferred check on a real idle layout (e.g. a sheet dismissed).
    if(_probePending&&feedIdle205(_owner)&&feedCanvas205(_owner,NO)){
        [self checkAfter:0 retry:YES];return;
    }
    if(_chrome&&_canvas.superview!=_chrome.superview){[self drop:@"new-layout"];}
    if(_chrome&&feedIdle205(_owner)&&!feedCanvas205(_owner,NO)){
        [self checkAfter:.04 retry:YES];return;
    }
    if((!had&&_chrome)||(_chrome&&!_verified&&!_blocked)||
       (!_chrome&&!_blocked&&([_reason isEqualToString:@"new-layout"]||[_reason isEqualToString:@"canvas-or-bar"])&&feedCanvas205(_owner,NO)))
        [self checkAfter:0 retry:YES];
}
@end

static void feedRefresh205(BOOL suspend){
    if(!NSThread.isMainThread)return;
    for(WCDFeedState205 *s in feedStates205.allObjects){
        @try{
            if(suspend||!feedParts205()){
                [s drop:suspend?@"inactive":@"off-or-policy"];
                if(suspend)s.keyboard=NO;
            }else{
                if(s.parts&&s.parts!=feedParts205())[s drop:@"part-change"];
                if(!s.chrome||!s.verified){[s prime207];[s checkAfter:0 retry:YES];}
            }
        }@catch(__unused NSException *e){[s drop:@"refresh-failed"];}
    }
    feedWatch205();
}
// Reuse the existing event observer for same-controller Flutter routes.
// Nothing is intercepted. Discard vertical drags and coalesce quick taps.
static void feedTouch205(UIWindow *window,UITouch *touch){
    for(WCDFeedState205 *s in feedStates205.allObjects){
        if(!s.visible||s.leaving||s.owner.viewIfLoaded.window!=window)continue;
        if(!touch||touch.phase==UITouchPhaseCancelled){s.startTouch=nil;continue;}
        if(touch.phase==UITouchPhaseBegan){
            s.startTouch=nil;
            if(!isWithin(touch.view,s.owner.viewIfLoaded)||!feedIdle205(s.owner))continue;
            CGPoint point=[touch locationInView:window];
            s.startPoint=point;s.startTouch=touch;
        }else if(touch.phase==UITouchPhaseEnded&&s.startTouch==touch){
            s.startTouch=nil;
            CGPoint p=[touch locationInView:window],a=s.startPoint;
            BOOL tap=hypot(a.x-p.x,a.y-p.y)<8;
            BOOL back=a.x<22&&p.x-a.x>28&&fabs(p.y-a.y)<p.x-a.x;
            if(!tap&&!back)continue;
            // Same-size in-canvas navigation may begin in a card or avatar.
            // If UIKit takes over, viewWillDisappear cancels this block.
            [s cancel];[s checkAfter:.38 retry:YES];
        }
    }
}
static void feedEvent205(UIViewController *page,WCDFeedPhase205 phase){
    WCDFeedState205 *s=objc_getAssociatedObject(page,&feedKey205);
    if(!s){
        if(phase!=FeedArrive205&&phase!=FeedVisible205)return;
        s=[WCDFeedState205 new];s.owner=page;
        objc_setAssociatedObject(page,&feedKey205,s,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
        if(!feedStates205)feedStates205=[NSHashTable weakObjectsHashTable];
        [feedStates205 addObject:s];
    }
    @try{[s phase:phase];}
    @catch(__unused NSException *e){[s drop:@"event-failed"];}
}
static void feedInstall205(void){
    static char installed;
    for(NSString *name in @[@"BrandTLFlutterViewController",@"BSTimelineFlutterViewController"]){
        Class cls=NSClassFromString(name);
        if(!cls||![cls isSubclassOfClass:UIViewController.class]||objc_getAssociatedObject(cls,&installed)||
           class_getSuperclass(cls)!=objc_lookUpClass("MMFlutterViewController")||
           !feedWeChat205(cls)||
           !feedWeChat205(class_getSuperclass(cls)))continue;
        SEL events[FeedPhaseCount205]={@selector(viewDidLayoutSubviews),@selector(viewWillAppear:),
            @selector(viewDidAppear:),@selector(viewWillDisappear:),@selector(viewDidDisappear:)};
        Method methods[FeedPhaseCount205]={0};
        BOOL safe=YES;
        for(int i=0;i<FeedPhaseCount205;i++){
            Method m=methods[i]=class_getInstanceMethod(cls,events[i]);
            char ret[8]={0};
            if(m)method_getReturnType(m,ret,sizeof(ret));
            if(!m||strcmp(ret,"v")||method_getNumberOfArguments(m)!=(i?3:2)||
               (i&&!wcgArg(m,2,"Bc"))||!method_getImplementation(m)){safe=NO;break;}
        }
        if(!safe)continue;
        objc_setAssociatedObject(cls,&installed,@YES,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
        for(int i=0;i<FeedPhaseCount205;i++){
            SEL sel=events[i];
            IMP previous=method_getImplementation(methods[i]);
            void (^after)(UIViewController *)=^(UIViewController *page){
                if(NSThread.isMainThread&&feedClass204(page)==cls)
                    feedEvent205(page,(WCDFeedPhase205)i);
            };
            IMP hook=i?imp_implementationWithBlock(^(UIViewController *page,BOOL animated){
                ((void(*)(id,SEL,BOOL))previous)(page,sel,animated);after(page);
            }):imp_implementationWithBlock(^(UIViewController *page){
                ((void(*)(id,SEL))previous)(page,sel);after(page);
            });
            // An inherited implementation must not be replaced on the shared base.
            class_replaceMethod(cls,sel,hook,method_getTypeEncoding(methods[i]));
        }
    }
}
