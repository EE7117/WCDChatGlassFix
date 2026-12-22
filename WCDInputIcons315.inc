// Input toolbar only. Re-evaluate the *current* paired asset after a snapshot.
// See HANDOFF.md for the WeChat API observations credited to huami.
@interface WCDIconReturn315 : NSObject
@property(nonatomic) BOOL prepared,queued;
@end
@implementation WCDIconReturn315 @end

static NSMapTable<UIViewController *,WCDIconReturn315 *> *iconReturns315;
static NSHashTable<UIImageView *> *iconFlags315;
static unsigned iconEarly315,iconActive315,iconSlots315,iconPairs315,iconWrites315,
                iconForced315,iconRestored315,iconExternal315,iconErrors315,iconResolved315;

static BOOL iconBool315(id target,SEL key,BOOL *result){
    Method method=class_getInstanceMethod(object_getClass(target),key);
    if(!method||method_getNumberOfArguments(method)!=2)return NO;
    char type[16]={0};
    method_getReturnType(method,type,sizeof type);
    if(type[0]!='B'&&type[0]!='c')return NO;
    *result=((BOOL(*)(id,SEL))objc_msgSend)(target,key);
    return YES;
}

// Only change a previously readable false flag. A setter-only implementation
// still gets both re-selections but never receives an irreversible preference.
static void iconFlag315(UIImageView *v,BOOL enabled){
    SEL set=NSSelectorFromString(@"setForceUpdateOnTraitChange:");
    Method method=class_getInstanceMethod(object_getClass(v),set);
    if(!method||method_getNumberOfArguments(method)!=3||!wcgArg(method,2,"Bc"))return;
    char type[16]={0};
    method_getReturnType(method,type,sizeof type);
    if(type[0]!='v')return;
    BOOL prior=NO;
    if(!iconBool315(v,NSSelectorFromString(@"forceUpdateOnTraitChange"),&prior)&&
       !iconBool315(v,NSSelectorFromString(@"isForceUpdateOnTraitChange"),&prior))return;
    if(prior==enabled)return;
    ((void(*)(id,SEL,BOOL))objc_msgSend)(v,set,enabled);
    if(enabled){
        if(!iconFlags315)iconFlags315=[NSHashTable weakObjectsHashTable];
        [iconFlags315 addObject:v];
        iconForced315++;
    }else iconRestored315++;
}

// A window override can already be set while its existing image views still
// report the previous style. Respect any nearer explicit chat/slot appearance.
// Derive a temporary trait collection only. Never set a view or window style.
static UITraitCollection *iconTraits315(UIImageView *glyph){
    UITraitCollection *traits=glyph.traitCollection;
    if(@available(iOS 17.0,*)){
        for(UIView *v=glyph;v;v=v.superview){
            UIUserInterfaceStyle style=v.overrideUserInterfaceStyle;
            if(style==UIUserInterfaceStyleUnspecified&&[v.nextResponder isKindOfClass:UIViewController.class])
                style=((UIViewController *)v.nextResponder).overrideUserInterfaceStyle;
            if(style==UIUserInterfaceStyleUnspecified)continue;
            if(style==traits.userInterfaceStyle)break;
            iconResolved315++;
            return [traits traitCollectionByModifyingTraits:^(id<UIMutableTraits> changes){
                changes.userInterfaceStyle=style;
            }];
        }
    }
    return traits;
}

static void iconVisit315(UIView *v,UIControl *owner,unsigned depth,unsigned *budget){
    if(!*budget||depth>18)return;
    --*budget;
    if(v.hidden||v.alpha<=0.01||[v isKindOfClass:UIScrollView.class]||
       [v isKindOfClass:UITextField.class]||[v isKindOfClass:UILabel.class])return;
    if([v isKindOfClass:UIButton.class]||([v isKindOfClass:UIControl.class]&&
       [NSStringFromClass(v.class) isEqualToString:@"MMUIButton"])){
        owner=(UIControl *)v;
        if(owner.tracking||owner.highlighted||!owner.enabled)return;
    }
    if([v isKindOfClass:UIImageView.class]){
        UIImageView *glyph=(UIImageView *)v;
        if(!owner||glyph.highlighted||glyph.isAnimating||glyph.animationImages.count)return;
        @try{
            UIImage *pair=glyph.image;
            BOOL dynamic=NO;
            if(!pair||!iconBool315(pair,NSSelectorFromString(@"isDynamicImage"),&dynamic)||!dynamic)return;
            iconPairs315++;
            [iconTraits315(glyph) performAsCurrentTraitCollection:^{
                iconFlag315(glyph,YES);
                // Never substitute a cached bitmap or send a button event.
                if(glyph.window&&isWithin(glyph,owner)){
                    [glyph setImage:pair];
                    iconWrites315++;
                }
            }];
        }@catch(__unused NSException *e){iconErrors315++;}
        return;
    }
    for(UIView *child in v.subviews){
        if(!*budget)break;
        iconVisit315(child,owner,depth+1,budget);
    }
}

static BOOL iconApply315(UIViewController *chat){
    if(coldWaiting326(chat))return NO;
    @try{
        UIWindow *window=chat.viewIfLoaded.window;
        if(!window||window.hidden||window.alpha<=0.01||!isChat(chat)||
           (chat.navigationController&&chat.navigationController.topViewController!=chat))return NO;
        UIView *bar=chatInputBar293(chat);
        UIView *tool=bar?bar.superview.superview:remarkChild538(chat.viewIfLoaded,@"MMInputToolView");
        if(!tool)return NO;
        if(class_getInstanceMethod(object_getClass(tool),NSSelectorFromString(@"wcfix_reselectGlassIcons"))){
            iconExternal315++;
            return YES;
        }
        // Prefer the observed path. A changed bar hierarchy must identify its own slot.
        UIView *slot=remarkChild538(bar,@"WCGlassEffectTransitionView");
        if(!slot){
            SEL key=NSSelectorFromString(@"slotGlassContainerView");
            Method getter=class_getInstanceMethod(object_getClass(tool),key);
            if(!wcgReturnsObject(getter)||method_getNumberOfArguments(getter)!=2)return NO;
            id candidate=((id(*)(id,SEL))objc_msgSend)(tool,key);
            if(![candidate isKindOfClass:UIView.class]||candidate==bar||candidate==tool||
               !isWithin(candidate,tool)||(bar&&!isWithin(candidate,bar)))return NO;
            slot=candidate;
        }
        if(slot.window!=window)return NO;
        for(UIView *p=slot;p&&p!=window;p=p.superview)if(p.hidden||p.alpha<=0.01)return NO;
        iconSlots315++;
        [UIView performWithoutAnimation:^{
            unsigned budget=160;
            iconVisit315(slot,nil,0,&budget);
        }];
        return YES;
    }@catch(__unused NSException *e){iconErrors315++;return NO;}
}

// Every deactivation invalidates outstanding callbacks. Weak keys allow a
// covered chat to consume its pending return when it actually reappears.
static void inputIconPause315(UIWindowScene *scene){
    if(!On176(G_chat)||!supportsGlassOS661())return;
    for(UIViewController *chat in chats176.allObjects){
        if(scene&&chat.viewIfLoaded.window.windowScene!=scene)continue;
        if(!iconReturns315)iconReturns315=[NSMapTable weakToStrongObjectsMapTable];
        [iconReturns315 setObject:[WCDIconReturn315 new] forKey:chat];
    }
}

static void inputIconResume315(UIViewController *chat){
    WCDIconReturn315 *token=[iconReturns315 objectForKey:chat];
    if(!token||token.queued||!On176(G_chat))return;
    UIWindow *window=chat.viewIfLoaded.window;
    if(!window||window.windowScene.activationState!=UISceneActivationStateForegroundActive)return;
    token.queued=YES;
    __weak UIViewController *weakChat=chat;
    __weak UIWindow *weakWindow=window;
    dispatch_async(dispatch_get_main_queue(),^{
        UIViewController *page=weakChat;
        if(!page||[iconReturns315 objectForKey:page]!=token)return;
        UIWindow *current=page.viewIfLoaded.window;
        if(On176(G_chat)&&current&&current==weakWindow&&
           current.windowScene.activationState==UISceneActivationStateForegroundActive&&iconApply315(page)){
            iconActive315++;
            if([iconReturns315 objectForKey:page]==token)[iconReturns315 removeObjectForKey:page];
        }
        token.queued=NO;
    });
}

static void inputIconForeground315(UIWindowScene *scene,BOOL active){
    if(!iconReturns315.count||!On176(G_chat))return;
    for(UIViewController *chat in iconReturns315.keyEnumerator.allObjects){
        UIWindow *window=chat.viewIfLoaded.window;
        if(!window||(scene&&window.windowScene!=scene))continue;
        if(active){inputIconResume315(chat);continue;}
        WCDIconReturn315 *token=[iconReturns315 objectForKey:chat];
        if(token.prepared||token.queued||(!scene&&window.windowScene.activationState==UISceneActivationStateBackground))continue;
        token.prepared=YES;
        if(iconApply315(chat))iconEarly315++;
    }
}

static void inputIconSettings315(void){
    if(On176(G_chat))return;
    iconReturns315=nil;
    for(UIImageView *glyph in iconFlags315.allObjects){
        @try{iconFlag315(glyph,NO);}@catch(__unused NSException *e){iconErrors315++;}
    }
    iconFlags315=nil;
}

static void inputIconReport315(NSMutableString *out){
    [out appendFormat:@"inputIcon315 early=%u active=%u slots=%u pairs=%u writes=%u forced=%u restored=%u external=%u errors=%u resolved=%u\n",
        iconEarly315,iconActive315,iconSlots315,iconPairs315,iconWrites315,
        iconForced315,iconRestored315,iconExternal315,iconErrors315,iconResolved315];
}
