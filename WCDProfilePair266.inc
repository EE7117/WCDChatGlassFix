#import "WCDProfilePolicy266.h"
// The profile pair stays on UIKit's shared material for its whole lifetime.
// Sizes are recognition constraints, never new frames for the two controls.
static NSUInteger profileCommits266,profileRollbacks266,profileBeforeWindow266,profileRepairs266;
static NSUInteger profileFirstLayouts266,profileFirstJoined266,profileFirstRequested266;
static double profilePeakMs266;
static NSUInteger profileSettled266,profileCancelled266,profileFirstBacking266;
static NSUInteger profileFirstGlyphs266,profileFirstGap266;
static void profileSettle266(UIViewController *page,BOOL cancelled){
    if(page.navigationItem.rightBarButtonItems.count!=2||!sides176()||!On176(G_contacts_profile))return;
    if(cancelled)profileCancelled266++;else profileSettled266++;
    profileArrival266(page,NO);
}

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

// Only the two visibility requests opt out of inherited UIView animations.
// Both the navigation transition and the controls' press animations stay native.
static void profileCommit266(WCDGlobalGlassBar544 *state,UIViewController *page,
    NSArray<UIBarButtonItem *> *items,UIView *__strong *hosts,unsigned *plans,BOOL current,BOOL pushing,
    BOOL boundary,NSMutableArray<WCDGlobalGlassItem544 *> *prepared){
    UINavigationBar *bar=state.bar;
    UINavigationItem *owner=page.navigationItem;
    CFTimeInterval start=CACurrentMediaTime();
    [UIView performWithoutAnimation:^{
        WCDGlobalGlassItem544 *written[2]={nil,nil};
        BOOL detached[2]={NO,NO},complete=NO;
        @try{
            for(unsigned i=0;i<2;i++){
                if(plans[i]!=WCDPrepare265&&plans[i]!=WCDRepair265)continue;
                if(page.navigationItem!=owner||(!pushing&&state.nav.topViewController!=page)||
                   (current&&bar.topItem!=owner)||![owner.rightBarButtonItems isEqualToArray:items]||
                   items[0].customView!=hosts[0]||items[1].customView!=hosts[1])return;
                UIBarButtonItem *button=items[i];
                if(!emptyBackgroundGet513(button))continue;
                // UIKit may exchange either host while applying the first flag.
                unsigned check=0;
                if(i&&(!entryCandidate264(state,page,button,YES,current,!current,NO,NO,&check)||check!=plans[i]))return;
                detached[i]=!hosts[i].window;
                written[i]=nativeReveal264(state,page,button,hosts[i],globalItem544(state,button),plans[i]==WCDRepair265);
                if(!written[i]){
                    if(button.customView==hosts[i])
                        objc_setAssociatedObject(hosts[i],&ProfileRejectedKey262,@YES,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
                    return;
                }
            }
            if(page.navigationItem!=owner||(!pushing&&state.nav.topViewController!=page)||
               (current&&bar.topItem!=owner)||![owner.rightBarButtonItems isEqualToArray:items])return;
            for(unsigned i=0;i<2;i++){
                if(items[i].customView!=hosts[i]||emptyBackgroundGet513(items[i])||
                   (written[i]&&!ownsNative265(written[i],items[i],owner)))return;
            }
            complete=YES;
        }@finally{
            state.measured=NO;
            for(unsigned i=0;i<2;i++){
                WCDGlobalGlassItem544 *entry=written[i];
                if(!entry)continue;
                unsigned action=wcdProfileFinish266(plans[i],complete,complete||ownsNative265(entry,items[i],owner));
                if(!complete){
                    if(action==WCDDiscard266)globalDiscard544(state,entry);
                    if(action==WCDUndoRepair266)emptyBackgroundSet513(items[i],YES);
                    continue;
                }
                if(action==WCDStage266)[prepared addObject:entry];
                else{state.repairs265++;profileRepairs266++;}
                if(detached[i])state.fresh264++;else state.live264++;
                if(!current)state.early265++;
                if(boundary)state.first265++;
            }
            if(complete){
                profileCommits266++;
                if(detached[0]||detached[1])profileBeforeWindow266++;
            }else profileRollbacks266++;
            profilePeakMs266=MAX(profilePeakMs266,(CACurrentMediaTime()-start)*1000);
        }
    }];
}

// Leave the system optics intact. Only a neutral opaque fill on our exact
// wrapper can obscure the shared rim. Never change the button or its platter.
static void profileMaterial266(WCDGlobalGlassBar544 *state,UIViewController *page,
    UIBarButtonItem *button,UIControl *control,UIView *plate){
    WCDGlobalGlassItem544 *entry=globalItem544(state,button);
    if(!ownsNative265(entry,button,page.navigationItem)||control.tracking||control.highlighted)return;
    WCDVisibleClaim242 *claim=(WCDVisibleClaim242 *)entry.backgroundClaim;
    UIView *host=button.customView;
    UIColor *fill=host.backgroundColor;
    BOOL opaqueFill=fill&&homeNeutralOpaquePaint579(host,fill);
    if(!claim.profileFill266&&!opaqueFill)return;
    NSArray<UIBarButtonItem *> *items=page.navigationItem.rightBarButtonItems;
    if(!plate||!profilePair266(page,items)||profileJoined266(items,state.bar)!=plate){
        if(claim.profileFill266)[claim restoreProfile266];
        return;
    }
    if(claim.profileHost266!=host&&claim.profileFill266)[claim restoreProfile266];
    UIBarButtonItem *peer=items.firstObject==button?items.lastObject:items.firstObject;
    if(!emptyBackgroundAPI513(peer)||emptyBackgroundGet513(peer))return;
    if(!opaqueFill||host.layer.contents||!host.layer.backgroundColor||
       !CGColorEqualToColor(host.layer.backgroundColor,[fill resolvedColorWithTraitCollection:host.traitCollection].CGColor)||
       !homePlusNativeDraws(plate,host)||!homePlusNativeDraws(plate,peer.customView))return;
    if(!claim.profileFill266)claim.profileOpaque266=host.opaque;
    claim.profileHost266=host;
    claim.profileFill266=fill;
    host.opaque=NO;
    host.backgroundColor=UIColor.clearColor;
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
