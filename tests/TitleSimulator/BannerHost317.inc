// A synthetic banner with independent sliding content and side action.
// This file is only compiled into the simulator host.
#import "WCDInApp317.inc"

static unsigned taps317,high317,release317,drag317;
static __weak UIView *sample317;
@interface QuickReplyMsgWindow : UIWindow @end
@implementation QuickReplyMsgWindow
- (void)sendEvent:(UIEvent *)event {
    [super sendEvent:event];
    if(event.type!=UIEventTypeTouches)return;
    UITouch *t=event.allTouches.count==1?event.allTouches.anyObject:nil;
    BOOL prior=bannerState317(sample317).glass.highlighted;
    bannerEvent317(self,t);
    BOOL held=bannerState317(sample317).glass.highlighted;
    if(!prior&&held)high317++;
    if(prior&&!held){
        release317++;
        if(t.phase==UITouchPhaseMoved)drag317++;
    }
}
@end

@interface QuickReplyMsgNotifyView : UIView
@property(nonatomic,strong) UIView *clip,*face;
@property(nonatomic,strong) UIButton *action;
@property(nonatomic,strong) UIVisualEffectView *blur;
@property(nonatomic) int layouts;
@end
@implementation QuickReplyMsgNotifyView
- (void)tap317 {taps317++;}
- (void)layoutSubviews {[super layoutSubviews];self.layouts++;}
- (instancetype)initWithFrame:(CGRect)frame {
    if((self=[super initWithFrame:frame])){
        _clip=[[UIView alloc] initWithFrame:self.bounds];
        _face=[[UIView alloc] initWithFrame:self.bounds];
        _clip.clipsToBounds=_face.clipsToBounds=YES;
        _clip.layer.cornerRadius=_face.layer.cornerRadius=16;
        [self addSubview:_clip];[_clip addSubview:_face];
        _blur=[[UIVisualEffectView alloc] initWithEffect:[UIBlurEffect effectWithStyle:UIBlurEffectStyleSystemMaterial]];
        _blur.frame=_face.bounds;
        _blur.contentView.backgroundColor=[UIColor colorWithWhite:1 alpha:.3];
        [_face addSubview:_blur];
        UIView *icon=[[UIView alloc] initWithFrame:CGRectMake(12,8,45,45)];
        icon.layer.cornerRadius=22;icon.backgroundColor=UIColor.systemTealColor;
        [_face addSubview:icon];
        for(int i=0;i<2;i++){
            UILabel *l=[[UILabel alloc] initWithFrame:CGRectMake(65,8+23*i,205,20)];
            l.text=i?@"Message preview":@"Local demo";l.textColor=UIColor.labelColor;
            [_face addSubview:l];
        }
        _action=[[UIButton alloc] initWithFrame:CGRectMake(CGRectGetWidth(frame)+8,0,86,61)];
        [_clip addSubview:_action];
        [_face addGestureRecognizer:[[UITapGestureRecognizer alloc] initWithTarget:self action:@selector(tap317)]];
    }
    return self;
}
@end
@interface BannerStats317 : UILabel @end
@implementation BannerStats317
- (NSString *)accessibilityLabel {
    return [NSString stringWithFormat:@"%@ taps=%u high=%u release=%u drag=%u held=%d",self.text,
        taps317,high317,release317,drag317,bannerState317(sample317).glass.highlighted];
}
@end

static void installBannerFixture317(UIWindow *w){
    bannerInstall317();bannerInstall317();
    UIViewController *home=[UIViewController new];
    w.rootViewController=home;
    [w makeKeyAndVisible];
    home.view.backgroundColor=UIColor.systemGroupedBackgroundColor;
    dispatch_async(dispatch_get_main_queue(),^{
        CGRect frame=CGRectMake(16,90,CGRectGetWidth(w.bounds)-32,61);
        QuickReplyMsgNotifyView *v=[[QuickReplyMsgNotifyView alloc] initWithFrame:frame];
        sample317=v;
        [home.view addSubview:v];[v layoutIfNeeded];
        UIButton *glass=bannerState317(v).glass;
        BOOL mount=glass&&glass.configuration&&glass.superview==v.face&&!v.blur.effect&&
            v.clip.layer.cornerRadius>20&&v.clip.layer.cornerRadius==v.face.layer.cornerRadius;
        UIView *hit=[v hitTest:CGPointMake(120,29) withEvent:nil];
        BOOL pass=glass&&!glass.userInteractionEnabled&&glass.accessibilityElementsHidden&&
            isWithin(hit,v.face)&&!isWithin(hit,glass);
        int start=v.layouts;
        for(int i=0;i<100;i++){[v setNeedsLayout];[v layoutIfNeeded];}
        BOOL stable=v.layouts-start==100&&bannerState317(v).glass==glass&&bannerMade317==1;
        v.face.frame=CGRectOffset(v.face.frame,-94,0);v.action.frame=CGRectOffset(v.action.frame,-94,0);
        [v setNeedsLayout];[v layoutIfNeeded];
        BOOL slide=bannerState317(v).glass==glass&&[v hitTest:CGPointMake(frame.size.width-42,25) withEvent:nil]==v.action&&
              CGRectEqualToRect(glass.frame,v.face.bounds)&&v.action.layer.cornerRadius==0;
        v.face.frame=v.bounds;v.action.frame=CGRectOffset(v.action.frame,94,0);
        QuickReplyMsgNotifyView *peer=[[QuickReplyMsgNotifyView alloc] initWithFrame:frame];
        [home.view addSubview:peer];[peer layoutIfNeeded];
        BOOL stack=bannerState317(peer).lip.superlayer==peer.layer&&!bannerState317(v).lip;
        [v removeFromSuperview];
        stack=stack&&!bannerState317(peer).lip;
        BOOL clean=!glass.superview&&v.blur.effect&&v.clip.layer.cornerRadius==16&&
            v.face.layer.cornerRadius==16&&fabs(CGColorGetAlpha(v.blur.contentView.backgroundColor.CGColor)-.30)<.01;
        [peer removeFromSuperview];[home.view addSubview:v];
        w.overrideUserInterfaceStyle=UIUserInterfaceStyleDark;
        v.blur.effect=[UIBlurEffect effectWithStyle:UIBlurEffectStyleDark];
        [v setNeedsLayout];[v layoutIfNeeded];
        BOOL dark=bannerState317(v).glass&&!v.blur.effect;
        fixtureEnabled307=NO;bannerRefresh317(nil);
        BOOL off=v.blur.effect&&!bannerState317(v).glass&&v.face.subviews.count==4;
        fixtureEnabled307=YES;bannerRefresh317(nil);
        BOOL back=bannerState317(v).glass&&!v.blur.effect;
        CGRect narrow=CGRectMake(0,0,80,80);
        QuickReplyMsgNotifyView *tiny=[[QuickReplyMsgNotifyView alloc] initWithFrame:narrow];
        [home.view addSubview:tiny];[tiny layoutIfNeeded];
        BOOL guard=tiny.blur.effect&&!bannerState317(tiny).glass;
        [tiny removeFromSuperview];
        BannerStats317 *label=[[BannerStats317 alloc] initWithFrame:CGRectMake(12,260,CGRectGetWidth(w.bounds)-24,300)];
        label.numberOfLines=0;label.accessibilityIdentifier=@"bannerStats";
        label.text=[NSString stringWithFormat:@"mount=%d pass=%d stable=%d slide=%d stack=%d clean=%d dark=%d off=%d back=%d guard=%d error=%lu",
                    mount,pass,stable,slide,stack,clean,dark,off,back,guard,bannerErrors317];
        [home.view addSubview:label];
    });
}
