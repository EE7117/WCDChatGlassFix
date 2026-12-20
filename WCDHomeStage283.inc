// This path only runs before the incoming view attaches. It does not
// enumerate outgoing chat controls or reuse a group as a single button.
static void homeStage283(WCGChatVisualHold *hold,UIViewController *page,UIBarButtonItem *item){
    UINavigationBar *bar=hold.bar;
    UIView *host=item.customView;
    if(!NSThread.isMainThread||visualFinishing||visualBarLayout518||!homeAllowed()||
       !On176(G_home)||!topPage176(page)||!groupRoomAllowed545()||!globalBarSupported544(bar)||
       !bar.window||bar.hidden||hold.nav.navigationBarHidden||hold.nav!=page.navigationController||
       (hold.nav.topViewController!=page&&hold.nav.topViewController!=hold.chat)||
       !hold.nativeHome637||hold.emptyPairMode516||!homeNativeBar637(page,bar)||
       objc_getAssociatedObject(bar,&ChatVisualHoldBarKey)!=hold||
       objc_getAssociatedObject(bar,&PlusLiveItem520Key)!=page.navigationItem||
       UIApplication.sharedApplication.applicationState!=UIApplicationStateActive||
       NSProcessInfo.processInfo.lowPowerModeEnabled||host.window||badgeItemBar(host)||
       steadyMerged512(host,bar)||!emptyBackgroundAPI513(item)||!emptyBackgroundGet513(item))return;
    UIControl *control=tabControl265(page,item,host);
    if(!control.enabled||control.window||control.tracking||control.highlighted||control.selected||
       objc_getAssociatedObject(host,&SteadyGlassKey)||page.navigationItem.rightBarButtonItems.count!=1||
       [hold.chat.navigationItem.rightBarButtonItems containsObject:item]||
       [hold.chat.navigationItem.leftBarButtonItems containsObject:item])return;
    WCDGlobalGlassBar544 *state=objc_getAssociatedObject(bar,&GlobalNavBarStateKey544);
    if(!state||state.bar!=bar||state.priming666||state.reconciling596)return;
    if(tabOwned265(page,item)){
        homeDetachedClaim282(page,bar,item);
        return;
    }
    if(state.items.count>=16||hold.homeNewEntry283)return;
    unsigned plan=WCDWait265;
    if(!entryCandidate264(state,page,item,YES,NO,YES,NO,YES,NO,&plan)||plan!=WCDPrepare265||
       item.customView!=host||host.window||page.navigationItem.rightBarButtonItem!=item)return;
    state.priming666=YES;
    [CATransaction begin];[CATransaction setDisableActions:YES];
    @try{
        WCDGlobalGlassItem544 *entry=nativeReveal264(state,page,item,host,nil,NO,NO);
        if(!entry)return;
        hold.homeNewEntry283=entry;hold.homeNewClaim283=entry.backgroundClaim;
        state.measured=NO;homeStaged283++;
        bindButtons281(state,page,@[item],NO);
    }@finally{[CATransaction commit];state.priming666=NO;}
}
static void homeCloseStage283(WCGChatVisualHold *hold,BOOL stayed){
    WCDGlobalGlassItem544 *entry=hold.homeNewEntry283;
    id claim=hold.homeNewClaim283;
    hold.homeNewEntry283=nil;hold.homeNewClaim283=nil;
    if(!entry||!claim||entry.backgroundClaim!=claim||
       objc_getAssociatedObject(entry.button,&GlobalNavBackgroundClaim546)!=claim)return;
    UIViewController *page=hold.home;
    // UIKit can temporarily hide the foreground while moving the original
    // host. Do not restore a hidden background just because its child is gone.
    UINavigationItem *owner=page.navigationItem;
    if(!stayed&&page&&hold.nav.topViewController==page&&entry.owner==owner&&
       owner.rightBarButtonItems.count==1&&owner.rightBarButtonItem==entry.button&&
       entry.host&&entry.host==entry.button.customView&&entry.button.buttonGroup.barButtonItems.count<=1)return;
    WCDGlobalGlassBar544 *state=objc_getAssociatedObject(hold.bar,&GlobalNavBarStateKey544);
    if(![state.items containsObject:entry])return;
    undoStage265(hold.bar,@[entry]);homeUndo283++;
}
