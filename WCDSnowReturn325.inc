// Window-local, short-lived history. No app models, display strings, view
// trees or screen-space paths in the cache. The view may die before the
// display link next sees a non-animated transition.
@interface WCDSnowRest325 : NSObject {
@public
    __weak UIView *anchor,*carrier;
    WCDSnowSurface291 *hint; // all view references are weak, recompute all coordinates
    int part,role;
    BOOL interior;
    CGRect local;
    double width;
    NSUInteger lane;
    NSData *heights;
}
@end
@implementation WCDSnowRest325 @end

@interface WCDSnowPage325 : NSObject {
@public
    __weak UIViewController *owner;
    __weak UIView *body;
    NSArray *route;
    NSMutableArray<WCDSnowRest325 *> *rims;
}
@end
@implementation WCDSnowPage325 @end

// A destination path is read-only. It owns no solver slot and must disappear
// on cancellation, replacement, weather reset or handoff to the active page.
@interface WCDSnowTrail327 : NSObject {
@public
    WCDSnowRest325 *rest;
    WCDSnowSurface291 *face;
    CAShapeLayer *cap;
    CGFloat width,radius;
    __weak UIView *replica328;
    NSUInteger childCount328;
    BOOL checked328;
}
@end
@implementation WCDSnowTrail327 @end

// Read only existing navigation chrome. Do not inspect fields, chat content
// or models. The in-process comparison tokens never enter diagnostics.
static NSUInteger wsCaption325(UIView *v,int depth,int *remaining){
    if(!v||depth>4||*remaining<=0||v.hidden)return 0;
    --*remaining;
    if([v isKindOfClass:UILabel.class]){
        UILabel *label=(UILabel *)v;
        NSString *title=label.text?:label.attributedText.string;
        return title.length?title.hash:0;
    }
    for(UIView *child in v.subviews){
        NSUInteger caption=wsCaption325(child,depth+1,remaining);
        if(caption||*remaining<=0)return caption;
    }
    return 0;
}
static NSUInteger wsHeading325(UIViewController *page){
    if(coldWaiting326(page))return 0;
    if(!page.isViewLoaded)return 0;
    UINavigationItem *item=page.navigationItem;
    NSString *title=item.title.length?item.title:page.title;
    int budget=16;
    return title.length?title.hash:wsCaption325(item.titleView,0,&budget);
}
static NSArray *wsRoute325(UIViewController *page){
    if(coldWaiting326(page))return nil;
    if(!page.isViewLoaded)return nil;
    NSUInteger title=wsHeading325(page),identifier=page.restorationIdentifier.hash;
    if(!title&&!identifier&&(isChat(page)||page.class==UIViewController.class))return nil;
    UINavigationController *nav=page.navigationController;
    NSArray<UIViewController *> *stack=nav.viewControllers;
    NSUInteger index=stack?[stack indexOfObjectIdenticalTo:page]:NSNotFound;
    UIViewController *parent=index!=NSNotFound&&index>0?stack[index-1]:
        (nav.presentingViewController?:page.presentingViewController);
    if([parent isKindOfClass:UITabBarController.class])parent=((UITabBarController *)parent).selectedViewController;
    if([parent isKindOfClass:UINavigationController.class])parent=((UINavigationController *)parent).topViewController;
    // A root tab's unread badge can change while a child is open.
    NSUInteger scope=parent&&(isChat(parent)||(index!=NSNotFound&&index>1))?wsHeading325(parent):0;
    if(parent&&isChat(parent)&&!scope)return nil;
    return @[page.class,@(title),@(identifier),@(index),(id)parent.class?:NSNull.null,@(scope)];
}

// Recreated controls have no shared object identity. Prefer semantic roles.
// For ordinary glass, take a bounded path through the existing parents,
// using list indices instead of the current reuse/registration order.
static NSUInteger wsLane325(WCDSnowSurface291 *f,UIViewController *page,int slot,BOOL manual){
    if(!f||f.toast318)return 0;
    if(manual)return 100+slot; // explicit adapter contract
    if(slot<2)return 1+slot;
    if(f.part)return 10+f.part;
    if(f.channel325)return f.channel325;
    if(f.role==WS293_INPUT||f.role==WS296_BOARD)return 20+f.role;
    UIView *v=f.anchor,*body=page.viewIfLoaded;
    NSUInteger hash=31;
    for(int depth=0;v&&depth<16;depth++){
        if(v==body||[v isKindOfClass:UINavigationBar.class])return hash|((NSUInteger)1<<63);
        UIView *parent=v.superview;
        if(!parent)return 0;
        NSUInteger index=NSNotFound;
        if([v isKindOfClass:UITableViewCell.class]||[v isKindOfClass:UICollectionViewCell.class]){
            UIView *list=parent;
            for(int i=0;i<4&&list&&![list isKindOfClass:UIScrollView.class];i++)list=list.superview;
            NSIndexPath *path=nil;
            if([v isKindOfClass:UITableViewCell.class]&&[list isKindOfClass:UITableView.class])
                path=[(UITableView *)list indexPathForCell:(UITableViewCell *)v];
            if([v isKindOfClass:UICollectionViewCell.class]&&[list isKindOfClass:UICollectionView.class])
                path=[(UICollectionView *)list indexPathForCell:(UICollectionViewCell *)v];
            if(!path)return 0;
            index=path.section*65537u+path.item;parent=list;
        }else{
            NSArray *siblings=parent.subviews;
            if(siblings.count>32)return 0;
            NSUInteger order=0;
            for(UIView *item in siblings){
                if(item==v){index=order;break;}
                if(item.class==v.class)order++;
            }
        }
        if(index==NSNotFound)return 0;
        hash=(hash*1000003u)^((NSUInteger)(__bridge void *)v.class+index);
        v=parent;
    }
    return 0;
}
