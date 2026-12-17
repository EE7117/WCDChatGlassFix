#import "WCDProfilePolicy267.h"

static NSUInteger profileSharesSet267,profileSharesRestored267,profileShareFailures267;
static NSUInteger profileBeforeTop267,profileBarPass267,profileRootPass267,profileReady267;
static NSUInteger profileRegistered267,profileStarts267,profileStartJoined267,profileStartBacking267,profileStartGlyphs267;
static NSUInteger profileSplit267,profileFirstShared267,profileFirstModel267,profileFirstLive267,profileUnknown267;
static NSUInteger profileEndJoined267,profileEndBacking267,profileVeils267;
static double profilePeakLayout267;
static char ProfileShareRejected267;

// Use the 239 signature checks. A missing getter is distinct from NO.
static int profileShares267(UIBarButtonItem *button){
    @try{
        if(sharingAPI239(button))
            return ((BOOL(*)(id,SEL))objc_msgSend)(button,NSSelectorFromString(@"sharesBackground"))?1:0;
    }@catch(__unused NSException *e){}
    return -1;
}
static void profileRestoreSharing267(UIBarButtonItem *button,WCDVisibleClaim242 *claim){
    UIView *host=claim.separateHost267;
    if(!host)return;
    claim.separateHost267=nil;
    @try{
        if(button.customView!=host||button.buttonGroup.barButtonItems.count>1||profileShares267(button)!=1)return;
        ((void(*)(id,SEL,BOOL))objc_msgSend)(button,NSSelectorFromString(@"setSharesBackground:"),NO);
        if(profileShares267(button)==0)profileSharesRestored267++;
    }@catch(__unused NSException *e){profileShareFailures267++;}
}
static unsigned profileShareMask267(WCDGlobalGlassBar544 *state,UINavigationItem *owner,
    NSArray<UIBarButtonItem *> *items){
    if(items.count!=2)return 0;
    UIBarButtonItem *a=items[0],*b=items[1];
    if(objc_getAssociatedObject(a.customView,&ProfileShareRejected267)||
       objc_getAssociatedObject(b.customView,&ProfileShareRejected267))return 0;
    return wcdProfileShare267(profileShares267(a),profileShares267(b),
        ownsNative265(globalItem544(state,a),a,owner),ownsNative265(globalItem544(state,b),b,owner));
}
static BOOL profileRequestSharing267(UIBarButtonItem *button,WCDVisibleClaim242 *claim){
    if(!claim||profileShares267(button)!=0)return NO;
    claim.separateHost267=button.customView;
    @try{
        ((void(*)(id,SEL,BOOL))objc_msgSend)(button,NSSelectorFromString(@"setSharesBackground:"),YES);
        if(profileShares267(button)==1){profileSharesSet267++;return YES;}
    }@catch(__unused NSException *e){}
    profileShareFailures267++;
    if(claim.separateHost267&&button.customView==claim.separateHost267)
        objc_setAssociatedObject(button.customView,&ProfileShareRejected267,@YES,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    return NO;
}
static BOOL profileNeutralVeil267(UIView *host,UIColor *fill){
    CGFloat r,g,b,a;
    return [[fill resolvedColorWithTraitCollection:host.traitCollection] getRed:&r green:&g blue:&b alpha:&a]&&
        wcdProfileVeil267(r,g,b,a);
}

static BOOL profileOwnsPair267(WCDGlobalGlassBar544 *state,UIViewController *page,UINavigationItem *owner,
    NSArray<UIBarButtonItem *> *items,UIView *__strong *hosts,WCDGlobalGlassItem544 *__strong *claims,
    BOOL current,BOOL pushing){
    UINavigationBar *bar=state.bar;
    if(page.navigationItem!=owner||(!pushing&&state.nav.topViewController!=page)||
       (current&&(state.nav.topViewController!=page||bar.topItem!=owner||
                  ![items isEqualToArray:globalSideItems544(bar,YES)]))||
       ![owner.rightBarButtonItems isEqualToArray:items])return NO;
    for(unsigned i=0;i<2;i++){
        UIBarButtonItem *button=items[i];
        UIView *host=hosts[i];
        UIControl *control=declaredControl265(host);
        if(button.customView!=host||!control||control.tracking||control.highlighted||
           button.buttonGroup.barButtonItems.count>1||
           (host.window&&(!current||host.window!=bar.window||!isWithin(host,bar)))||
           (claims[i]?!ownsNative265(claims[i],button,owner):
             objc_getAssociatedObject(button,&GlobalNavBackgroundClaim546)!=nil))return NO;
    }
    return YES;
}

// Two circles can each cover their own icon. Require the same layer to
// cover both hosts in the model tree, then repeat on its presentation.
enum { WCDNoBacking267,WCDModel267,WCDLive267 };
static unsigned profileCoverage267(CALayer *layer,UIView *a,UIView *b){
    CALayer *root=a.window.layer;
    if(!homePlusLayerCovers(layer,a.layer,root)||!homePlusLayerCovers(layer,b.layer,root))return WCDNoBacking267;
    CALayer *live=layer.presentationLayer,*window=root.presentationLayer;
    return homePlusLayerCovers(live,a.layer.presentationLayer,window)&&
           homePlusLayerCovers(live,b.layer.presentationLayer,window)?WCDLive267:WCDModel267;
}
static unsigned profileBacking267(UIView *plate,UIView *a,UIView *b){
    if(!plate||plate.hidden||plate.layer.hidden||plate.alpha<.80||
       objc_getAssociatedObject(plate.layer,&SideGateOpacityKey)||
       objc_getAssociatedObject(plate.layer,&SuppressKey))return WCDNoBacking267;
    if(originalGlass(plate))return profileCoverage267(plate.layer,a,b);
    unsigned result=WCDNoBacking267,budget=32;
    UIView *p=plate.superview;
    for(unsigned depth=0;p&&depth<10&&![p isKindOfClass:UINavigationBar.class];depth++,p=p.superview){
        if(named(p,@"SwiftUI._UIInheritedView"))for(CALayer *layer in p.layer.sublayers){
            if(!budget--)return result;
            if(layer.class!=CALayer.class||[layer.delegate isKindOfClass:UIView.class]||!compactBackingPaint633(layer))continue;
            unsigned coverage=profileCoverage267(layer,a,b);
            if(coverage==WCDLive267)return coverage;
            if(coverage==WCDModel267)result=coverage;
        }
        if(named(p,@"NavigationBarPlatterContainer"))break;
    }
    return result;
}

enum { WCDFirst267,WCDStart267,WCDEnd267 };
static CGFloat profileFirstWidths267[4];
static void profileSample267(UIViewController *page,UINavigationBar *bar,unsigned phase){
    @try{
        NSArray<UIBarButtonItem *> *items=page.navigationItem.rightBarButtonItems;
        if(!bar.window||bar.topItem!=page.navigationItem||page.navigationController.topViewController!=page||
           !profilePair266(page,items))return;
        UIView *a=items[0].customView,*b=items[1].customView;
        UIView *plate=profileJoined266(items,bar);
        unsigned coverage=profileBacking267(plate,a,b);
        if(phase==WCDFirst267){
            UIView *x=tracePlate(a,bar),*y=tracePlate(b,bar);
            if(x&&y&&x!=y)profileSplit267++;
            profileFirstWidths267[0]=x.bounds.size.width;
            profileFirstWidths267[1]=y.bounds.size.width;
            CALayer *px=x.layer.presentationLayer,*py=y.layer.presentationLayer;
            profileFirstWidths267[2]=px.bounds.size.width;
            profileFirstWidths267[3]=py.bounds.size.width;
            int first=profileShares267(items[0]),second=profileShares267(items[1]);
            if(first<0||second<0)profileUnknown267++;
            if(first==1&&second==1)profileFirstShared267++;
            if(coverage>=WCDModel267)profileFirstModel267++;
            if(coverage==WCDLive267)profileFirstLive267++;
            return;
        }
        BOOL backing=coverage==WCDLive267;
        if(phase==WCDStart267){
            profileStarts267++;
            if(plate)profileStartJoined267++;
            if(backing)profileStartBacking267++;
            CALayer *root=bar.layer.presentationLayer;
            if(root&&profileLayerVisibility536(profileEntranceIcon536(a).layer.presentationLayer,root)>.05&&
               profileLayerVisibility536(profileEntranceIcon536(b).layer.presentationLayer,root)>.05)profileStartGlyphs267++;
        }else{
            if(plate)profileEndJoined267++;
            if(backing)profileEndBacking267++;
        }
    }@catch(__unused NSException *e){}
}

// Resolve UIKit's outstanding layout in the current transaction. No view
// is moved, animated, snapshotted or retained. Never re-enter bar layout
// from barLayout, and never lay out a detached or outgoing platter.
static void profileRoot267(UIViewController *page,UINavigationBar *bar){
    @try{
        WCGProfileEntrance536 *entry=objc_getAssociatedObject(page,&ProfileEntranceKey536);
        if(!entry||entry.appeared||entry.bar!=bar||entry.platterLayout267||visualFinishing||
           !sides176()||!On176(G_contacts_profile)||!groupRoomAllowed545()||flatListMaterials592()||bar.hidden||
           page.navigationController.navigationBarHidden||!profileEntranceCurrent536(entry)||
           UIApplication.sharedApplication.applicationState!=UIApplicationStateActive)return;
        WCDGlobalGlassBar544 *state=objc_getAssociatedObject(bar,&GlobalNavBarStateKey544);
        if(!state||state.nav!=page.navigationController||state.reconciling596||state.priming666)return;
        NSArray<UIBarButtonItem *> *items=page.navigationItem.rightBarButtonItems;
        if(!profilePair266(page,items)||![items isEqualToArray:globalSideItems544(bar,YES)])return;
        for(UIBarButtonItem *button in items){
            unsigned plan=0;
            if(profileShares267(button)!=1||!ownsNative265(globalItem544(state,button),button,page.navigationItem)||
               !entryCandidate264(state,page,button,YES,YES,NO,NO,NO,&plan)||plan!=WCDKeep265)return;
        }
        UIView *a=items[0].customView,*b=items[1].customView;
        UIView *root=sideRootFor(a,bar);
        BOOL common=root&&root==sideRootFor(b,bar)&&root.window==bar.window&&isWithin(root,bar);
        if(common&&(root.hidden||root.layer.hidden||objc_getAssociatedObject(root.layer,&SideGateOpacityKey)||
                    objc_getAssociatedObject(root.layer,&SuppressKey)))return;
        UIView *plate=profileJoined266(items,bar);
        BOOL ready=plate&&profileBacking267(plate,a,b)>=WCDModel267;
        unsigned action=wcdProfileLayout267(bar.topItem==page.navigationItem,visualFinishing,
            ready,common,visualBarLayout518,entry.barLayout267,entry.platterLayout267);
        if(action==WCDWait267)return;
        CFTimeInterval start=CACurrentMediaTime();
        if(action==WCDBar267){
            entry.barLayout267=YES;
            profileBarPass267++;
            [bar layoutIfNeeded];
        }else{
            entry.platterLayout267=YES;
            profileRootPass267++;
            state.priming666=YES;
            @try{
                [root setNeedsLayout];
                [root layoutIfNeeded];
            }@finally{state.priming666=NO;state.measured=NO;}
            if(profileEntranceCurrent536(entry)&&[page.navigationItem.rightBarButtonItems isEqualToArray:items]&&
               items[0].customView==a&&items[1].customView==b&&profileJoined266(items,bar))profileReady267++;
        }
        profilePeakLayout267=MAX(profilePeakLayout267,(CACurrentMediaTime()-start)*1000);
    }@catch(__unused NSException *e){}
}
static void profilePrime267(UIViewController *page){
    WCGProfileEntrance536 *entry=objc_getAssociatedObject(page,&ProfileEntranceKey536);
    if(!entry||entry.appeared||visualBarLayout518||visualFinishing)return;
    profileArrival266(page,NO);
    profileRoot267(page,entry.bar);
}
static void profileTransition267(UIViewController *page){
    @try{
        WCGProfileEntrance536 *entry=objc_getAssociatedObject(page,&ProfileEntranceKey536);
        if(!entry||entry.appeared||visualBarLayout518||visualFinishing||!sides176()||!On176(G_contacts_profile)||
           !groupRoomAllowed545()||!profilePair266(page,page.navigationItem.rightBarButtonItems))return;
        profilePrime267(page);
        if(entry.coordinated267)return;
        id<UIViewControllerTransitionCoordinator> coordinator=page.transitionCoordinator?:page.navigationController.transitionCoordinator;
        if(!coordinator.isAnimated||coordinator.isInteractive||
           [coordinator viewControllerForKey:UITransitionContextToViewControllerKey]!=page)return;
        __weak WCGProfileEntrance536 *weakEntry=entry;
        entry.coordinated267=[coordinator animateAlongsideTransition:^(id<UIViewControllerTransitionCoordinatorContext> context){
            WCGProfileEntrance536 *live=weakEntry;
            UIViewController *target=live.page;
            if(!live||!target||context.isCancelled||objc_getAssociatedObject(target,&ProfileEntranceKey536)!=live||
               !profileEntranceCurrent536(live))return;
            profilePrime267(target);
            profileSample267(target,live.bar,WCDStart267);
        } completion:nil];
        if(entry.coordinated267)profileRegistered267++;
    }@catch(__unused NSException *e){}
}

static void profileReport267(NSMutableString *out){
    [out appendFormat:@"profilePair267 beforeTop=%lu shareWrites=%lu shareRestores=%lu shareFailures=%lu barPass=%lu rootPass=%lu joinedAfterRoot=%lu peakLayoutMs=%.3f firstLayouts=%lu firstShared=%lu shareUnknown=%lu firstSplit=%lu firstModel=%lu firstLive=%lu firstJoined=%lu firstBacking=%lu firstGlyphs=%lu possibleGap=%lu lastFirstWidths=%.1f,%.1f presentation=%.1f,%.1f registered=%lu starts=%lu startJoined=%lu startBacking=%lu startGlyphs=%lu endJoined=%lu endBacking=%lu veils=%lu\n",
        (unsigned long)profileBeforeTop267,(unsigned long)profileSharesSet267,(unsigned long)profileSharesRestored267,
        (unsigned long)profileShareFailures267,(unsigned long)profileBarPass267,(unsigned long)profileRootPass267,
        (unsigned long)profileReady267,profilePeakLayout267,
        (unsigned long)profileFirstLayouts266,(unsigned long)profileFirstShared267,
        (unsigned long)profileUnknown267,(unsigned long)profileSplit267,(unsigned long)profileFirstModel267,(unsigned long)profileFirstLive267,
        (unsigned long)profileFirstJoined266,(unsigned long)profileFirstBacking266,
        (unsigned long)profileFirstGlyphs266,(unsigned long)profileFirstGap266,
        profileFirstWidths267[0],profileFirstWidths267[1],profileFirstWidths267[2],profileFirstWidths267[3],
        (unsigned long)profileRegistered267,(unsigned long)profileStarts267,(unsigned long)profileStartJoined267,(unsigned long)profileStartBacking267,
        (unsigned long)profileStartGlyphs267,(unsigned long)profileEndJoined267,(unsigned long)profileEndBacking267,
        (unsigned long)profileVeils267];
}
