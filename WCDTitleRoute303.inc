// Let WeChat resolve the original target before considering a title.
// No UIWindow, UIKit base-class or per-controller hooks. No event replay.
// Restrict the layout exception to system navigation scaffolding.
// Never use full width by itself as proof that a view is inert.
static BOOL titleSystem304(Class cls){
    const char *path=cls?class_getImageName(cls):NULL;
    // Swift generic specializations can have no image of their own.
    if(!path&&cls){
        NSString *name=NSStringFromClass(cls);
        return [name hasPrefix:@"UIKit."]||[name hasPrefix:@"SwiftUI."]||
               [name hasPrefix:@"_TtGC5UIKit"]||[name hasPrefix:@"_TtGC7SwiftUI"];
    }
    const char *leaf=path?strrchr(path,'/'):NULL;
    return leaf&&(!strcmp(leaf,"/UIKitCore")||!strcmp(leaf,"/UIKit")||
                  !strcmp(leaf,"/SwiftUI")||!strcmp(leaf,"/SwiftUICore"));
}

static BOOL titleLayoutNode304(UIView *p,UIView *bar){
    if(!titleSystem304(p.class)||p.isAccessibilityElement)return NO;
    CGRect r=[p convertRect:p.bounds toView:bar],b=bar.bounds;
    if(!wcdTitleFull304(r.origin.x-b.origin.x,r.origin.y-b.origin.y,
                        r.size.width,r.size.height,b.size.width,b.size.height))return NO;
    if(p.class==UIView.class)
        return [NSStringFromClass(p.superview.class) isEqualToString:@"UIKit.NavigationBarTransitionContainer"];
    NSString *name=NSStringFromClass(p.class);
    return [name hasPrefix:@"UIKit.NavigationBar"]||[name hasPrefix:@"_UINavigationBar"]||
           [name hasPrefix:@"SwiftUI."]||[name hasPrefix:@"_TtGC5UIKit"]||
           [name hasPrefix:@"_UIHosting"]||[name hasPrefix:@"_TtGC7SwiftUI"];
}

// Check the path UIKit actually selected, never all siblings under the
// same pixel. A nil result means even the original bar found no target.
static BOOL titleOwnsPoint303(UIView *hit,UIView *bar,WCDTitleSurface289 *v){
    if(titleMenu303((UINavigationBar *)bar)){titleMenuHeld304++;return NO;}
    if(!hit){titleEmpty304++;return YES;}
    UIView *label=v.caption290?:[titleAnchors288 objectForKey:v];
    BOOL layout=NO,slot=NO;
    for(UIView *p=hit;p&&p!=bar;p=p.superview){
        WCDTitleNode304 node={0};
        node.control=[p isKindOfClass:UIControl.class];
        node.scroll=[p isKindOfClass:UIScrollView.class];
        node.shared=isWithin(v,p);
        if(node.control&&[NSStringFromClass(p.class) isEqualToString:@"_UINavigationBarTitleControl"]){
            UIControl *c=(UIControl *)p;
            // Only an actionless alignment wrapper can be skipped. Targets
            // and configured menus win even when UIKit uses a tiny frame.
            node.control=c.allControlEvents||c.allTargets.count;
        }
        for(UIGestureRecognizer *g in p.gestureRecognizers){
            if(!g.enabled)continue;
            node.gesture=YES;
            id delegate=g.delegate;
            // Explicit application gestures, including ordinary tap and
            // long-press recognizers without a delegate, keep the touch.
            if(!titleSystem304(g.class)||(delegate&&!titleSystem304(object_getClass(delegate)))||
               (!delegate&&(g.class==UITapGestureRecognizer.class||
                            g.class==UILongPressGestureRecognizer.class)))
                node.appInteraction=true;
        }
        for(id<UIInteraction> interaction in p.interactions){
            if(![interaction isKindOfClass:UIContextMenuInteraction.class])continue;
            node.menu=YES;
            id delegate=((UIContextMenuInteraction *)interaction).delegate;
            if(!delegate||!titleSystem304(object_getClass(delegate)))node.appInteraction=true;
        }
        if((node.menu||(node.gesture&&!node.shared))&&!node.appInteraction&&!node.control&&!node.scroll){
            node.systemLayout=titleLayoutNode304(p,bar);
            node.alignment=p.bounds.size.width<=2&&isWithin(label,p)&&titleSystem304(p.class)&&
                !p.isAccessibilityElement;
            layout|=node.systemLayout;
            slot|=node.alignment;
        }
        switch(wcdTitleDecision304(node)){
            case WCDTitleMenu304:titleMenuHeld304++;return NO;
            case WCDTitleControl304:titleActionHeld304++;return NO;
            case WCDTitleGesture304:titleGestureHeld304++;return NO;
            case WCDTitleScroll304:titleScrollHeld304++;return NO;
            case WCDTitleAllow304:break;
        }
    }
    if(layout)titleLayout304++;
    if(slot)titleSlot304++;
    return YES;
}

static BOOL titleAtPoint303(WCDTitleSurface289 *v,UIView *bar,CGPoint point){
    if(!v.interactiveMaterial||!v.userInteractionEnabled||v.window!=bar.window||
       !v.receiver305.userInteractionEnabled||!isWithin(v,bar))return NO;
    if(v.button305&&(!v.button305.enabled||!v.button305.configuration))return NO;
    UIView *source=[titleAnchors288 objectForKey:v];
    UIView *label=v.caption290?:source;
    if(!titleLabel303(label)||label.hidden||!isWithin(label,bar)||!isWithin(source,bar))return NO;
    if(v.caption290){
        if(label.superview!=v.superview||label.alpha<.02||label.layer.opacity<.02)return NO;
    }else{
        WCDTextGlass289 *shell=(WCDTextGlass289 *)v.superview;
        if(!v.ink||![shell isKindOfClass:WCDTextGlass289.class]||
           shell.backend!=v||shell.titleAnchor288!=label)return NO;
        // Preserve the successful direct home route. Only its overhanging
        // capsule edges need the bar to resolve a hit outside its parent.
        if(shell.superview!=bar&&!titleDirectHost289(shell.superview,label,shell))return NO;
        // The copied label is the visible ink. The source itself was faded
        // by reconcileSources, so check only its ancestors for stale pages.
        for(UIView *p=label.superview;p&&p!=bar;p=p.superview)
            if(p.hidden||p.alpha<.02||p.layer.opacity<.02)return NO;
    }
    CGPoint local=[v convertPoint:point fromView:bar];
    CGRect b=v.bounds;
    if(!titleInside288(b.size.width,b.size.height,local.x-b.origin.x,local.y-b.origin.y))return NO;
    if(!titleVisible288(v,bar.window,v.receiver305))return NO;
    for(UIView *p=v.superview;p&&p!=bar;p=p.superview)
        if(p.clipsToBounds&&!CGRectContainsPoint(p.bounds,[p convertPoint:point fromView:bar]))return NO;
    return YES;
}

static UIView *titleResolve303(UIView *bar,CGPoint point,UIEvent *event,UIView *hit){
    if(hit&&(hit.window!=bar.window||!isWithin(hit,bar)))return hit;
    if([hit isKindOfClass:UIButton.class])return hit;
    WCDTitleSurface289 *chosen=nil;
    for(WCDTitleSurface289 *surface in titleAnchors288.keyEnumerator){
        if(isWithin(hit,surface.receiver305))return hit;
        if(!titleAtPoint303(surface,bar,point))continue;
        if(chosen){titleOverlap303++;return hit;}
        chosen=surface;
    }
    if(!chosen)return hit;
    if(!titleOwnsPoint303(hit,bar,chosen)){titleProtected303++;return hit;}
    // A configured button must be the actual touch recipient, not a
    // decorative descendant. Preserve the local effect's normal result.
    UIView *receiver=chosen.receiver305;
    CGPoint local=[receiver convertPoint:point fromView:bar];
    UIView *native=[receiver hitTest:local withEvent:event];
    if(!isWithin(native,receiver)||native.window!=bar.window){titleMiss304++;return hit;}
    titleRouted303++;
    return (UIView *)chosen.button305?:native;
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
            @catch(__unused NSException *e){titleFailed304++;return hit;}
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
