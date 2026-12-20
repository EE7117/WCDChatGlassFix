// Keep the public UIKit configuration of a verified, already claimed item
// consistent through a WeChat refresh. A detached, replaced or regrouped
// button is never proof that the new button belongs to the same page.
static void bindButtons281(WCDGlobalGlassBar544 *state,UIViewController *page,
                           NSArray<UIBarButtonItem *> *items,BOOL pair){
    if(!guardMask281||items.count!=(pair?2:1)||![items isEqualToArray:page.navigationItem.rightBarButtonItems])return;
    if(pair){
        if(!profilePage525(page)||profileFlags268(items)!=0)return;
    }else if(!homeNativeBar637(page,state.bar)||!tabControl265(page,items[0],items[0].customView))return;
    WCDGlobalGlassItem544 *entries[2]={nil,nil};
    for(NSUInteger i=0;i<items.count;i++){
        UIBarButtonItem *item=items[i];
        WCDGlobalGlassItem544 *entry=globalItem544(state,item);
        if(!ownsNative265(entry,item,page.navigationItem)||!item.customView||
           pair!=[entry.backgroundClaim isKindOfClass:WCDProfileClaim268.class]||
           !emptyBackgroundAPI513(item)||emptyBackgroundGet513(item))return;
        entries[i]=entry;
    }
    for(NSUInteger i=0;i<items.count;i++){
        WCDVisibleClaim242 *claim=(WCDVisibleClaim242 *)entries[i].backgroundClaim;
        claim.entry281=entries[i];
        claim.page281=page;
        claim.peer281=pair?entries[1-i]:nil;
    }
}
static void homeDetachedClaim282(UIViewController *page,UINavigationBar *bar,UIBarButtonItem *item){
    if(visualBarLayout518||visualFinishing||!NSThread.isMainThread||!On176(G_home)||
       !groupRoomAllowed545()||!topPage176(page)||bar.hidden||page.navigationController.navigationBarHidden||
       UIApplication.sharedApplication.applicationState!=UIApplicationStateActive||
       NSProcessInfo.processInfo.lowPowerModeEnabled||
       NSProcessInfo.processInfo.thermalState>=NSProcessInfoThermalStateCritical||
       objc_getAssociatedObject(bar,&PlusLiveItem520Key)!=page.navigationItem)return;
    UIView *host=item.customView;
    UIControl *control=tabControl265(page,item,host);
    if(!control.enabled||control.tracking||control.selected||control.highlighted||
       host.window||control.window||badgeItemBar(host)||host.hidden||host.layer.hidden||
       objc_getAssociatedObject(item,&PlusCompactLease522Key)||objc_getAssociatedObject(host,&SteadyGlassKey)||
       objc_getAssociatedObject(host.layer,&SideGateOpacityKey)||objc_getAssociatedObject(host,&ProfileRejectedKey262)||
       objc_getAssociatedObject(item,&ProfileCapsuleItemKey528)||!emptyBackgroundGet513(item))return;
    WCDGlobalGlassBar544 *state=objc_getAssociatedObject(bar,&GlobalNavBarStateKey544);
    if(!state||state.priming666||state.reconciling596||state.bar!=bar)return;
    WCDGlobalGlassItem544 *entry=globalItem544(state,item);
    if(!ownsNative265(entry,item,page.navigationItem)||entry.backgroundClaim.class!=WCDVisibleClaim242.class||
       ((WCDVisibleClaim242 *)entry.backgroundClaim).page281!=page)return;
    state.priming666=YES;
    @try{
        emptyBackgroundSet513(item,NO);
        if(!emptyBackgroundGet513(item)){state.measured=NO;homeDetached282++;}
    }@finally{state.priming666=NO;}
}
// Hold on to an existing claim during the two short gaps in UIKit's
// ownership of this exact button. No nested property write or layout.
static BOOL homeTicket283(UIViewController *page,UINavigationBar *bar,UIBarButtonItem *item){
    WCGCardState *state=objc_getAssociatedObject(page,&CardStateKey);
    WCDHomeLanding281 *ticket=state.return281;
    UIView *host=item.customView;
    if(!ticket||ticket.item!=item||!host||ticket.host!=host||ticket.bar!=bar||
       !ticket.window||ticket.window!=bar.window||bar.hidden||!homeNativeBar637(page,bar)||
       !homeAllowed()||!On176(G_home)||!On176(G_home_plus)||!groupRoomAllowed545()||
       NSProcessInfo.processInfo.lowPowerModeEnabled||page.navigationController.navigationBarHidden||
       UIApplication.sharedApplication.applicationState!=UIApplicationStateActive||
       page.navigationItem.rightBarButtonItems.count!=1||steadyMerged512(host,bar))return NO;
    UIControl *control=tabControl265(page,item,host);
    return control.enabled&&!control.tracking&&!control.highlighted&&!control.selected&&
        !objc_getAssociatedObject(host,&SteadyGlassKey)&&!objc_getAssociatedObject(item,&PlusCompactLease522Key)&&
        !objc_getAssociatedObject(host,&ProfileRejectedKey262)&&!objc_getAssociatedObject(item,&ProfileCapsuleItemKey528)&&
        !objc_getAssociatedObject(host.layer,&SideGateOpacityKey);
}
static BOOL homeIncoming283(UIViewController *page,UINavigationBar *bar,UIBarButtonItem *item,
                             WCDGlobalGlassItem544 *entry){
    if(!homeTicket283(page,bar,item)||!ownsNative265(entry,item,page.navigationItem)||
       !emptyBackgroundAPI513(item)||emptyBackgroundGet513(item))return NO;
    WCGCardState *state=objc_getAssociatedObject(page,&CardStateKey);
    WCDHomeLanding281 *ticket=state.return281;
    WCGChatVisualHold *hold=ticket.hold;
    BOOL held=hold&&hold.home==page&&hold.bar==bar&&hold.nativeHome637&&!hold.emptyPairMode516&&
        objc_getAssociatedObject(bar,&ChatVisualHoldBarKey)==hold&&
        objc_getAssociatedObject(bar,&PlusLiveItem520Key)==page.navigationItem;
    UIViewController *top=page.navigationController.topViewController;
    BOOL attached=entry.host.window!=nil;
    if(attached?(entry.host.window!=bar.window||!isWithin(entry.host,bar)):badgeItemBar(entry.host)!=nil)return NO;
    BOOL destination=top==page&&bar.topItem==page.navigationItem;
    if(!wcdIncoming283(held,visualFinishing,ticket.landing,attached,destination,
                      top==page||(held&&top==hold.chat),hold!=nil))return NO;
    if(visualFinishing)homeEndGuard283++;else homePreGuard283++;
    return YES;
}
static BOOL keepButton281(UIBarButtonItem *item,WCDVisibleClaim242 *claim,BOOL share){
    WCDGlobalGlassItem544 *entry=claim.entry281;
    UIViewController *page=claim.page281;
    if(!entry||!page||entry.button!=item||entry.backgroundClaim!=claim||!sides176()||
       !topPage176(page)||page.presentedViewController||
       UIApplication.sharedApplication.applicationState!=UIApplicationStateActive)return NO;
    UINavigationController *nav=page.navigationController;
    if(!nav.isViewLoaded||nav.navigationBarHidden)return NO;
    UINavigationBar *bar=nav.navigationBar;
    UINavigationItem *owner=entry.owner;
    UIView *host=entry.host;
    BOOL pair=[claim isKindOfClass:WCDProfileClaim268.class];
    if(!pair&&!share&&(visualFinishing||!host.window)&&homeIncoming283(page,bar,item,entry))return YES;
    if(visualFinishing)return NO;
    WCGCardState *state=pair?nil:objc_getAssociatedObject(page,&CardStateKey);
    WCDHomeTrip282 *trip=state.trip282;
    BOOL pushing=trip.pushing&&!share&&homeSameTrip282(trip,item,bar);
    if(!pushing&&(nav.topViewController!=page||owner!=bar.topItem))return NO;
    if(!owner||owner!=page.navigationItem||!host||host!=item.customView||
       !bar.window||bar.window!=host.window||bar.hidden||!isWithin(host,bar)||
       !ownsNative265(entry,item,owner)||item.buttonGroup.barButtonItems.count>1||
       objc_getAssociatedObject(item,&PlusCompactLease522Key)||
       objc_getAssociatedObject(item,&ProfileCapsuleItemKey528)||
       objc_getAssociatedObject(host.layer,&SideGateOpacityKey))return NO;
    int phase=WCDPass282;
    NSArray<UIBarButtonItem *> *right=owner.rightBarButtonItems;
    BOOL tracking=NO,leased=NO;
    if(pair){
        WCDGlobalGlassItem544 *peer=claim.peer281;
        UIBarButtonItem *other=peer.button;
        if(!On176(G_contacts_profile)||!profilePage525(page)||!peer||!other||item==other||
           right.count!=2||![right containsObject:item]||![right containsObject:other]||
           !profileOwner268(peer,other,owner)||!peer.host||peer.host!=other.customView||
           peer.host.window!=bar.window||!isWithin(peer.host,bar)||
           other.buttonGroup.barButtonItems.count>1||visualHoldForBar(bar)||visualGestureActive(nav))return NO;
        UIControl *a=declaredControl265(host),*b=declaredControl265(peer.host);
        if(!nativeShape264(item,a)||!nativeShape264(other,b)||!a.enabled||!b.enabled)return NO;
        tracking=a.highlighted||b.highlighted||a.tracking||b.tracking||a.selected||b.selected;
        leased=(((WCDProfileClaim268 *)claim).changes&(share?WCDShares268:WCDHides268))!=0;
    }else{
        if(share||right.count!=1||right.firstObject!=item||!homeNativeBar637(page,bar)||
           steadyMerged512(host,bar)||!On176(G_home_plus)||!On176(G_home))return NO;
        UIControl *control=tabControl265(page,item,host);
        if(!control.enabled||control.selected)return NO;
        tracking=control.highlighted||control.tracking;
        if(pushing||!state.return281){
            if(!homeSameTrip282(trip,item,bar)||tracking||!homeAllowed()||
               NSProcessInfo.processInfo.lowPowerModeEnabled||
               NSProcessInfo.processInfo.thermalState>=NSProcessInfoThermalStateCritical)return NO;
            // Synchronous push only. Never transfer a home permission to
            // the chat's button or to the next page in the stack.
            UIViewController *target=trip.chat;
            BOOL destination=pushing&&target&&
                (nav.topViewController==page||nav.topViewController==target)&&
                (bar.topItem==owner||bar.topItem==target.navigationItem);
            BOOL current=!pushing&&trip.landed&&state.plusCheckPending&&cardVisiblePage(page)&&
                nav.viewControllers.count==1&&bar.topItem==owner;
            BOOL blocked=visualHoldForBar(bar)||visualGestureActive(nav);
            phase=wcdGuard282(state.plusHost==host,blocked,pushing,destination,
                              trip.landed,current,current&&nativeVisible246(bar,item,host));
            if(phase==WCDPass282)return NO;
        }else if(state.return281.item!=item||state.return281.host!=host||
                 state.return281.bar!=bar||state.return281.window!=bar.window)return NO;
        leased=YES;
    }
    // These are the original getters, never a second write or a synthetic
    // background. Fail open if UIKit has already changed the property.
    BOOL unchanged=share?(sharingAPI239(item)&&!profileShares268(item)):
                         (emptyBackgroundAPI513(item)&&!emptyBackgroundGet513(item));
    BOOL foreground=page.viewIfLoaded.window==bar.window&&!host.hidden&&!host.layer.hidden;
    BOOL conflict=objc_getAssociatedObject(host,&SteadyGlassKey)!=nil||
        objc_getAssociatedObject(host,&ProfileRejectedKey262)!=nil||
        objc_getAssociatedObject(host,&ProfileRejectedKey268)!=nil||!groupRoomAllowed545();
    if(!wcdRetain281(pair,share,leased,unchanged,foreground,conflict,tracking))return NO;
    if(phase==WCDPush282)homePush282++;
    else if(phase==WCDSteady282)homeIdle282++;
    else if(!pair)homePinned281++;else if(share)sharePinned281++;else splitPinned281++;
    return YES;
}

// A class-local override only on MMBarButtonItem. Inherited UIKit methods
// must never be modified. Pass the original IMP exactly one value per call.
static void installButton281(Class cls,SEL sel,BOOL share){
    unsigned bit=share?2:1;
    if(guardMask281&bit)return;
    Method m=class_getInstanceMethod(cls,sel);
    if(!m||method_getNumberOfArguments(m)!=3||!wcgArg(m,2,"Bc"))return;
    char result[16]={0};method_getReturnType(m,result,sizeof(result));
    if(strcmp(result,"v"))return;
    void (*previous)(id,SEL,BOOL)=(void(*)(id,SEL,BOOL))method_getImplementation(m);
    if(!previous)return;
    IMP replacement=imp_implementationWithBlock(^(UIBarButtonItem *item,BOOL requested){
        static BOOL evaluating;
        BOOL value=requested;
        if(requested&&NSThread.isMainThread&&!evaluating&&object_getClass(item)==cls){
            id claim=objc_getAssociatedObject(item,&GlobalNavBackgroundClaim546);
            if([claim isKindOfClass:WCDVisibleClaim242.class]){
                evaluating=YES;
                @try{if(keepButton281(item,claim,share))value=NO;}
                @catch(__unused NSException *e){value=requested;}
                @finally{evaluating=NO;}
            }
        }
        previous(item,sel,value);
    });
    if(!replacement)return;
    if(!class_addMethod(cls,sel,replacement,method_getTypeEncoding(m))){
        if(m==class_getInstanceMethod(class_getSuperclass(cls),sel)||class_getInstanceMethod(cls,sel)!=m||
           method_getImplementation(m)!=(IMP)previous){imp_removeBlock(replacement);return;}
        method_setImplementation(m,replacement);
    }
    guardMask281|=bit;
}
static void installOwnedButtons281(void){
    Class cls=NSClassFromString(@"MMBarButtonItem");
    if(!cls||cls==UIBarButtonItem.class||![cls isSubclassOfClass:UIBarButtonItem.class]||!supportsGlassOS661())return;
    installButton281(cls,NSSelectorFromString(@"setHidesSharedBackground:"),NO);
    installButton281(cls,NSSelectorFromString(@"setSharesBackground:"),YES);
}
