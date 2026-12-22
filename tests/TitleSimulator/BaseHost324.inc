// Only stand-ins for unrelated paths and WeChat view classes. Materials,
// geometry, colour ownership and the three search actions use plugin code.
@interface WCGFlatListCard592 : UIView @end
@implementation WCGFlatListCard592 @end
@interface WCGCardRecord : NSObject
@property(nonatomic,weak) UIView *host,*searchOwner;
@property(nonatomic,strong) UIView *glass;
@property(nonatomic) BOOL searchSibling;
- (void)useSearchPageBase583:(BOOL)value;
@end
@implementation WCGCardRecord
- (void)useSearchPageBase583:(BOOL)value {}
@end
static void settingsRestorePlate530(UIView *plate,NSArray *original){
    if(original&&[plate.backgroundColor isEqual:UIColor.clearColor]){
        plate.backgroundColor=original[0];plate.opaque=[original[1] boolValue];
    }
}
static char SettingsRootSearchKey592,LibraryPaintContext642,FTSHistoryKey198;
static __weak UIViewController *addFriendSource633;
static NSUInteger noticeSearchEarly605;
static BOOL flatListMaterials592(void){return NO;}
static BOOL listCardsAllowed592(void){return YES;}
static UIView *listCardSurface592(CGRect frame,CGFloat radius,BOOL flat){
    UIView *v=contactCardsNewGlass531(frame,radius);v.frame=frame;return v;
}
static void addFriendSearchBase600(UIViewController *page,WCGCardRecord *record,UITableView *table){}
static void paintListFooter598(UITableView *table){}
static void readerSearchActionsClear619(UIViewController *page);
static void settingsSearchClear592(UIViewController *page){
    readerSearchActionsClear619(page);
    WCGCardRecord *r=objc_getAssociatedObject(page,&SettingsRootSearchKey592);
    [r.glass removeFromSuperview];if(r.host)unsuppress(r.host);
    objc_setAssociatedObject(page,&SettingsRootSearchKey592,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
}
#import "SheetFunctions324.inc"
#import "WCDSheet324.inc"
@interface MMPageSheetNavigationBar : UIView @end
@implementation MMPageSheetNavigationBar @end
@interface MMUILabel : UILabel @end
@implementation MMUILabel @end
@interface FTSFeatureCell : UITableViewCell @end
@implementation FTSFeatureCell @end
@interface FTSFavCell : UITableViewCell @end
@implementation FTSFavCell @end
@interface FTSDetailResultViewController : UIViewController @end
@implementation FTSDetailResultViewController @end
@interface MMTagTextField : UITextField @end
@implementation MMTagTextField @end
@interface MMBarItemCustomView : UIView @end
@implementation MMBarItemCustomView @end
@interface MMNavigationAdaptiveButton : UIButton @end
@implementation MMNavigationAdaptiveButton @end
@interface MMBarButton : UIButton @end
@implementation MMBarButton @end
static UIView *hotFixture324(const char *name,UIView *host){
    Class cls=objc_getClass(name);
    if(!cls){
        cls=objc_allocateClassPair(UIView.class,name,0);
        objc_registerClassPair(cls);
    }
    UIView *view=[[cls alloc] initWithFrame:host.bounds];
    [host addSubview:view];
    return view;
}
static unsigned fixtureBase324(UIViewController *parent,UIColor *base,UIColor *paper){
    unsigned bits=0;
    CGFloat w=parent.view.bounds.size.width;
    FTSHomeViewController *page=[FTSHomeViewController new];
    [parent addChildViewController:page];
    UIView *root=page.view;root.frame=CGRectMake(0,0,w,620);root.backgroundColor=paper;
    [parent.view addSubview:root];[page didMoveToParentViewController:parent];
    UIView *shell=block314(root,CGRectMake(0,135,w,485),paper);
    UIView *hot=hotFixture324("WeChat.WSNativeHotListContainerView",shell);
    UIView *list=hotFixture324("WeChat.WSNativeHotListTableView",hot);
    UIView *band=block314(root,CGRectMake(0,0,w,135),paper);
    WCWebSearchBar *web=[[WCWebSearchBar alloc] initWithFrame:CGRectMake(0,54,w,65)];
    [root addSubview:web];
    baseSearch323(page,nil);
    if([shell.backgroundColor isEqual:base]&&sample314(band,10,130)==sample314(shell,10,20))bits|=1;
    list.backgroundColor=paper;hot.backgroundColor=UIColor.systemOrangeColor;
    baseSearch323(page,nil);
    if([list.backgroundColor isEqual:base]&&[hot.backgroundColor isEqual:UIColor.systemOrangeColor])bits|=2;
    hot.hidden=YES;
    UIView *canvas=block314(shell,shell.bounds,base);
    MMTableView *table=[[MMTableView alloc] initWithFrame:shell.bounds style:UITableViewStylePlain];
    table.contentInsetAdjustmentBehavior=UIScrollViewContentInsetAdjustmentNever;
    [shell addSubview:table];[table layoutIfNeeded];table.backgroundColor=UIColor.clearColor;
    objc_setAssociatedObject(table,&ProfileBackdropKey532,canvas,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    FTSSearchCell *row=[[FTSSearchCell alloc] initWithStyle:UITableViewCellStyleDefault reuseIdentifier:nil];
    row.frame=CGRectMake(0,80,w,72);[table addSubview:row];[row layoutIfNeeded];
    row.backgroundColor=paper;row.opaque=YES;
    UIView *seam=block314(table,CGRectMake(0,68,w,12),paper);
    UIView *detail=block314(row.contentView,CGRectMake(16,16,40,40),paper);
    // A coloured swatch stands in for the shadow that traverses this edge.
    UIView *shadow=block314(canvas,CGRectMake(0,55,w,60),UIColor.systemBlueColor);
    baseMounted324(table);baseSearch323(page,table);
    uint32_t sample=sample314(shadow,10,5);
    if([row.backgroundColor isEqual:UIColor.clearColor]&&!row.opaque&&
       sample314(shell,10,72)==sample&&sample314(shell,10,87)==sample&&[detail.backgroundColor isEqual:paper])bits|=4;
    NSUInteger n=baseClear324;
    for(int i=0;i<100;i++)baseSearch323(page,table);
    BOOL stable=baseClear324==n;
    row.backgroundColor=paper;baseSearch323(page,table);
    BOOL fixed=[row.backgroundColor isEqual:UIColor.clearColor];
    seam.backgroundColor=UIColor.systemRedColor;
    baseReleaseList324(table);
    if(stable&&fixed&&row.opaque&&[row.backgroundColor isEqual:paper]&&
       [seam.backgroundColor isEqual:UIColor.systemRedColor])bits|=8;
    restorePageBases176();
    [page willMoveToParentViewController:nil];[root removeFromSuperview];[page removeFromParentViewController];

    FTSMsgScopeViewController *scope=[FTSMsgScopeViewController new];
    [parent addChildViewController:scope];scope.view.frame=CGRectMake(0,0,w,520);
    [parent.view addSubview:scope.view];[scope didMoveToParentViewController:parent];
    WCSearchBar *bar=[[WCSearchBar alloc] initWithFrame:CGRectMake(0,54,w,46)];
    [scope.view addSubview:bar];
    UIStackView *outer=[[UIStackView alloc] initWithFrame:CGRectMake(8,10,w-16,36)];
    UIStackView *inner=[[UIStackView alloc] initWithFrame:CGRectMake(33,0,w-94,36)];
    [bar addSubview:outer];[outer addSubview:inner];
    UIView *paint=block314(inner,inner.bounds,paper);paint.layer.cornerRadius=6;
    MMTagTextField *field=[[MMTagTextField alloc] initWithFrame:CGRectMake(39,6,w-172,24)];
    [inner addSubview:field];
    MMBarItemCustomView *a=[[MMBarItemCustomView alloc] initWithFrame:CGRectMake(0,0,30,36)];
    MMBarItemCustomView *b=[[MMBarItemCustomView alloc] initWithFrame:CGRectMake(w-49,0,33,36)];
    [outer addSubview:a];[outer addSubview:b];
    MMBarButton *back=[[MMBarButton alloc] initWithFrame:a.bounds];[a addSubview:back];
    MMNavigationAdaptiveButton *cancel=[[MMNavigationAdaptiveButton alloc] initWithFrame:b.bounds];
    [b addSubview:cancel];
    CGRect original=field.frame;
    ftsScopeSync324(scope);
    WCGCardRecord *record=objc_getAssociatedObject(scope,&SettingsRootSearchKey592);
    WCGSearchActions619 *actions=objc_getAssociatedObject(scope,&ReaderSearchActionsKey619);
    UIView *material=record.glass;
    if(material.superview==bar&&paint.layer.opacity==0&&field.superview==inner&&CGRectEqualToRect(original,field.frame))bits|=16;
    if(actions.back.button==back&&actions.cancel.button==cancel&&actions.back.surface.superview==bar&&
       actions.cancel.surface.superview==bar&&!CGRectIntersectsRect(material.frame,actions.back.surface.frame)&&
       !CGRectIntersectsRect(material.frame,actions.cancel.surface.frame)&&!material.userInteractionEnabled)bits|=32;
    for(int i=0;i<30;i++)ftsScopeSync324(scope);
    BOOL reused=record.glass==material&&material.window!=nil&&back.superview==a&&cancel.superview==b;
    [bar removeFromSuperview];ftsScopeSync324(scope);
    if(reused&&paint.layer.opacity==1&&!material.superview&&!actions.back.surface.superview)bits|=64;
    [scope willMoveToParentViewController:nil];[scope.view removeFromSuperview];[scope removeFromParentViewController];

    // Same direct WCSearchBar as the feature detail tree. Verify fallback
    // before identification, native feedback, reuse, hit areas and cleanup.
    BOOL detailOK=!ftsExtra334(Nil)&&!ftsExtra334(FTSSearchCell.class);
    for(Class cls in @[FTSFeatureCell.class,FTSFavCell.class]){
        FTSDetailResultViewController *detailPage=[FTSDetailResultViewController new];
        [parent addChildViewController:detailPage];
        detailPage.view.frame=CGRectMake(0,0,w,520);
        [parent.view addSubview:detailPage.view];[detailPage didMoveToParentViewController:parent];
        [detailPage.view addSubview:bar];
        ftsHeader198(detailPage);
        detailOK&=!objc_getAssociatedObject(detailPage,&SettingsRootSearchKey592);
        objc_setAssociatedObject(detailPage,&FTSHistoryKey198,cls,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
        ftsHeader198(detailPage);
        WCGSearchActions619 *buttons=objc_getAssociatedObject(detailPage,&ReaderSearchActionsKey619);
        WCGCardRecord *input=objc_getAssociatedObject(detailPage,&SettingsRootSearchKey592);
        UIView *left=buttons.back.surface,*right=buttons.cancel.surface,*pill334=input.glass;
        detailOK&=[left isKindOfClass:WCDNativeSurface246.class]&&[right isKindOfClass:WCDNativeSurface246.class]&&
            [nativeControls246 objectForKey:back]==left&&[nativeControls246 objectForKey:cancel]==right&&
            !left.userInteractionEnabled&&!right.userInteractionEnabled&&pill334.superview==bar&&paint.layer.opacity==0&&
            !CGRectIntersectsRect(left.frame,pill334.frame)&&!CGRectIntersectsRect(right.frame,pill334.frame);
        for(int i=0;i<30;i++)ftsHeader198(detailPage);
        detailOK&=buttons.back.surface==left&&buttons.cancel.surface==right&&input.glass==pill334&&
            CGRectEqualToRect(original,field.frame)&&[bar hitTest:left.center withEvent:nil]==back&&
            [bar hitTest:right.center withEvent:nil]==cancel;
        [bar removeFromSuperview];ftsHeader198(detailPage);
        detailOK&=!left.superview&&!right.superview&&!pill334.superview&&paint.layer.opacity==1&&
            ![nativeControls246 objectForKey:back]&&![nativeControls246 objectForKey:cancel];
        [detailPage willMoveToParentViewController:nil];[detailPage.view removeFromSuperview];
        [detailPage removeFromParentViewController];
    }
    if(detailOK)bits|=4096;

    UIView *host=block314(parent.view,CGRectMake(0,130,w,500),paper);
    UIView *body=block314(host,host.bounds,paper);
    table=[[MMTableView alloc] initWithFrame:body.bounds style:UITableViewStylePlain];
    [body addSubview:table];[table layoutIfNeeded];table.contentSize=CGSizeMake(w,1500);
    UIView *wrapper=block314(table,CGRectMake(0,226,w,44),UIColor.clearColor);
    UIView *plate=block314(wrapper,CGRectMake(16,0,w-32,44),paper);
    MMUILabel *title=[[MMUILabel alloc] initWithFrame:CGRectMake(16,10,58,20)];
    [plate addSubview:title];
    UIButton *button=[[UIButton alloc] initWithFrame:CGRectMake(w-145,0,80,44)];
    [plate addSubview:button];
    NSMapTable *panels=[NSMapTable weakToStrongObjectsMapTable];NSMutableSet *kept=[NSMutableSet set];
    UIView *header=recentHeader324(table,nil);
    recentMount324(header,panels,kept);
    WCGSettingsPanel592 *panel=[panels objectForKey:plate];UIView *glass=panel.surface;
    if(header==plate&&glass.superview==plate&&plate.subviews.firstObject==glass&&!glass.userInteractionEnabled)bits|=128;
    BOOL followed=YES;
    for(int i=0;i<120;i++){
        CGFloat offset=(i<60?i:120-i)*4;
        table.contentOffset=CGPointMake(0,offset);
        UIView *target=offset>=164?host:wrapper;
        if(plate.superview!=target)[target addSubview:plate];
        plate.frame=CGRectMake(16,offset>=164?62:0,w-(i%2?32:24),44);
        header=recentHeader324(table,header);
        recentMount324(header,panels,kept);
        followed&=header==plate&&glass==panel.surface&&CGRectEqualToRect(glass.frame,plate.bounds)&&
            [plate hitTest:button.center withEvent:nil]==button;
    }
    if(followed&&panels.count==1)bits|=256;
    [panel clear];[body removeFromSuperview];

    MMPageSheetNavigationBar *nav=[[MMPageSheetNavigationBar alloc] initWithFrame:CGRectMake(0,0,w,70)];
    [host addSubview:nav];
    UIView *slot=[[NSClassFromString(@"MMTitleView") alloc] initWithFrame:CGRectMake((w-1)/2,17,1,36)];
    [nav addSubview:slot];
    MMUILabel *label=[[MMUILabel alloc] initWithFrame:CGRectMake(-16,0,33,36)];[slot addSubview:label];
    UIStackView *right=[[UIStackView alloc] initWithFrame:CGRectMake(w-116,0,116,70)];[nav addSubview:right];
    replyTitle324(nav);BOOL guarded=!objc_getAssociatedObject(nav,&ReplyGlass324);
    BaseMsgContentViewController *chat=[BaseMsgContentViewController new];
    [parent addChildViewController:chat];chat.view.frame=CGRectMake(0,70,w,430);
    [host addSubview:chat.view];[chat didMoveToParentViewController:parent];
    UIView *tool=[[NSClassFromString(@"MMInputToolView") alloc] initWithFrame:chat.view.bounds];
    [chat.view addSubview:tool];replyTitle324(nav);
    UIView *pill=objc_getAssociatedObject(nav,&ReplyGlass324);
    if(guarded&&pill.superview==slot&&pill.frame.size.width>=61&&label.superview==slot&&
       slot.bounds.size.width==1&&label.layer.opacity==1)bits|=512;
    label.frame=CGRectMake(-65,0,131,36);
    for(int i=0;i<30;i++){
        host.center=CGPointMake(w/2,300+i);replyTitle324(nav);
    }
    CGRect caption=[pill convertRect:pill.bounds toView:nav];
    if(pill==objc_getAssociatedObject(nav,&ReplyGlass324)&&caption.size.width>=131&&
       CGRectGetMaxX(caption)<CGRectGetMinX(right.frame)&&fabs(CGRectGetMidX(caption)-w/2)<1)bits|=1024;
    [tool removeFromSuperview];replyTitle324(nav);
    if(!pill.superview&&label.superview==slot&&right.superview==nav&&!objc_getAssociatedObject(nav,&ReplyGlass324))bits|=2048;
    [chat willMoveToParentViewController:nil];[chat.view removeFromSuperview];[chat removeFromParentViewController];
    [host removeFromSuperview];restorePageBases176();
    return bits;
}
