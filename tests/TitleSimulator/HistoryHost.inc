// Exercise the production layouts against a synthetic widget hierarchy.
// Only the WeChat factory, shared preferences and unrelated paths are stubbed.
#define nativeTracking246 historyTrackingFixture313
#import "WCDNativeSurface246.inc"
#undef nativeTracking246
static NSMapTable<UIWindow *,UINavigationController *> *wsNavigation292;
#import "WCDSnowScope313.inc"
static const NSInteger CardTag=0x57434748;
static char SuppressKey,HomeTitleLinkKey,NativeNumberBadgeKey;
static void (*originalOpacity)(CALayer *,SEL,float);
static UIColor *homeLightBase586,*homeDarkBase586;
static UIUserInterfaceLevel homeLevel323[2];
static void baseList323(UITableView *table);
static void baseSearchShell323(UISearchBar *bar);
static NSMapTable *pageBases176;
static char ContactBackdropOrderKey543,ProfileBackdropKey532;
@interface WCGSettingsCards530 : NSObject
@property(nonatomic,weak) UIViewController *page566;
@property(nonatomic,weak) UISearchBar *roomSearchBar;
@property(nonatomic,strong) UIView *roomSearchGlass;
@property(nonatomic,weak) UIView *roomSearchImage,*payeePlate621,*roomPaintedSearchField;
@property(nonatomic,strong) NSArray *roomSearchFieldFill;
@property(nonatomic) float roomSearchImageOpacity;
@property(nonatomic) BOOL lockField336,keepReaderFieldGlass605,friendField634,friendGone634;
@end
@implementation WCGSettingsCards530 @end
static BOOL groupRoomAllowed545(void){return YES;}
static BOOL sides176(void){return YES;}
static char requestedStyle322;
static void wcgRememberEffect551(UIView *v,NSInteger style,CGFloat radius){
    objc_setAssociatedObject(v,&requestedStyle322,@(style),OBJC_ASSOCIATION_RETAIN_NONATOMIC);
}
static CGRect payeeFieldRect622(WCGSettingsCards530 *s,UISearchBar *bar,UITextField *f){return f.bounds;}
static void listSearchBaseApply601(WCGSettingsCards530 *s,UISearchBar *bar,BOOL active){}
static UIView *contactCardsNewGlass531(CGRect frame,CGFloat radius);
static void commonRoomSearchClear542(WCGSettingsCards530 *state);
#import "HistoryFunctions.inc"
#import "WCDPageBase323.inc"
static void commonRoomSearchClear542(WCGSettingsCards530 *state){
    [state.roomSearchGlass removeFromSuperview];state.roomSearchGlass=nil;
    roomSearchImageRestore621(state);
}
static UIView *contactCardsNewGlass531(CGRect frame,CGFloat radius){
    UIView *v=wcgUIKitMaterial247(frame,radius,0,nil,YES);
    v.tag=CardTag;v.userInteractionEnabled=NO;
    return v;
}
#import "WCDHistory313.inc"
@interface MsgBrowserDefaultViewController : UIViewController @end
@implementation MsgBrowserDefaultViewController @end
@interface IntelligentMsgBrowseView : UIView @end
@implementation IntelligentMsgBrowseView @end
@interface WCC2CMsgImageSquareThumbView : UIView @end
@implementation WCC2CMsgImageSquareThumbView @end
@interface IntelligenGridImageView : UIView @end
@implementation IntelligenGridImageView @end
@interface EmojiBrowseView : UIView @end
@implementation EmojiBrowseView @end
@interface EmojiCell : UICollectionViewCell @end
@implementation EmojiCell @end
@interface MMEmoticonView : UIView @end
@implementation MMEmoticonView @end
static void installHistoryFixture313(UIWindow *w){
    historyInstall313();historyInstall313();
    MsgBrowserDefaultViewController *page=[MsgBrowserDefaultViewController new];
    UINavigationController *nav=[[UINavigationController alloc] initWithRootViewController:page];
    w.rootViewController=nav;[w makeKeyAndVisible];
    UIView *root=page.view;
    [w layoutIfNeeded];
    root.backgroundColor=UIColor.whiteColor;
    UISearchBar *bar=[[UISearchBar alloc] initWithFrame:CGRectMake(0,150,root.bounds.size.width,64)];
    [root addSubview:bar];[bar layoutIfNeeded];
    UITextField *field=bar.searchTextField;
    historyField313(bar);
    WCGSettingsCards530 *record=objc_getAssociatedObject(bar,&HistoryBar313);
    UIView *glass=record.roomSearchGlass;
    historyField313(bar);
    BOOL mounted=glass&&glass.superview==field&&glass==record.roomSearchGlass&&!glass.userInteractionEnabled;
    BOOL base=[root.backgroundColor isEqual:sharedPageBase586(root.traitCollection)];
    // Reproduce the dimensions of the observed cancel slot without relying
    // on UIKit's private button class. Its original target remains hittable.
    UIView *tray=[[UIView alloc] initWithFrame:bar.bounds];
    [bar addSubview:tray];
    CGFloat width=tray.bounds.size.width;
    UITextField *input=[[UITextField alloc] initWithFrame:CGRectMake(8,8,width-56,36)];
    UIButton *button=[[UIButton alloc] initWithFrame:CGRectMake(width-37,10,29,30)];
    [button setTitle:@"X" forState:UIControlStateNormal];
    [tray addSubview:input];[tray addSubview:button];[button layoutIfNeeded];
    historyPlace313(bar,input,nil,button);
    WCDHistoryCancel313 *cancel=objc_getAssociatedObject(bar,&HistoryCancel313);
    historyPlace313(bar,input,nil,button);
    BOOL native=cancel.plate.renderer.configuration.image&&cancel.plate.source==button&&
        cancel.plate.superview==tray&&historyCancels313==1&&button.titleLabel.layer.opacity==0&&
        [tray hitTest:button.center withEvent:nil]==button&&CGRectGetWidth(cancel.plate.frame)==36;
    historyCancelClear313(bar);
    BOOL restored=!cancel.plate.superview&&button.titleLabel.layer.opacity==1;
    [tray removeFromSuperview];
    IntelligentMsgBrowseView *browse=[[IntelligentMsgBrowseView alloc] initWithFrame:root.bounds];
    [root addSubview:browse];
    UIView *grid=[[IntelligenGridImageView alloc] initWithFrame:CGRectMake(0,280,340,110)];
    [browse addSubview:grid];
    UIView *tile=[[WCC2CMsgImageSquareThumbView alloc] initWithFrame:CGRectMake(0,0,107.5,107.5)];
    tile.layer.cornerRadius=2;
    [grid addSubview:tile];[tile setNeedsLayout];[tile layoutIfNeeded];
    CGFloat big=tile.layer.cornerRadius;
    tile.frame=CGRectMake(0,0,48,48);[tile setNeedsLayout];[tile layoutIfNeeded];
    BOOL resized=big>12&&tile.layer.cornerRadius==6&&tile.clipsToBounds&&!grid.clipsToBounds;
    EmojiBrowseView *stickers=[[EmojiBrowseView alloc] initWithFrame:root.bounds];[root addSubview:stickers];
    EmojiCell *cell=[[EmojiCell alloc] initWithFrame:CGRectMake(20,410,72,72)];
    UIView *image=[[MMEmoticonView alloc] initWithFrame:CGRectMake(0,8,72,55)];
    UIImageView *badge=[[UIImageView alloc] initWithFrame:CGRectMake(60,-8,20,20)];
    [cell.contentView addSubview:image];[cell.contentView addSubview:badge];
    [stickers addSubview:cell];[cell setNeedsLayout];[cell layoutIfNeeded];
    BOOL emoji=image.layer.cornerRadius>8&&image.layer.cornerRadius<10&&image.clipsToBounds&&badge.layer.cornerRadius==0;
    fixtureEnabled307=NO;historyRefresh313();
    restored=restored&&!glass.superview&&tile.layer.cornerRadius==2&&!tile.clipsToBounds&&!image.clipsToBounds;
    fixtureEnabled307=YES;
    [root addSubview:tile];[tile setNeedsLayout];[tile layoutIfNeeded];
    BOOL guard=tile.layer.cornerRadius==2&&!tile.clipsToBounds&&!historyBrowser313([UIViewController new]);
    wsNavigation292=[NSMapTable weakToWeakObjectsMapTable];[wsNavigation292 setObject:nav forKey:w];
    UISearchController *search=[[UISearchController alloc] initWithSearchResultsController:nil];
    search.view.frame=w.bounds;[w addSubview:search.view];
    UIView *newRim=[UIView new];[search.view addSubview:newRim];
    wsNoteSearch313(search,YES);
    UIViewController *current=wsFront313(w,nav,nav);
    BOOL scoped=current==search&&!wsOwns313(tile,current,nav.view)&&wsOwns313(newRim,current,nav.view);
    wsNoteSearch313(search,NO);[search.view removeFromSuperview];
    BOOL resumed=wsFront313(w,nav,nav)==page&&wsOwns313(tile,page,nav.view)&&!wsOwns313(newRim,page,nav.view);
    UILabel *result=[[UILabel alloc] initWithFrame:CGRectMake(10,330,root.bounds.size.width-20,180)];
    result.numberOfLines=0;result.accessibilityIdentifier=@"historyStats";
    result.text=[NSString stringWithFormat:@"field=%d base=%d cancel=%d restore=%d resize=%d emoji=%d guard=%d snow=%d resume=%d hooks=%u errors=%lu",
        mounted,base,native,restored,resized,emoji,guard,scoped,resumed,historyHooks313,(unsigned long)historyErrors313];
    [root addSubview:result];
}
