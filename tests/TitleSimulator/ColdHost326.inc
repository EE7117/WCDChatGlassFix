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
// A UITableView can discard a synthetic contentSize on its next layout. Use
// the actual table data source and the same post-layout signal as the tweak.
@interface ColdList326 : MMTableView <UITableViewDataSource>
@property(nonatomic) NSInteger count326;
@end
@implementation ColdList326
- (NSInteger)tableView:(UITableView *)table numberOfRowsInSection:(NSInteger)section {
    return self.count326;
}
- (UITableViewCell *)tableView:(UITableView *)table cellForRowAtIndexPath:(NSIndexPath *)path {
    return [[UITableViewCell alloc] initWithStyle:UITableViewCellStyleDefault reuseIdentifier:nil];
}
- (void)layoutSubviews {
    [super layoutSubviews];
    if(coldPending326()&&self.superview==coldOwner326.viewIfLoaded)coldQueue326(coldOwner326);
}
@end
static void coldRowsFixture326(UINavigationController *nav,void (^done)(BOOL,NSString *)){
    coldResetFixture326();
    UIViewController *filled=[BaseMsgContentViewController new];
    BOOL armed=coldBegin326(nav,filled,NO,1,NO);
    [nav pushViewController:filled animated:NO];
    filled.navigationItem.titleView=[[UIView alloc] initWithFrame:CGRectMake(0,0,90,32)];
    ColdList326 *list=[[ColdList326 alloc] initWithFrame:filled.view.bounds style:UITableViewStylePlain];
    list.dataSource=list;
    list.rowHeight=65;
    list.estimatedRowHeight=0;
    [filled.view addSubview:list];
    coldNextFixture326(^{
        coldAppeared326(filled);
        coldNextFixture326(^{
            BOOL blank=coldWaiting326(filled)&&cold326.probes>0&&coldResumes326==1;
            list.count326=2;
            [list reloadData];
            [list layoutIfNeeded];
            coldNextFixture326(^{
                BOOL rows=armed&&blank&&list.contentSize.height>0&&cold326.content&&!cold326.title&&coldResumes326==2;
                NSString *detail=[NSString stringWithFormat:@"armed=%d blank=%d height=%.0f checks=%lu",
                    armed,blank,list.contentSize.height,(unsigned long)cold326.probes];
                [nav popViewControllerAnimated:NO];
                coldNextFixture326(^{done(rows,detail);});
            });
        });
    });
}
static void coldLeaveFixture326(UINavigationController *nav,NSString *report){
    coldResetFixture326();
    UIViewController *leaving=[BaseMsgContentViewController new];
    BOOL armed=coldBegin326(nav,leaving,NO,1,NO);
    [nav pushViewController:leaving animated:NO];
    leaving.navigationItem.title=@"Ready";
    coldAppeared326(leaving);
    coldPause326(leaving);
    [nav popViewControllerAnimated:NO];
    coldLeave326(leaving);
    coldNextFixture326(^{
        BOOL left=armed&&cold326.left&&!coldWaiting326(leaving)&&!coldOwner326&&!coldStack326;
        UILabel *stats=[[UILabel alloc] initWithFrame:CGRectMake(8,156,300,250)];
        stats.accessibilityIdentifier=@"coldStats";
        stats.numberOfLines=0;
        stats.text=[NSString stringWithFormat:@"%@ leave=%d resumes=%d",report,left,coldResumes326];
        [nav.topViewController.view addSubview:stats];
    });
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
                    coldNextFixture326(^{
                        coldRowsFixture326(nav,^(BOOL rows,NSString *detail){
                            NSString *report=[NSString stringWithFormat:@"scope=%d untouched=%d empty=%d cancel=%d caption=%d rows=%d once=%d %@",
                                scope,untouched,empty,cancel,ready,rows,once,detail];
                            coldLeaveFixture326(nav,report);
                        });
                    });
                });
            });
        });
    });
}
