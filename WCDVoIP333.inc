// WeChat owns the call, the controls, the video renderer and the drag surface.
// Keep only the visual changes made by this host, even across view reuse.
typedef NS_ENUM(unsigned, WCDCallMode333){CallNone333, CallInvite333, CallSmall333, CallResult333};
typedef NS_ENUM(unsigned, WCDPaint333){
    CallFill333, CallRadius333, CallCurve333, CallAlpha333, CallLabel333, CallFrame333,
    CallTitle333, CallTint333, CallGlyph333
};
@interface WCDChange333 : NSObject
@property(nonatomic,weak) UIView *view;
@property(nonatomic) WCDPaint333 key;
@property(nonatomic,strong) id original,applied;
@property(nonatomic) BOOL used;
@end
@implementation WCDChange333 @end

@interface WCDCall333 : NSObject
@property(nonatomic,weak) UIView *host,*face,*bar,*answer,*decline,*fold,*pressed;
@property(nonatomic,weak) UITouch *touch;
@property(nonatomic) CGPoint down;
@property(nonatomic,strong) NSMutableArray<WCDChange333 *> *changes;
@property(nonatomic,strong) UIView *glass;
@property(nonatomic,strong) UIButton *yes,*no,*hide;
@property(nonatomic) WCDCallMode333 mode;
@property(nonatomic) CGFloat radius;
@property(nonatomic) NSInteger portrait;
@property(nonatomic) BOOL busy,video,dragged,entered;
@end
@implementation WCDCall333 @end

static char callKey333,flightKey333;
static NSHashTable<UIView *> *callHosts333;
static unsigned long callHooks333,invites333,minis333,videoMinis333,results333,reuses333,
    restores333,flights333,expands333,compacts333,drags333,misses333,errors333;
static WCDCall333 *callState333(UIView *v){return objc_getAssociatedObject(v,&callKey333);}
static BOOL callIs333(UIView *view,NSString *name){
    return view&&[NSStringFromClass(view.class) isEqualToString:name];
}
static id callRead333(UIView *v,WCDPaint333 key){
    switch(key){
        case CallFill333:return v.backgroundColor;
        case CallRadius333:return @(v.layer.cornerRadius);
        case CallCurve333:return v.layer.cornerCurve;
        case CallAlpha333:return @(v.alpha);
        case CallLabel333:return ((UILabel *)v).textColor;
        case CallFrame333:return [NSValue valueWithCGRect:v.frame];
        case CallTitle333:return [(UIButton *)v titleColorForState:UIControlStateNormal];
        case CallTint333:return v.tintColor;
        case CallGlyph333:return ((UIImageView *)v).image;
    }
    return nil;
}
static void callWrite333(UIView *v,WCDPaint333 key,id value){
    switch(key){
        case CallFill333:v.backgroundColor=value;break;
        case CallRadius333:v.layer.cornerRadius=[value doubleValue];break;
        case CallCurve333:v.layer.cornerCurve=value;break;
        case CallAlpha333:v.alpha=[value doubleValue];break;
        case CallLabel333:((UILabel *)v).textColor=value;break;
        case CallFrame333:v.frame=[value CGRectValue];break;
        case CallTitle333:[(UIButton *)v setTitleColor:value forState:UIControlStateNormal];break;
        case CallTint333:v.tintColor=value;break;
        case CallGlyph333:((UIImageView *)v).image=value;break;
    }
}
static BOOL callEqual333(id a,id b){return a==b||[a isEqual:b];}
static void callSet333(WCDCall333 *s,UIView *v,WCDPaint333 key,id value){
    if(!v)return;
    WCDChange333 *entry=nil;
    for(WCDChange333 *p in s.changes)if(p.view==v&&p.key==key){entry=p;break;}
    id current=callRead333(v,key);
    if(!entry){
        if(callEqual333(current,value))return;
        entry=[WCDChange333 new];entry.key=key;entry.view=v;entry.original=current;
        [s.changes addObject:entry];
    }else if(!callEqual333(entry.applied,current))entry.original=current;
    entry.used=YES;
    if(!callEqual333(current,value))callWrite333(v,key,value);
    entry.applied=callRead333(v,key);
}
static void callRevert333(WCDCall333 *s,BOOL all){
    for(NSInteger i=(NSInteger)s.changes.count-1;i>=0;i--){
        WCDChange333 *p=s.changes[i];
        UIView *v=p.view;
        if(!all&&p.used&&v)continue;
        if(v&&callEqual333(p.applied,callRead333(v,p.key)))callWrite333(v,p.key,p.original);
        [s.changes removeObjectAtIndex:i];
    }
}
static void callRound333(WCDCall333 *s,UIView *v,CGFloat radius){
    callSet333(s,v,CallRadius333,@(radius));
    callSet333(s,v,CallCurve333,kCACornerCurveContinuous);
}
static void callIcon333(WCDCall333 *s,UIImageView *icon,UIColor *color){
    if(!icon.image||icon.animationImages.count)return;
    UIImage *image=icon.image;
    if(image.renderingMode!=UIImageRenderingModeAlwaysTemplate)
        image=[image imageWithRenderingMode:UIImageRenderingModeAlwaysTemplate];
    callSet333(s,icon,CallGlyph333,image);
    callSet333(s,icon,CallTint333,color);
}
static BOOL callFull333(UIView *part,UIView *parent){
    return part&&bannerSize317(part,parent)&&
        fabs(CGRectGetMinX(part.frame)-CGRectGetMinX(parent.bounds))<2&&
        fabs(CGRectGetMinY(part.frame)-CGRectGetMinY(parent.bounds))<2;
}
static UIView *callPlate333(UIView *host){
    for(UIView *v in host.subviews){
        if(!callFull333(v,host)||![v isKindOfClass:UIImageView.class]||v.subviews.count>3)continue;
        for(UIView *blur in v.subviews)
            if([blur isKindOfClass:UIVisualEffectView.class]&&callFull333(blur,v)&&
               !((UIVisualEffectView *)blur).contentView.subviews.count)return v;
    }
    return nil;
}
static UIButton *callAction333(UIColor *tint,CGRect bounds){
    SEL make=NSSelectorFromString(@"prominentGlassButtonConfiguration");
    Method m=class_getClassMethod(UIButtonConfiguration.class,make);
    if(!wcgReturnsObject(m)||method_getNumberOfArguments(m)!=2)return nil;
    UIButtonConfiguration *style=((id(*)(id,SEL))objc_msgSend)(UIButtonConfiguration.class,make);
    if(![style isKindOfClass:UIButtonConfiguration.class])return nil;
    style.baseBackgroundColor=tint;
    style.cornerStyle=UIButtonConfigurationCornerStyleCapsule;
    style.contentInsets=NSDirectionalEdgeInsetsZero;
    UIButton *b=[UIButton buttonWithConfiguration:style primaryAction:nil];
    b.frame=bounds;b.userInteractionEnabled=NO;b.isAccessibilityElement=NO;b.accessibilityElementsHidden=YES;
    return b;
}
static UIView *callMaterial333(CGRect frame,CGFloat radius,BOOL video){
    UIColor *wash=video?[UIColor colorWithWhite:.04 alpha:.23]:nil;
    UIView *g=wcgUIKitMaterial247(frame,radius,wcgGlassStyle548(video),wash,NO);
    g.userInteractionEnabled=NO;g.isAccessibilityElement=NO;g.accessibilityElementsHidden=YES;
    g.autoresizingMask=UIViewAutoresizingFlexibleWidth|UIViewAutoresizingFlexibleHeight;
    return g;
}
static NSString *const callPop333=@"WCD.call.scale",*const callFade333=@"WCD.call.reveal";
static void callEnd333(WCDCall333 *s){
    s.touch=nil;s.pressed=nil;s.dragged=NO;
    if(s.yes.highlighted)s.yes.highlighted=NO;
    if(s.no.highlighted)s.no.highlighted=NO;
    if(s.hide.highlighted)s.hide.highlighted=NO;
}
static void callRestore333(WCDCall333 *s){
    callEnd333(s);
    [s.host.layer removeAnimationForKey:callPop333];
    [s.host.layer removeAnimationForKey:callFade333];
    for(UIView *v in s.host.subviews)[v.layer removeAnimationForKey:@"WCD.call.depart"];
    [s.bar.layer removeAnimationForKey:callPop333];
    [s.glass removeFromSuperview];[s.yes removeFromSuperview];[s.no removeFromSuperview];[s.hide removeFromSuperview];
    callRevert333(s,YES);
    if(s.mode)restores333++;
    s.glass=nil;s.yes=nil;s.no=nil;s.hide=nil;
    s.face=nil;s.bar=nil;s.answer=nil;s.decline=nil;s.fold=nil;
    s.mode=CallNone333;s.entered=NO;
}
static BOOL callPrepare333(WCDCall333 *s,UIView *face,WCDCallMode333 mode,CGFloat radius,BOOL video){
    if(s.mode&&(s.face!=face||s.mode!=mode||s.video!=video||fabs(s.radius-radius)>.1||
       s.glass.superview!=face))callRestore333(s);
    if(!s.glass){
        UIView *glass=callMaterial333(face.bounds,radius,video&&mode==CallSmall333);
        if(!glass)return NO;
        s.glass=glass;s.face=face;s.mode=mode;s.video=video;s.radius=radius;
        if(mode==CallInvite333){s.portrait=readRatio332();invites333++;}
        if(mode==CallSmall333){minis333++;if(video)videoMinis333++;}
        if(mode==CallResult333)results333++;
        [face insertSubview:glass atIndex:0];
    }else reuses333++;
    if(!CGRectEqualToRect(s.glass.frame,face.bounds))s.glass.frame=face.bounds;
    return YES;
}
// Keep the real button, its hit area, spinner and glyph. Only the coloured
// disk underneath the glyph is replaced, and only after both styles exist.
static UIView *callDisk333(UIView *button){
    UIView *disk=nil;BOOL glyph=NO;
    for(UIView *v in button.subviews)if([v isKindOfClass:UIImageView.class]){
        if(callFull333(v,button))disk=v;
        else if(v.bounds.size.width>=12&&v.bounds.size.width<=button.bounds.size.width*.8)glyph=YES;
    }
    return glyph?disk:nil;
}
static void callUnder333(UIButton *back,UIView *button){
    if(!back)return;
    if(back.superview!=button.superview)[button.superview insertSubview:back belowSubview:button];
    if(!CGRectEqualToRect(back.frame,button.frame))back.frame=button.frame;
}
static BOOL callPair333(CGRect bounds,CGRect avatar,CGFloat rowTop,CGFloat line,CGRect *name,CGRect *type){
    CGFloat x=CGRectGetMaxX(avatar)+12,w=CGRectGetMaxX(bounds)-x-16;
    CGFloat y=CGRectGetMidY(avatar)-line-1;
    if(!isfinite(line)||line<12||w<110||y<CGRectGetMinY(bounds)+8||y+2*line+2>rowTop-4)return NO;
    *name=CGRectMake(x,y,w,line);
    *type=CGRectMake(x,y+line+2,w,line);
    return YES;
}
static BOOL callInvite333(WCDCall333 *s){
    UIView *v=s.host,*plate=callPlate333(v),*avatar=nil,*left=nil,*right=nil;
    UIButton *fold=nil;UILabel *name=nil,*type=nil;UIVisualEffectView *veil=nil;
    if(!plate||!v.clipsToBounds||v.bounds.size.height<100||v.bounds.size.height>210||
       v.bounds.size.width<245||v.subviews.count>24)return NO;
    for(UIView *part in v.subviews){
        if(part==s.glass||part==s.hide||part==s.no||part==s.yes)continue;
        if(callIs333(part,@"MultiTalkHDHeadView"))avatar=part;
        if(callIs333(part,@"VoipDescriptionButton")){
            if(!left)left=part;
            else if(!right)right=part;
            else return NO;
        }
        if([part isKindOfClass:UILabel.class]){
            if(callIs333(part,@"MMUILabel"))name=(id)part;
            if(callIs333(part,@"VoipAutoUpdateLabel"))type=(id)part;
        }
        if([part isKindOfClass:UIButton.class]&&callIs333(part,@"MMUIButton")&&
           part.bounds.size.width>=50&&part.bounds.size.width<v.bounds.size.width*.55&&
           part.bounds.size.height>=28&&part.bounds.size.height<=54)fold=(id)part;
        if([part isKindOfClass:UIVisualEffectView.class]&&callFull333(part,v))veil=(id)part;
    }
    if(!name||!type||!avatar||!left||!right||!fold||!goodRect(avatar.frame)||
       !goodRect(left.frame)||!goodRect(right.frame)||CGRectIntersectsRect(left.frame,right.frame))return NO;
    if(CGRectGetMidX(left.frame)>CGRectGetMidX(right.frame)){UIView *tmp=left;left=right;right=tmp;}
    if(CGRectGetMaxX(fold.frame)>CGRectGetMinX(left.frame))return NO;
    // The captured accept control alone owns the connecting spinner.
    // Follow it on mirrored layouts instead of guessing from the caption.
    for(UIView *part in left.subviews)if(callIs333(part,@"MMUIActivityIndicatorView")){
        UIView *tmp=left;left=right;right=tmp;break;
    }
    BOOL video=veil&&!veil.hidden;
    if(!callPrepare333(s,v,CallInvite333,30,video))return NO;
    callRound333(s,v,s.radius);
    callSet333(s,plate,CallAlpha333,@0);
    // Leave the video stream and its privacy blur behind the glass. Never
    // turn an obscured video preview into an unfiltered frame.
    if(veil&&veil.superview==v&&[v.subviews indexOfObject:s.glass]<[v.subviews indexOfObject:veil])
        [v insertSubview:s.glass aboveSubview:veil];
    if(!veil&&v.subviews.firstObject!=s.glass)[v sendSubviewToBack:s.glass];
    if(s.portrait>0&&!avatar.layer.mask){
        CGFloat r=launchRadius332(avatar.bounds.size,s.portrait);
        if(r>0)callRound333(s,avatar,r);
    }
    callSet333(s,name,CallLabel333,UIColor.labelColor);
    callSet333(s,type,CallLabel333,UIColor.secondaryLabelColor);
    CGRect a,b;
    CGFloat line=ceil(MAX(name.font.lineHeight,type.font.lineHeight));
    if(CGAffineTransformIsIdentity(name.transform)&&CGAffineTransformIsIdentity(type.transform)&&
       callPair333(v.bounds,avatar.frame,MIN(fold.frame.origin.y,MIN(left.frame.origin.y,right.frame.origin.y)),line,&a,&b)){
        callSet333(s,name,CallFrame333,[NSValue valueWithCGRect:a]);
        callSet333(s,type,CallFrame333,[NSValue valueWithCGRect:b]);
    }
    s.fold=fold;s.answer=right;s.decline=left;
    if(!s.hide)s.hide=nativeBacking246(fold.frame,fold.bounds.size.height*.5);
    if(s.hide){
        callUnder333(s.hide,fold);
        callSet333(s,fold,CallFill333,UIColor.clearColor);
        callSet333(s,fold,CallTitle333,UIColor.labelColor);
        callIcon333(s,fold.imageView,UIColor.labelColor);
    }
    UIView *red=callDisk333(left),*green=callDisk333(right);
    if(red&&green){
        if(!s.no)s.no=callAction333(UIColor.systemRedColor,left.frame);
        if(!s.yes)s.yes=callAction333(UIColor.systemGreenColor,right.frame);
        if(s.yes&&s.no){
            callUnder333(s.no,left);callUnder333(s.yes,right);
            callSet333(s,red,CallAlpha333,@0);callSet333(s,green,CallAlpha333,@0);
        }
    }else{
        [s.no removeFromSuperview];[s.yes removeFromSuperview];s.no=nil;s.yes=nil;
    }
    return YES;
}

// The second VoipMinimizeView sits BELOW the clipped face. Never decorate
// that cached copy, the app switcher, or a full-screen video controller.
static BOOL callMiniSize333(CGSize size){
    return size.width>=48&&size.width<=124&&size.height>=48&&size.height<=185&&
        size.height>=size.width*.92&&size.height<=size.width*1.7;
}
static BOOL callSmall333(WCDCall333 *s){
    UIView *v=s.host,*face=nil,*hud=nil,*bar=v.superview;
    if(!callMiniSize333(v.bounds.size)||v.subviews.count>10)return NO;
    for(int k=0;k<6&&bar&&!callIs333(bar,@"MinimizeAbsorbFloatingView");k++)bar=bar.superview;
    if(!callIs333(bar,@"MinimizeAbsorbFloatingView"))return NO;
    for(UIView *p in v.subviews){
        if(!p.clipsToBounds||p.hidden||!callFull333(p,v)||[p isKindOfClass:UIControl.class])continue;
        for(UIView *t in p.subviews)if(callIs333(t,@"VoipMinimizeView")&&callFull333(t,p)){
            face=p;hud=t;break;
        }
        if(face)break;
    }
    if(!face||hud.hidden||hud.subviews.count>12)return NO;
    UIVisualEffectView *blur=nil;UILabel *label=nil,*timer=nil;UIImageView *icon=nil;
    for(UIView *p in hud.subviews){
        if(p==s.glass)continue;
        if([p isKindOfClass:UIVisualEffectView.class]&&callFull333(p,hud))blur=(id)p;
        if([p isKindOfClass:UILabel.class]){
            if(callIs333(p,@"MMTimerLabel"))timer=(id)p;else label=(id)p;
        }
        if([p isKindOfClass:UIImageView.class]&&p.bounds.size.width>=16&&p.bounds.size.width<=40)icon=(id)p;
    }
    if(!timer||(!label&&!icon))return NO;
    BOOL video=v.bounds.size.height>v.bounds.size.width*1.18;
    CGFloat radius=MIN(video?25:22,v.bounds.size.width*.4);
    if(!callPrepare333(s,hud,CallSmall333,radius,video))return NO;
    s.bar=bar;
    callSet333(s,face,CallFill333,UIColor.clearColor);
    callRound333(s,face,radius);
    if(blur&&[hud.subviews indexOfObject:s.glass]<[hud.subviews indexOfObject:blur])
        [hud insertSubview:s.glass aboveSubview:blur];
    // A connected video may remove the waiting veil. Keep live video clear.
    s.glass.hidden=video&&(!timer.hidden||!blur||blur.hidden||blur.alpha<.01);
    static UIColor *green;
    if(!green)green=[UIColor colorWithDynamicProvider:^UIColor *(UITraitCollection *traits){
        return traits.userInterfaceStyle==UIUserInterfaceStyleDark?rgb176(0x35DC8B):rgb176(0x008B50);
    }];
    UIColor *ink=video?UIColor.whiteColor:green;
    callSet333(s,label,CallLabel333,ink);
    if(!timer.hidden)callSet333(s,timer,CallLabel333,ink);
    if(!video)callIcon333(s,icon,ink);
    return YES;
}

// Compact feedback has no dedicated class in the supplied captures. It
// must be a short child of the invitation container, with a real action
// and a confirmed decorative background. No status text is parsed.
static BOOL callCompactSize333(CGSize b,CGFloat width){
    return b.height>=40&&b.height<=82&&b.width>=width*.68&&b.width<=width&&b.width>3*b.height;
}
static BOOL callResult333(WCDCall333 *s){
    UIView *v=s.host,*plate=callPlate333(v);
    if(!callCompactSize333(v.bounds.size,v.window.bounds.size.width)||v.subviews.count>18)return NO;
    UIButton *action=nil;UILabel *label=nil;UIImageView *icon=nil;
    for(UIView *p in v.subviews){
        if(p==s.glass||p==s.yes||p==s.no||p==s.hide||p.hidden)continue;
        if([p isKindOfClass:UIButton.class]&&CGRectGetMidX(p.frame)>v.bounds.size.width*.6)action=(id)p;
        if([p isKindOfClass:UILabel.class])label=(id)p;
        if([p isKindOfClass:UIImageView.class]&&p.bounds.size.width<=36)icon=(id)p;
        if(!plate&&[p isKindOfClass:UIVisualEffectView.class]&&callFull333(p,v)&&
           !((UIVisualEffectView *)p).contentView.subviews.count)plate=p;
    }
    if(!action||!label||(!plate&&!settingsHasFill530(v)&&s.mode!=CallResult333))return NO;
    if(!callPrepare333(s,v,CallResult333,v.bounds.size.height*.5,NO))return NO;
    callSet333(s,plate,CallAlpha333,@0);callSet333(s,v,CallFill333,UIColor.clearColor);
    callRound333(s,v,s.radius);
    callSet333(s,label,CallLabel333,UIColor.labelColor);
    callIcon333(s,icon,UIColor.secondaryLabelColor);
    callSet333(s,action,CallTitle333,UIColor.secondaryLabelColor);
    callIcon333(s,action.imageView,UIColor.secondaryLabelColor);
    return YES;
}

// The invitation lives in VoIPMainWindow, the mini in the app window.
// Store only scene-local geometry between a real tap and the destination.
// A single, empty glass surface can bridge the two clipping hierarchies.
@interface WCDFlight333 : NSObject
@property(nonatomic) CGRect source,sceneBounds;
@property(nonatomic) WCDCallMode333 target;
@property(nonatomic) CFTimeInterval stamp;
@property(nonatomic) CGFloat radius;
@property(nonatomic,weak) UIView *arrival,*departure;
@property(nonatomic,weak) UIView *carrier;
@end
@implementation WCDFlight333 @end
static WCDFlight333 *flight333(UIWindowScene *scene){
    return objc_getAssociatedObject(scene,&flightKey333);
}
static void callCancel333(UIWindowScene *scene){
    WCDFlight333 *f=flight333(scene);
    if(!f)return;
    objc_setAssociatedObject(scene,&flightKey333,nil,OBJC_ASSOCIATION_ASSIGN);
    for(UIView *p in f.departure.subviews)[p.layer removeAnimationForKey:@"WCD.call.depart"];
    [f.carrier removeFromSuperview];
    [f.arrival.layer removeAnimationForKey:callFade333];
}
static BOOL callVisible333(UIView *view){
    UIWindow *window=view.window;
    if(!window||window.hidden||!goodRect(view.bounds))return NO;
    for(UIView *p=view;p&&p!=window;p=p.superview)if(p.hidden||p.alpha<.01)return NO;
    CGRect r=[view convertRect:view.bounds toView:window];
    return goodRect(r)&&CGRectContainsPoint(window.bounds,CGPointMake(CGRectGetMidX(r),CGRectGetMidY(r)));
}
static void callSync333(UIView *v);
static void callArm333(WCDCall333 *s,WCDCallMode333 target){
    UIWindow *w=s.host.window;
    UIWindowScene *scene=w.windowScene;
    if(!scene||!bannerMotion317()||!callVisible333(s.host))return;
    callCancel333(scene);
    WCDFlight333 *f=[WCDFlight333 new];
    CGRect from=[s.host convertRect:s.host.bounds toView:w];
    f.source=[w convertRect:from toCoordinateSpace:scene.coordinateSpace];
    f.sceneBounds=scene.coordinateSpace.bounds;f.target=target;f.stamp=CACurrentMediaTime();f.radius=s.radius;
    f.departure=s.host;
    objc_setAssociatedObject(scene,&flightKey333,f,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    // A reused host may just be unhidden by the original touch handler,
    // without a new layout pass. Reconcile existing hosts once after it.
    __weak UIWindowScene *weakScene=scene;
    dispatch_async(dispatch_get_main_queue(),^{
        UIWindowScene *owner=weakScene;
        if(!owner||flight333(owner)!=f||f.carrier)return;
        for(UIView *v in callHosts333.allObjects)if(v.window.windowScene==owner&&callVisible333(v)){
            callSync333(v);
            if(f.carrier)break;
        }
    });
}
static void callScale333(UIView *v,CGFloat from,CGFloat to,BOOL hold){
    if(!v||!CGAffineTransformIsIdentity(v.transform)||!bannerMotion317())return;
    CASpringAnimation *a=[CASpringAnimation animationWithKeyPath:@"transform.scale"];
    a.additive=NO;a.fromValue=@(from);a.toValue=@(to);a.mass=1;a.stiffness=420;a.damping=33;
    a.duration=MIN(.34,a.settlingDuration);
    if(hold){a.fillMode=kCAFillModeForwards;a.removedOnCompletion=NO;}
    [v.layer addAnimation:a forKey:callPop333];
}
static BOOL callFresh333(CFTimeInterval age,BOOL boundsMatch){
    return boundsMatch&&isfinite(age)&&age>=0&&age<.8;
}
static void callEnter333(WCDCall333 *s){
    UIView *v=s.host;UIWindow *w=v.window;UIWindowScene *scene=w.windowScene;
    if(!scene||!callVisible333(v)||scene.activationState!=UISceneActivationStateForegroundActive)return;
    WCDFlight333 *f=flight333(scene);
    if(f&&!callFresh333(CACurrentMediaTime()-f.stamp,CGRectEqualToRect(scene.coordinateSpace.bounds,f.sceneBounds))){
        callCancel333(scene);f=nil;
    }
    if(!bannerMotion317()){callCancel333(scene);s.entered=YES;return;}
    if(!f||f.target!=s.mode||f.carrier||f.arrival){
        if(!s.entered&&s.mode==CallInvite333&&!v.layer.animationKeys.count)
            callScale333(v,.966,1,NO);
        s.entered=YES;return;
    }
    CGRect start=[w convertRect:f.source fromCoordinateSpace:scene.coordinateSpace];
    CGRect end=[v convertRect:v.bounds toView:w];
    if(!goodRect(start)||!goodRect(end)||!CGRectContainsRect(CGRectInset(w.bounds,-2,-2),end))return;
    UIView *glass=callMaterial333(start,f.radius,NO);
    if(!glass){callCancel333(scene);return;}
    s.entered=YES;
    f.arrival=v;f.carrier=glass;
    UIView *old=f.departure;
    if(old&&old!=v&&callVisible333(old)&&callState333(old).mode==CallInvite333){
        CABasicAnimation *out=[CABasicAnimation animationWithKeyPath:@"opacity"];
        out.toValue=@0;out.duration=.115;out.removedOnCompletion=NO;out.fillMode=kCAFillModeForwards;
        for(UIView *p in old.subviews)if(!p.hidden&&!callFull333(p,old))
            [p.layer addAnimation:out forKey:@"WCD.call.depart"];
    }
    [w addSubview:glass];
    [v.layer removeAnimationForKey:callPop333];
    CFTimeInterval duration=s.mode==CallResult333?.265:.35;
    CAKeyframeAnimation *show=[CAKeyframeAnimation animationWithKeyPath:@"opacity"];
    show.values=@[@0,@0,@(v.layer.opacity)];show.keyTimes=@[@0,@.59,@1];show.duration=duration;
    [v.layer addAnimation:show forKey:callFade333];
    if(s.mode==CallSmall333)flights333++;else if(s.mode==CallResult333)compacts333++;else expands333++;
    __weak UIWindowScene *weakScene=scene;
    // Only our decoration moves. A new tap cancels the previous animation
    // without a completion block being able to remove a newer destination.
    [UIView animateWithDuration:duration delay:0 usingSpringWithDamping:.9 initialSpringVelocity:.12
        options:UIViewAnimationOptionAllowUserInteraction|UIViewAnimationOptionBeginFromCurrentState animations:^{
            glass.frame=end;
            glass.layer.cornerRadius=s.radius;
        } completion:^(__unused BOOL finished){
            UIWindowScene *owner=weakScene;
            if(owner&&flight333(owner)==f)callCancel333(owner);
            else [glass removeFromSuperview];
        }];
    CAKeyframeAnimation *fade=[CAKeyframeAnimation animationWithKeyPath:@"opacity"];
    fade.values=@[@1,@1,@0];fade.keyTimes=@[@0,@.64,@1];fade.duration=duration;
    fade.fillMode=kCAFillModeForwards;fade.removedOnCompletion=NO;
    [glass.layer addAnimation:fade forKey:callFade333];
}

static BOOL callAllowed333(void){
    return On176(G_global_voip)&&supportsGlassOS661()&&!UIAccessibilityIsReduceTransparencyEnabled()&&
        NSProcessInfo.processInfo.thermalState<NSProcessInfoThermalStateCritical;
}
static void callSync333(UIView *v){
    if(!v||!NSThread.isMainThread)return;
    WCDCall333 *s=callState333(v);
    if(s.busy)return;
    UIWindow *w=v.window;
    if(!s){
        if(!w)return;
        s=[WCDCall333 new];s.host=v;
        s.changes=[NSMutableArray arrayWithCapacity:16];
        objc_setAssociatedObject(v,&callKey333,s,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
        [callHosts333 addObject:v];
    }
    s.busy=YES;
    @try{
        BOOL active=w&&!w.hidden&&callAllowed333()&&UIApplication.sharedApplication.applicationState!=UIApplicationStateBackground;
        BOOL mini=callIs333(v,@"VoIPMiniInAppView");
        BOOL invitation=callIs333(w,@"VoIPMainWindow")&&callIs333(v.superview,@"VoIPInvitationBreadthView");
        [UIView performWithoutAnimation:^{
            for(WCDChange333 *entry in s.changes)entry.used=NO;
            BOOL matched=NO;
            if(active&&goodRect(v.bounds)){
                if(mini)matched=callSmall333(s);
                else if(invitation){
                    if(callCompactSize333(v.bounds.size,w.bounds.size.width))matched=callResult333(s);
                    else if(callIs333(v,@"VoIPNewMTInvitationBreadthInviteView"))matched=callInvite333(s);
                }
                if(!matched)misses333++;
            }
            if(matched)callRevert333(s,NO);
            else if(s.mode)callRestore333(s);
        }];
        if(!w){
            [callHosts333 removeObject:v];
            objc_setAssociatedObject(v,&callKey333,nil,OBJC_ASSOCIATION_ASSIGN);
        }else if(s.mode)callEnter333(s);
    }@catch(__unused NSException *e){
        errors333++;
        @try{callCancel333(w.windowScene);callRestore333(s);}@catch(__unused NSException *ignored){}
    }@finally{s.busy=NO;}
}

static void callPanel333(UIView *panel){
    if(!panel.window){
        for(UIView *v in panel.subviews)if(callState333(v)&&!v.window)callSync333(v);
        return;
    }
    if(!callIs333(panel.window,@"VoIPMainWindow")||panel.subviews.count>10)return;
    for(UIView *v in panel.subviews){
        if(callIs333(v,@"VoIP2PInvitationFullScreenView"))continue;
        if(callState333(v)||callIs333(v,@"VoIPNewMTInvitationBreadthInviteView")||
           callCompactSize333(v.bounds.size,panel.window.bounds.size.width))callSync333(v);
    }
}
static void callAfter333(UIView *v){
    if(!NSThread.isMainThread)return;
    @try{
        if(callIs333(v,@"VoIPInvitationBreadthView"))callPanel333(v);
        else if(callIs333(v,@"VoipMinimizeView")){
            UIView *mini=v.superview.superview;
            if(callIs333(mini,@"VoIPMiniInAppView")&&callFull333(v.superview,mini))callSync333(mini);
        }else callSync333(v);
    }@catch(__unused NSException *e){errors333++;}
}
static void voipInstall333(void){
    if(!callHosts333)callHosts333=[NSHashTable weakObjectsHashTable];
    if(callHooks333==8)return;
    static IMP original[4][2];
    NSString *names[]={@"VoIPNewMTInvitationBreadthInviteView",@"VoIPMiniInAppView",
                       @"VoIPInvitationBreadthView",@"VoipMinimizeView"};
    for(unsigned i=0;i<4;i++){
        Class cls=NSClassFromString(names[i]);
        if(!cls||cls==UIView.class||![cls isSubclassOfClass:UIView.class])continue;
        for(unsigned j=0;j<2;j++){
            IMP *imp=&original[i][j];
            if(*imp)continue;
            SEL sel=j?@selector(didMoveToWindow):@selector(layoutSubviews);
            IMP hook=imp_implementationWithBlock(^(UIView *view){
                ((void(*)(UIView *,SEL))*imp)(view,sel);
                if(view.class==cls)callAfter333(view);
            });
            if(!hook)continue;
            if(install(cls,sel,hook,imp))callHooks333++;
            else imp_removeBlock(hook);
        }
    }
}
static void voipPause333(UIWindowScene *scene){
    if(scene)callCancel333(scene);
    else for(UIScene *item in UIApplication.sharedApplication.connectedScenes)
        if([item isKindOfClass:UIWindowScene.class])callCancel333((id)item);
    for(UIView *v in callHosts333.allObjects){
        if(scene&&v.window.windowScene!=scene)continue;
        WCDCall333 *s=callState333(v);
        callEnd333(s);
        [v.layer removeAnimationForKey:callPop333];[v.layer removeAnimationForKey:callFade333];
        [s.bar.layer removeAnimationForKey:callPop333];
    }
}
static void voipRefresh333(UIWindow *window){
    if(callHooks333<8)voipInstall333();
    if(!window&&(!callAllowed333()||!bannerMotion317()))voipPause333(nil);
    if(window.hidden&&flight333(window.windowScene).arrival.window==window)callCancel333(window.windowScene);
    for(UIView *v in callHosts333.allObjects)if(!window||v.window==window)callSync333(v);
    if(callIs333(window,@"VoIPMainWindow")&&!window.hidden){
        UIView *root=window.rootViewController.viewIfLoaded;
        if(root.subviews.count<=16)for(UIView *v in root.subviews)
            if(callIs333(v,@"VoIPInvitationBreadthView"))callPanel333(v);
    }
}
static BOOL callDrag333(CGPoint start,CGPoint point){
    return hypot(start.x-point.x,start.y-point.y)>6;
}
// Observe the existing sendEvent: path. No replacement targets, simulated
// taps or additional gesture recognizers. Record the source before dispatch.
static void voipTouch333(UIWindow *w,UITouch *t){
    if(!callHosts333.count)return;
    if(!t){
        for(UIView *v in callHosts333.allObjects)if(v.window==w){
            WCDCall333 *s=callState333(v);
            [s.bar.layer removeAnimationForKey:callPop333];
            callEnd333(s);
        }
        return;
    }
    for(UIView *v in callHosts333.allObjects){
        if(v.window!=w)continue;
        WCDCall333 *s=callState333(v);
        if(!s.mode||s.mode==CallResult333)continue;
        if(t.phase==UITouchPhaseBegan){
            BOOL small=s.mode==CallSmall333;
            if(!isWithin(t.view,small?s.bar:v)||s.touch||!callVisible333(v))continue;
            if(small&&!CGRectContainsPoint(v.bounds,[t locationInView:v]))continue;
            UIView *button=small?v:isWithin(t.view,s.fold)?s.fold:
                isWithin(t.view,s.decline)?s.decline:isWithin(t.view,s.answer)?s.answer:nil;
            if(!button)continue;
            callCancel333(w.windowScene);
            s.touch=t;s.pressed=button;s.down=[t locationInView:w];
            if(On176(G_global_press)&&bannerMotion317()){
                if(small)callScale333(s.bar,1,1.035,YES);
                else if(button==s.fold)s.hide.highlighted=YES;
                else if(button==s.answer)s.yes.highlighted=YES;
                else s.no.highlighted=YES;
            }
            return;
        }
        if(s.touch!=t)continue;
        UIView *button=s.pressed;
        BOOL small=s.mode==CallSmall333;
        if(small&&callDrag333(s.down,[t locationInView:w])&&!s.dragged){s.dragged=YES;drags333++;}
        BOOL inside=button&&!button.hidden&&CGRectContainsPoint(button.bounds,[t locationInView:button]);
        if(t.phase==UITouchPhaseMoved&&(small||inside))return;
        if(small&&[s.bar.layer animationForKey:callPop333]){
            [s.bar.layer removeAnimationForKey:callPop333];
            callScale333(s.bar,1.035,1,NO);
        }
        if(t.phase==UITouchPhaseEnded&&inside&&!s.dragged){
            if(small)callArm333(s,CallInvite333);
            else if(button==s.fold)callArm333(s,CallSmall333);
            else if(button==s.decline)callArm333(s,CallResult333);
        }
        callEnd333(s);
        return;
    }
}
static void voipReport333(NSMutableString *out){
    unsigned long live=0,buttons=0;
    for(UIView *v in callHosts333){
        WCDCall333 *s=callState333(v);
        if(s.glass.window&&callVisible333(v)){live++;if(s.yes.window&&s.no.window)buttons++;}
    }
    [out appendFormat:@"voip333 hooks=%lu enabled=%d live=%lu actions=%lu invites=%lu minis=%lu videoMinis=%lu results=%lu reuse=%lu restores=%lu fold=%lu expand=%lu compact=%lu drag=%lu miss=%lu errors=%lu\n",
        callHooks333,On176(G_global_voip),live,buttons,invites333,minis333,videoMinis333,results333,
        reuses333,restores333,flights333,expands333,compacts333,drags333,misses333,errors333];
}
