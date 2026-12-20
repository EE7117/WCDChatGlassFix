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
static BOOL keepButton281(UIBarButtonItem *item,WCDVisibleClaim242 *claim,BOOL share){
    WCDGlobalGlassItem544 *entry=claim.entry281;
    UIViewController *page=claim.page281;
    if(!entry||!page||entry.button!=item||entry.backgroundClaim!=claim||!sides176()||
       !topPage176(page)||visualFinishing||page.presentedViewController||
       UIApplication.sharedApplication.applicationState!=UIApplicationStateActive)return NO;
    UINavigationController *nav=page.navigationController;
    if(!nav.isViewLoaded||nav.topViewController!=page||nav.navigationBarHidden)return NO;
    UINavigationBar *bar=nav.navigationBar;
    UINavigationItem *owner=entry.owner;
    UIView *host=entry.host;
    if(!owner||owner!=page.navigationItem||owner!=bar.topItem||!host||host!=item.customView||
       !bar.window||bar.window!=host.window||bar.hidden||!isWithin(host,bar)||
       !ownsNative265(entry,item,owner)||item.buttonGroup.barButtonItems.count>1||
       objc_getAssociatedObject(item,&PlusCompactLease522Key)||
       objc_getAssociatedObject(item,&ProfileCapsuleItemKey528)||
       objc_getAssociatedObject(host.layer,&SideGateOpacityKey))return NO;
    BOOL pair=[claim isKindOfClass:WCDProfileClaim268.class];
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
        WCGCardState *state=objc_getAssociatedObject(page,&CardStateKey);
        if(share||right.count!=1||right.firstObject!=item||!homeNativeBar637(page,bar)||
           state.return281.item!=item||state.return281.host!=host||state.return281.bar!=bar||state.return281.window!=bar.window||
           steadyMerged512(host,bar)||!On176(G_home_plus)||!On176(G_home))return NO;
        UIControl *control=tabControl265(page,item,host);
        if(!control.enabled)return NO;
        tracking=control.highlighted||control.tracking;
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
    if(!pair)homePinned281++;else if(share)sharePinned281++;else splitPinned281++;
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
