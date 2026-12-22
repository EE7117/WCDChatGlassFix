// UIKit-only fixture. Reuse the production admission, readiness and queue logic.
// Only the final decoration is replaced with an invocation counter.
@interface NewMainFrameViewController : UIViewController @end
@implementation NewMainFrameViewController @end
static int coldResumes326;
static void coldDecorate326(UIViewController *page){
    if(page.viewIfLoaded.window&&page.navigationController.topViewController==page)coldResumes326++;
}
static void coldResetFixture326(void){
    NSUInteger epoch=cold326.epoch+1;
    coldOwner326=nil;
    coldStack326=nil;
    memset(&cold326,0,sizeof(cold326));
    cold326.epoch=epoch;
}
static void coldNextFixture326(dispatch_block_t work){
    dispatch_after(dispatch_time(DISPATCH_TIME_NOW,200*NSEC_PER_MSEC),dispatch_get_main_queue(),work);
}
static void installColdFixture326(UIWindow *window){
    UINavigationController *nav=[[UINavigationController alloc] initWithRootViewController:[NewMainFrameViewController new]];
    window.rootViewController=nav;
    [window makeKeyAndVisible];
    coldNextFixture326(^{
        UIViewController *chat=[BaseMsgContentViewController new];
        BOOL scope=!coldBegin326(nav,chat,YES,1,NO)&&!coldBegin326(nav,chat,NO,1,NO);
        coldResetFixture326();
        scope&=!coldBegin326(nav,chat,NO,1,YES);
        coldResetFixture326();
        scope&=!coldBegin326(nav,chat,NO,30,NO);
        coldResetFixture326();
        scope&=!coldBegin326(nav,[UIViewController new],NO,1,NO);
        scope&=coldBegin326(nav,chat,NO,1.2,NO)&&!coldWaiting326(nav.topViewController);
        BOOL untouched=!chat.isViewLoaded&&!coldReady326(chat);
        [nav pushViewController:chat animated:NO];
        UIView *title=[[UIView alloc] initWithFrame:CGRectMake(0,0,130,32)];
        UILabel *caption=[UILabel new];
        [title addSubview:caption];
        chat.navigationItem.titleView=title;
        chat.navigationItem.title=@"Placeholder";
        MMTableView *table=[[MMTableView alloc] initWithFrame:chat.view.bounds style:UITableViewStylePlain];
        [chat.view addSubview:table];
        coldAppeared326(chat);
        coldNextFixture326(^{
            BOOL empty=coldBar326(nav.navigationBar)&&cold326.probes>0&&coldResumes326==0&&
                coldWaiting326(chat)&&!coldReady326(chat)&&!cold326.title&&!cold326.content;
            coldQueue326(chat);
            coldPause326(chat);
            caption.text=@"Title";
            caption.frame=CGRectMake(0,0,112,30);
            coldNextFixture326(^{
                BOOL cancel=coldResumes326==0&&coldWaiting326(chat)&&!coldReady326(chat);
                coldAppeared326(chat);
                coldQueue326(chat);
                coldNextFixture326(^{
                    BOOL ready=coldResumes326==1&&cold326.title&&!cold326.content&&!coldBar326(nav.navigationBar);
                    coldCheck326(chat);
                    BOOL once=coldResumes326==1&&!coldBegin326(nav,[BaseMsgContentViewController new],NO,2,NO);
                    [nav popViewControllerAnimated:NO];
                    coldResetFixture326();
                    UIViewController *filled=[BaseMsgContentViewController new];
                    BOOL armed=coldBegin326(nav,filled,NO,1,NO);
                    [nav pushViewController:filled animated:NO];
                    [filled.view addSubview:table];
                    filled.navigationItem.titleView=[UIView new];
                    coldAppeared326(filled);
                    table.contentSize=CGSizeMake(320,130);
                    coldCheck326(filled);
                    BOOL rows=armed&&coldResumes326==2&&cold326.content&&!cold326.title;
                    [nav popViewControllerAnimated:NO];
                    coldResetFixture326();
                    UIViewController *leaving=[BaseMsgContentViewController new];
                    BOOL armedAgain=coldBegin326(nav,leaving,NO,1,NO);
                    [nav pushViewController:leaving animated:NO];
                    leaving.navigationItem.title=@"Ready";
                    coldAppeared326(leaving);
                    coldPause326(leaving);
                    [nav popViewControllerAnimated:NO];
                    coldLeave326(leaving);
                    coldNextFixture326(^{
                        BOOL left=armedAgain&&cold326.left&&!coldWaiting326(leaving)&&!coldOwner326&&!coldStack326;
                        UILabel *stats=[[UILabel alloc] initWithFrame:CGRectMake(8,156,300,190)];
                        stats.accessibilityIdentifier=@"coldStats";
                        stats.numberOfLines=0;
                        stats.text=[NSString stringWithFormat:@"scope=%d untouched=%d empty=%d cancel=%d caption=%d rows=%d leave=%d once=%d resumes=%d",
                            scope,untouched,empty,cancel,ready,rows,left,once,coldResumes326];
                        [nav.topViewController.view addSubview:stats];
                    });
                });
            });
        });
    });
}
