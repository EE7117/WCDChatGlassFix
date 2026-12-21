// The empty state, list, grid and emoji collection are siblings of the search
// tray in the device reports. No private UIKit classes or user data here.
@interface MMTableView : UITableView @end
@implementation MMTableView @end
@interface MsgBrowserCell : UITableViewCell @end
@implementation MsgBrowserCell @end
@interface MMTableViewCell : UITableViewCell @end
@implementation MMTableViewCell @end
@interface MMTableSectionHeaderView : UIView @end
@implementation MMTableSectionHeaderView @end
@interface IntelligentMsgImgLabelListView : UIView @end
@implementation IntelligentMsgImgLabelListView @end

static UIView *block314(UIView *parent,CGRect frame,UIColor *color){
    UIView *view=[[UIView alloc] initWithFrame:frame];
    view.backgroundColor=color;
    [parent addSubview:view];
    return view;
}
static uint32_t sample314(UIView *view,CGFloat x,CGFloat y){
    uint32_t rgba=0;
    CGColorSpaceRef space=CGColorSpaceCreateDeviceRGB();
    CGContextRef context=CGBitmapContextCreate(&rgba,1,1,8,4,space,kCGImageAlphaPremultipliedLast|kCGBitmapByteOrder32Big);
    CGColorSpaceRelease(space);
    if(!context)return 0;
    CGContextTranslateCTM(context,-x,-y);
    [view.layer renderInContext:context];
    CGContextRelease(context);
    return rgba;
}
static void installHistoryBaseFixture314(UIWindow *w){
    BOOL dark=[NSProcessInfo.processInfo.arguments containsObject:@"-DarkFixture"];
    w.overrideUserInterfaceStyle=dark?UIUserInterfaceStyleDark:UIUserInterfaceStyleLight;
    homeLightBase586=[UIColor colorWithWhite:.935 alpha:1];
    homeDarkBase586=[UIColor colorWithWhite:.095 alpha:1];
    UIColor *base=dark?homeDarkBase586:homeLightBase586;
    UIColor *paper=dark?UIColor.blackColor:UIColor.whiteColor;
    historyInstall313();
    MsgBrowserDefaultViewController *page=[MsgBrowserDefaultViewController new];
    w.rootViewController=page;[w makeKeyAndVisible];[w layoutIfNeeded];
    UIView *root=page.view;
    root.backgroundColor=paper;
    CGFloat width=root.bounds.size.width;
    UIView *body=block314(root,CGRectMake(0,120,width,480),paper);
    UIView *head=block314(body,CGRectMake(0,0,width,68),paper);
    UISearchBar *bar=[[UISearchBar alloc] initWithFrame:CGRectMake(0,0,width,64)];
    [head addSubview:bar];[bar layoutIfNeeded];
    MMTableView *list=[[MMTableView alloc] initWithFrame:CGRectMake(0,68,width,412) style:UITableViewStylePlain];
    list.backgroundColor=UIColor.clearColor;
    list.contentInsetAdjustmentBehavior=UIScrollViewContentInsetAdjustmentNever;
    [body addSubview:list];[list layoutIfNeeded];
    UIView *empty=block314(list,list.bounds,paper);
    [empty addSubview:[UILabel new]];
    historyField313(bar);
    WCDHistoryBase314 *s=objc_getAssociatedObject(bar,&HistoryBaseKey314);
    BOOL blank=s&&[head.backgroundColor isEqual:base]&&[body.backgroundColor isEqual:base]&&
        [empty.backgroundColor isEqual:base]&&[list.backgroundColor isEqual:UIColor.clearColor];
    uint32_t top=sample314(head,15,66);
    BOOL pixels=top!=0&&top==sample314(empty,12,6);
    [empty removeFromSuperview];
    MMTableSectionHeaderView *section=[[MMTableSectionHeaderView alloc] initWithFrame:CGRectMake(0,8,width,31)];
    [list addSubview:section];
    UIView *stripe=block314(section,CGRectMake(0,-8,width,39),paper);
    MsgBrowserCell *row=[[MsgBrowserCell alloc] initWithStyle:UITableViewCellStyleDefault reuseIdentifier:nil];
    row.frame=CGRectMake(0,39,width,103);
    [list addSubview:row];[row layoutIfNeeded];
    UIView *wrapper=block314(row.contentView,row.contentView.bounds,UIColor.clearColor);
    UIView *plate=block314(wrapper,wrapper.bounds,paper);
    UIView *small=block314(wrapper,CGRectMake(2,1,24,24),paper);
    UIView *accent=block314(wrapper,wrapper.bounds,UIColor.systemRedColor);
    UIView *shadow=block314(wrapper,wrapper.bounds,[UIColor colorWithWhite:0 alpha:.05]);
    historyListLayout314(list);
    BOOL populated=[plate.backgroundColor isEqual:base]&&[stripe.backgroundColor isEqual:base];
    pixels=pixels&&top==sample314(plate,12,6)&&top==sample314(stripe,12,6);
    BOOL guard=[small.backgroundColor isEqual:paper]&&[accent.backgroundColor isEqual:UIColor.systemRedColor]&&
        CGColorGetAlpha(shadow.backgroundColor.CGColor)<.1;
    NSUInteger writes=historyWrites314;
    for(int i=0;i<20;i++)historyListLayout314(list);
    BOOL stable=historyWrites314==writes;
    head.backgroundColor=paper;plate.backgroundColor=paper;
    historyForeground314(nil);
    BOOL resume=[head.backgroundColor isEqual:base]&&[plate.backgroundColor isEqual:base];
    plate.backgroundColor=UIColor.systemOrangeColor;
    historyBaseClear314(bar);
    BOOL restore=[head.backgroundColor isEqual:paper]&&[stripe.backgroundColor isEqual:paper]&&
        [plate.backgroundColor isEqual:UIColor.systemOrangeColor];
    [list removeFromSuperview];
    MMTableView *outer=[[MMTableView alloc] initWithFrame:body.bounds style:UITableViewStylePlain];
    [body addSubview:outer];
    head.frame=CGRectMake(0,0,width,112);
    outer.tableHeaderView=head;
    IntelligentMsgImgLabelListView *filters=[[IntelligentMsgImgLabelListView alloc] initWithFrame:CGRectMake(0,64,width,48)];
    [head addSubview:filters];filters.backgroundColor=paper;
    IntelligentMsgBrowseView *media=[[IntelligentMsgBrowseView alloc] initWithFrame:CGRectMake(0,112,width,368)];
    [body addSubview:media];media.backgroundColor=paper;
    MMTableView *grid=[[MMTableView alloc] initWithFrame:media.bounds style:UITableViewStylePlain];
    grid.contentInsetAdjustmentBehavior=UIScrollViewContentInsetAdjustmentNever;
    grid.backgroundColor=paper;
    [media addSubview:grid];[grid layoutIfNeeded];
    MMTableViewCell *tile=[[MMTableViewCell alloc] initWithStyle:UITableViewCellStyleDefault reuseIdentifier:nil];
    tile.frame=CGRectMake(0,0,width,110);
    [grid addSubview:tile];[tile layoutIfNeeded];
    UIView *gaps=block314(tile,tile.bounds,paper);
    IntelligenGridImageView *strip=[[IntelligenGridImageView alloc] initWithFrame:tile.contentView.bounds];
    [tile.contentView addSubview:strip];
    UIView *thumb=block314(strip,CGRectMake(2,2,90,90),paper);
    historyMountBase314(bar,root);
    BOOL gridOK=[gaps.backgroundColor isEqual:base]&&[media.backgroundColor isEqual:base]&&
        [grid.backgroundColor isEqual:base]&&[filters.backgroundColor isEqual:base]&&[thumb.backgroundColor isEqual:paper];
    historyBaseClear314(bar);
    [media removeFromSuperview];outer.tableHeaderView=nil;[outer removeFromSuperview];
    [body addSubview:head];
    EmojiBrowseView *stickers=[[EmojiBrowseView alloc] initWithFrame:CGRectMake(0,112,width,368)];
    [body addSubview:stickers];
    UICollectionView *collection=[[UICollectionView alloc] initWithFrame:stickers.bounds
        collectionViewLayout:[UICollectionViewFlowLayout new]];
    collection.backgroundColor=paper;
    [stickers addSubview:collection];[collection layoutIfNeeded];
    historyMountBase314(bar,root);
    UICollectionReusableView *section2=[[UICollectionReusableView alloc] initWithFrame:CGRectMake(0,0,width,41)];
    [collection addSubview:section2];section2.backgroundColor=paper;
    UIView *band=block314(section2,CGRectMake(0,13,width,23),paper);
    [stickers setNeedsLayout];[stickers layoutIfNeeded];
    BOOL emoji=[collection.backgroundColor isEqual:base]&&[section2.backgroundColor isEqual:base]&&[band.backgroundColor isEqual:base];
    fixtureEnabled307=NO;historyRefresh313();fixtureEnabled307=YES;
    restore=restore&&[collection.backgroundColor isEqual:paper]&&[head.backgroundColor isEqual:paper];
    UILabel *result=[[UILabel alloc] initWithFrame:CGRectMake(12,260,width-24,250)];
    result.numberOfLines=0;result.accessibilityIdentifier=@"baseStats";
    result.text=[NSString stringWithFormat:@"blank=%d populated=%d pixels=%d guard=%d stable=%d resume=%d restore=%d grid=%d emoji=%d errors=%lu",
        blank,populated,pixels,guard,stable,resume,restore,gridOK,emoji,(unsigned long)historyErrors313];
    [root addSubview:result];
}
