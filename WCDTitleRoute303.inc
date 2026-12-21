// Let WeChat resolve the original target before considering a title.
// No UIWindow, UIKit base-class or per-controller hooks. No event replay.
static BOOL titleOwnsPoint303(UIView *hit,UIView *bar,WCDTitleSurface289 *v){
    if(!isWithin(hit,bar)||!isWithin(v.material,v))return NO;
    if(titleMenu303((UINavigationBar *)bar))return NO;
    for(UIView *p=hit;p&&p!=bar;p=p.superview){
        BOOL control=[p isKindOfClass:UIControl.class];
        if(control&&[NSStringFromClass(p.class) isEqualToString:@"_UINavigationBarTitleControl"]){
            UIControl *c=(UIControl *)p;
            control=c.allControlEvents||c.allTargets.count;
        }
        BOOL gesture=NO,menu=NO;
        for(UIGestureRecognizer *g in p.gestureRecognizers)if(g.enabled){gesture=YES;break;}
        for(id<UIInteraction> interaction in p.interactions)
            if([interaction isKindOfClass:UIContextMenuInteraction.class]){menu=YES;break;}
        if(wcdTitleKeep303(control,isWithin(v,p),gesture,[p isKindOfClass:UIScrollView.class],menu))return NO;
    }
    return YES;
}

static BOOL titleAtPoint303(WCDTitleSurface289 *v,UIView *bar,CGPoint point){
    if(!v.interactiveMaterial||!v.userInteractionEnabled||v.window!=bar.window||
       !v.material.userInteractionEnabled||!isWithin(v,bar))return NO;
    UIView *source=[titleAnchors288 objectForKey:v];
    UIView *label=v.caption290?:source;
    if(!titleLabel303(label)||label.hidden||!isWithin(label,bar)||!isWithin(source,bar))return NO;
    if(v.caption290){
        if(label.superview!=v.superview||label.alpha<.02||label.layer.opacity<.02)return NO;
    }else{
        WCDTextGlass289 *shell=(WCDTextGlass289 *)v.superview;
        if(!v.ink||![shell isKindOfClass:WCDTextGlass289.class]||shell.superview!=bar||
           shell.backend!=v||shell.titleAnchor288!=label)return NO;
        // The copied label is the visible ink. The source itself was faded
        // by reconcileSources, so check only its ancestors for stale pages.
        for(UIView *p=label.superview;p&&p!=bar;p=p.superview)
            if(p.hidden||p.alpha<.02||p.layer.opacity<.02)return NO;
    }
    CGPoint local=[v convertPoint:point fromView:bar];
    CGRect b=v.bounds;
    if(!titleInside288(b.size.width,b.size.height,local.x-b.origin.x,local.y-b.origin.y))return NO;
    if(!titleVisible288(v,bar.window,v.material))return NO;
    for(UIView *p=v.superview;p&&p!=bar;p=p.superview)
        if(p.clipsToBounds&&!CGRectContainsPoint(p.bounds,[p convertPoint:point fromView:bar]))return NO;
    return YES;
}

static UIView *titleResolve303(UIView *bar,CGPoint point,UIEvent *event,UIView *hit){
    if(hit&&(hit.window!=bar.window||!isWithin(hit,bar)))return hit;
    if([hit isKindOfClass:UIButton.class])return hit;
    WCDTitleSurface289 *chosen=nil;
    for(WCDTitleSurface289 *surface in titleAnchors288.keyEnumerator){
        if(isWithin(hit,surface.material))return hit;
        if(!titleAtPoint303(surface,bar,point))continue;
        if(chosen){titleOverlap303++;return hit;}
        chosen=surface;
    }
    if(!chosen)return hit;
    // Some translucent bars deliberately return nil for bare background.
    // Only accept that case when the visible, unoccupied title was found.
    if(!hit){
        NSUInteger budget=64;
        UIView *shell=chosen.ink?chosen.superview:chosen;
        if(titleOccupied290(bar,shell,point,&budget)){titleProtected303++;return nil;}
    }
    if(!titleOwnsPoint303(hit?:bar,bar,chosen)){titleProtected303++;return hit;}
    // UIKit's descendant hit test keeps the entire sequence (including
    // cancellation) on the original interactive UIGlassEffect.
    UIVisualEffectView *material=chosen.material;
    CGPoint local=[material convertPoint:point fromView:bar];
    UIView *native=[material hitTest:local withEvent:event];
    if(!isWithin(native,material)||native.window!=bar.window)return hit;
    titleRouted303++;
    return native;
}

static void titleInstallBar303(Class cls){
    static char installed;
    if(!cls||cls==UIView.class||cls==UINavigationBar.class||![cls isSubclassOfClass:UIView.class]||
       objc_getAssociatedObject(cls,&installed))return;
    SEL sel=@selector(hitTest:withEvent:);
    Method method=class_getInstanceMethod(cls,sel);
    if(!wcgReturnsObject(method)||method_getNumberOfArguments(method)!=4||
       !wcgArg(method,0,"@")||!wcgArg(method,1,":")||!wcgArg(method,3,"@"))return;
    char type[128]={0};
    method_getArgumentType(method,2,type,sizeof(type));
    if(strcmp(type,@encode(CGPoint)))return;
    Method own=messageOwnMethod613(cls,sel);
    Class parent=class_getSuperclass(cls);
    IMP prior=own?method_getImplementation(own):NULL;
    IMP hook=imp_implementationWithBlock(^UIView *(UIView *bar,CGPoint point,UIEvent *event){
        BOOL eligible=!titleQueryBar303&&event&&event.type==UIEventTypeTouches&&NSThread.isMainThread&&
            titleAnchors288.count&&title176()&&On176(G_master)&&bar.window&&!bar.hidden&&
            bar.alpha>.02&&bar.userInteractionEnabled&&CGRectContainsPoint(bar.bounds,point)&&
            !UIAccessibilityIsReduceTransparencyEnabled();
        if(eligible)titleQueryBar303=(__bridge const void *)bar;
        @try{
            UIView *hit=nil;
            if(prior)hit=((UIView *(*)(UIView *,SEL,CGPoint,UIEvent *))prior)(bar,sel,point,event);
            else{
                struct objc_super receiver={.receiver=bar,.super_class=parent};
                hit=((UIView *(*)(struct objc_super *,SEL,CGPoint,UIEvent *))objc_msgSendSuper)(&receiver,sel,point,event);
            }
            if(!eligible)return hit;
            @try{return titleResolve303(bar,point,event,hit);}
            @catch(__unused NSException *e){return hit;}
        }@finally{if(eligible)titleQueryBar303=NULL;}
    });
    if(!hook)return;
    if(own)method_setImplementation(own,hook);
    else if(!class_addMethod(cls,sel,hook,method_getTypeEncoding(method))){imp_removeBlock(hook);return;}
    objc_setAssociatedObject(cls,&installed,@YES,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
}
static void titleInstall303(void){
    for(NSString *name in @[@"WCCustomNavigationBar",@"MMUINavigationBar",@"MMPageSheetNavigationBar"])
        titleInstallBar303(NSClassFromString(name));
}
