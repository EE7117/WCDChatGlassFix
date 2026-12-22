// No WeChat data or framework. Exercise production helpers on real UIKit objects.
@interface FTSHomeViewController : UIViewController @end
@implementation FTSHomeViewController @end
@interface FTSMsgScopeViewController : UIViewController @end
@implementation FTSMsgScopeViewController @end
@interface FTSMsgScopeView : UIView @end
@implementation FTSMsgScopeView @end
@interface FTSSearchCell : UITableViewCell @end
@implementation FTSSearchCell @end
@interface WCWebSearchBar : UIView @end
@implementation WCWebSearchBar @end
@interface WCSearchBar : UIView @end
@implementation WCSearchBar @end
@interface MsgBrowserTabController : UIViewController @end
@implementation MsgBrowserTabController @end
@interface MMNavigationBarEdgeEffectView : UIView @end
@implementation MMNavigationBarEdgeEffectView @end
@interface MMNavigationBarSoftEdgeEffectView : UIView @end
@implementation MMNavigationBarSoftEdgeEffectView @end

static unsigned fixtureDate323(UISearchBar *bar,UITableView *grid,UIColor *base,UIColor *paper){
    unsigned bits=0;
    CGFloat w=grid.bounds.size.width;
    UIView *date=block314(grid,CGRectMake(0,120,w,30),UIColor.clearColor);
    UIImageView *image=[[UIImageView alloc] initWithFrame:date.bounds];
    image.backgroundColor=paper;[date addSubview:image];
    UILabel *caption=[[UILabel alloc] initWithFrame:CGRectMake(16,5,64,20)];
    caption.text=@"Date";[date addSubview:caption];
    uint32_t original=sample314(date,w-10,12);
    WCDHistoryBase314 *s=objc_getAssociatedObject(bar,&HistoryBaseKey314);
    historyListLayout314(grid);
    if([date.backgroundColor isEqual:base]&&image.layer.opacity==0&&caption.layer.opacity==1&&
       [caption.text isEqualToString:@"Date"])bits|=1;
    UIView *swatch=[[UIView alloc] initWithFrame:date.bounds];swatch.backgroundColor=base;
    if(sample314(date,w-10,12)!=original&&sample314(date,w-10,12)==sample314(swatch,w-10,12))bits|=2;
    NSUInteger count=baseDates323;
    for(int i=0;i<100;i++)historyListLayout314(grid);
    if(s.dates.count==1&&baseDates323==count&&image.superview==date)bits|=4;
    [caption removeFromSuperview];historyListLayout314(grid);
    if(!s.dates.count&&image.layer.opacity==1&&[date.backgroundColor isEqual:UIColor.clearColor])bits|=8;
    [date addSubview:caption];historyListLayout314(grid);
    BOOL active=image.layer.opacity==0;
    historyBaseClear314(bar);
    if(active&&image.layer.opacity==1&&sample314(date,w-10,12)==original)bits|=16;
    [date removeFromSuperview];
    return bits;
}
static unsigned fixtureBase323(UIViewController *parent,UIColor *base,UIColor *paper){
    unsigned bits=0;
    CGFloat w=parent.view.bounds.size.width;
    CGRect bounds=CGRectMake(0,0,w,520);
    FTSHomeViewController *page=[FTSHomeViewController new];
    [parent addChildViewController:page];
    UIView *root=page.view;root.frame=bounds;root.backgroundColor=paper;
    [parent.view addSubview:root];[page didMoveToParentViewController:parent];
    UIView *body=block314(root,CGRectMake(0,135,w,385),paper);
    UIView *band=block314(root,CGRectMake(0,0,w,135),paper);
    WCWebSearchBar *bar=[[WCWebSearchBar alloc] initWithFrame:CGRectMake(0,54,w,65)];
    [root addSubview:bar];
    UIView *inset=block314(bar,CGRectMake(16,10,w-32,52),paper);
    MMTableView *table=[[MMTableView alloc] initWithFrame:body.bounds style:UITableViewStylePlain];
    table.contentInsetAdjustmentBehavior=UIScrollViewContentInsetAdjustmentNever;
    [body addSubview:table];[table layoutIfNeeded];table.backgroundColor=UIColor.clearColor;
    FTSSearchCell *row=[[FTSSearchCell alloc] initWithStyle:UITableViewCellStyleDefault reuseIdentifier:nil];
    row.frame=CGRectMake(0,40,w,72);[table addSubview:row];[row layoutIfNeeded];row.backgroundColor=paper;
    baseSearch323(page,table);
    if([root.backgroundColor isEqual:base]&&[body.backgroundColor isEqual:base]&&[band.backgroundColor isEqual:base]&&
       sample314(band,10,130)==sample314(body,10,300))bits|=1;
    if([row.backgroundColor isEqual:base]&&[inset.backgroundColor isEqual:paper]&&
       [table.backgroundColor isEqual:UIColor.clearColor])bits|=2;
    [row setHighlighted:YES animated:NO];
    row.backgroundColor=paper;
    baseSearch323(page,table);
    BOOL guarded=[row.backgroundColor isEqual:paper];
    [row setHighlighted:NO animated:NO];row.backgroundColor=UIColor.systemOrangeColor;
    baseSearch323(page,table);
    restorePageBases176();
    if(guarded&&[row.backgroundColor isEqual:UIColor.systemOrangeColor]&&[root.backgroundColor isEqual:paper]&&
       [band.backgroundColor isEqual:paper])bits|=4;
    [page willMoveToParentViewController:nil];[root removeFromSuperview];[page removeFromParentViewController];

    FTSMsgScopeViewController *scope=[FTSMsgScopeViewController new];
    [parent addChildViewController:scope];
    scope.view.frame=bounds;[parent.view addSubview:scope.view];[scope didMoveToParentViewController:parent];
    UIView *shell=block314(scope.view,CGRectMake(0,110,w,410),paper);
    FTSMsgScopeView *holder=[[FTSMsgScopeView alloc] initWithFrame:shell.bounds];[shell addSubview:holder];
    [row removeFromSuperview];[holder addSubview:table];table.frame=holder.bounds;[table layoutIfNeeded];
    table.backgroundColor=paper;
    UIView *stripe=block314(table,CGRectMake(0,60,w,6.5),paper);
    WCSearchBar *search=[[WCSearchBar alloc] initWithFrame:CGRectMake(0,54,w,46)];
    [scope.view addSubview:search];search.backgroundColor=paper;
    baseSearch323(scope,nil);
    if([shell.backgroundColor isEqual:base]&&[stripe.backgroundColor isEqual:base]&&
       [search.backgroundColor isEqual:base]&&[table.backgroundColor isEqual:base])bits|=8;
    [scope willMoveToParentViewController:nil];[scope.view removeFromSuperview];[scope removeFromParentViewController];

    MsgBrowserTabController *owner=[MsgBrowserTabController new];
    [parent addChildViewController:owner];
    owner.view.frame=bounds;[parent.view addSubview:owner.view];[owner didMoveToParentViewController:parent];
    owner.view.backgroundColor=paper;
    UIView *clip=block314(owner.view,CGRectMake(0,116,w,404),UIColor.clearColor);
    UIView *child=block314(clip,clip.bounds,paper);
    baseBrowser323(child);
    if([owner.view.backgroundColor isEqual:base]&&[clip.backgroundColor isEqual:UIColor.clearColor])bits|=16;
    UINavigationBar *nav=[[UINavigationBar alloc] initWithFrame:CGRectMake(0,60,w,54)];
    [owner.view addSubview:nav];nav.items=@[owner.navigationItem];[nav layoutIfNeeded];
    MMNavigationBarEdgeEffectView *edge=[[MMNavigationBarEdgeEffectView alloc] initWithFrame:nav.bounds];
    [nav addSubview:edge];
    MMNavigationBarSoftEdgeEffectView *soft=[[MMNavigationBarSoftEdgeEffectView alloc] initWithFrame:edge.bounds];
    [edge addSubview:soft];
    UIView *plate=block314(soft,soft.bounds,paper);
    CAGradientLayer *mask=[CAGradientLayer layer];plate.layer.mask=mask;
    baseNavigation323(owner,nav);
    if([plate.backgroundColor isEqual:base]&&plate.layer.mask==mask)bits|=32;
    nav.items=@[parent.navigationItem];
    baseNavigation323(parent,nav);
    if([plate.backgroundColor isEqual:paper]&&plate.layer.mask==mask)bits|=64;
    [owner willMoveToParentViewController:nil];[owner.view removeFromSuperview];[owner removeFromParentViewController];
    UIColor *dynamic=[UIColor colorWithDynamicProvider:^UIColor *(UITraitCollection *t){
        return t.userInterfaceLevel==UIUserInterfaceLevelElevated?paper:base;
    }];
    UIColor *fixed=levelBase323(dynamic,YES);
    if([[fixed resolvedColorWithTraitCollection:[UITraitCollection traitCollectionWithUserInterfaceLevel:UIUserInterfaceLevelElevated]]
        isEqual:base])bits|=128;
    restorePageBases176();
    UIViewController *plain=[UIViewController new];
    [parent addChildViewController:plain];plain.view.frame=bounds;[parent.view addSubview:plain.view];
    [plain didMoveToParentViewController:parent];plain.view.backgroundColor=paper;
    UIView *top=block314(plain.view,CGRectMake(0,0,w,110),paper);
    MMTableView *list=[[MMTableView alloc] initWithFrame:CGRectMake(0,110,w,410) style:UITableViewStylePlain];
    list.contentInsetAdjustmentBehavior=UIScrollViewContentInsetAdjustmentNever;
    [plain.view addSubview:list];[list layoutIfNeeded];list.backgroundColor=paper;
    MMTableSectionHeaderView *section=[[MMTableSectionHeaderView alloc] initWithFrame:CGRectMake(0,10,w,36)];
    [list addSubview:section];section.backgroundColor=paper;
    UIView *under=block314(section,CGRectMake(0,0,w,8),paper);
    UIView *badge=block314(section,CGRectMake(8,10,60,22),paper);
    paintListBase586(list);
    if([plain.view.backgroundColor isEqual:base]&&[top.backgroundColor isEqual:base]&&
       [section.backgroundColor isEqual:base]&&[under.backgroundColor isEqual:base]&&
       [badge.backgroundColor isEqual:paper]&&sample314(top,20,100)==sample314(list,20,380))bits|=256;
    UIColor *replacement=[UIColor colorWithWhite:.61 alpha:1];
    homeDarkBase586=homeLightBase586=replacement;
    paintListBase586(list);
    BOOL repainted=[top.backgroundColor isEqual:replacement];
    under.backgroundColor=UIColor.systemBlueColor;
    restorePageBases176();
    if(repainted&&[top.backgroundColor isEqual:paper]&&[section.backgroundColor isEqual:paper]&&
       [under.backgroundColor isEqual:UIColor.systemBlueColor])bits|=512;
    [plain willMoveToParentViewController:nil];[plain.view removeFromSuperview];[plain removeFromParentViewController];
    homeLightBase586=[UIColor colorWithWhite:.935 alpha:1];
    homeDarkBase586=[UIColor colorWithWhite:.095 alpha:1];
    return bits;
}
