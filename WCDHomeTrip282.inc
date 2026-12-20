// Capture only structural properties of the already visible native backing.
// Never keep a drawing, a presentation layer or the transition coordinator.
static WCDHomeTrip282 *homeTrip282(UIViewController *page,UINavigationBar *bar,
                                   UIViewController *chat,BOOL animated){
    WCGCardState *state=objc_getAssociatedObject(page,&CardStateKey);
    state.trip282=nil;
    if(state.return281.landing){
        state.return281=nil;
        state.plusCheckToken++;state.plusCheckPending=NO;
        homeCancelled281++;
    }
    int work=wcdWork283(NSProcessInfo.processInfo.thermalState,NSProcessInfo.processInfo.lowPowerModeEnabled);
    if(!state||!animated||!homeAllowed()||!On176(G_home)||!sides176()||
       !cardVisiblePage(page)||bar.topItem!=page.navigationItem||!bar.window||
       page.viewIfLoaded.window!=bar.window||page.navigationController.viewControllers.count!=1||
       objc_getAssociatedObject(bar,&ChatVisualHoldBarKey)||chat.navigationController||
       UIApplication.sharedApplication.applicationState!=UIApplicationStateActive||
       work==WCDOff283)return nil;
    UIBarButtonItem *item=page.navigationItem.rightBarButtonItem;
    UIView *host=item.customView;
    UIControl *control=tabControl265(page,item,host);
    if(!control.enabled||control.tracking||control.highlighted||control.selected||
       host!=state.plusHost||host.window!=bar.window||!isWithin(host,bar)||
       !tabOwned265(page,item)||!emptyBackgroundAPI513(item)||emptyBackgroundGet513(item)||
       objc_getAssociatedObject(item,&PlusCompactLease522Key)||steadyMerged512(host,bar))return nil;
    UIView *plate=homeNativePlusPlate(host);
    WCGCardRecord *record=cardFind(state,host);
    if(!named(plate,@"UIPlatformGlassInteractionView")||!plate.userInteractionEnabled||
       !record.glass.hidden||record.glass.superview!=host||record.plusScroll)return nil;
    CALayer *local=record.glass.layer.presentationLayer;
    if(local&&!local.hidden&&local.opacity>.01)return nil;
    CALayer *backing=nil;
    if(work==WCDFull283&&(!homePlusDraws279(plate,host,YES,&backing)||!backing))return nil;
    WCDHomeTrip282 *trip=[WCDHomeTrip282 new];
    trip.chat=chat;trip.host=host;trip.item=item;trip.bar=bar;trip.window=bar.window;
    CGRect actual,model;
    if(backing&&plusPresentation515(host,&actual,&model)&&plusRectNear515(actual,model)&&plusIconReady515(host))
        trip.source=homeBacking282(backing,host,plate);
    if(trip.source)homeSource282++;
    homeTrips282++;
    state.trip282=trip;
    return trip;
}
