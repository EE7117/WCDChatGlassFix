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
@property(nonatomic,weak) UIView *plate320;
@property(nonatomic,strong) UIColor *plateColor320;
@property(nonatomic) BOOL plateOpaque320;
@property(nonatomic) BOOL busy,retired,originalOpaque,openedClip,queued319;
@end
@implementation WCDToastState318 @end

static void snackInstall319(void);
static void snackRefresh319(UIWindow *window);
static unsigned long toastBox319,toastText319,toastBusy319,toastForeign319,toastContent319,
    toastFit319,toastFallback319,toastNoGlass319,toastRetry319,toastRecovered319;
static int toastWidth319,toastHeight319;
static unsigned long toastPlates320,toastClears320,toastRepaints320,toastRestores320,toastChecks320;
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
// A saved image has a solid, empty sibling behind the icon and caption.
// WeChat can assign its rounded CAShapeLayer *after* layout. Leave that
// mask alone: changing the fill works in either order.
static UIView *toastPlate320(UIView *v,UIView *base){
    UIView *plate=base?:v.subviews.firstObject;
    if(plate.superview!=v||plate.class!=UIView.class||plate.subviews.count||
       plate.gestureRecognizers.count||plate.isAccessibilityElement||plate.layer.contents)return nil;
    if(!base&&!plate.clipsToBounds)return nil;
    CGRect r=plate.frame,b=v.bounds;
    if(!goodRect(r)||fabs(r.origin.x-b.origin.x)>.75||fabs(r.origin.y-b.origin.y)>.75||
       fabs(r.size.width-b.size.width)>.75||fabs(r.size.height-b.size.height)>.75)return nil;
    return plate;
}
static void toastRestorePlate320(WCDToastState318 *s){
    UIView *plate=s.plate320;
    if(plate&&s.plateColor320&&[plate.backgroundColor isEqual:UIColor.clearColor]){
        plate.backgroundColor=s.plateColor320;
        if(!plate.opaque)plate.opaque=s.plateOpaque320;
        toastRestores320++;
    }
    s.plate320=nil;s.plateColor320=nil;s.plateOpaque320=NO;
}
static void toastPaintPlate320(WCDToastState318 *s,UIView *plate){
    if(s.plate320!=plate){
        toastRestorePlate320(s);
        s.plate320=plate;
        if(plate)toastPlates320++;
    }
    if(!plate)return;
    UIColor *color=plate.backgroundColor;
    if(color&&CGColorGetAlpha(color.CGColor)>.001){
        if(s.plateColor320)toastRepaints320++;
        else s.plateOpaque320=plate.opaque;
        s.plateColor320=color;
        plate.backgroundColor=UIColor.clearColor;
        toastClears320++;
    }
    if(s.plateColor320&&plate.opaque)plate.opaque=NO;
}
static void toastRestore318(UIView *v,WCDToastState318 *s){
    if(!s.pill)return;
    toastWeather318(s.pill,NO);
    toastRestorePlate320(s);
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
// Result and loading share a host. Some builds keep a stopped indicator
// and a multi-line caption attached while the completion glyph animates.
static BOOL toastActive319(UIView *indicator){
    if(!toastVisible318(indicator)||CGRectIsEmpty(indicator.bounds))return NO;
    SEL sel=@selector(isAnimating);
    Method m=class_getInstanceMethod(indicator.class,sel);
    if(!m||method_getNumberOfArguments(m)!=2)return YES;
    char ret[8]={0};method_getReturnType(m,ret,sizeof(ret));
    if(strcmp(ret,"B")&&strcmp(ret,"c"))return YES;
    return ((BOOL(*)(id,SEL))objc_msgSend)(indicator,sel);
}
static NSString *toastString319(id value){
    if([value isKindOfClass:NSAttributedString.class])value=[value string];
    if(![value isKindOfClass:NSString.class]||![value length]||[value length]>64)return nil;
    return [value stringByTrimmingCharactersInSet:NSCharacterSet.whitespaceAndNewlineCharacterSet];
}
static NSString *toastProperty319(UIView *host,NSString *name){
    SEL sel=NSSelectorFromString(name);
    Method m=class_getInstanceMethod(host.class,sel);
    if(!wcgReturnsObject(m)||method_getNumberOfArguments(m)!=2)return nil;
    return toastString319(((id(*)(id,SEL))objc_msgSend)(host,sel));
}
static NSString *toastCaption319(UIView *view){
    if(![view isKindOfClass:UILabel.class])return nil;
    UILabel *l=(UILabel *)view;
    return toastString319(l.attributedText)?:toastString319(l.text);
}
// MultiLineTextView can wrap a single UILabel. Read only this verified
// presentation subtree and reject multiple, conflicting visible texts.
static NSString *toastSingle319(UIView *node,NSUInteger depth,int *budget){
    if(!toastVisible318(node)||depth>4||--*budget<0)return nil;
    if([node isKindOfClass:UILabel.class])return toastCaption319(node);
    if([node isKindOfClass:UIControl.class]||[node isKindOfClass:UIScrollView.class])return nil;
    NSString *found=nil;
    for(UIView *child in node.subviews){
        if(*budget<=0)return nil;
        NSString *line=toastSingle319(child,depth+1,budget);
        if(!line.length)continue;
        if(found&&![line isEqual:found])return nil;
        found=line;
    }
    return found;
}
static BOOL toastLinks319(UILabel *label){
    NSAttributedString *a=label.attributedText;
    if(!a.length)return NO;
    __block BOOL linked=NO;
    [a enumerateAttribute:NSLinkAttributeName inRange:NSMakeRange(0,a.length) options:0
        usingBlock:^(id value,NSRange range,BOOL *stop){if(value){linked=YES;*stop=YES;}}];
    return linked;
}
static NSInteger toastKind318(NSString *text);
static BOOL toastPlain318(UIView *node,UIView *pill,NSString *text,BOOL result,int depth,int *budget){
    if(node==pill||!toastVisible318(node))return YES;
    if(--*budget<0||depth>6||[node isKindOfClass:UIControl.class]||
       [node isKindOfClass:UIScrollView.class]||[node isKindOfClass:UIProgressView.class])return NO;
    if([node isKindOfClass:UIActivityIndicatorView.class])return result&&!toastActive319(node);
    if([node isKindOfClass:UILabel.class]){
        NSString *other=toastCaption319(node);
        return (!other.length||[other isEqualToString:text])&&!toastLinks319((UILabel *)node);
    }
    if([node isKindOfClass:UIImageView.class])return result||![(UIImageView *)node isAnimating];
    if([node isKindOfClass:UIVisualEffectView.class])node=((UIVisualEffectView *)node).contentView;
    for(UIView *child in node.subviews)if(!toastPlain318(child,pill,text,result,depth+1,budget))return NO;
    return YES;
}
static NSString *toastResult318(UIView *v,WCDToastState318 *s,UIView **plateOut){
    if(v.subviews.count>20){toastContent319++;return nil;}
    UIView *base=toastPart318(v,@"backgroundView");
    CGRect bounds=goodRect(base.bounds)?base.bounds:v.bounds;
    if(!goodRect(bounds)||bounds.size.width<32||bounds.size.height<20){toastBox319++;return nil;}
    toastWidth319=(int)MIN(9999,round(bounds.size.width));
    toastHeight319=(int)MIN(9999,round(bounds.size.height));
    UIView *label=toastPart318(v,@"textLabel");
    UIView *custom=toastPart318(v,@"customView");
    int lookup=18;
    NSString *text=toastSingle319(label,0,&lookup);
    NSString *other=toastSingle319(custom,0,&lookup);
    if(!text.length)text=other;
    if(!text.length){
        NSString *value=toastProperty319(v,@"text")?:toastProperty319(v,@"attributedString");
        if(value.length&&toastKind318(value)){
            text=value;toastFallback319++;
        }
    }
    if(!text.length){
        int scan=22;
        for(UIView *child in v.subviews){
            if(child==s.pill||scan<=0)continue;
            NSString *line=toastSingle319(child,0,&scan);
            if(line.length&&toastKind318(line)){text=line;toastFallback319++;break;}
        }
    }
    if(!text.length||text.length>56){toastText319++;return nil;}
    BOOL result=toastKind318(text)!=0;
    if([text hasPrefix:@"正在"]||[text hasSuffix:@"中…"]||[text hasSuffix:@"中..."]||
       [text hasSuffix:@"%"]||[text hasPrefix:@"Loading"]){toastBusy319++;return nil;}
    UIView *spinner=toastPart318(v,@"activityIndicatorView");
    UIView *progress=toastPart318(v,@"sightIconView");
    if(toastActive319(spinner)||(toastVisible318(progress)&&!CGRectIsEmpty(progress.bounds)&&
        (!result||[progress isKindOfClass:UIProgressView.class]))){toastBusy319++;return nil;}
    // A display-only custom caption is permitted only for an explicit result.
    if(toastVisible318(custom)&&!CGRectIsEmpty(custom.bounds)&&(!result||(![other isEqual:text]&&
       ![toastProperty319(custom,@"text") isEqual:text]&&
       ![toastProperty319(custom,@"attributedText") isEqual:text]))){
        toastContent319++;return nil;
    }
    if(!result){
        if(!toastVisible318(label)||v.layer.mask){toastForeign319++;return nil;}
        for(UIView *a=label.superview;a&&a!=v;a=a.superview)
            if(!toastVisible318(a)){toastContent319++;return nil;}
    }
    UIView *plate=toastPlate320(v,base);
    int budget=48;
    for(UIView *child in v.subviews){
        if(child==s.pill)continue;
        if(child.layer.mask&&child.layer.mask!=[s.covers objectForKey:child]&&
           !(child==plate&&[child.layer.mask isKindOfClass:CAShapeLayer.class])){
            toastForeign319++;return nil;
        }
        if(!toastPlain318(child,s.pill,text,result,0,&budget)){toastContent319++;return nil;}
    }
    *plateOut=plate;
    return text;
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
            @"图片已保存到手机相册",@"视频已保存到手机相册",@"已添加表情",@"已添加到表情",@"已添加",@"已转发",@"已发送",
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
static BOOL toastArrange318(UIView *v,NSString *text,WCDToast318 *pill,BOOL changed){
    UIWindow *w=v.window;
    CGRect safe=UIEdgeInsetsInsetRect(w.bounds,w.safeAreaInsets);
    CGRect room=[v convertRect:CGRectInset(safe,14,0) fromView:w];
    // Keep pre-existing rounded host masks. Fit within them rather than
    // rejecting every masked result or changing the native clipping path.
    if(v.layer.mask)room=CGRectIntersection(room,v.bounds);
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
    CGFloat padding=limit<152?10:18,available=floor(limit-2*padding-side-gap);
    if(limit<190&&font.pointSize<=16&&text.length<=10&&available>0){
        CGFloat fit=[text sizeWithAttributes:@{NSFontAttributeName:font}].width;
        CGFloat smaller=floor(font.pointSize*(available-2)/MAX(1,fit)*2)*.5;
        if(smaller>=13&&smaller<font.pointSize)font=[font fontWithSize:smaller];
    }
    if(available<24)return NO;
    CGRect need=[text boundingRectWithSize:CGSizeMake(available,CGFLOAT_MAX)
        options:NSStringDrawingUsesLineFragmentOrigin|NSStringDrawingUsesFontLeading
        attributes:@{NSFontAttributeName:font} context:nil];
    if(ceil(need.size.height)>2*ceil(font.lineHeight)+1||need.size.width>available+.5)return NO;
    CGFloat line=ceil(need.size.height)+1,ink=MIN(available,ceil(need.size.width)+2);
    CGFloat width=MIN(limit,MAX(108,2*padding+ink+side+gap));
    CGFloat height=MIN(MAX(46,MAX(line,side)+22),floor(room.size.height));
    if(height<MAX(line,side)+10)return NO;
    if(height>room.size.height||width<height+12)return NO;
    CGRect box=CGRectMake(round(x-width*.5),round(y-height*.5),width,height);
    if(!CGRectContainsRect(CGRectInset(room,-.6,-.6),box))return NO;
    CGFloat r=height*.5;
    if(pill.material.superview!=pill||fabs(pill.radius-r)>.25){
        BOOL factory=NO;
        UIView *glass=wcgSearchStyleSurface573((CGRect){CGPointZero,box.size},r,&factory);
        if(!glass){toastNoGlass319++;return NO;}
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
static void toastSync318(UIView *v,BOOL animate);
static void toastApply318(UIView *v,WCDToastState318 *s,BOOL animate){
    BOOL allowed=On176(G_global_toast)&&supportsGlassOS661()&&v.window&&!v.window.hidden&&!v.hidden&&
        !UIAccessibilityIsReduceTransparencyEnabled()&&NSProcessInfo.processInfo.thermalState<NSProcessInfoThermalStateCritical;
    UIView *plate=nil;
    NSString *text=allowed?toastResult318(v,s,&plate):nil;
    if(!text){if(allowed)toastSkip318++;toastRestore318(v,s);return;}
    BOOL fresh=!s.pill,changed=![text isEqualToString:s.pill.caption.text];
    if(!changed&&s.retired)return;
    if(s.pill&&s.pill.superview!=v){
        toastRestore318(v,s);
        fresh=YES;changed=YES;
    }
    WCDToast318 *pill=s.pill?:[[WCDToast318 alloc] initWithFrame:CGRectZero];
    if(!toastArrange318(v,text,pill,changed)){
        toastFit319++;toastSkip318++;toastRestore318(v,s);return;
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
        if(old.superview!=v||old==plate)toastUncover318(s,old);
    toastPaintPlate320(s,plate);
    for(UIView *child in v.subviews){
        if(child==pill||child==plate||child.layer.mask)continue;
        CALayer *empty=[CALayer layer];
        [s.covers setObject:empty forKey:child];child.layer.mask=empty;
    }
    if(v.backgroundColor&&CGColorGetAlpha(v.backgroundColor.CGColor)>0){
        s.fill=v.backgroundColor;s.originalOpaque=v.opaque;
        v.backgroundColor=UIColor.clearColor;v.opaque=NO;
    }
    // One bounded check for fills assigned by the presenter after updateFrame.
    // Never carry the check over to a new result, reused host or loading state.
    if(fresh&&toastKind318(text)){
        __weak UIView *weak=v;
        __weak WCDToast318 *token=pill;
        dispatch_async(dispatch_get_main_queue(),^{
            UIView *host=weak;
            WCDToast318 *live=token;
            if(!host||!live||live.superview!=host||!host.window||host.hidden||live.hidden||
               toastState318(host).pill!=live||![live.caption.text isEqual:text])return;
            toastChecks320++;
            toastSync318(host,NO);
        });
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
// Some result hosts attach with zero bounds, then finish their label and
// frame in updateFrame. Recheck once for the same attachment, never poll.
static IMP toastFrameIMP319;
static void toastReady319(UIView *v){
    toastSync318(v,YES);
    if(!NSThread.isMainThread)return;
    WCDToastState318 *s=toastState318(v);
    if(!s||s.busy||s.pill||s.queued319||!v.window||v.hidden||!On176(G_global_toast))return;
    s.queued319=YES;
    __weak UIView *weak=v;
    __weak WCDToastState318 *key=s;
    dispatch_async(dispatch_get_main_queue(),^{
        UIView *host=weak;
        WCDToastState318 *current=key;
        if(!current||!host||toastState318(host)!=current)return;
        if(current.pill||!host.window||host.hidden||!On176(G_global_toast))return;
        toastRetry319++;toastSync318(host,YES);
        if(current.pill)toastRecovered319++;
    });
}
static void toastFrame319(UIView *v,SEL cmd){
    ((void(*)(id,SEL))toastFrameIMP319)(v,cmd);toastReady319(v);
}
static void toastLayout318(UIView *v,SEL cmd){
    ((void(*)(id,SEL))toastLayoutIMP318)(v,cmd);toastSync318(v,YES);
}
static void toastUpdate318(UIView *v,SEL cmd){
    ((void(*)(id,SEL))toastUpdateIMP318)(v,cmd);toastReady319(v);
}
static void toastMove318(UIView *v,SEL cmd){
    ((void(*)(id,SEL))toastMoveIMP318)(v,cmd);toastReady319(v);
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
    snackInstall319();
    if(toastLayoutIMP318&&toastMoveIMP318)return;
    Class cls=NSClassFromString(@"MMToastView");
    if(![cls isSubclassOfClass:UIView.class]||cls==UIView.class)return;
    Method label=class_getInstanceMethod(cls,NSSelectorFromString(@"textLabel"));
    if(!wcgReturnsObject(label)||method_getNumberOfArguments(label)!=2)return;
    install(cls,@selector(layoutSubviews),(IMP)toastLayout318,&toastLayoutIMP318);
    install(cls,@selector(didMoveToWindow),(IMP)toastMove318,&toastMoveIMP318);
    install(cls,NSSelectorFromString(@"updateFrame"),(IMP)toastFrame319,&toastFrameIMP319);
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
    snackRefresh319(window);
    for(UIView *v in toastViews318.allObjects)
        if(!window||v.window==window)toastSync318(v,NO);
}
#import "WCDSnack319.inc"
static void toastReport318(NSMutableString *out){
    NSUInteger live=0;
    for(UIView *v in toastViews318)if(toastState318(v).pill.window&&!toastState318(v).retired)live++;
    [out appendFormat:@"toast318 hooks=%d enabled=%d live=%lu mount=%lu factory=%lu uikit=%lu reuse=%lu change=%lu exit=%lu swap=%lu restore=%lu skip=%lu errors=%lu\n",
        !!toastLayoutIMP318+!!toastUpdateIMP318+!!toastMoveIMP318+!!toastHiddenIMP318+!!toastAlphaIMP318,
        On176(G_global_toast),(unsigned long)live,toastMade318,toastNative318,toastUIKit318,toastReused318,
        toastChanged318,toastExits318,toastSwap318,toastOff318,toastSkip318,toastErrors318];
    snackReport319(out);
    [out appendFormat:@"toast320 plates=%lu clear=%lu repaint=%lu restore=%lu check=%lu\n",
        toastPlates320,toastClears320,toastRepaints320,toastRestores320,toastChecks320];
}
