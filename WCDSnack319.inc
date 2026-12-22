// The chat favourite result has a separate action region. Keep the actual
// label, image, control, recognizers, frame and accessibility tree in place.
@interface WCDSnackInk319 : NSObject
@property(nonatomic,weak) UIView *node;
@property(nonatomic,strong) UIColor *oldInk,*appliedInk,*fill;
@property(nonatomic,strong) UIImage *oldIcon,*appliedIcon;
@property(nonatomic) BOOL opaque;
@end
@implementation WCDSnackInk319 @end
@interface WCDSnackState319 : NSObject
@property(nonatomic,strong) WCDToast318 *pill;
@property(nonatomic,strong) NSMapTable<UIView *,WCDSnackInk319 *> *parts;
@property(nonatomic) BOOL busy,queued,adding322,checked322;
@end
@implementation WCDSnackState319 @end

static char snackKey319;
static unsigned long snackAdds322,snackTransitions322;
static IMP snackLayoutIMP319,snackMoveIMP319,snackApplyIMP319,snackUpdateIMP319,snackHiddenIMP319;
static NSHashTable<UIView *> *snackViews319;
static unsigned long snackSeen319,snackMade319,snackReuse319,snackRestored319,snackAction319,
    snackBox319,snackWait319,snackOther319,snackLoading319,snackErrors319;
static WCDSnackState319 *snackState319(UIView *v){
    return objc_getAssociatedObject(v,&snackKey319);
}
static WCDSnackInk319 *snackPart319(WCDSnackState319 *s,UIView *node){
    WCDSnackInk319 *ink=[s.parts objectForKey:node];
    if(!ink){
        ink=[WCDSnackInk319 new];ink.node=node;
        [s.parts setObject:ink forKey:node];
    }
    return ink;
}
static void snackRevert319(WCDSnackInk319 *ink){
    UIView *node=ink.node;
    if(ink.fill&&[node.backgroundColor isEqual:UIColor.clearColor]){
        node.backgroundColor=ink.fill;
        if(!node.opaque)node.opaque=ink.opaque;
    }
    if([node isKindOfClass:UIActivityIndicatorView.class]){
        UIActivityIndicatorView *spinner=(id)node;
        if(ink.appliedInk&&[spinner.color isEqual:ink.appliedInk])spinner.color=ink.oldInk;
    }else if([node isKindOfClass:UILabel.class]){
        UILabel *label=(id)node;
        if(ink.appliedInk&&[label.textColor isEqual:ink.appliedInk])label.textColor=ink.oldInk;
    }else if([node isKindOfClass:UIImageView.class]){
        UIImageView *icon=(id)node;
        if(ink.appliedIcon&&icon.image==ink.appliedIcon)icon.image=ink.oldIcon;
        if(ink.appliedInk&&[icon.tintColor isEqual:ink.appliedInk])icon.tintColor=ink.oldInk;
    }
}
static void snackRestore319(WCDSnackState319 *s){
    if(!s.pill)return;
    toastWeather318(s.pill,NO);
    [s.pill removeFromSuperview];
    for(WCDSnackInk319 *ink in s.parts.objectEnumerator.allObjects)snackRevert319(ink);
    s.parts=nil;s.pill=nil;s.adding322=NO;s.checked322=NO;snackRestored319++;
}
static void snackClear319(WCDSnackState319 *s,UIView *node){
    UIColor *color=node.backgroundColor;
    if(!color||CGColorGetAlpha(color.CGColor)<.01)return;
    WCDSnackInk319 *ink=snackPart319(s,node);
    if(!ink.fill)ink.opaque=node.opaque;
    ink.fill=color;
    node.backgroundColor=UIColor.clearColor;node.opaque=NO;
}
static void snackLabel319(WCDSnackState319 *s,UIView *node,UIColor *color){
    if(![node isKindOfClass:UILabel.class])return;
    UILabel *label=(id)node;
    WCDSnackInk319 *ink=snackPart319(s,node);
    if(![label.textColor isEqual:ink.appliedInk])ink.oldInk=label.textColor;
    if(![label.textColor isEqual:color])label.textColor=color;
    ink.appliedInk=color;
}
static void snackImage319(WCDSnackState319 *s,UIView *node,UIColor *color,NSString *symbol){
    if(![node isKindOfClass:UIImageView.class]||!toastVisible318(node))return;
    UIImageView *icon=(id)node;
    if(!icon.image||icon.isAnimating)return;
    WCDSnackInk319 *ink=snackPart319(s,node);
    if(icon.image!=ink.appliedIcon||![ink.appliedInk isEqual:color]){
        if(icon.image!=ink.appliedIcon)ink.oldIcon=icon.image;
        UIImage *image=symbol?[UIImage systemImageNamed:symbol]:nil;
        ink.appliedIcon=[(image?:ink.oldIcon) imageWithRenderingMode:UIImageRenderingModeAlwaysTemplate];
        icon.image=ink.appliedIcon;
    }
    if(![icon.tintColor isEqual:ink.appliedInk])ink.oldInk=icon.tintColor;
    if(![icon.tintColor isEqual:color])icon.tintColor=color;
    ink.appliedInk=color;
}
// Loading, completion and a possible retry use the same native bar. Never
// synthesize a result or drive the lifetime of the app's activity indicator.
static BOOL snackAdding322(NSString *text){
    return [text isEqualToString:@"正在添加"]||[text isEqualToString:@"正在添加表情"];
}
static void snackSpinner322(WCDSnackState319 *s,UIView *indicator){
    if(![indicator isKindOfClass:UIActivityIndicatorView.class])return;
    UIActivityIndicatorView *spinner=(id)indicator;
    WCDSnackInk319 *ink=snackPart319(s,indicator);
    if(!ink.appliedInk||![spinner.color isEqual:ink.appliedInk])ink.oldInk=spinner.color;
    ink.appliedInk=UIColor.secondaryLabelColor;
    if(![spinner.color isEqual:ink.appliedInk])spinner.color=ink.appliedInk;
}
static void snackSync319(UIView *v,BOOL animate);
static void snackPaint319(UIView *v,WCDSnackState319 *s,BOOL animate){
    if(!On176(G_global_toast)||!supportsGlassOS661()||!v.window||v.window.hidden||v.hidden||
       UIAccessibilityIsReduceTransparencyEnabled()||NSProcessInfo.processInfo.thermalState>=NSProcessInfoThermalStateCritical){
        snackRestore319(s);return;
    }
    CGFloat width=v.bounds.size.width,height=v.bounds.size.height;
    if(!goodRect(v.bounds)||height<32||height>112||width<height*2||width>v.window.bounds.size.width+2){
        snackBox319++;snackRestore319(s);return;
    }
    UIView *title=toastPart318(v,@"titleLabel"),*action=toastPart318(v,@"actionLabel");
    UIView *op=toastPart318(v,@"actionView");
    UIView *tick=toastPart318(v,@"titleImageView"),*arrow=toastPart318(v,@"actionImageView");
    // The sticker result retains an invisible action label and chevron.
    // Leave their appearance alone, including on reuse after a favourite.
    if(!toastVisible318(action))action=nil;
    if(!toastVisible318(arrow))arrow=nil;
    int budget=16;
    NSString *text=toastSingle319(title,0,&budget);
    if(!text.length){
        for(UIView *part in v.subviews){
            if(part==s.pill||part==op||part==action||budget<=0)continue;
            NSString *candidate=toastSingle319(part,0,&budget);
            if(candidate.length&&(toastKind318(candidate)||snackAdding322(candidate))){text=candidate;title=part;break;}
        }
    }
    // Title and spinner may be changed by separate layout calls. Keep the
    // current material across that gap, but never attach to an unknown job.
    UIView *indicator=toastPart318(v,@"indicator");
    BOOL active=toastActive319(indicator);
    BOOL adding=!action&&!arrow&&(snackAdding322(text)||(!text.length&&s.adding322&&active));
    if(!text.length&&!adding){snackWait319++;snackRestore319(s);return;}
    if(!text.length)text=@"";
    NSInteger result=toastKind318(text);
    if(!adding&&(!result||text.length>36)){snackOther319++;snackRestore319(s);return;}
    BOOL sticker=[text isEqualToString:@"已添加表情"]||[text isEqualToString:@"已添加到表情"];
    if(active&&!adding&&!sticker&&!(s.adding322&&result<0)){
        snackLoading319++;snackRestore319(s);return;
    }
    BOOL pending=adding||active;
    if(pending)tick=nil;
    CGFloat radius=MIN(height*.5,32);
    WCDToast318 *pill=s.pill;
    if(!pill||pill.superview!=v||fabs(pill.radius-radius)>.25){
        BOOL factory=NO;
        CGRect bounds=(CGRect){CGPointZero,v.bounds.size};
        UIView *glass=wcgSearchStyleSurface573(bounds,radius,&factory);
        if(!glass){toastNoGlass319++;snackRestore319(s);return;}
        snackRestore319(s);
        pill=[[WCDToast318 alloc] initWithFrame:v.bounds];
        pill.caption.hidden=YES;pill.symbol.hidden=YES;
        pill.radius=radius;pill.material=glass;
        [pill addSubview:glass];
        s.pill=pill;s.parts=[NSMapTable weakToStrongObjectsMapTable];
        [v insertSubview:pill atIndex:0];
        toastWeather318(pill,YES);
        // The host already animates from 0.9 to 1 along with its foreground.
        if(animate&&!pending&&!sticker)toastScale318(pill,NO,.16);
        snackMade319++;
        if(action||toastVisible318(op))snackAction319++;
    }else{
        if(!CGRectEqualToRect(pill.frame,v.bounds))pill.frame=v.bounds;
        if(!CGRectEqualToRect(pill.material.frame,pill.bounds))pill.material.frame=pill.bounds;
        snackReuse319++;
    }
    if(pending&&!s.adding322)snackAdds322++;
    if(!pending&&s.adding322)snackTransitions322++;
    s.adding322=pending;
    // A reused bar may have replaced a foreground label without detaching.
    for(UIView *old in s.parts.keyEnumerator.allObjects){
        if(old==v||old==title||old==action||old==tick||old==arrow||(pending&&old==indicator)||
           (old.superview==v&&old.class==UIView.class&&CGRectEqualToRect(old.frame,v.bounds)))continue;
        snackRevert319([s.parts objectForKey:old]);[s.parts removeObjectForKey:old];
    }
    snackClear319(s,v);
    for(UIView *child in v.subviews){
        if(child==op||child.class!=UIView.class||!CGRectEqualToRect(child.frame,v.bounds)||
           child.gestureRecognizers.count)continue;
        snackClear319(s,child);
    }
    snackLabel319(s,title,UIColor.labelColor);
    if(adding||!pending)s.checked322=NO;
    if(pending){
        snackSpinner322(s,indicator);
        // Some layouts publish the final title before stopping the spinner.
        // Reconcile once on that handoff only, never poll an ongoing load.
        if(!adding&&!s.checked322){
            s.checked322=YES;
            __weak UIView *host=v,*owner=pill;
            dispatch_async(dispatch_get_main_queue(),^{
                UIView *bar=host;
                WCDSnackState319 *state=snackState319(bar);
                if(state.checked322&&state.pill==owner&&bar.window)snackSync319(bar,NO);
            });
        }
        return;
    }
    snackLabel319(s,action,UIColor.systemBlueColor);
    snackImage319(s,tick,result>0?UIColor.systemGreenColor:UIColor.systemRedColor,
        result>0?@"checkmark.circle.fill":@"exclamationmark.circle.fill");
    snackImage319(s,arrow,UIColor.systemBlueColor,nil);
}
static void snackSync319(UIView *v,BOOL animate){
    if(!NSThread.isMainThread||!v)return;
    WCDSnackState319 *s=snackState319(v);
    if(s.busy)return;
    if(!s){
        if(!v.window)return;
        s=[WCDSnackState319 new];
        objc_setAssociatedObject(v,&snackKey319,s,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
        if(!snackViews319)snackViews319=[NSHashTable weakObjectsHashTable];
        [snackViews319 addObject:v];snackSeen319++;
    }
    s.busy=YES;
    [CATransaction begin];[CATransaction setDisableActions:YES];
    @try{
        [UIView performWithoutAnimation:^{snackPaint319(v,s,animate);}];
        if(!v.window){
            [snackViews319 removeObject:v];
            objc_setAssociatedObject(v,&snackKey319,nil,OBJC_ASSOCIATION_ASSIGN);
        }else if(!s.queued&&!s.pill&&On176(G_global_toast)&&!v.hidden){
            s.queued=YES;
            __weak UIView *weak=v;
            __weak WCDSnackState319 *key=s;
            dispatch_async(dispatch_get_main_queue(),^{
                UIView *host=weak;
                WCDSnackState319 *current=key;
                if(host&&current&&!current.pill&&snackState319(host)==current)snackSync319(host,YES);
            });
        }
    }@catch(__unused NSException *error){
        snackErrors319++;
        @try{snackRestore319(s);}@catch(__unused NSException *ignored){}
    }@finally{[CATransaction commit];s.busy=NO;}
}
static void snackLayout319(UIView *v,SEL cmd){
    ((void(*)(id,SEL))snackLayoutIMP319)(v,cmd);snackSync319(v,YES);
}
static void snackMove319(UIView *v,SEL cmd){
    ((void(*)(id,SEL))snackMoveIMP319)(v,cmd);snackSync319(v,YES);
}
static void snackApply319(UIView *v,SEL cmd){
    ((void(*)(id,SEL))snackApplyIMP319)(v,cmd);snackSync319(v,YES);
}
static void snackUpdate319(UIView *v,SEL cmd){
    ((void(*)(id,SEL))snackUpdateIMP319)(v,cmd);snackSync319(v,YES);
}
static void snackHidden319(UIView *v,SEL cmd,BOOL hidden){
    ((void(*)(id,SEL,BOOL))snackHiddenIMP319)(v,cmd,hidden);snackSync319(v,YES);
}
static void snackInstall319(void){
    if(snackMoveIMP319&&snackLayoutIMP319)return;
    Class cls=NSClassFromString(@"MMSnackBarView");
    if(![cls isSubclassOfClass:UIView.class]||cls==UIView.class)return;
    Method title=class_getInstanceMethod(cls,NSSelectorFromString(@"titleLabel"));
    if(!wcgReturnsObject(title)||method_getNumberOfArguments(title)!=2)return;
    install(cls,@selector(layoutSubviews),(IMP)snackLayout319,&snackLayoutIMP319);
    install(cls,@selector(didMoveToWindow),(IMP)snackMove319,&snackMoveIMP319);
    install(cls,NSSelectorFromString(@"applyLayout"),(IMP)snackApply319,&snackApplyIMP319);
    install(cls,NSSelectorFromString(@"createOrUpdateLayout"),(IMP)snackUpdate319,&snackUpdateIMP319);
    badgeInstallLife(cls,@selector(setHidden:),(IMP)snackHidden319,&snackHiddenIMP319);
}
static void snackRefresh319(UIWindow *window){
    if(!snackLayoutIMP319)snackInstall319();
    for(UIView *v in snackViews319.allObjects)
        if(!window||v.window==window)snackSync319(v,NO);
}
static void snackReport319(NSMutableString *out){
    [out appendFormat:@"snack322 adding=%lu completed=%lu\n",snackAdds322,snackTransitions322];
    [out appendFormat:@"toast319 frame=%d size=%dx%d box=%lu text=%lu busy=%lu mask=%lu content=%lu fit=%lu material=%lu fallback=%lu retry=%lu recovered=%lu\n",
        !!toastFrameIMP319,toastWidth319,toastHeight319,toastBox319,toastText319,toastBusy319,toastForeign319,
        toastContent319,toastFit319,toastNoGlass319,toastFallback319,toastRetry319,toastRecovered319];
    [out appendFormat:@"snack319 hooks=%d seen=%lu mount=%lu action=%lu reuse=%lu restore=%lu box=%lu wait=%lu other=%lu loading=%lu errors=%lu\n",
        !!snackLayoutIMP319+!!snackMoveIMP319+!!snackApplyIMP319+!!snackUpdateIMP319+!!snackHiddenIMP319,
        snackSeen319,snackMade319,snackAction319,snackReuse319,snackRestored319,
        snackBox319,snackWait319,snackOther319,snackLoading319,snackErrors319];
}
