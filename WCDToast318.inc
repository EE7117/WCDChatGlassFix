// WeToast and MMLoadingView share MMToastView. Decorate only the short,
// noninteractive result state. Never initiate, dismiss or time a toast here.
@interface WCDToast318 : UIView
@property(nonatomic,strong) UIView *material;
@property(nonatomic,strong) UILabel *caption;
@property(nonatomic,strong) UIImageView *symbol;
@property(nonatomic) CGFloat radius;
@property(nonatomic) CGRect lastRoom,lastCenter;
@property(nonatomic) UIUserInterfaceLayoutDirection direction;
@property(nonatomic,copy) UIContentSizeCategory typeSize;
@property(nonatomic,weak) UIImage *lastImage;
@end
@implementation WCDToast318
- (instancetype)initWithFrame:(CGRect)frame {
    if((self=[super initWithFrame:frame])){
        self.userInteractionEnabled=NO;
        self.isAccessibilityElement=NO;
        self.accessibilityElementsHidden=YES;
        self.opaque=NO;
        _caption=[UILabel new];
        _caption.numberOfLines=2;
        _caption.textAlignment=NSTextAlignmentCenter;
        _caption.textColor=UIColor.labelColor;
        _symbol=[UIImageView new];
        _symbol.contentMode=UIViewContentModeScaleAspectFit;
        [self addSubview:_symbol];[self addSubview:_caption];
    }
    return self;
}
@end
@interface WCDToastState318 : NSObject
@property(nonatomic,strong) WCDToast318 *pill;
@property(nonatomic,strong) NSMapTable<UIView *,CALayer *> *covers;
@property(nonatomic,strong) UIColor *fill;
@property(nonatomic) BOOL busy,retired,originalOpaque,openedClip;
@end
@implementation WCDToastState318 @end

static IMP toastLayoutIMP318,toastUpdateIMP318,toastMoveIMP318,toastHiddenIMP318,toastAlphaIMP318;
static NSHashTable<UIView *> *toastViews318;
static char toastKey318;
static unsigned long toastMade318,toastReused318,toastChanged318,toastOff318,toastSkip318,
    toastErrors318,toastSwap318,toastNative318,toastUIKit318,toastExits318;
static WCDToastState318 *toastState318(UIView *v){
    return objc_getAssociatedObject(v,&toastKey318);
}
static BOOL toastMotion318(void){
    return !UIAccessibilityIsReduceMotionEnabled()&&!NSProcessInfo.processInfo.lowPowerModeEnabled&&
        NSProcessInfo.processInfo.thermalState<NSProcessInfoThermalStateSerious;
}
static void toastWeather318(WCDToast318 *pill,BOOL attach){
    if(attach){
        if(!wsToastRims318)wsToastRims318=[NSHashTable weakObjectsHashTable];
        [wsToastRims318 addObject:pill];
    }else [wsToastRims318 removeObject:pill];
    if(!wsManager291)return;
    for(WCDSnowOverlay291 *o in wsManager291->_overlays){
        if(!attach){
            for(int k=2;k<WSN_SURFACES;k++)
                if([o faceAt:k].anchor==pill)[o bind:nil slot:k];
        }else if(wsToastWindow318(pill,o.window))o->_nextDiscovery=0;
    }
}
static void toastUncover318(WCDToastState318 *s,UIView *child){
    CALayer *ours=[s.covers objectForKey:child];
    if(ours&&child.layer.mask==ours)child.layer.mask=nil;
    [s.covers removeObjectForKey:child];
}
static void toastRestore318(UIView *v,WCDToastState318 *s){
    if(!s.pill)return;
    toastWeather318(s.pill,NO);
    for(UIView *child in s.covers.keyEnumerator.allObjects)toastUncover318(s,child);
    if(s.openedClip&&!v.clipsToBounds)v.clipsToBounds=YES;
    s.openedClip=NO;
    if(s.fill&&[v.backgroundColor isEqual:UIColor.clearColor]){
        v.backgroundColor=s.fill;
        if(!v.opaque)v.opaque=s.originalOpaque;
    }
    [s.pill removeFromSuperview];s.pill=nil;s.covers=nil;s.fill=nil;s.retired=NO;
    toastOff318++;
}
static BOOL toastVisible318(UIView *v){
    return v&&!v.hidden&&v.alpha>.01;
}
// Only consult view-valued getters on the verified class, with type and
// ancestry checks. A getter may return an unused, detached progress view.
static UIView *toastPart318(UIView *v,NSString *name){
    SEL sel=NSSelectorFromString(name);
    Method m=class_getInstanceMethod(v.class,sel);
    if(!wcgReturnsObject(m)||method_getNumberOfArguments(m)!=2)return nil;
    id part=((id(*)(id,SEL))objc_msgSend)(v,sel);
    return [part isKindOfClass:UIView.class]&&part!=v&&[part isDescendantOfView:v]?part:nil;
}
static BOOL toastPlain318(UIView *node,UIView *pill,UILabel *label,int depth,int *budget){
    if(node==pill||!toastVisible318(node))return YES;
    if(--*budget<0||depth>5||[node isKindOfClass:UIControl.class]||
       [node isKindOfClass:UIScrollView.class]||[node isKindOfClass:UIProgressView.class]||
       [node isKindOfClass:UIActivityIndicatorView.class])return NO;
    if([node isKindOfClass:UILabel.class])return node==label;
    if([node isKindOfClass:UIImageView.class])return ![(UIImageView *)node isAnimating];
    if([node isKindOfClass:UIVisualEffectView.class])node=((UIVisualEffectView *)node).contentView;
    for(UIView *child in node.subviews)if(!toastPlain318(child,pill,label,depth+1,budget))return NO;
    return YES;
}
static UILabel *toastResult318(UIView *v,WCDToastState318 *s){
    if(!goodRect(v.bounds)||v.bounds.size.width<32||v.bounds.size.height<20||
       v.subviews.count>12||v.layer.mask)return nil;
    UILabel *label=(id)toastPart318(v,@"textLabel");
    if(![label isKindOfClass:UILabel.class]||!toastVisible318(label))return nil;
    for(UIView *a=label.superview;a&&a!=v;a=a.superview)
        if(!toastVisible318(a))return nil;
    NSString *text=label.text;
    if(!text.length||text.length>56||[text hasPrefix:@"正在"]||[text hasSuffix:@"中…"]||
       [text hasSuffix:@"中..."]||[text hasSuffix:@"%"]||[text hasPrefix:@"Loading"])return nil;
    if([label.attributedText length]){
        __block BOOL linked=NO;
        [label.attributedText enumerateAttribute:NSLinkAttributeName inRange:NSMakeRange(0,label.attributedText.length)
            options:0 usingBlock:^(id value,NSRange range,BOOL *stop){if(value){linked=YES;*stop=YES;}}];
        if(linked)return nil;
    }
    if(toastVisible318(toastPart318(v,@"customView")))return nil;
    UIView *spinner=toastPart318(v,@"activityIndicatorView");
    UIView *progress=toastPart318(v,@"sightIconView");
    if((toastVisible318(spinner)&&!CGRectIsEmpty(spinner.bounds))||
       (toastVisible318(progress)&&!CGRectIsEmpty(progress.bounds)))return nil;
    int budget=28;
    for(UIView *child in v.subviews){
        if(child==s.pill)continue;
        if(child.layer.mask&&child.layer.mask!=[s.covers objectForKey:child])return nil;
        if(!toastPlain318(child,s.pill,label,0,&budget))return nil;
    }
    return label;
}
// Only assign a success/failure glyph when the result is unambiguous.
// For other wording use the original icon, or just the native text.
static NSInteger toastKind318(NSString *text){
    static NSSet *done,*failed;
    static dispatch_once_t once;
    dispatch_once(&once,^{
        done=[NSSet setWithArray:@[@"已复制",@"已复制到剪贴板",@"链接已复制",@"已复制链接",@"已复制到粘贴板",
            @"已收藏",@"已添加到收藏",@"已保存",@"已保存至相册",@"已保存到相册",@"已保存到系统相册",
            @"已保存到手机相册",@"图片已保存",@"视频已保存",@"图片已保存到相册",@"视频已保存到相册",
            @"图片已保存到手机相册",@"视频已保存到手机相册",@"已添加到表情",@"已添加",@"已转发",@"已发送",
            @"Copied",@"Saved",@"Sent",@"Added to Favorites",@"已複製",@"已儲存"]];
        failed=[NSSet setWithArray:@[@"操作失败",@"复制失败",@"收藏失败",@"保存失败",@"发送失败",@"转发失败",
            @"下载失败",@"添加失败",@"保存图片失败",@"保存视频失败",@"网络错误",@"Failed"]];
    });
    if([failed containsObject:text]||[text hasSuffix:@"失败"])return -1;
    if([done containsObject:text]||([text hasSuffix:@"成功"]&&![text hasSuffix:@"未成功"]&&
       ![text hasSuffix:@"不成功"]))return 1;
    return 0;
}
static void toastScale318(WCDToast318 *pill,BOOL exit,CFTimeInterval duration){
    if(!toastMotion318()||pill.hidden||duration<=0)return;
    CABasicAnimation *a=[CABasicAnimation animationWithKeyPath:@"transform.scale"];
    CALayer *live=pill.layer.presentationLayer;
    a.fromValue=exit?@(live?live.transform.m11:1):@.91;
    a.toValue=exit?@.94:@1;
    a.duration=duration;
    a.timingFunction=[CAMediaTimingFunction functionWithName:exit?kCAMediaTimingFunctionEaseIn:kCAMediaTimingFunctionEaseOut];
    if(exit){a.fillMode=kCAFillModeForwards;a.removedOnCompletion=NO;toastExits318++;}
    [pill.layer addAnimation:a forKey:@"wcgToastScale318"];
}
static BOOL toastArrange318(UIView *v,UILabel *source,WCDToast318 *pill,BOOL changed){
    UIWindow *w=v.window;
    CGRect safe=UIEdgeInsetsInsetRect(w.bounds,w.safeAreaInsets);
    CGRect room=[v convertRect:CGRectInset(safe,14,0) fromView:w];
    if(!goodRect(room))return NO;
    for(UIView *p=v.superview;p&&p!=w;p=p.superview)if(p.clipsToBounds)
        room=CGRectIntersection(room,[v convertRect:p.bounds fromView:p]);
    if(!goodRect(room))return NO;
    UIView *base=toastPart318(v,@"backgroundView");
    CGRect center=base&&goodRect(base.bounds)?[base convertRect:base.bounds toView:v]:v.bounds;
    if(!goodRect(center))return NO;
    CGFloat x=CGRectGetMidX(center),y=CGRectGetMidY(center);
    CGFloat limit=MIN(360,2*MIN(x-CGRectGetMinX(room),CGRectGetMaxX(room)-x));
    UILabel *label=pill.caption;
    NSString *text=source.text;
    UIImageView *icon=(id)toastPart318(v,@"iconView");
    UIImage *original=[icon isKindOfClass:UIImageView.class]&&toastVisible318(icon)?icon.image:nil;
    UIContentSizeCategory size=v.traitCollection.preferredContentSizeCategory;
    UIUserInterfaceLayoutDirection direction=v.effectiveUserInterfaceLayoutDirection;
    if(!changed&&pill.material.superview==pill&&pill.lastImage==original&&pill.direction==direction&&
       CGRectEqualToRect(room,pill.lastRoom)&&CGRectEqualToRect(center,pill.lastCenter)&&
       [pill.typeSize isEqual:size])return YES;
    NSInteger kind=toastKind318(text);
    UIImage *image=kind?[UIImage systemImageNamed:kind>0?@"checkmark.circle.fill":@"exclamationmark.circle.fill"]:nil;
    if(!image)image=original;
    UIFont *font=[[UIFontMetrics metricsForTextStyle:UIFontTextStyleSubheadline]
        scaledFontForFont:[UIFont systemFontOfSize:15.5 weight:UIFontWeightSemibold]
        compatibleWithTraitCollection:v.traitCollection];
    if(font.pointSize>26)return NO;
    CGFloat side=image?ceil(MAX(20,font.pointSize*1.28)):0,gap=image?8:0;
    CGFloat padding=limit<152?12:18,available=floor(limit-2*padding-side-gap);
    if(available<24)return NO;
    CGRect need=[text boundingRectWithSize:CGSizeMake(available,CGFLOAT_MAX)
        options:NSStringDrawingUsesLineFragmentOrigin|NSStringDrawingUsesFontLeading
        attributes:@{NSFontAttributeName:font} context:nil];
    if(ceil(need.size.height)>2*ceil(font.lineHeight)+1||need.size.width>available+.5)return NO;
    CGFloat line=ceil(need.size.height)+1,ink=MIN(available,ceil(need.size.width)+2);
    CGFloat width=MIN(limit,MAX(108,2*padding+ink+side+gap));
    CGFloat height=MAX(46,MAX(line,side)+22);
    if(height>room.size.height||width<height+12)return NO;
    CGRect box=CGRectMake(round(x-width*.5),round(y-height*.5),width,height);
    if(!CGRectContainsRect(CGRectInset(room,-.6,-.6),box))return NO;
    CGFloat r=height*.5;
    if(pill.material.superview!=pill||fabs(pill.radius-r)>.25){
        BOOL factory=NO;
        UIView *glass=wcgSearchStyleSurface573((CGRect){CGPointZero,box.size},r,&factory);
        if(!glass)return NO;
        if(factory)toastNative318++;else toastUIKit318++;
        [pill.material removeFromSuperview];pill.material=glass;pill.radius=r;
        [pill insertSubview:glass atIndex:0];
    }
    if(!CGRectEqualToRect(pill.frame,box))pill.frame=box;
    if(!CGRectEqualToRect(pill.material.frame,pill.bounds))pill.material.frame=pill.bounds;
    CGFloat inset=(width-ink-side-gap)*.5;
    pill.lastRoom=room;pill.lastCenter=center;
    pill.typeSize=size;pill.direction=direction;pill.lastImage=original;
    BOOL rtl=direction==UIUserInterfaceLayoutDirectionRightToLeft;
    if(changed||![font isEqual:label.font])label.font=font;
    if(changed)label.text=text;
    label.frame=CGRectMake(rtl?inset:inset+side+gap,(height-line)*.5,ink,line);
    pill.symbol.image=image;
    pill.symbol.tintColor=kind>0?UIColor.systemGreenColor:(kind<0?UIColor.systemRedColor:UIColor.labelColor);
    pill.symbol.frame=CGRectMake(rtl?width-inset-side:inset,(height-side)*.5,side,side);
    return YES;
}
static void toastApply318(UIView *v,WCDToastState318 *s,BOOL animate){
    BOOL allowed=On176(G_global_toast)&&supportsGlassOS661()&&v.window&&!v.window.hidden&&!v.hidden&&
        !UIAccessibilityIsReduceTransparencyEnabled()&&NSProcessInfo.processInfo.thermalState<NSProcessInfoThermalStateCritical;
    UILabel *label=allowed?toastResult318(v,s):nil;
    if(!label){if(allowed)toastSkip318++;toastRestore318(v,s);return;}
    BOOL fresh=!s.pill,changed=![label.text isEqualToString:s.pill.caption.text];
    if(!changed&&s.retired)return;
    if(s.pill&&s.pill.superview!=v){
        toastRestore318(v,s);
        fresh=YES;changed=YES;
    }
    WCDToast318 *pill=s.pill?:[[WCDToast318 alloc] initWithFrame:CGRectZero];
    if(!toastArrange318(v,label,pill,changed)){
        toastSkip318++;toastRestore318(v,s);return;
    }
    if(fresh){
        s.pill=pill;s.covers=[NSMapTable weakToStrongObjectsMapTable];
        [v addSubview:pill];toastMade318++;
    }else if(changed)toastChanged318++;
    else toastReused318++;
    if(v.clipsToBounds&&!CGRectContainsRect(v.bounds,pill.frame)){
        s.openedClip=YES;v.clipsToBounds=NO;
    }
    // Hide original pixels only. Leave original accessibility elements,
    // layout, alpha, hit testing, target/actions and completion blocks intact.
    for(UIView *old in s.covers.keyEnumerator.allObjects)
        if(old.superview!=v)toastUncover318(s,old);
    for(UIView *child in v.subviews){
        if(child==pill||child.layer.mask)continue;
        CALayer *empty=[CALayer layer];
        [s.covers setObject:empty forKey:child];child.layer.mask=empty;
    }
    if(v.backgroundColor&&CGColorGetAlpha(v.backgroundColor.CGColor)>0){
        s.fill=v.backgroundColor;s.originalOpaque=v.opaque;
        v.backgroundColor=UIColor.clearColor;v.opaque=NO;
    }
    if(v.alpha<=.01)return;
    BOOL entering=fresh||s.retired||![wsToastRims318 containsObject:pill];
    if(entering||changed){
        s.retired=NO;pill.hidden=NO;
        if(!fresh&&changed)toastWeather318(pill,NO);
        // Retire only an older, overlapping result in the very same host.
        // Its late layout/removal must never bring back a second capsule.
        CGRect box=[pill convertRect:pill.bounds toView:v.window];
        for(UIView *peer in toastViews318){
            if(peer==v||peer.window!=v.window||peer.superview!=v.superview)continue;
            WCDToastState318 *older=toastState318(peer);
            WCDToast318 *p=older.pill;
            if(!p||p.hidden||!CGRectIntersectsRect(box,[p convertRect:p.bounds toView:v.window]))continue;
            p.hidden=YES;older.retired=YES;toastWeather318(p,NO);toastSwap318++;
        }
        toastWeather318(pill,YES);
        if(animate&&toastMotion318()){
            if(entering)toastScale318(pill,NO,.19);
            else{
                CABasicAnimation *fade=[CABasicAnimation animationWithKeyPath:@"opacity"];
                fade.fromValue=@.34;fade.toValue=@1;fade.duration=.14;
                [pill.caption.layer addAnimation:fade forKey:@"wcgToastText318"];
                [pill.symbol.layer addAnimation:fade forKey:@"wcgToastIcon318"];
            }
        }
    }
}
static void toastSync318(UIView *v,BOOL animate){
    if(!NSThread.isMainThread)return;
    WCDToastState318 *s=toastState318(v);
    if(s.busy)return;
    if(!s){
        if(!v.window)return;
        s=[WCDToastState318 new];
        objc_setAssociatedObject(v,&toastKey318,s,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
        if(!toastViews318)toastViews318=[NSHashTable weakObjectsHashTable];
        [toastViews318 addObject:v];
    }
    s.busy=YES;
    [CATransaction begin];[CATransaction setDisableActions:YES];
    @try{
        [UIView performWithoutAnimation:^{toastApply318(v,s,animate);}];
        if(!v.window){
            [toastViews318 removeObject:v];
            objc_setAssociatedObject(v,&toastKey318,nil,OBJC_ASSOCIATION_ASSIGN);
        }
    }@catch(__unused NSException *error){
        toastErrors318++;
        @try{toastRestore318(v,s);}@catch(__unused NSException *ignored){}
    }@finally{[CATransaction commit];s.busy=NO;}
}
static void toastLayout318(UIView *v,SEL cmd){
    ((void(*)(id,SEL))toastLayoutIMP318)(v,cmd);toastSync318(v,YES);
}
static void toastUpdate318(UIView *v,SEL cmd){
    ((void(*)(id,SEL))toastUpdateIMP318)(v,cmd);toastSync318(v,YES);
}
static void toastMove318(UIView *v,SEL cmd){
    ((void(*)(id,SEL))toastMoveIMP318)(v,cmd);toastSync318(v,YES);
}
static void toastHidden318(UIView *v,SEL cmd,BOOL hidden){
    ((void(*)(id,SEL,BOOL))toastHiddenIMP318)(v,cmd,hidden);toastSync318(v,YES);
}
static void toastAlpha318(UIView *v,SEL cmd,CGFloat alpha){
    CGFloat prior=v.alpha;
    ((void(*)(id,SEL,CGFloat))toastAlphaIMP318)(v,cmd,alpha);
    if(!NSThread.isMainThread||!v.window)return;
    @try{
        WCDToastState318 *s=toastState318(v);
        if(prior>.01&&alpha<=.01&&s.pill){
            toastWeather318(s.pill,NO);
            toastScale318(s.pill,YES,MIN(.17,UIView.inheritedAnimationDuration));
        }
        else if(prior<=.01&&alpha>.01){
            [s.pill.layer removeAnimationForKey:@"wcgToastScale318"];
            toastSync318(v,YES);
        }
    }@catch(__unused NSException *error){toastErrors318++;}
}
static void toastInstall318(void){
    if(toastLayoutIMP318&&toastMoveIMP318)return;
    Class cls=NSClassFromString(@"MMToastView");
    if(![cls isSubclassOfClass:UIView.class]||cls==UIView.class)return;
    Method label=class_getInstanceMethod(cls,NSSelectorFromString(@"textLabel"));
    if(!wcgReturnsObject(label)||method_getNumberOfArguments(label)!=2)return;
    install(cls,@selector(layoutSubviews),(IMP)toastLayout318,&toastLayoutIMP318);
    install(cls,@selector(didMoveToWindow),(IMP)toastMove318,&toastMoveIMP318);
    install(cls,NSSelectorFromString(@"updateLayout"),(IMP)toastUpdate318,&toastUpdateIMP318);
    badgeInstallLife(cls,@selector(setHidden:),(IMP)toastHidden318,&toastHiddenIMP318);
    SEL a=@selector(setAlpha:);
    Method m=class_getInstanceMethod(cls,a);
    char ret[16]={0};
    if(m&&!toastAlphaIMP318&&method_getNumberOfArguments(m)==3&&wcgArg(m,2,"d")){
        method_getReturnType(m,ret,sizeof(ret));
        if(strcmp(ret,"v"))return;
        toastAlphaIMP318=method_getImplementation(m);
        if(!class_addMethod(cls,a,(IMP)toastAlpha318,method_getTypeEncoding(m)))method_setImplementation(m,(IMP)toastAlpha318);
    }
}
static void toastRefresh318(UIWindow *window){
    if(!toastLayoutIMP318)toastInstall318();
    for(UIView *v in toastViews318.allObjects)
        if(!window||v.window==window)toastSync318(v,NO);
}
static void toastReport318(NSMutableString *out){
    NSUInteger live=0;
    for(UIView *v in toastViews318)if(toastState318(v).pill.window&&!toastState318(v).retired)live++;
    [out appendFormat:@"toast318 hooks=%d enabled=%d live=%lu mount=%lu factory=%lu uikit=%lu reuse=%lu change=%lu exit=%lu swap=%lu restore=%lu skip=%lu errors=%lu\n",
        !!toastLayoutIMP318+!!toastUpdateIMP318+!!toastMoveIMP318+!!toastHiddenIMP318+!!toastAlphaIMP318,
        On176(G_global_toast),(unsigned long)live,toastMade318,toastNative318,toastUIKit318,toastReused318,
        toastChanged318,toastExits318,toastSwap318,toastOff318,toastSkip318,toastErrors318];
}
