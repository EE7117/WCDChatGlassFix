// Contact pages previously reserved both sides for a passive local surface.
// Hand verified items to the existing UIKit owner, including the second
// right item. Do not change sharesBackground, actions, artwork or hit tests.
static char ProfileRejectedKey262;
static BOOL profileNativeSlot262(UIViewController *page,UINavigationBar *bar,UIBarButtonItem *button,BOOL right){
    if(!button||!contactNavigationPage529(page)||bar.topItem!=page.navigationItem||
       page.navigationController.topViewController!=page||page.navigationController.navigationBar!=bar||
       !nativeButtonPage242(page)||!globalBarSupported544(bar)||NSProcessInfo.processInfo.lowPowerModeEnabled||
       !emptyBackgroundAPI513(button)||objc_getAssociatedObject(button,&PlusCompactLease522Key))return NO;
    UIView *host=button.customView;
    if(!nativeControl246(button,globalForeground544(host),bar)||
       objc_getAssociatedObject(host,&ProfileRejectedKey262)||objc_getAssociatedObject(host,&SteadyGlassKey))return NO;
    NSArray<UIBarButtonItem *> *items=globalSideItems544(bar,right);
    BOOL pair=right&&items.count==2&&nativePair246(items,button,bar,YES);
    if(!wcdProfileSide262((unsigned)items.count,right,[items indexOfObjectIdenticalTo:button]!=NSNotFound,
                          pair,button.buttonGroup.barButtonItems.count>1))return NO;
    UIView *plate=tracePlate(host,bar);
    if(!plate||!named(plate,@"UIPlatformGlassInteractionView")||!isWithin(host,plate))return NO;
    CGRect frame=inBar(host,bar);
    if(!goodRect(frame)||(right?CGRectGetMidX(frame)<=CGRectGetMidX(bar.bounds):
                         CGRectGetMidX(frame)>=CGRectGetMidX(bar.bounds)))return NO;
    if(pair){
        UIBarButtonItem *other=items.firstObject==button?items.lastObject:items.firstObject;
        UIView *neighbor=tracePlate(other.customView,bar);
        if(!neighbor||!named(neighbor,@"UIPlatformGlassInteractionView"))return NO;
        if(neighbor==plate){
            // UIKit can coalesce two 48x44 items into one 104x44 platter.
            // Retain that result without splitting it or claiming a new group.
            if(emptyBackgroundGet513(button)||!isWithin(other.customView,plate))return NO;
            CGRect a=[host convertRect:host.bounds toView:plate],b=[other.customView convertRect:other.customView.bounds toView:plate];
            return wcdJoined264(plate.bounds.size.width,plate.bounds.size.height,
                a.origin.x,a.origin.y,a.size.width,a.size.height,b.origin.x,b.origin.y,b.size.width,b.size.height);
        }
    }
    return wcdProfileGeometry262(host.bounds.size.width,host.bounds.size.height,
                                plate.bounds.size.width,plate.bounds.size.height);
}

static void profileMaterial266(WCDGlobalGlassBar544 *state,UIViewController *page,
    UIBarButtonItem *button,UIControl *control,UIView *plate);
static NSString *profileRoute262(WCDGlobalGlassBar544 *state,UIViewController *page,
    UIBarButtonItem *button,BOOL right,UIControl *control,WCDGlobalGlassItem544 *entry,
    UIView *plate,WCDGlobalBacking544 proof,BOOL external){
    UINavigationBar *bar=state.bar;
    UIView *host=button.customView;
    if(!profileNativeSlot262(page,bar,button,right))return nil;
    if(visualBarLayout518||visualFinishing)return @"profile-wait-layout";
    if(objc_getAssociatedObject(button,&ProfileCapsuleItemKey528))return nil;
    BOOL ours=[entry.backgroundClaim isKindOfClass:WCDVisibleClaim242.class];
    NSObject *holder=objc_getAssociatedObject(button,&GlobalNavBackgroundClaim546);
    if(external||proof.legacy||proof.foreign||proof.other||proof.exhausted||
       proof.owned>(entry.surface.superview==host?1UL:0UL)||
       (ours?holder!=entry.backgroundClaim:holder!=nil))return nil;
    if(!ours&&(proof.native||proof.container)){
        if(entry)globalDiscard544(state,entry);
        return @"profile-existing-glass";
    }
    if(host.hidden||host.layer.hidden||objc_getAssociatedObject(host.layer,&SideGateOpacityKey)||
       objc_getAssociatedObject(sideRootFor(plate,bar).layer,&SideGateOpacityKey))return @"profile-wait-host";
    // The verified platter itself is the interaction host. A momentarily
    // empty SwiftUI layer during a push must not create a second surface.
    if(nativeRoute242(state,page,button,right,control,entry,proof,external,YES,YES,YES)){
        if(right&&profilePage525(page))profileMaterial266(state,page,button,control,plate);
        return @"profile-native-262";
    }
    // A host that rejects a public flag gets the existing fallback once,
    // instead of retrying a setter on every pass through layout.
    if(host==button.customView&&emptyBackgroundGet513(button)){
        objc_setAssociatedObject(host,&ProfileRejectedKey262,@YES,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
        profileCapsuleSchedule525(bar,page);
    }
    return nil;
}

static void profileNativeReport262(UIViewController *page,UINavigationBar *bar,NSMutableString *out){
    if(!contactNavigationPage529(page)||bar.topItem!=page.navigationItem||!bar.window)return;
    NSUInteger slots[2]={0},shown=0,interactive=0,rendered=0,local=0;
    for(NSUInteger side=0;side<2;side++){
        for(UIBarButtonItem *button in globalSideItems544(bar,side!=0)){
            UIView *host=button.customView;
            WCGProfileCapsule525 *old=objc_getAssociatedObject(button,&ProfileCapsuleItemKey528);
            if(old.glass.superview&&old.page==page)local++;
            if(!profileNativeSlot262(page,bar,button,side!=0))continue;
            slots[side]++;
            if(emptyBackgroundGet513(button)||!visible(host,bar))continue;
            shown++;
            UIView *plate=tracePlate(host,bar);
            if(plate.userInteractionEnabled&&host.userInteractionEnabled&&globalForeground544(host).userInteractionEnabled)interactive++;
            if(homePlusNativeDraws(plate,host)||steadyBacking511(host,bar)==1)rendered++;
        }
    }
    NSArray<UIBarButtonItem *> *pair=page.navigationItem.rightBarButtonItems;
    BOOL joined=slots[1]==2&&pair.count==2&&tracePlate(pair.firstObject.customView,bar)==tracePlate(pair.lastObject.customView,bar);
    [out appendFormat:@"profileNative262 left=%lu right=%lu unhidden=%lu interactive=%lu backing=%lu local=%lu joined264=%d\n",
        (unsigned long)slots[0],(unsigned long)slots[1],(unsigned long)shown,
        (unsigned long)interactive,(unsigned long)rendered,(unsigned long)local,joined];
}
