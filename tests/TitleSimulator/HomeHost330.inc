// Synthetic chat and home in a real navigation controller. Only the names
// and hierarchy of the two decorative views reproduce the device reports.
static char ChatVisualHoldBarKey;
static NSUInteger nameHits655,nameMisses655;
#import "HomeFunctions330.inc"
#import "WCDHomeEdge330.inc"

static UIView *fixtureEdge330(UINavigationBar *bar){
    CGRect box=bar.bounds;
    box.origin.y-=bar.safeAreaInsets.top;
    box.size.height=bar.safeAreaInsets.top+22;
    UIView *edge=[[MMNavigationBarEdgeEffectView alloc] initWithFrame:box];
    UIView *soft=[[MMNavigationBarSoftEdgeEffectView alloc] initWithFrame:edge.bounds];
    [edge addSubview:soft];
    UIView *fill=block314(soft,soft.bounds,UIColor.blackColor);
    CAGradientLayer *ramp=[CAGradientLayer layer];
    ramp.frame=fill.bounds;
    ramp.colors=@[(__bridge id)UIColor.blackColor.CGColor,(__bridge id)UIColor.clearColor.CGColor];
    fill.layer.mask=ramp;
    [bar addSubview:edge];
    return edge;
}
static void installHomeFixture330(UIWindow *window){
    UINavigationController *nav=[[UINavigationController alloc] initWithNavigationBarClass:WCCustomNavigationBar.class toolbarClass:nil];
    UIViewController *home=[NewMainFrameViewController new],*chat=[BaseMsgContentViewController new];
    nav.viewControllers=@[home,chat];
    window.rootViewController=nav;
    [window makeKeyAndVisible];
    coldNextFixture326(^{
        UINavigationBar *bar=nav.navigationBar;
        UIView *edge=fixtureEdge330(bar);
        NSObject *owner=[NSObject new];
        objc_setAssociatedObject(bar,&ChatVisualHoldBarKey,owner,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
        BOOL scope=!homeEdgeStart330(owner,bar,chat,home,NO)&&!homeEdgeStart330(owner,bar,chat,[UIViewController new],YES)
            &&!homeEdgeStart330(owner,bar,home,chat,YES)&&!homeEdgeStart330([NSObject new],bar,chat,home,YES);
        WCDHomeEdge330 *state=homeEdgeStart330(owner,bar,chat,home,YES);
        CGFloat w=bar.bounds.size.width;
        CGRect page=CGRectMake(0,0,w,window.bounds.size.height);
        CALayer *ramp=edge.subviews.firstObject.subviews.firstObject.layer.mask;
        UIView *button=[[UIButton alloc] initWithFrame:CGRectMake(5,5,36,36)];
        [bar addSubview:button];
        for(int i=0;i<65;i++)[state project:CGRectOffset(page,w*i/128,0)];
        BOOL chatOK=edge.layer.mask&&CGRectContainsPoint(edge.layer.mask.frame,CGPointMake(w*.75,2))&&
            ramp==edge.subviews.firstObject.subviews.firstObject.layer.mask&&edge.alpha==1&&!button.layer.mask;
        BOOL homeOK=!CGRectContainsPoint(edge.layer.mask.frame,CGPointMake(w*.25,2));
        [state project:CGRectOffset(page,w,0)];
        homeOK&=CGRectIsEmpty(CGRectIntersection(edge.layer.mask.frame,edge.bounds));
        [state project:CGRectOffset(page,w*.1,0)];
        [state project:page];
        BOOL cancel=CGRectContainsRect(edge.layer.mask.frame,edge.bounds);
        [state finish:YES];
        cancel&=!edge.layer.mask&&!state.clock;
        state=homeEdgeStart330(owner,bar,chat,home,YES);
        [state project:CGRectOffset(page,w*.4,0)];
        [edge removeFromSuperview];
        UIView *next=fixtureEdge330(bar);
        [state bind];
        [state project:CGRectOffset(page,w*.6,0)];
        BOOL replace=!edge.layer.mask&&next.layer.mask&&next.layer.mask==state.clip;
        CALayer *foreign=[CALayer layer];
        next.layer.mask=foreign;
        [state project:page];
        [state finish:NO];
        BOOL conflict=next.layer.mask==foreign&&!homeEdgeStart330(owner,bar,chat,home,YES)&&next.layer.mask==foreign;
        next.layer.mask=nil;
        WCDHomeEdge330 *live=homeEdgeStart330(owner,bar,chat,home,YES);
        // Exercise actual display-link sampling of a moving ancestor, including
        // the case where the model already has its final position.
        UIView *source=chat.view;
        [UIView animateWithDuration:.36 animations:^{source.transform=CGAffineTransformMakeTranslation(w*.63,0);}
            completion:^(BOOL finished){
                coldNextFixture326(^{
                    BOOL follows=finished&&live.clip&&fabs(live.clip.frame.origin.x-w*.63)<2&&next.layer.mask==live.clip;
                    [live finish:NO];
                    BOOL release=!next.layer.mask&&!live.clock&&next.alpha==1;
                    source.transform=CGAffineTransformIdentity;
                    [next removeFromSuperview];
                    [button removeFromSuperview];
                    objc_setAssociatedObject(bar,&ChatVisualHoldBarKey,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
                    UILabel *stats=[[UILabel alloc] initWithFrame:CGRectMake(8,150,w-16,240)];
                    stats.numberOfLines=0;
                    stats.accessibilityIdentifier=@"homeStats";
                    stats.text=[NSString stringWithFormat:@"scope=%d chat=%d home=%d cancel=%d replace=%d foreign=%d release=%d live=%d frames=%lu",
                        scope,chatOK,homeOK,cancel,replace,conflict,release,follows,(unsigned long)edgeFrames330];
                    [source addSubview:stats];
                });
            }];
    });
}
