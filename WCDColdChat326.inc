// The first unanimated push before the home list has rendered may race the
// initial conversation layout. This is a UI heuristic, not a notification hook.
// Main-thread only. Never keep a controller, a title or a message alive.
static __weak UIViewController *coldOwner326;
static __weak UINavigationController *coldStack326;
static struct {
    BOOL seen,animated,homeReady,fromHome,attempted,appeared,queued,title,content,resumed,left;
    NSUInteger epoch,probes;
} cold326;
static void coldDecorate326(UIViewController *page);

static inline BOOL coldPending326(void){
    return cold326.attempted&&!cold326.resumed&&!cold326.left;
}
static inline BOOL coldWaiting326(UIViewController *page){
    return coldPending326()&&page&&page==coldOwner326;
}
static BOOL coldBar326(UINavigationBar *bar){
    if(!coldPending326()||!NSThread.isMainThread)return NO;
    UINavigationController *nav=coldStack326;
    return nav.isViewLoaded&&coldWaiting326(nav.topViewController)&&nav.navigationBar==bar;
}
static BOOL coldBegin326(UINavigationController *nav,UIViewController *page,BOOL animated,
                         CFTimeInterval age,BOOL homeReady){
    if(cold326.seen||!isChat(page)||!On176(G_master))return NO;
    cold326.seen=YES;
    cold326.animated=animated;
    cold326.homeReady=homeReady;
    if(animated||homeReady||!(age>=0&&age<=15)||!nav.isViewLoaded||
       page.class!=NSClassFromString(@"BaseMsgContentViewController"))return NO;
    UIViewController *root=nav.topViewController;
    if(!root||root!=nav.viewControllers.firstObject||page.navigationController)return NO;
    NSString *source=NSStringFromClass(root.class);
    cold326.fromHome=[source isEqualToString:@"NewMainFrameViewController"]||
                     [source isEqualToString:@"MainFrameViewController"];
    if(!cold326.fromHome)return NO;
    coldOwner326=page;
    coldStack326=nav;
    cold326.attempted=YES;
    return YES;
}
// Invalidate even an already queued release on an interactive departure.
// UIKit calls didAppear again if the user cancels the pop.
static void coldPause326(UIViewController *page){
    if(!coldWaiting326(page))return;
    cold326.epoch++;
    cold326.appeared=cold326.queued=NO;
}
static void coldLeave326(UIViewController *page){
    if(!coldWaiting326(page))return;
    coldPause326(page);
    cold326.left=YES;
    coldOwner326=nil;
    coldStack326=nil;
}
static BOOL coldCaption326(UIView *node,int depth,int *budget){
    if(!node||depth>3||*budget<=0)return NO;
    --*budget;
    if(node.hidden||node.alpha<.01)return NO;
    if([node isKindOfClass:UILabel.class])
        return node.bounds.size.width>0&&node.bounds.size.height>0&&((UILabel *)node).text.length>0;
    if(depth<3)for(UIView *child in node.subviews){
        if(*budget<=0)break;
        if(coldCaption326(child,depth+1,budget))return YES;
    }
    return NO;
}
// Observe only already-laid-out UI. No data-source calls, visibleCells,
// layoutIfNeeded, contact lookups, or forced view loads.
static BOOL coldReady326(UIViewController *page){
    if(!coldWaiting326(page)||!cold326.appeared)return NO;
    UINavigationController *nav=coldStack326;
    UIWindow *window=page.viewIfLoaded.window;
    if(!window||window.hidden||nav.topViewController!=page||page.navigationController!=nav||
       page.isMovingFromParentViewController||page.isBeingDismissed||nav.isBeingDismissed||
       page.transitionCoordinator||nav.transitionCoordinator||page.presentedViewController||
       UIApplication.sharedApplication.applicationState!=UIApplicationStateActive||
       !UIApplication.sharedApplication.protectedDataAvailable||
       (window.windowScene&&window.windowScene.activationState!=UISceneActivationStateForegroundActive))return NO;
    UINavigationBar *bar=nav.navigationBar;
    if(bar.window!=window||bar.topItem!=page.navigationItem)return NO;
    cold326.probes++;
    UINavigationItem *item=bar.topItem;
    int budget=16;
    cold326.title=item.titleView?coldCaption326(item.titleView,0,&budget):item.title.length>0;
    cold326.content=NO;
    for(UIView *v in page.viewIfLoaded.subviews){
        if(v.hidden||v.alpha<.01||![v isKindOfClass:UITableView.class]||
           ![v isKindOfClass:NSClassFromString(@"MMTableView")])continue;
        CGFloat height=((UITableView *)v).contentSize.height;
        if(isfinite(height)&&height>.5){cold326.content=YES;break;}
    }
    // A real new conversation can have a title and no messages.
    return cold326.title||cold326.content;
}
static void coldCheck326(UIViewController *page){
    if(!coldReady326(page))return;
    cold326.resumed=YES;
    coldOwner326=nil;
    coldStack326=nil;
    if(On176(G_master))coldDecorate326(page);
}
// Coalesce existing bar/table/page layout and unlock callbacks. Check after
// UIKit returns, never synchronously mount from those callbacks or use a timer.
static void coldQueue326(UIViewController *page){
    if(!coldWaiting326(page)||!cold326.appeared||cold326.queued)return;
    cold326.queued=YES;
    NSUInteger epoch=cold326.epoch;
    __weak UIViewController *weak=page;
    dispatch_async(dispatch_get_main_queue(),^{
        UIViewController *current=weak;
        if(!coldWaiting326(current)||epoch!=cold326.epoch)return;
        cold326.queued=NO;
        coldCheck326(current);
    });
}
static void coldAppeared326(UIViewController *page){
    if(!coldWaiting326(page)||cold326.appeared)return;
    cold326.appeared=YES;
    coldQueue326(page);
}
static void coldReport326(NSMutableString *out){
    [out appendFormat:@"cold326 attempted=%d waiting=%d appeared=%d probes=%lu title=%d content=%d resumed=%d left=%d seen=%d animated=%d homeReady=%d fromHome=%d\n",
        cold326.attempted,coldWaiting326(coldOwner326),cold326.appeared,(unsigned long)cold326.probes,
        cold326.title,cold326.content,cold326.resumed,cold326.left,cold326.seen,cold326.animated,cold326.homeReady,cold326.fromHome];
}
