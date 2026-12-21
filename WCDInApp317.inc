// Only the foreground Quick Reply banner. The two clipped containers move
// independently during a swipe. The action button is a sibling of the face.
@interface WCDBanner317 : NSObject
@property(nonatomic,weak) UIView *clip,*face;
@property(nonatomic,weak) UIVisualEffectView *blur;
@property(nonatomic,strong) UIVisualEffect *effect;
@property(nonatomic,strong) UIColor *wash;
@property(nonatomic,strong) UIButton *glass;
@property(nonatomic,strong) CALayer *lip;
@property(nonatomic,weak) UITouch *finger;
@property(nonatomic) CGPoint down;
@property(nonatomic) CGFloat outer,inner,radius;
@property(nonatomic) BOOL busy;
@end
@implementation WCDBanner317 @end

static char bannerKey317;
static Class bannerWindowClass317,bannerClass317;
static IMP bannerLayoutIMP317,bannerMoveIMP317;
static NSHashTable<UIView *> *banners317;
static unsigned long bannerMade317,bannerKept317,bannerOff317,bannerSkipped317,
    bannerPressed317,bannerStacked317,bannerErrors317;
static NSString *const bannerEntry317=@"WCDGlass117.banner.entry";
static WCDBanner317 *bannerState317(UIView *v){
    return objc_getAssociatedObject(v,&bannerKey317);
}
static void bannerEnd317(WCDBanner317 *s){
    s.finger=nil;
    if(s.glass.highlighted)s.glass.highlighted=NO;
}
static void bannerRestore317(WCDBanner317 *s){
    if(!s.glass)return;
    bannerEnd317(s);
    [s.clip.layer removeAnimationForKey:bannerEntry317];
    [s.lip removeFromSuperlayer];s.lip=nil;
    UIVisualEffectView *blur=s.blur;
    if(blur&&!blur.effect){
        blur.effect=s.effect;
        if(!blur.contentView.backgroundColor||[blur.contentView.backgroundColor isEqual:UIColor.clearColor])
            blur.contentView.backgroundColor=s.wash;
    }
    if(s.clip.layer.cornerRadius==s.radius)s.clip.layer.cornerRadius=s.outer;
    if(s.face.layer.cornerRadius==s.radius)s.face.layer.cornerRadius=s.inner;
    [s.glass removeFromSuperview];
    s.glass=nil;s.blur=nil;s.clip=nil;s.face=nil;s.effect=nil;s.wash=nil;
    bannerOff317++;
}
static BOOL bannerSize317(UIView *v,UIView *parent){
    CGSize a=v.bounds.size,b=parent.bounds.size;
    return fabs(a.width-b.width)<=3&&fabs(a.height-b.height)<=3;
}
// Match only a full-size backdrop next to original foreground views. No
// strings, sender IDs, avatars or message data are needed or retained.
static UIVisualEffectView *bannerBackground317(UIView *v,WCDBanner317 *s){
    CGRect b=v.bounds;
    if(!goodRect(b)||b.size.width<154||b.size.height<38||b.size.height>155||
       b.size.width<b.size.height*1.65||v.subviews.count>8)return nil;
    for(UIView *clip in v.subviews){
        if(!clip.clipsToBounds||!bannerSize317(clip,v)||clip.subviews.count>8)continue;
        for(UIView *face in clip.subviews){
            if(!face.clipsToBounds||[face isKindOfClass:UIControl.class]||
               !bannerSize317(face,clip)||face.subviews.count>16)continue;
            UIVisualEffectView *base=nil;BOOL foreground=NO;
            for(UIView *part in face.subviews){
                if(part==s.glass)continue;
                if([part isKindOfClass:UILabel.class])foreground=YES;
                if(![part isKindOfClass:UIVisualEffectView.class]||!bannerSize317(part,face))continue;
                UIVisualEffectView *candidate=(id)part;
                if(base||candidate.hidden||candidate.contentView.subviews.count||
                   (![candidate.effect isKindOfClass:UIBlurEffect.class]&&
                   !(candidate==s.blur&&!candidate.effect)))return nil;
                base=candidate;
            }
            if(base&&foreground)return base;
        }
    }
    return nil;
}
static BOOL bannerMotion317(void){
    return !UIAccessibilityIsReduceMotionEnabled()&&!NSProcessInfo.processInfo.lowPowerModeEnabled&&
        NSProcessInfo.processInfo.thermalState<NSProcessInfoThermalStateSerious;
}
// Thin, content-free rim for simultaneous overlapping siblings only. Do
// not clone the last message or change the window's z order or hit area.
static void bannerDepth317(UIView *v){
    WCDBanner317 *s=bannerState317(v);
    if(!s.glass)return;
    unsigned depth=0;
    if(banners317.count>1&&!v.hidden&&v.alpha>.01&&!v.clipsToBounds){
        for(UIView *peer in v.superview.subviews){
            if(peer==v)break;
            if(![peer isKindOfClass:bannerClass317]||peer.hidden||peer.alpha<=.01||
               !bannerState317(peer).glass)continue;
            CGRect overlap=CGRectIntersection(peer.frame,v.frame);
            if(!CGRectIsNull(overlap)&&overlap.size.height>v.bounds.size.height*.8&&
               overlap.size.width>v.bounds.size.width*.85&&++depth==2)break;
        }
    }
    if(!depth){[s.lip removeFromSuperlayer];s.lip=nil;return;}
    if(!s.lip){
        s.lip=[CALayer layer];s.lip.cornerCurve=kCACornerCurveContinuous;
        [v.layer insertSublayer:s.lip below:s.clip.layer];bannerStacked317++;
    }
    CGFloat h=depth==1?5:7;
    s.lip.frame=CGRectMake(CGRectGetMinX(v.bounds)+14,CGRectGetMaxY(v.bounds)-h,
                           v.bounds.size.width-28,h*2);
    s.lip.cornerRadius=h;
    BOOL dark=v.traitCollection.userInterfaceStyle==UIUserInterfaceStyleDark;
    s.lip.backgroundColor=[UIColor colorWithWhite:dark?.35:.91 alpha:.68].CGColor;
    s.lip.borderColor=[UIColor colorWithWhite:1 alpha:.4].CGColor;
    s.lip.borderWidth=.5;
}
static void bannerApply317(UIView *v,WCDBanner317 *s,BOOL entering){
    UIWindow *w=v.window;
    BOOL allowed=On176(G_global_banner)&&[w isKindOfClass:bannerWindowClass317]&&!w.hidden&&
        supportsGlassOS661()&&!UIAccessibilityIsReduceTransparencyEnabled()&&
        NSProcessInfo.processInfo.thermalState<NSProcessInfoThermalStateCritical;
    UIVisualEffectView *blur=allowed?bannerBackground317(v,s):nil;
    UIView *face=blur.superview,*clip=face.superview;
    CGFloat radius=face?MIN(33,CGRectGetHeight(face.bounds)*.44):0;
    if(s.glass&&(!blur||blur!=s.blur||face!=s.face||clip!=s.clip||s.glass.superview!=face||
        fabs(s.radius-radius)>.25))bannerRestore317(s);
    if(!blur){if(allowed)bannerSkipped317++;return;}
    if(!bannerMotion317()){
        bannerEnd317(s);
        [clip.layer removeAnimationForKey:bannerEntry317];
    }
    BOOL fresh=!s.glass;
    if(fresh){
        UIButton *glass=nativeBacking246(face.bounds,radius);
        if(!glass){bannerSkipped317++;return;}
        s.clip=clip;s.face=face;s.blur=blur;s.glass=glass;
        s.outer=clip.layer.cornerRadius;s.inner=face.layer.cornerRadius;s.radius=radius;
        s.effect=blur.effect;s.wash=blur.contentView.backgroundColor;
        glass.autoresizingMask=UIViewAutoresizingFlexibleWidth|UIViewAutoresizingFlexibleHeight;
        [face insertSubview:glass belowSubview:blur];
        bannerMade317++;
    }else{
        bannerKept317++;
        if(!CGRectEqualToRect(s.glass.frame,face.bounds))s.glass.frame=face.bounds;
        if(clip.layer.cornerRadius!=s.radius)s.outer=clip.layer.cornerRadius;
        if(face.layer.cornerRadius!=s.radius)s.inner=face.layer.cornerRadius;
    }
    // Leave the original blur view itself in the hit chain. Its content
    // tint (alpha .30 on the device) otherwise flattens the system material.
    if(blur.effect){s.effect=blur.effect;blur.effect=nil;}
    UIColor *wash=blur.contentView.backgroundColor;
    if(wash&&![wash isEqual:UIColor.clearColor]){
        s.wash=wash;blur.contentView.backgroundColor=UIColor.clearColor;
    }
    if(clip.layer.cornerRadius!=s.radius)clip.layer.cornerRadius=s.radius;
    if(face.layer.cornerRadius!=s.radius)face.layer.cornerRadius=s.radius;
    if(fresh&&entering&&bannerMotion317()&&!clip.layer.animationKeys.count&&
       CATransform3DIsIdentity(clip.layer.transform)){
        // One short expansion of the complete strip inside WeChat's own
        // translation. Do not change model geometry or replay on relayout.
        CABasicAnimation *a=[CABasicAnimation animationWithKeyPath:@"transform.scale"];
        a.fromValue=@.956;a.toValue=@1;a.duration=.21;
        a.timingFunction=[CAMediaTimingFunction functionWithControlPoints:.18 :.84 :.28 :1];
        [clip.layer addAnimation:a forKey:bannerEntry317];
    }
}
static void bannerSync317(UIView *v,BOOL entering){
    if(!NSThread.isMainThread)return;
    WCDBanner317 *s=bannerState317(v);
    if(s.busy)return;
    if(!s){
        if(![v.window isKindOfClass:bannerWindowClass317])return;
        s=[WCDBanner317 new];
        objc_setAssociatedObject(v,&bannerKey317,s,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
        if(!banners317)banners317=[NSHashTable weakObjectsHashTable];
        [banners317 addObject:v];
    }
    s.busy=YES;
    [CATransaction begin];[CATransaction setDisableActions:YES];
    @try{
        BOOL prior=s.glass!=nil;
        [UIView performWithoutAnimation:^{bannerApply317(v,s,entering);}];
        if(![v.window isKindOfClass:bannerWindowClass317]){
            [banners317 removeObject:v];
            objc_setAssociatedObject(v,&bannerKey317,nil,OBJC_ASSOCIATION_ASSIGN);
        }
        if(prior!=(s.glass!=nil)||banners317.count>1){
            for(UIView *peer in banners317)bannerDepth317(peer);
        }else if(s.lip)bannerDepth317(v);
    }@catch(__unused NSException *error){
        bannerErrors317++;
        @try{bannerRestore317(s);}@catch(__unused NSException *ignored){}
    }@finally{[CATransaction commit];s.busy=NO;}
}
static void bannerLayout317(UIView *v,SEL cmd){
    ((void(*)(id,SEL))bannerLayoutIMP317)(v,cmd);
    bannerSync317(v,YES);
}
static void bannerMove317(UIView *v,SEL cmd){
    ((void(*)(id,SEL))bannerMoveIMP317)(v,cmd);
    bannerSync317(v,YES);
}
static void bannerInstall317(void){
    if(bannerMoveIMP317&&bannerLayoutIMP317)return;
    Class win=NSClassFromString(@"QuickReplyMsgWindow");
    Class view=NSClassFromString(@"QuickReplyMsgNotifyView");
    if(![win isSubclassOfClass:UIWindow.class]||![view isSubclassOfClass:UIView.class]||
       win==UIWindow.class||view==UIView.class)return;
    bannerClass317=view;bannerWindowClass317=win;
    install(view,@selector(layoutSubviews),(IMP)bannerLayout317,&bannerLayoutIMP317);
    install(view,@selector(didMoveToWindow),(IMP)bannerMove317,&bannerMoveIMP317);
}
static void bannerRefresh317(UIWindow *window){
    if(!bannerWindowClass317)bannerInstall317();
    if(window&&![window isKindOfClass:bannerWindowClass317])return;
    BOOL found=NO;
    for(UIView *v in banners317.allObjects){
        if(window&&v.window!=window)continue;
        found=YES;
        bannerSync317(v,window&&!window.hidden);
    }
    // A lazily loaded window may have attached its first banner before
    // installation. Only inspect immediate children of its loaded root.
    if(!found&&window&&!window.hidden&&On176(G_global_banner)){
        UIView *root=window.rootViewController.viewIfLoaded;
        if(root.subviews.count<=12)for(UIView *v in root.subviews)
            if([v isKindOfClass:bannerClass317]&&v.window==window)bannerSync317(v,YES);
    }
}
static void bannerPause317(UIWindowScene *scene){
    for(UIView *v in banners317){
        if(scene&&v.window.windowScene!=scene)continue;
        WCDBanner317 *s=bannerState317(v);
        bannerEnd317(s);
        [s.clip.layer removeAnimationForKey:bannerEntry317];
    }
}
// Observe only touches already dispatched to the native notification.
// Cancel early on swipe, multi-touch, backgrounding or leaving the face.
static void bannerEvent317(UIWindow *window,UITouch *touch){
    if(!bannerWindowClass317||![window isKindOfClass:bannerWindowClass317])return;
    for(UIView *v in banners317){
        if(v.window!=window)continue;
        WCDBanner317 *s=bannerState317(v);
        if(!s.glass)continue;
        if(touch&&touch.phase!=UITouchPhaseBegan&&!s.finger&&!s.glass.highlighted)continue;
        if(!touch||touch.phase==UITouchPhaseEnded||touch.phase==UITouchPhaseCancelled||
            v.hidden||s.face.hidden||UIAccessibilityIsReduceMotionEnabled()){
            bannerEnd317(s);continue;
        }
        if(touch.phase==UITouchPhaseBegan){
            bannerEnd317(s);
            if(!isWithin(touch.view,s.face)&&touch.view!=v&&touch.view!=s.clip)continue;
            if(!CGRectContainsPoint(s.face.bounds,[touch locationInView:s.face]))continue;
            s.down=[touch locationInView:window];s.finger=touch;
            s.glass.highlighted=YES;bannerPressed317++;
        }else if(s.finger==touch){
            CGPoint p=[touch locationInView:window];
            if(hypot(p.x-s.down.x,p.y-s.down.y)>9||
               !CGRectContainsPoint(s.face.bounds,[touch locationInView:s.face]))bannerEnd317(s);
        }
    }
}
static void bannerReport317(NSMutableString *out){
    NSUInteger live=0;
    for(UIView *v in banners317)if(bannerState317(v).glass.window)live++;
    [out appendFormat:@"banner317 hooks=%d enabled=%d live=%lu native=%lu reuse=%lu restore=%lu press=%lu stack=%lu skip=%lu errors=%lu\n",
        !!bannerMoveIMP317+!!bannerLayoutIMP317,On176(G_global_banner),(unsigned long)live,
        bannerMade317,bannerKept317,bannerOff317,bannerPressed317,bannerStacked317,bannerSkipped317,bannerErrors317];
}
