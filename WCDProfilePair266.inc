#import "WCDProfilePolicy266.h"
// The profile pair stays on UIKit's shared material for its whole lifetime.
// Sizes are recognition constraints, never new frames for the two controls.
static NSUInteger profileCommits266,profileRollbacks266,profileBeforeWindow266,profileRepairs266;
static NSUInteger profileFirstLayouts266,profileFirstJoined266,profileFirstRequested266;
static double profilePeakMs266;
static NSUInteger profileSettled266,profileCancelled266,profileFirstBacking266;
static NSUInteger profileFirstGlyphs266,profileFirstGap266;
static BOOL profilePair266(UIViewController *page,NSArray<UIBarButtonItem *> *items){
    if(items.count!=2||!profilePage525(page)||items.firstObject==items.lastObject||
       items.firstObject.customView==items.lastObject.customView||
       ![items isEqualToArray:page.navigationItem.rightBarButtonItems])return NO;
    for(UIBarButtonItem *button in items){
        UIView *host=button.customView;
        UIControl *control=declaredControl265(host);
        CGSize size=host.bounds.size;
        if(!nativeShape264(button,control)||control.class!=NSClassFromString(@"MMBarButton")||
           button.buttonGroup.barButtonItems.count>1||
           !wcdProfileHost266(size.width,size.height,!host.window))return NO;
    }
    return YES;
}
static UIView *profileJoined266(NSArray<UIBarButtonItem *> *items,UINavigationBar *bar){
    UIView *a=items.firstObject.customView,*b=items.lastObject.customView;
    if(!bar.window||a.window!=bar.window||b.window!=bar.window)return nil;
    UIView *plate=tracePlate(a,bar);
    if(!plate||plate!=tracePlate(b,bar)||!named(plate,@"UIPlatformGlassInteractionView"))return nil;
    CGRect x=[a convertRect:a.bounds toView:plate],y=[b convertRect:b.bounds toView:plate];
    return wcdProfileJoined266(plate.bounds.size.width,plate.bounds.size.height,
        x.origin.x,x.origin.y,x.size.width,x.size.height,y.origin.x,y.origin.y,y.size.width,y.size.height)?plate:nil;
}

#import "WCDProfileEntry267.inc"

static void profileSettle266(UIViewController *page,BOOL cancelled){
    if(page.navigationItem.rightBarButtonItems.count!=2||!sides176()||!On176(G_contacts_profile))return;
    if(cancelled)profileCancelled266++;else profileSettled266++;
    profileArrival266(page,NO);
    profileSample267(page,page.navigationController.navigationBar,WCDEnd267);
}

// Reserve both hidden items before changing UIKit. Grouping must be
// resolved before either visibility setter can create an individual circle.
static void profileCommit266(WCDGlobalGlassBar544 *state,UIViewController *page,
    NSArray<UIBarButtonItem *> *items,UIView *__strong *hosts,unsigned *plans,BOOL current,BOOL pushing,
    BOOL boundary,NSMutableArray<WCDGlobalGlassItem544 *> *prepared){
    UINavigationItem *owner=page.navigationItem;
    CFTimeInterval start=CACurrentMediaTime();
    [UIView performWithoutAnimation:^{
        WCDGlobalGlassItem544 *written[2]={nil,nil};
        BOOL detached[2]={NO,NO},complete=NO;
        unsigned changed=0,revealed=0;
        @try{
            for(unsigned i=0;i<2;i++){
                if(plans[i]==WCDWait265)continue; // Already visible, no claim.
                UIBarButtonItem *button=items[i];
                WCDGlobalGlassItem544 *existing=globalItem544(state,button);
                if(button.customView!=hosts[i])return;
                detached[i]=!hosts[i].window;
                if(plans[i]==WCDPrepare265){
                    if(existing||objc_getAssociatedObject(button,&GlobalNavBackgroundClaim546)||!emptyBackgroundGet513(button))return;
                    written[i]=nativeClaim264(state,page,button,hosts[i],nil,NO);
                }else{
                    if(!ownsNative265(existing,button,owner))return;
                    written[i]=existing;
                }
            }
            unsigned share=profileShareMask267(state,owner,items);
            // A setter may synchronously rebuild either custom view. Check
            // both original tokens and the current side before each write.
            for(unsigned phase=0;phase<2;phase++)for(unsigned i=0;i<2;i++){
                if(!written[i]||(!phase&&!(share&(1u<<i)))||(phase&&plans[i]==WCDKeep265))continue;
                if(!profileOwnsPair267(state,page,owner,items,hosts,written,current,pushing))return;
                UIBarButtonItem *button=items[i];
                unsigned check=0;
                if(!entryCandidate264(state,page,button,YES,current,!current,NO,NO,&check))return;
                if(!phase){
                    if(profileShares267(button)==1)continue;
                    changed|=1u<<i;
                    if(!profileRequestSharing267(button,(WCDVisibleClaim242 *)written[i].backgroundClaim))return;
                }else if(emptyBackgroundGet513(button)){
                    revealed|=1u<<i;
                    if(!nativeShow264(button)){
                        if(button.customView==hosts[i])
                            objc_setAssociatedObject(hosts[i],&ProfileRejectedKey262,@YES,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
                        return;
                    }
                }
            }
            if(!profileOwnsPair267(state,page,owner,items,hosts,written,current,pushing))return;
            for(unsigned i=0;i<2;i++){
                if(items[i].customView!=hosts[i]||emptyBackgroundGet513(items[i])||
                   (share&&profileShares267(items[i])!=1))return;
            }
            complete=YES;
        }@finally{
            state.measured=NO;
            for(unsigned i=0;i<2;i++){
                WCDGlobalGlassItem544 *entry=written[i];
                if(!entry)continue;
                unsigned action=wcdProfileFinish266(plans[i],complete,complete||ownsNative265(entry,items[i],owner));
                if(!complete){
                    if(action==WCDDiscard266){
                        // A fresh reservation on a replaced view has no paint
                        // to restore. Never hide the replacement's background.
                        if(items[i].customView!=hosts[i]&&
                           objc_getAssociatedObject(items[i],&GlobalNavBackgroundClaim546)==entry.backgroundClaim)
                            objc_setAssociatedObject(items[i],&GlobalNavBackgroundClaim546,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
                        globalDiscard544(state,entry);
                    }
                    if(action==WCDUndoRepair266&&(revealed&(1u<<i))){
                        @try{emptyBackgroundSet513(items[i],YES);}@catch(__unused NSException *e){}
                    }
                    if((changed&(1u<<i))&&ownsNative265(entry,items[i],owner))
                        profileRestoreSharing267(items[i],(WCDVisibleClaim242 *)entry.backgroundClaim);
                    continue;
                }
                if(plans[i]==WCDKeep265)continue;
                if(action==WCDStage266)[prepared addObject:entry];
                else if(revealed&(1u<<i)){state.repairs265++;profileRepairs266++;}
                if(detached[i])state.fresh264++;else state.live264++;
                if(!current)state.early265++;
                if(boundary)state.first265++;
            }
            if(complete){
                profileCommits266++;
                unsigned writes=changed|revealed;
                if((detached[0]&&(writes&1u))||(detached[1]&&(writes&2u)))profileBeforeWindow266++;
            }else profileRollbacks266++;
            profilePeakMs266=MAX(profilePeakMs266,(CACurrentMediaTime()-start)*1000);
        }
    }];
}

// Preserve the system optics. Only clear paint on the verified wrapper.
static void profileMaterial266(WCDGlobalGlassBar544 *state,UIViewController *page,
    UIBarButtonItem *button,UIControl *control,UIView *plate){
    WCDGlobalGlassItem544 *entry=globalItem544(state,button);
    if(!ownsNative265(entry,button,page.navigationItem)||control.tracking||control.highlighted)return;
    WCDVisibleClaim242 *claim=(WCDVisibleClaim242 *)entry.backgroundClaim;
    UIView *host=button.customView;
    UIColor *fill=host.backgroundColor;
    BOOL opaqueFill=fill&&homeNeutralOpaquePaint579(host,fill);
    BOOL veil=fill&&!opaqueFill&&profileNeutralVeil267(host,fill);
    if(!claim.profileFill266&&!opaqueFill&&!veil)return;
    NSArray<UIBarButtonItem *> *items=page.navigationItem.rightBarButtonItems;
    if(!plate||!profilePair266(page,items)||profileJoined266(items,state.bar)!=plate){
        if(claim.profileFill266)[claim restoreProfile266];
        return;
    }
    if(claim.profileHost266!=host&&claim.profileFill266)[claim restoreProfile266];
    UIBarButtonItem *peer=items.firstObject==button?items.lastObject:items.firstObject;
    if(!emptyBackgroundAPI513(peer)||emptyBackgroundGet513(peer))return;
    if(veil){
        UIControl *other=declaredControl265(peer.customView);
        if(!other||other.tracking||other.highlighted||!ownsNative265(globalItem544(state,peer),peer,page.navigationItem)||
           profileShares267(button)!=1||profileShares267(peer)!=1||
           profileBacking267(plate,host,peer.customView)!=WCDLive267)return;
    }
    if((!opaqueFill&&!veil)||host.layer.contents||!host.layer.backgroundColor||
       !CGColorEqualToColor(host.layer.backgroundColor,[fill resolvedColorWithTraitCollection:host.traitCollection].CGColor)||
       !homePlusNativeDraws(plate,host)||!homePlusNativeDraws(plate,peer.customView))return;
    if(!claim.profileFill266)claim.profileOpaque266=host.opaque;
    claim.profileHost266=host;
    claim.profileFill266=fill;
    host.opaque=NO;
    host.backgroundColor=UIColor.clearColor;
    if(veil)profileVeils267++;
    profileClears266++;
}

// One sample per appearance. This is a layout boundary, not a rendered frame.
static void profileFirstLayout266(UIViewController *page,UINavigationBar *bar){
    if(!objc_getAssociatedObject(page,&ProfileFirstLayoutKey266)||!bar.window||!sides176()||
       !On176(G_contacts_profile)||!groupRoomAllowed545()||visualHoldForBar(bar))return;
    @try{
        NSArray<UIBarButtonItem *> *items=page.navigationItem.rightBarButtonItems;
        if(!profilePair266(page,items))return;
        objc_setAssociatedObject(page,&ProfileFirstLayoutKey266,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
        profileFirstLayouts266++;
        profileSample267(page,bar,WCDFirst267);
        UIView *plate=profileJoined266(items,bar);
        UIView *a=items[0].customView,*b=items[1].customView;
        BOOL backing=plate&&homePlusNativeDraws(plate,a)&&homePlusNativeDraws(plate,b);
        if(plate)profileFirstJoined266++;
        if(backing)profileFirstBacking266++;
        CALayer *root=bar.layer.presentationLayer;
        if(root&&profileLayerVisibility536(profileEntranceIcon536(a).layer.presentationLayer,root)>.05&&
           profileLayerVisibility536(profileEntranceIcon536(b).layer.presentationLayer,root)>.05){
            profileFirstGlyphs266++;
            if(!backing)profileFirstGap266++;
        }
        if(emptyBackgroundAPI513(items[0])&&emptyBackgroundAPI513(items[1])&&
           !emptyBackgroundGet513(items[0])&&!emptyBackgroundGet513(items[1]))profileFirstRequested266++;
        profileRoot267(page,bar);
    }@catch(__unused NSException *exception){}
}
static void profileReport266(UIViewController *page,UINavigationBar *bar,NSMutableString *out){
    [out appendFormat:@"profilePair266 commits=%lu early=%lu repairs=%lu rollback=%lu peakWriteMs=%.3f firstLayouts=%lu firstJoined=%lu firstRequested=%lu firstBacking=%lu firstGlyphs=%lu possibleGap=%lu settled=%lu cancelled=%lu cleared=%lu restored=%lu\n",
        (unsigned long)profileCommits266,(unsigned long)profileBeforeWindow266,(unsigned long)profileRepairs266,
        (unsigned long)profileRollbacks266,profilePeakMs266,(unsigned long)profileFirstLayouts266,
        (unsigned long)profileFirstJoined266,(unsigned long)profileFirstRequested266,
        (unsigned long)profileFirstBacking266,(unsigned long)profileFirstGlyphs266,(unsigned long)profileFirstGap266,
        (unsigned long)profileSettled266,(unsigned long)profileCancelled266,
        (unsigned long)profileClears266,(unsigned long)profileRestores266];
    if(!profilePage525(page)||bar.topItem!=page.navigationItem||page.navigationController.topViewController!=page)return;
    NSArray<UIBarButtonItem *> *items=page.navigationItem.rightBarButtonItems;
    if(!profilePair266(page,items))return;
    UIView *plate=profileJoined266(items,bar);
    UIView *a=items.firstObject.customView,*b=items.lastObject.customView;
    CALayer *live=plate.layer.presentationLayer,*root=bar.layer.presentationLayer;
    NSUInteger budget=32;
    UIVisualEffectView *glass=wcgEffectViewForStyle548(plate,NSClassFromString(@"UIGlassEffect"),wcgGlassStyle548(NO),&budget);
    [out appendFormat:@"profilePlatter266 joined=%d type=%@ regularEffect=%@ model=%@ presentation=%@ foreground=%.2f,%.2f backing=%d,%d\n",
        plate!=nil,globalClassName544(plate),globalClassName544(glass.effect),plate?NSStringFromCGRect(inBar(plate,bar)):@"-",
        profileLayerVisibility536(live,root)>=0?NSStringFromCGRect([live convertRect:live.bounds toLayer:root]):@"-",
        profileHostVisibility536(a,bar),profileHostVisibility536(b,bar),
        homePlusNativeDraws(plate,a),homePlusNativeDraws(plate,b)];
}
