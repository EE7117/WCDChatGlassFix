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
#import "BaseHost323.inc"
#import "BaseHost324.inc"
static unsigned searchFixture325(UIView *root){
    UIView *bar=[[UIView alloc] initWithFrame:CGRectMake(0,54,440,65)];
    [root addSubview:bar];
    UIButton *mic=[[UIButton alloc] initWithFrame:CGRectMake(375,15,45,45)];
    [bar addSubview:mic];
    CGRect target=CGRectMake(16,10,408,55);
    __block UIView *glass=nil;
    __block unsigned result=0;
    [UIView animateWithDuration:.28 animations:^{
        UIView *first=nil;
        for(int i=0;i<120;i++){
            CGRect raw=target;
            raw.size.width+=(i%4==3?0:8);
            CGRect rim=searchRim325(bar.bounds,raw,UIEdgeInsetsZero);
            glass=searchMount325(bar,glass,rim,YES);
            if(!i)first=glass;
            if(!glass||glass!=first||!CGRectEqualToRect(glass.frame,target))return;
        }
        result|=1;
        if(bar.subviews.count==2&&bar.subviews.firstObject==glass&&
           [bar hitTest:mic.center withEvent:nil]==mic&&!glass.userInteractionEnabled)result|=2;
        CGRect small=CGRectMake(12,10,336,55);
        bar.bounds=CGRectMake(0,0,360,65);
        if(searchMount325(bar,glass,searchRim325(bar.bounds,small,UIEdgeInsetsZero),YES)==first&&
           CGRectEqualToRect(glass.frame,small)&&![glass.layer animationForKey:@"bounds.size"]&&
           ![glass.layer animationForKey:@"bounds"])result|=4;
        CGRect field=CGRectMake(49,10,303,55);
        if(CGRectEqualToRect(searchRim325(bar.bounds,field,UIEdgeInsetsZero),field)&&
           CGRectEqualToRect(searchRim325(bar.bounds,small,UIEdgeInsetsMake(0,30,0,0)),small))result|=8;
    }];
    [bar removeFromSuperview];
    return result;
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
    UIColor *originalHead=head.backgroundColor;
    UIColor *originalEmpty=empty.backgroundColor;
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
    UIColor *originalStripe=stripe.backgroundColor;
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
    unsigned restored=[head.backgroundColor isEqual:originalHead]?1:0;
    if([stripe.backgroundColor isEqual:originalStripe])restored|=2;
    if([plate.backgroundColor isEqual:UIColor.systemOrangeColor])restored|=4;
    if([empty.backgroundColor isEqual:originalEmpty])restored|=8;
    unsigned raw=[head.backgroundColor isEqual:paper]|([stripe.backgroundColor isEqual:paper]<<1)|
        ([plate.backgroundColor isEqual:UIColor.systemOrangeColor]<<2);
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
    UIColor *originalGap=gaps.backgroundColor;
    historyMountBase314(bar,root);
    BOOL gridOK=[gaps.backgroundColor isEqual:base]&&[media.backgroundColor isEqual:base]&&
        [grid.backgroundColor isEqual:base]&&[filters.backgroundColor isEqual:base]&&[thumb.backgroundColor isEqual:paper];
    unsigned dates323=fixtureDate323(bar,grid,base,paper);
    historyBaseClear314(bar);
    if([gaps.backgroundColor isEqual:originalGap])restored|=16;
    [media removeFromSuperview];outer.tableHeaderView=nil;[outer removeFromSuperview];
    [body addSubview:head];
    EmojiBrowseView *stickers=[[EmojiBrowseView alloc] initWithFrame:CGRectMake(0,112,width,368)];
    [body addSubview:stickers];
    UICollectionView *collection=[[UICollectionView alloc] initWithFrame:stickers.bounds
        collectionViewLayout:[UICollectionViewFlowLayout new]];
    collection.backgroundColor=paper;
    [stickers addSubview:collection];[collection layoutIfNeeded];
    // UITableView can change a tableHeaderView's background on attachment.
    // Compare the pre-mount colours of THIS hierarchy, not the previous page.
    UIColor *originalStickerHead=head.backgroundColor;
    UIColor *originalCollection=collection.backgroundColor;
    historyMountBase314(bar,root);
    UICollectionReusableView *section2=[[UICollectionReusableView alloc] initWithFrame:CGRectMake(0,0,width,41)];
    [collection addSubview:section2];section2.backgroundColor=paper;
    UIView *band=block314(section2,CGRectMake(0,13,width,23),paper);
    UIColor *originalBand=band.backgroundColor;
    [stickers setNeedsLayout];[stickers layoutIfNeeded];
    BOOL emoji=[collection.backgroundColor isEqual:base]&&[section2.backgroundColor isEqual:base]&&[band.backgroundColor isEqual:base];
    fixtureEnabled307=NO;historyRefresh313();fixtureEnabled307=YES;
    if([collection.backgroundColor isEqual:originalCollection])restored|=32;
    if(head.backgroundColor==originalStickerHead||[head.backgroundColor isEqual:originalStickerHead])restored|=64;
    if([band.backgroundColor isEqual:originalBand])restored|=128;
    raw|=([collection.backgroundColor isEqual:paper]<<3)|([head.backgroundColor isEqual:paper]<<4);
    unsigned originals=[originalCollection isEqual:paper]|([originalStickerHead isEqual:paper]<<1);
    BOOL restore=restored==255;
    unsigned match323=fixtureBase323(page,base,paper);
    unsigned match324=fixtureBase324(page,base,paper);
    UILabel *result=[[UILabel alloc] initWithFrame:CGRectMake(12,260,width-24,250)];
    result.numberOfLines=0;result.accessibilityIdentifier=@"baseStats";
    result.text=[NSString stringWithFormat:@"blank=%d populated=%d pixels=%d guard=%d stable=%d resume=%d restore=%d grid=%d emoji=%d mask=%u raw=%u prior=%u errors=%lu",
        blank,populated,pixels,guard,stable,resume,restore,gridOK,emoji,restored,raw,originals,(unsigned long)historyErrors313];
    result.text=[result.text stringByAppendingFormat:@" base323=%u date323=%u",match323,dates323];
    result.text=[result.text stringByAppendingFormat:@" base324=%u",match324];
    result.text=[result.text stringByAppendingFormat:@" rim325=%u",searchFixture325(root)];
    [root addSubview:result];
}
