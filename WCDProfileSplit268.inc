#import "WCDProfilePolicy268.h"

// UIKit creates and animates both platters. Never move or recreate the
// original controls, and never infer the grouping from a combined width.
static unsigned long glyphRetained269;
static unsigned long splitWrites268,splitRepeats268,splitRestores268,splitFailures268;
static unsigned long splitTransitions268,splitCancelled268,splitLayouts268;
static double splitLastMs268,splitPeakMs268;
static char ProfileRejectedKey268;
static BOOL profileShares268(UIBarButtonItem *button){
    return ((BOOL(*)(id,SEL))objc_msgSend)(button,NSSelectorFromString(@"sharesBackground"));
}
static void profileSetShares268(UIBarButtonItem *button,BOOL value){
    ((void(*)(id,SEL,BOOL))objc_msgSend)(button,NSSelectorFromString(@"setSharesBackground:"),value);
}
static BOOL profileAPIs268(UIBarButtonItem *button){
    return button.buttonGroup.barButtonItems.count<=1&&sharingAPI239(button)&&emptyBackgroundAPI513(button);
}
// -1 means unavailable. Two already visible items may still share a platter.
static int profileFlags268(NSArray<UIBarButtonItem *> *items){
    if(items.count!=2||items.firstObject==items.lastObject)return -1;
    @try{
        unsigned flags=0;
        for(UIBarButtonItem *button in items){
            if(!profileAPIs268(button)||objc_getAssociatedObject(button.customView,&ProfileRejectedKey268))return -1;
            flags|=wcdProfileFlags268(profileShares268(button),emptyBackgroundGet513(button));
        }
        return (int)flags;
    }@catch(__unused NSException *exception){return -1;}
}
static BOOL profileOwner268(WCDGlobalGlassItem544 *entry,UIBarButtonItem *button,UINavigationItem *owner){
    return owner&&entry.owner==owner&&entry.button==button&&
        [entry.backgroundClaim isKindOfClass:WCDProfileClaim268.class]&&
        objc_getAssociatedObject(button,&GlobalNavBackgroundClaim546)==entry.backgroundClaim;
}

// Reuse the global single-item entry and token. A visible item may still
// need separation. Disable sharing before revealing a hidden background.
static BOOL profileConfigure268(WCDGlobalGlassItem544 *entry,UIBarButtonItem *button,UIView *host){
    UINavigationItem *owner=entry.owner;
    if(!profileAPIs268(button)||button.customView!=host||owner.rightBarButtonItems.count!=2||
       ![owner.rightBarButtonItems containsObject:button]||
       objc_getAssociatedObject(button,&GlobalNavBackgroundClaim546)!=entry.backgroundClaim)return NO;
    WCDProfileClaim268 *claim;
    if([entry.backgroundClaim isKindOfClass:WCDProfileClaim268.class]){
        claim=(WCDProfileClaim268 *)entry.backgroundClaim;
    }else{
        claim=[WCDProfileClaim268 new];
        if([entry.backgroundClaim isKindOfClass:WCDVisibleClaim242.class])claim.changes=WCDHides268;
        entry.backgroundClaim=claim;
        objc_setAssociatedObject(button,&GlobalNavBackgroundClaim546,claim,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    }
    BOOL success=NO;
    @try{
        if(profileShares268(button)){
            if(claim.changes&WCDShares268)splitRepeats268++;
            claim.changes|=WCDShares268;
            splitWrites268++;
            profileSetShares268(button,NO);
        }
        if(!ownsNative265(entry,button,owner)||button.customView!=host||
           owner.rightBarButtonItems.count!=2||![owner.rightBarButtonItems containsObject:button]||
           button.buttonGroup.barButtonItems.count>1||profileShares268(button))return NO;
        if(emptyBackgroundGet513(button)){
            if(claim.changes&WCDHides268)splitRepeats268++;
            claim.changes|=WCDHides268;
            splitWrites268++;
            emptyBackgroundSet513(button,NO);
        }
        success=ownsNative265(entry,button,owner)&&button.customView==host&&
            owner.rightBarButtonItems.count==2&&[owner.rightBarButtonItems containsObject:button]&&
            !profileShares268(button)&&!emptyBackgroundGet513(button);
        return success;
    }@finally{if(!success)splitFailures268++;}
}
static void profileRestore268(UIBarButtonItem *button,WCDProfileClaim268 *claim){
    // Restore visibility first so an originally hidden item cannot flash
    // a joined background as its grouping preference is returned to UIKit.
    unsigned changed=claim.changes;
    claim.changes=0;
    @try{
        if(emptyBackgroundAPI513(button)&&wcdProfileRestore268(changed,WCDHides268,emptyBackgroundGet513(button),
           objc_getAssociatedObject(button,&GlobalNavBackgroundClaim546)==claim)){
            emptyBackgroundSet513(button,YES);
            splitRestores268++;
        }
    }@catch(__unused NSException *exception){splitFailures268++;}
    @try{
        if(sharingAPI239(button)&&wcdProfileRestore268(changed,WCDShares268,profileShares268(button),
           objc_getAssociatedObject(button,&GlobalNavBackgroundClaim546)==claim)){
            profileSetShares268(button,YES);
            splitRestores268++;
        }
    }@catch(__unused NSException *exception){splitFailures268++;}
}

static NSString *profileRoute268(WCDGlobalGlassBar544 *state,UIViewController *page,
    UIBarButtonItem *button,WCDGlobalGlassItem544 *entry,WCDGlobalBacking544 proof,BOOL external){
    NSArray<UIBarButtonItem *> *items=page.navigationItem.rightBarButtonItems;
    UIView *host=button.customView;
    BOOL split=profileOwner268(entry,button,page.navigationItem);
    // Keep an existing item-owned claim during temporary UIKit host/group exchanges.
    // Never restore and reveal again merely because a transient inspection fails.
    if(split&&On176(G_contacts_profile)&&items.count==2&&[items containsObject:button]&&
       !external&&!proof.foreign&&!proof.legacy&&!proof.other&&!proof.owned&&
       sharingAPI239(button)&&emptyBackgroundAPI513(button)&&
       !profileShares268(button)&&!emptyBackgroundGet513(button)){
        if(host&&nativeShape264(button,declaredControl265(host)))entry.host=host;
        glyphRetained269++;
        return @"profile-split-268";
    }
    // A declared pair can temporarily be regrouped by UIKit during completion.
    // Keep its claim pending rather than restore flags and trigger another rebuild.
    if(split&&On176(G_contacts_profile)&&sides176()&&items.count==2&&
       [items containsObject:button]&&!external&&!proof.foreign&&!proof.legacy&&!proof.other&&!proof.owned&&
       sharingAPI239(button)&&emptyBackgroundAPI513(button)&&
       (!host||!host.window||button.buttonGroup.barButtonItems.count>1||proof.exhausted)){
        return @"profile-pending-272";
    }
    if(!On176(G_contacts_profile)||!profileAPIs268(button)||![items containsObject:button]||
       external||blocked265(proof,page,host,NO)||(entry&&!split&&!ownsNative265(entry,button,page.navigationItem))){
        if(entry)globalDiscard544(state,entry);
        return @"profile-system-268";
    }
    if(!host||profileFlags268(items)!=0||!profileNativeSlot262(page,state.bar,button,YES))
        return @"profile-pending-268";
    if(split&&entry.host!=host)entry.host=host;
    return @"profile-split-268";
}

typedef struct {
    int shares[2],hides[2],joined;
    unsigned containers;
} WCDProfileSample268;
static WCDProfileSample268 splitFirst268={{-1,-1},{-1,-1},0,0};
static BOOL splitBefore268;
static unsigned splitFirstItems268;
static WCDProfileSample268 profileSample268(NSArray<UIBarButtonItem *> *items,UINavigationBar *bar){
    WCDProfileSample268 sample={{-1,-1},{-1,-1},0,0};
    if(items.count!=2)return sample;
    UIView *plates[2]={nil,nil};
    BOOL single[2]={NO,NO};
    for(unsigned i=0;i<2;i++){
        UIBarButtonItem *button=items[i];
        UIView *host=button.customView;
        @try{
            if(sharingAPI239(button))sample.shares[i]=profileShares268(button);
            if(emptyBackgroundAPI513(button))sample.hides[i]=emptyBackgroundGet513(button);
        }@catch(__unused NSException *exception){}
        if(!nativeControl246(button,declaredControl265(host),bar))continue;
        UIView *plate=tracePlate(host,bar);
        if(!named(plate,@"UIPlatformGlassInteractionView")||!isWithin(host,plate))continue;
        plates[i]=plate;
        single[i]=plate.userInteractionEnabled&&wcdProfileGeometry262(host.bounds.size.width,
            host.bounds.size.height,plate.bounds.size.width,plate.bounds.size.height);
    }
    sample.joined=plates[0]&&plates[0]==plates[1];
    sample.containers=wcdIndependent268(single[0],single[1],sample.joined);
    return sample;
}
// Observe the original outer layout once, before any late attachment work.
// A missing or replaced declaration is a missed preflight, never a success.
static void profileFirstLayout268(UIViewController *page,UINavigationBar *bar,
    NSArray<UIBarButtonItem *> *before,BOOL ready){
    if(!profilePage525(page)||!bar.window||bar.topItem!=page.navigationItem||
       objc_getAssociatedObject(page,&ProfileFirstLayoutKey268)||!sides176()||!On176(G_contacts_profile))return;
    @try{
        NSArray<UIBarButtonItem *> *items=page.navigationItem.rightBarButtonItems;
        splitFirst268=profileSample268(items,bar);
        splitFirstItems268=(unsigned)before.count;
        splitBefore268=ready&&items.count==2&&before.firstObject==items.firstObject&&before.lastObject==items.lastObject;
        splitLayouts268++;
        objc_setAssociatedObject(page,&ProfileFirstLayoutKey268,@1,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    }@catch(__unused NSException *exception){}
}
static BOOL profileTransition268(UIViewController *page){
    return profilePage525(page)&&page.navigationItem.rightBarButtonItems.count==2;
}
static void profileDuration268(CFTimeInterval start,BOOL cancelled){
    splitLastMs268=(CACurrentMediaTime()-start)*1000;
    splitPeakMs268=MAX(splitPeakMs268,splitLastMs268);
    splitTransitions268++;
    if(cancelled)splitCancelled268++;
}
static void profileReport268(UIViewController *page,UINavigationBar *bar,NSMutableString *out){
    BOOL current=profileTransition268(page)&&bar.topItem==page.navigationItem&&bar.window&&
        page.navigationController.topViewController==page;
    NSArray<UIBarButtonItem *> *items=current?page.navigationItem.rightBarButtonItems:nil;
    WCDProfileSample268 s=profileSample268(items,bar),f=splitFirst268;
    [out appendFormat:@"profileGlyph269 retained=%lu\n",(unsigned long)glyphRetained269];
    [out appendFormat:@"profileSplit268 current=%d containers=%u joined=%d sharesBackground=%d,%d hidesSharedBackground=%d,%d firstLayouts=%lu firstItems=%u firstReady=%d firstContainers=%u firstJoined=%d firstShares=%d,%d firstHides=%d,%d writes=%lu repeatWrites=%lu restores=%lu failures=%lu transitions=%lu cancelled=%lu transitionMs=%.2f peakMs=%.2f\n",
        current,s.containers,s.joined,s.shares[0],s.shares[1],s.hides[0],s.hides[1],
        splitLayouts268,splitFirstItems268,splitBefore268,f.containers,f.joined,
        f.shares[0],f.shares[1],f.hides[0],f.hides[1],splitWrites268,splitRepeats268,splitRestores268,
        splitFailures268,splitTransitions268,splitCancelled268,splitLastMs268,splitPeakMs268];
    for(UIBarButtonItem *button in items){
        UIView *host=button.customView,*plate=tracePlate(host,bar);
        NSUInteger budget=32;
        UIVisualEffectView *glass=plate?wcgEffectViewForStyle548(plate,NSClassFromString(@"UIGlassEffect"),
            wcgGlassStyle548(NO),&budget):nil;
        [out appendFormat:@" profileItem268 type=%@ regularEffect=%@ rect=%@ backing=%d\n",
            globalClassName544(plate),globalClassName544(glass.effect),plate?NSStringFromCGRect(inBar(plate,bar)):@"-",
            plate&&homePlusNativeDraws(plate,host)];
    }
}
