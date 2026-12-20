// Consume actual bar, host and changed-row events on the main queue. Do not
// register or release update observers from layout / transaction callbacks.
static void profileStop275(WCDGlobalGlassBar544 *state){
    profileRelease279(state);
    state.glyphSettledAt279=0;state.glyphDeferred283=0;
    state.glyphOwner275=nil;state.glyphUntil275=0;
    state.glyphFirst276=nil;state.glyphSecond276=nil;
}
static void profileQueue274(UIViewController *page,UINavigationBar *bar,UIView *host){
    if(!NSThread.isMainThread||!bar.window||bar.topItem!=page.navigationItem||
       visualFinishing||!On176(G_master)||!On176(G_contacts_profile)||!sides176())return;
    WCDGlobalGlassBar544 *state=objc_getAssociatedObject(bar,&GlobalNavBarStateKey544);
    if(!state||state.glyphBusy276||state.transitioning||state.nav.topViewController!=page||
       !profileReady274(state,page)||NSProcessInfo.processInfo.lowPowerModeEnabled||
       NSProcessInfo.processInfo.thermalState>=NSProcessInfoThermalStateCritical)return;
    NSArray<UIBarButtonItem *> *items=bar.topItem.rightBarButtonItems;
    if(items.count!=2||(host&&host!=items.firstObject.customView&&host!=items.lastObject.customView))return;
    // A late item can finish its layout outside the parent bar pass.
    if(host&&!visualBarLayout518&&!state.priming666)profileBoundary280(state,page);
    BOOL light=NSProcessInfo.processInfo.thermalState==NSProcessInfoThermalStateSerious;
    if(light){
        // Never queue the full animation/key inspection at this temperature.
        // Watch actual bar / row refreshes and at most two merged turn ends
        // for a renewed pair. A synchronous host check needs no extra work.
        if(!host&&!visualBarLayout518&&!state.priming666)profileBoundary280(state,page);
        if(state.glyphDeferred283>=2||!profileRenewal276(state,page.navigationItem))return;
    }
    if(state.glyphPending274==bar.topItem){glyphMerged276++;return;}
    if(light){state.glyphDeferred283++;profileQueued283++;}
    __weak WCDGlobalGlassBar544 *weakState=state;
    __weak UIViewController *weakPage=page;
    __weak UINavigationItem *owner=bar.topItem;
    __weak UIWindow *window=bar.window;
    NSUInteger epoch=state.transitionEpoch;
    state.glyphPending274=owner;
    glyphQueued274++;
    dispatch_async(dispatch_get_main_queue(),^{
        WCDGlobalGlassBar544 *live=weakState;
        UIViewController *current=weakPage;
        UINavigationItem *item=owner;
        if(!live||!item||epoch!=live.transitionEpoch||live.glyphPending274!=item){glyphStale276++;return;}
        live.glyphPending274=nil;
        if(!current||!window||live.bar.window!=window||live.bar.topItem!=item||current.navigationItem!=item||
           live.nav.topViewController!=current||live.transitioning||visualBarLayout518||visualFinishing||
           live.glyphBusy276||live.priming666||live.reconciling596||!On176(G_master)||
           NSProcessInfo.processInfo.lowPowerModeEnabled||
           NSProcessInfo.processInfo.thermalState>=NSProcessInfoThermalStateCritical||
           live.nav.transitionCoordinator.isAnimated||current.transitionCoordinator.isAnimated){
            glyphStale276++;return;
        }
        if(light||NSProcessInfo.processInfo.thermalState==NSProcessInfoThermalStateSerious){
            profileBoundary280(live,current);
            return;
        }
        @try{profileArtwork281(live,current);}@catch(__unused NSException *e){}
        live.glyphBusy276=YES;
        @try{
            glyphChecked276++;
            if(profileRenewal276(live,item))glyphTicks275++;
            profileForeground273(live,current);
        }@catch(__unused NSException *exception){profileStop275(live);}
        @finally{live.glyphBusy276=NO;}
    });
}

// This is a short identity proof, not a timer. Only real notifications
// can trigger checks, and a replaced pair cannot inherit its predecessor's proof.
static void profileWatch275(WCDGlobalGlassBar544 *state,UIViewController *page){
    if(!NSThread.isMainThread||state.transitioning||state.nav.topViewController!=page||
       !profilePage525(page)||!state.bar.window||state.bar.topItem!=page.navigationItem||
       !profileReady274(state,page)||NSProcessInfo.processInfo.lowPowerModeEnabled||
       NSProcessInfo.processInfo.thermalState>=NSProcessInfoThermalStateCritical)return;
    UINavigationItem *item=page.navigationItem;
    NSArray<UIBarButtonItem *> *pair=item.rightBarButtonItems;
    if(pair.count!=2||pair.firstObject==pair.lastObject)return;
    if(!profileRenewal276(state,item)){
        // A later, distinct renewal must not inherit an expired key if
        // there was no final bright layout notification in the last one.
        if(state.glyphBridgeUntil279>0&&CACurrentMediaTime()>=state.glyphBridgeUntil279){
            glyphExpired280++;profileRelease279(state);
        }
        state.glyphOwner275=item;
        state.glyphFirst276=pair.firstObject;
        state.glyphSecond276=pair.lastObject;
        state.glyphUntil275=CACurrentMediaTime()+.15;
        glyphArmed275++;
    }
    // A repair can be initiated outside bar layout. Catch the confirmed
    // pair before this transaction commits, then retain the normal audit.
    if(!visualBarLayout518&&NSProcessInfo.processInfo.thermalState<NSProcessInfoThermalStateSerious)
        profileBoundary280(state,page);
    profileQueue274(page,state.bar,nil);
}
