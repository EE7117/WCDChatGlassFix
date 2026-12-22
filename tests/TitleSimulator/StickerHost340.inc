// The viewport is a stand-in for the page's WKWebSearchView. Scroll events,
// clipping, native UIKit glass, layers and hit testing run through UIKit.
@interface StickerViewport340 : UIView
@property(nonatomic,strong) UIScrollView *scrollView;
@end
@implementation StickerViewport340 @end
#define WKWebView StickerViewport340
#define wcgWeChatBuild661(...) nil
#import "WCDSticker340.inc"
#undef wcgWeChatBuild661
#undef WKWebView

static void fixtureSticker340(UIWindow *window){
    UIViewController *page=[UIViewController new];
    window.rootViewController=page;
    [window makeKeyAndVisible];
    dispatch_async(dispatch_get_main_queue(),^{
        UIView *root=page.view;
        CGFloat width=root.bounds.size.width;
        CGRect field=CGRectMake(12,124,width-24,40+1./3);
        UIView *plate=[[UIView alloc] initWithFrame:field];
        UIVisualEffectView *other=[[UIVisualEffectView alloc] initWithEffect:[UIBlurEffect effectWithStyle:UIBlurEffectStyleRegular]];
        other.frame=field;
        UITextField *editor=[[UITextField alloc] initWithFrame:CGRectInset(field,32,0)];
        WCDStickerCapsule340 *clip=[WCDStickerCapsule340 capsule:field];
        if(clip)[root addSubview:clip];
        [root addSubview:other];[root addSubview:plate];[root addSubview:editor];
        [clip protectPlate:plate duplicate:other];
        BOOL glass=[clip.subviews.firstObject isKindOfClass:UIVisualEffectView.class]&&
            clip.clipsToBounds&&clip.accessibilityElementsHidden&&!clip.userInteractionEnabled;
        CALayer *cover=other.layer.mask;
        for(int i=0;i<40;i++){
            other.hidden=i%2;
            other.layer.cornerRadius=plate.layer.cornerRadius=4;
            [clip protectPlate:plate duplicate:other];
            [clip setNeedsLayout];[clip layoutIfNeeded];
        }
        other.hidden=NO;
        BOOL guarded=other.hidden&&clip.watching341&&clip.blocked341>0&&
            fabs(clip.subviews.firstObject.layer.cornerRadius-field.size.height/2)<.01;
        BOOL round=cover&&other.layer.mask==cover&&plate.layer.mask&&clip.covers.count==2&&
            fabs(clip.layer.cornerRadius-field.size.height/2)<.01;
        BOOL hit=[root hitTest:editor.center withEvent:nil]==editor||
            [[root hitTest:editor.center withEvent:nil] isDescendantOfView:editor];
        CALayer *foreign=[CALayer layer];
        plate.layer.mask=foreign;[clip protectPlate:plate duplicate:other];
        UIScrollView *pan=[[UIScrollView alloc] initWithFrame:CGRectMake(0,200,width,120)];
        [root addSubview:pan];
        __block int checks=0;
        [clip bind341:pan];clip.refresh341=^{checks++;};
        [NSNotificationCenter.defaultCenter postNotificationName:UIKeyboardWillHideNotification object:nil];
        [clip removeFromSuperview];
        [NSNotificationCenter.defaultCenter postNotificationName:UIKeyboardDidHideNotification object:nil];
        BOOL edges=checks==1&&!clip.source341&&!clip.refresh341;
        [pan removeFromSuperview];
        BOOL restore=!other.hidden&&!other.layer.mask&&plate.layer.mask==foreign&&!clip.covers.count;
        StickerViewport340 *web=[[StickerViewport340 alloc] initWithFrame:CGRectMake(0,183,width,390)];
        [root addSubview:web];
        UIScrollView *scroll=[[UIScrollView alloc] initWithFrame:web.bounds];
        scroll.contentInsetAdjustmentBehavior=UIScrollViewContentInsetAdjustmentNever;
        scroll.contentSize=CGSizeMake(width,850);
        [web addSubview:scroll];web.scrollView=scroll;
        WCDStickerFade340 *fade=[WCDStickerFade340 new];
        scroll.contentOffset=CGPointMake(0,1./3);
        [fade bind:web];
        BOOL rest=!web.layer.mask;
        scroll.contentOffset=CGPointMake(0,50+1./3);
        CAGradientLayer *gradient=fade.gradient;
        BOOL up=gradient&&web.layer.mask==gradient&&fabs(gradient.endPoint.y*390-30)<.01;
        web.frame=CGRectMake(0,183,width,236);
        [fade bind:web];
        scroll.contentOffset=CGPointMake(0,16);
        CGFloat band=gradient.endPoint.y*gradient.bounds.size.height;
        BOOL reverse=web.layer.mask==gradient&&band>0&&band<30&&CGRectEqualToRect(gradient.frame,web.bounds);
        scroll.contentOffset=CGPointZero;
        BOOL back=!web.layer.mask;
        scroll.contentOffset=CGPointMake(0,40);
        BOOL reused=web.layer.mask==gradient;
        [fade bind:nil];
        scroll.contentOffset=CGPointMake(0,50);
        BOOL off=!web.layer.mask&&!fade.scroll;
        CALayer *newMask=[CALayer layer];
        web.layer.mask=newMask;
        [fade bind:web];scroll.contentOffset=CGPointMake(0,64);[fade bind:nil];
        BOOL safe=web.layer.mask==newMask;
        [web removeFromSuperview];
        UILabel *stats=[[UILabel alloc] initWithFrame:CGRectMake(10,250,width-20,170)];
        stats.numberOfLines=0;stats.accessibilityIdentifier=@"sticker340";
        stats.text=[NSString stringWithFormat:@"shares=%d guarded=%d edges=%d glass=%d round=%d hit=%d restore=%d rest=%d up=%d reverse=%d back=%d reused=%d off=%d safe=%d",
            shareFixtures341(),guarded,edges,glass,round,hit,restore,rest,up,reverse,back,reused,off,safe];
        [root addSubview:stats];
    });
}
