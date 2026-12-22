// Two synthetic editors and a separate custom input host. Only the focus
// flag and inputView ownership are simulated. The controls and material
// use UIKit, and layout, restoration and hit testing use production code.
@interface WCRedEnvelopesMakeRedEnvelopesViewController : UIViewController @end
@implementation WCRedEnvelopesMakeRedEnvelopesViewController @end
@interface PadEditor338 : UITextField
@property(nonatomic) BOOL focused338;
@property(nonatomic,weak) UIView *pad338;
@end
@implementation PadEditor338
- (BOOL)isFirstResponder {return self.focused338;}
- (UIView *)inputView {return self.pad338;}
@end
static BOOL homeAllowed(void){return YES;}
#import "PadColor338.inc"
#import "WCDEnvelopePad336.inc"

static void fixturePad338(UIWindow *window){
    UIViewController *page=[WCRedEnvelopesMakeRedEnvelopesViewController new];
    window.rootViewController=page;
    [window makeKeyAndVisible];
    dispatch_async(dispatch_get_main_queue(),^{
        CGFloat width=page.view.bounds.size.width;
        PadEditor338 *amount=[[PadEditor338 alloc] initWithFrame:CGRectMake(68,155,240,56)];
        PadEditor338 *count=[[PadEditor338 alloc] initWithFrame:CGRectMake(205,91,92,56)];
        [page.view addSubview:count];[page.view addSubview:amount];
        UIView *pad=[[UIView alloc] initWithFrame:CGRectMake(0,window.bounds.size.height-266,width,266)];
        [window addSubview:pad];
        UIView *host=[[UIView alloc] initWithFrame:pad.bounds];[pad addSubview:host];
        UIView *plate=[[UIView alloc] initWithFrame:host.bounds];[host addSubview:plate];
        plate.backgroundColor=UIColor.systemBackgroundColor;
        NSMutableArray<UIButton *> *keys=[NSMutableArray array];
        CGFloat step=(width-8)/4;
        for(int r=0;r<4;r++)for(int c=0;c<4;c++){
            if((c==3&&r>1)||(c==1&&r==3))continue;
            UIButton *button=[UIButton buttonWithType:UIButtonTypeCustom];
            button.frame=CGRectMake(8+c*step,8+r*56,(r==3&&c==0?2:1)*step-8,r==1&&c==3?160:48);
            button.backgroundColor=button.bounds.size.height>90?UIColor.systemOrangeColor:UIColor.systemBackgroundColor;
            button.layer.cornerRadius=6;
            [host addSubview:button];[keys addObject:button];
        }
        amount.pad338=count.pad338=pad;
        amount.focused338=YES;
        amountBind336(page,amount,count);
        WCDAmountPad336 *record=objc_getAssociatedObject(page,&AmountPadKey336);
        UIView *glass=record.glass;
        UIButton *first=keys.firstObject;
        BOOL mount=glass&&glass.superview==host&&!glass.userInteractionEnabled&&record.keys.count==13&&
            [glass.subviews.firstObject isKindOfClass:UIVisualEffectView.class]&&first.layer.cornerRadius>18;
        BOOL order=host.subviews[0]==plate&&host.subviews[1]==glass&&host.subviews[2]==first;
        BOOL hit=YES;
        for(UIButton *key in keys)hit&=[host hitTest:key.center withEvent:nil]==key;
        [host insertSubview:plate belowSubview:first];
        first.layer.cornerRadius=6;
        for(int i=0;i<30;i++)[record sync];
        BOOL repair=glass&&record.glass==glass&&host.subviews[1]==glass&&first.layer.cornerRadius>18&&
            [keys[7].backgroundColor isEqual:UIColor.systemOrangeColor]&&padViews336==1;
        CGRect before=pad.bounds;
        pad.bounds=CGRectZero;[record sync];
        BOOL held=record.glass==glass&&padHeld338>0;
        pad.bounds=before;[record sync];
        amount.focused338=NO;count.focused338=YES;[record sync];
        BOOL change=record.glass&&record.field==count&&!glass.superview;
        count.secureTextEntry=YES;[record sync];
        BOOL secure=!record.glass&&first.layer.cornerRadius==6&&first.layer.borderWidth==0;
        count.secureTextEntry=NO;[record sync];
        BOOL resumed=record.glass!=nil;
        amountBind336(page,nil,nil);
        BOOL off=resumed&&!record.glass&&!objc_getAssociatedObject(page,&AmountPadKey336)&&
            !padErrors338&&[first.backgroundColor isEqual:UIColor.systemBackgroundColor];
        [pad removeFromSuperview];
        UILabel *stats=[[UILabel alloc] initWithFrame:CGRectMake(10,250,width-20,170)];
        stats.numberOfLines=0;stats.accessibilityIdentifier=@"pad338";
        stats.text=[NSString stringWithFormat:@"mount=%d order=%d hit=%d repair=%d held=%d change=%d secure=%d off=%d",
            mount,order,hit,repair,held,change,secure,off];
        [page.view addSubview:stats];
    });
}
