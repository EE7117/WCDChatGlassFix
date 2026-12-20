#import "WCDButtonPolicy242.h"
// Use the existing global adapter's verified hosts instead of a page-name
// list. The timeline, Flutter slots and leased items keep their own owners.
static BOOL nativeButtonPage242(UIViewController *page){
    return page&&supportsGlassOS661()&&!momentsBarKind628(addressBookKind558(page))&&
        !flutterWrapper666(page)&&!flutterTransferPage598(page);
}
static BOOL nativeShape264(UIBarButtonItem *button,UIControl *control){
    UIView *host=button.customView;
    NSString *name=NSStringFromClass(control.class);
    return control&&host&&isWithin(control,host)&&
        [NSStringFromClass(button.class) isEqualToString:@"MMBarButtonItem"]&&
        [NSStringFromClass(host.class) isEqualToString:@"MMBarItemCustomView"]&&
        ([name isEqualToString:@"MMBarButton"]||[name isEqualToString:@"MMNavigationAdaptiveButton"]||
         [name isEqualToString:@"MMNavigationStandardButton"]);
}
static BOOL nativeControl246(UIBarButtonItem *button,UIControl *control,UINavigationBar *bar){
    UIView *host=button.customView;
    return bar.window&&host.window==bar.window&&isWithin(host,bar)&&nativeShape264(button,control);
}
// Two independent buttons can share a side. Never split a UIKit group or
// change the neighbouring item's flags. Each item still passes its own
// geometry, material, badge and ownership checks in globalApplyItem544.
static BOOL nativeDeclaredPair264(NSArray *items,UIBarButtonItem *button,UINavigationBar *bar,BOOL right){
    if(items.count!=2||![items containsObject:button]||items.firstObject==items.lastObject)return NO;
    NSArray *declared=right?bar.topItem.rightBarButtonItems:bar.topItem.leftBarButtonItems;
    if(![declared isEqualToArray:items])return NO;
    UIBarButtonItem *other=items.firstObject==button?items.lastObject:items.firstObject;
    return other.customView!=button.customView&&other.buttonGroup.barButtonItems.count<=1&&
        button.buttonGroup.barButtonItems.count<=1;
}
static BOOL nativePair246(NSArray *items,UIBarButtonItem *button,UINavigationBar *bar,BOOL right){
    if(!nativeDeclaredPair264(items,button,bar,right))return NO;
    UIBarButtonItem *other=items.firstObject==button?items.lastObject:items.firstObject;
    return nativeControl246(other,globalForeground544(other.customView),bar);
}
static BOOL profileConfigure268(WCDGlobalGlassItem544 *entry,UIBarButtonItem *button,UIView *host);
static BOOL profileIdle273(WCDGlobalGlassBar544 *state,UIViewController *page);
static void profileWatch275(WCDGlobalGlassBar544 *state,UIViewController *page);
static unsigned long glyphRefresh273;
// One restore token for the early request and subsequent reconciliation.
static WCDGlobalGlassItem544 *nativeReveal264(WCDGlobalGlassBar544 *state,UIViewController *page,
    UIBarButtonItem *button,UIView *host,WCDGlobalGlassItem544 *entry,BOOL owned,BOOL split){
    if(!entry){
        entry=[WCDGlobalGlassItem544 new];
        entry.button=button;
        entry.owner=page.navigationItem;
        [state.items addObject:entry];
    }
    if(!owned&&!split){
        entry.backgroundClaim=[WCDVisibleClaim242 new];
        objc_setAssociatedObject(button,&GlobalNavBackgroundClaim546,entry.backgroundClaim,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    }
    entry.host=host;
    entry.settingsOwned597=NO;
    @try{
        if(split){
            if(profileIdle273(state,page)){
                // Only a repeat configuration on the already displayed page.
                __block BOOL ok=NO;
                [UIView performWithoutAnimation:^{ok=profileConfigure268(entry,button,host);}];
                if(ok){
                    glyphRefresh273++;
                    @try{profileWatch275(state,page);}@catch(__unused NSException *e){}
                    return entry;
                }
            }else if(profileConfigure268(entry,button,host))return entry;
        }else{
            emptyBackgroundSet513(button,NO);
            if(!emptyBackgroundGet513(button))return entry;
        }
    }@catch(__unused NSException *exception){}
    globalDiscard544(state,entry);
    return nil;
}
static BOOL nativeRoute242(WCDGlobalGlassBar544 *state,UIViewController *page,
    UIBarButtonItem *button,BOOL right,UIControl *control,WCDGlobalGlassItem544 *entry,
    WCDGlobalBacking544 proof,BOOL external,BOOL candidate,BOOL allowed,BOOL inGlass){
    BOOL owned=[entry.backgroundClaim isKindOfClass:WCDVisibleClaim242.class];
    if(!candidate&&!owned)return NO;
    BOOL scoped=nativeButtonPage242(page);
    if(!scoped&&!owned)return NO;
    UINavigationBar *bar=state.bar;
    UIView *host=button.customView;
    BOOL exact=bar.topItem==page.navigationItem&&page.navigationController.topViewController==page&&
        nativeControl246(button,control,bar);
    NSArray *items=globalSideItems544(bar,right);
    BOOL single=items.count==1&&items.firstObject==button;
    BOOL eligibleSide=button.buttonGroup.barButtonItems.count<=1&&(single||nativePair246(items,button,bar,right));
    BOOL api=supportsGlassOS661()&&emptyBackgroundAPI513(button);
    NSObject *holder=objc_getAssociatedObject(button,&GlobalNavBackgroundClaim546);
    BOOL conflict=external||proof.foreign||proof.legacy||proof.other||proof.exhausted||
        (owned?holder!=entry.backgroundClaim:(holder!=nil||proof.native||proof.container));
    // UIKit can detach its custom child while rebuilding the shared
    // platter. Never flip the flag back in the middle of that exchange.
    // A reveal can temporarily detach the neighbour. Do not restore and
    // re-hide the first button between two layouts of the same declared pair.
    if(owned&&scoped&&api&&!conflict&&entry.owner==bar.topItem&&entry.owner==page.navigationItem&&
       entry.host==host&&bar.window&&!eligibleSide&&nativeDeclaredPair264(items,button,bar,right)){
        UIBarButtonItem *other=items.firstObject==button?items.lastObject:items.firstObject;
        UIView *peer=other.customView;
        if((!host.window||exact)&&peer&&!peer.window&&
           nativeShape264(other,globalForeground544(peer)))return YES;
    }
    if(owned&&scoped&&eligibleSide&&api&&!conflict&&entry.owner==bar.topItem&&
       entry.owner==page.navigationItem&&bar.window&&
       (!host||((!host.window||!control)&&entry.host==host)))return YES;
    BOOL hidden=api&&emptyBackgroundGet513(button);
    unsigned plan=wcdBarPlan242(scoped,exact,eligibleSide,api,conflict,owned,hidden);
    if(plan==WCDRelease242){
        globalDiscard544(state,entry);
        return YES;
    }
    if(plan==WCDSkip242)return NO;
    if(plan==WCDKeep242){
        if(wcdNeedsBacking242(owned,allowed,inGlass,proof.native||proof.container))return NO;
        if(entry&&!owned)globalDiscard544(state,entry);
        if(owned&&(inGlass||proof.native||proof.container)){
            [entry.surface removeFromSuperview];
            entry.surface=nil;
            entry.host=host;
            entry.settingsOwned597=NO;
        }
        return YES;
    }
    entry=nativeReveal264(state,page,button,host,entry,owned,NO);
    if(!entry)return NO;
    // A flag change can cause a synchronous host exchange. Re-evaluate
    // on the next UIKit layout, without attaching anything to the old host.
    if(button.customView!=host||host.window!=bar.window){
        [entry.surface removeFromSuperview];
        entry.surface=nil;
        [bar setNeedsLayout];
        return YES;
    }
    UIView *plate=tracePlate(host,bar);
    BOOL placed=plate&&named(plate,@"UIPlatformGlassInteractionView")&&isWithin(host,plate);
    if(!placed&&allowed){
        WCDGlobalBacking544 now=globalBacking544(host,bar,plate);
        if(wcdNeedsBacking242(YES,!now.foreign&&!now.legacy&&!now.other&&!now.exhausted,
                              placed,now.native||now.container))return NO;
    }
    [entry.surface removeFromSuperview];
    entry.surface=nil;
    return YES;
}

// Our own settings entry is a custom UIControl. Keep its measured Core Text
// label and its action, and isolate its background from adjacent bar items.
static BOOL nativeManager242(UIBarButtonItem *item,BOOL enabled){
    if(!item||![item.customView isKindOfClass:WCDManagerButton181.class]||
       !supportsGlassOS661()||!emptyBackgroundAPI513(item))return NO;
    @try{
        if(!enabled){emptyBackgroundSet513(item,YES);return NO;}
        if(item.buttonGroup.barButtonItems.count>1)return YES;
        if(!sharingAPI239(item)){emptyBackgroundSet513(item,YES);return NO;}
        if(((BOOL(*)(id,SEL))objc_msgSend)(item,NSSelectorFromString(@"sharesBackground")))
            ((void(*)(id,SEL,BOOL))objc_msgSend)(item,NSSelectorFromString(@"setSharesBackground:"),NO);
        emptyBackgroundSet513(item,NO);
        return !emptyBackgroundGet513(item);
    }@catch(__unused NSException *e){return NO;}
}
