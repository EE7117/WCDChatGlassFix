// Item attachment and the table's changed-row path are independent of the
// bar fingerprint. Coalesce host signals per owner. Never inspect a coordinator
// during bar layout or retain a disappearing page to perform the check.
static void profileQueue274(UIViewController *page,UINavigationBar *bar,UIView *host){
    if(!NSThread.isMainThread||!bar.window||bar.topItem!=page.navigationItem||
       visualFinishing||!On176(G_master)||!On176(G_contacts_profile)||!sides176())return;
    WCDGlobalGlassBar544 *state=objc_getAssociatedObject(bar,&GlobalNavBarStateKey544);
    if(!state||state.transitioning||state.nav.topViewController!=page||
       !profileReady274(state,page)||NSProcessInfo.processInfo.lowPowerModeEnabled)return;
    NSArray<UIBarButtonItem *> *items=bar.topItem.rightBarButtonItems;
    if(items.count!=2||(host&&host!=items.firstObject.customView&&host!=items.lastObject.customView))return;
    // A changed profile row can share the very transaction that clears
    // both glyphs. Its old presentation contents are only available before
    // that transaction commits. No layout is requested by this check.
    if(!host&&!visualBarLayout518&&!state.priming666&&!state.reconciling596&&
       !state.nav.transitionCoordinator.isAnimated&&!page.transitionCoordinator.isAnimated){
        @try{profileForeground273(state,page);}@catch(__unused NSException *exception){}
        return;
    }
    if(state.glyphPending274==bar.topItem)return;
    __weak WCDGlobalGlassBar544 *weakState=state;
    __weak UIViewController *weakPage=page;
    __weak UINavigationItem *owner=bar.topItem;
    NSUInteger epoch=state.transitionEpoch;
    state.glyphPending274=owner;
    glyphQueued274++;
    dispatch_async(dispatch_get_main_queue(),^{
        WCDGlobalGlassBar544 *live=weakState;
        UIViewController *current=weakPage;
        UINavigationItem *item=owner;
        if(!live||!item||epoch!=live.transitionEpoch||live.glyphPending274!=item)return;
        live.glyphPending274=nil;
        if(!current||live.bar.topItem!=item||current.navigationItem!=item||
           live.nav.topViewController!=current||live.transitioning||visualBarLayout518||
           live.priming666||live.reconciling596||live.nav.transitionCoordinator.isAnimated||
           current.transitionCoordinator.isAnimated)return;
        @try{profileForeground273(live,current);}@catch(__unused NSException *exception){}
    });
}

// Passive, bounded observation of the two foregrounds after a repeated
// split configuration. UIKit can install the reveal after host layout,
// without another change to the bar fingerprint. Never request frames.
static void profileStop275(WCDGlobalGlassBar544 *state){
    if(@available(iOS 18.0,*)){
        UIUpdateLink *link=state.glyphLink275;
        link.enabled=NO;
    }
    state.glyphLink275=nil;state.glyphOwner275=nil;state.glyphUntil275=0;
}
static void profileWatch275(WCDGlobalGlassBar544 *state,UIViewController *page){
    if(@available(iOS 18.0,*)){
        if(!NSThread.isMainThread||state.transitioning||state.nav.topViewController!=page||
           !profilePage525(page)||!state.bar.window||state.bar.topItem!=page.navigationItem||
           !profileReady274(state,page)||NSProcessInfo.processInfo.thermalState>=NSProcessInfoThermalStateSerious)return;
        CFTimeInterval now=CACurrentMediaTime();
        if(state.glyphOwner275==page.navigationItem&&state.glyphLink275&&now<state.glyphUntil275)return;
        profileStop275(state);
        __weak WCDGlobalGlassBar544 *weak=state;
        __weak UIViewController *target=page;
        NSUInteger epoch=state.transitionEpoch;
        __block unsigned remaining=6;
        UIUpdateLink *link=[UIUpdateLink updateLinkForView:state.bar];
        link.requiresContinuousUpdates=NO;
        [link addActionToPhase:UIUpdateActionPhase.beforeCATransactionCommit
            handler:^(UIUpdateLink *current,__unused UIUpdateInfo *info){
                WCDGlobalGlassBar544 *live=weak;
                UIViewController *owner=target;
                if(!live||live.glyphLink275!=current){current.enabled=NO;return;}
                if(!owner||live.transitionEpoch!=epoch||live.transitioning||
                   live.nav.topViewController!=owner||live.glyphOwner275!=live.bar.topItem||
                   live.bar.topItem!=owner.navigationItem||!live.bar.window||
                   CACurrentMediaTime()>=live.glyphUntil275||!remaining||
                   UIApplication.sharedApplication.applicationState!=UIApplicationStateActive||
                   NSProcessInfo.processInfo.lowPowerModeEnabled||visualGestureActive(live.nav)){
                    profileStop275(live);return;
                }
                remaining--;
                unsigned long prior=glyphPairs273+glyphBlurPairs275;
                if(!visualBarLayout518&&!live.priming666&&!live.reconciling596&&
                   !live.nav.transitionCoordinator.isAnimated&&!owner.transitionCoordinator.isAnimated){
                    glyphTicks275++;
                    @try{profileForeground273(live,owner);}@catch(__unused NSException *exception){remaining=0;}
                }
                if(!remaining||prior!=glyphPairs273+glyphBlurPairs275)profileStop275(live);
            }];
        state.glyphUntil275=now+.15;
        state.glyphOwner275=page.navigationItem;
        state.glyphLink275=link;
        link.enabled=YES;
        glyphArmed275++;
    }
}
