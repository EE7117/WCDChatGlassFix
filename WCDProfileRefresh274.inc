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
