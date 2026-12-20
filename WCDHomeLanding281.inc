static void homeDetachedClaim282(UIViewController *page,UINavigationBar *bar,UIBarButtonItem *item);
// Bind the destination before the first home layout. The hold is released
// before homeAppearPrime(), while UIKit can still be rebuilding its glass.
static void homeArm281(WCGChatVisualHold *hold,UIViewController *page){
    UINavigationBar *bar=hold.bar;
    UIBarButtonItem *item=page.navigationItem.rightBarButtonItem;
    WCGCardState *state=objc_getAssociatedObject(page,&CardStateKey);
    if(!state)return;
    state.return281=nil;
    if(!hold.chat||state.trip282.chat!=hold.chat||!homeSameTrip282(state.trip282,item,bar))
        state.trip282=nil;
    if(!bar.window||!hold.nativeHome637||hold.emptyPairMode516||!homeNativeBar637(page,bar)||
       !homeAllowed()||!sides176()||!On176(G_home_plus)||!item||
       !tabControl265(page,item,item.customView)||!emptyBackgroundAPI513(item))return;
    homeBindLanding281(state,hold,item,bar);
    // Only repair an existing, still-owned detached claim. UIKit may have
    // restored the old value while this exact button was off screen.
    if(state.trip282.source&&!item.customView.window)homeDetachedClaim282(page,bar,item);
    UIView *host=item.customView;
    if(host.window==bar.window&&isWithin(host,bar))homePlusSync(host,page,state);
}
static void homeFinish281(WCGChatVisualHold *hold,BOOL stayed){
    UIViewController *page=hold.home;
    WCGCardState *state=objc_getAssociatedObject(page,&CardStateKey);
    WCDHomeLanding281 *ticket=state.return281;
    if(!ticket||ticket.hold!=hold)return;
    state.plusCheckToken++;state.plusCheckPending=NO;
    if(stayed||hold.nav.topViewController!=page||ticket.bar!=hold.bar||
       !ticket.item||ticket.item!=page.navigationItem.rightBarButtonItem||
       !ticket.host||ticket.host!=ticket.item.customView||
       !ticket.window||ticket.window!=hold.bar.window){
        if(!stayed)state.trip282=nil;
        state.return281=nil;homeCancelled281++;return;
    }
    ticket.landing=YES;homeLanding281++;
    // Re-use the existing finite post-layout observations. Never keep a
    // coordinator, create a second surface, or force a navigation layout.
    UIView *host=ticket.item.customView;
    if(host&&host.window==ticket.window&&isWithin(host,hold.bar)){
        homePlusSync(host,page,state);
        if(state.return281==ticket&&state.plusHost==host)homePlusScheduleChecks(host,page,state);
    }
}
