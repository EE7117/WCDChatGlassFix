// Recreate the two result shapes without invoking photo or favourite APIs.
@interface IdleIndicator319 : UIView
@property(nonatomic,getter=isAnimating) BOOL animating;
@end
@implementation IdleIndicator319 @end
@interface MMSnackBarView : UIView
@property(nonatomic,strong) UILabel *titleLabel,*actionLabel;
@property(nonatomic,strong) UIImageView *titleImageView,*actionImageView;
@property(nonatomic,strong) UIButton *actionView;
@property(nonatomic,strong) IdleIndicator319 *indicator;
@property(nonatomic) NSUInteger layouts;
- (void)applyLayout;
- (void)createOrUpdateLayout;
@end
static unsigned hits319;
@implementation MMSnackBarView
- (void)operate319 {hits319++;}
- (void)applyLayout {self.layouts++;}
- (void)createOrUpdateLayout {[self applyLayout];}
- (instancetype)initWithFrame:(CGRect)frame {
    if((self=[super initWithFrame:frame])){
        self.backgroundColor=UIColor.darkGrayColor;
        self.layer.cornerRadius=8;
        _titleLabel=[[UILabel alloc] initWithFrame:CGRectMake(50,6,108,40)];
        _titleLabel.text=@"已收藏";_titleLabel.textColor=UIColor.whiteColor;
        _titleImageView=[[UIImageView alloc] initWithFrame:CGRectMake(17,15,22,22)];
        _titleImageView.image=[UIImage systemImageNamed:@"checkmark"];
        _actionView=[[UIButton alloc] initWithFrame:CGRectMake(frame.size.width-112,0,112,52)];
        _actionView.isAccessibilityElement=YES;_actionView.accessibilityLabel=@"添加标签";
        _actionView.accessibilityIdentifier=@"addTag319";
        [_actionView addTarget:self action:@selector(operate319) forControlEvents:UIControlEventTouchUpInside];
        _actionLabel=[[UILabel alloc] initWithFrame:CGRectMake(10,6,80,40)];
        _actionLabel.text=@"添加标签";_actionLabel.textColor=UIColor.lightGrayColor;
        _actionImageView=[[UIImageView alloc] initWithFrame:CGRectMake(87,17,10,18)];
        _actionImageView.image=[UIImage systemImageNamed:@"chevron.right"];
        [_actionView addSubview:_actionLabel];[_actionView addSubview:_actionImageView];
        [self addSubview:_titleLabel];[self addSubview:_titleImageView];[self addSubview:_actionView];
        _indicator=[[IdleIndicator319 alloc] initWithFrame:CGRectMake(8,12,28,28)];
        [self addSubview:_indicator];
    }
    return self;
}
@end
@interface SnackStats319 : UILabel @end
@implementation SnackStats319
- (NSString *)accessibilityLabel {
    return [NSString stringWithFormat:@"%@ hits=%u",self.text,hits319];
}
@end

static void installSnackFixture319(UIWindow *w){
    toastInstall318();toastInstall318();
    UIViewController *home=[UIViewController new];
    w.rootViewController=home;
    home.view.backgroundColor=UIColor.systemGroupedBackgroundColor;
    [w makeKeyAndVisible];
    dispatch_async(dispatch_get_main_queue(),^{
        UIView *root=home.view;
        CGFloat width=root.bounds.size.width;
        CGRect center=CGRectMake(floor((width-146)*.5),106,146,130);
        MMToastView *v=[[MMToastView alloc] initWithFrame:center];
        v.textLabel.text=@"已保存到系统相册";
        IdleIndicator319 *spinner=[[IdleIndicator319 alloc] initWithFrame:CGRectMake(53,20,40,40)];
        [v addSubview:spinner];v.activityIndicatorView=spinner;
        CAShapeLayer *mask=[CAShapeLayer layer];mask.frame=v.bounds;
        mask.path=[UIBezierPath bezierPathWithRoundedRect:v.bounds cornerRadius:8].CGPath;
        v.layer.mask=mask;
        [root addSubview:v];[v updateFrame];
        WCDToast318 *p=toastState318(v).pill;
        BOOL save=toastCenter318(p,v)&&[p.caption.text isEqual:v.textLabel.text]&&
            CGRectContainsRect(v.bounds,p.frame)&&v.backgroundView.layer.mask&&v.layer.mask==mask;
        spinner.animating=YES;[v updateLayout];
        BOOL loading=!toastState318(v).pill&&!v.backgroundView.layer.mask;
        spinner.animating=NO;
        v.layer.mask=nil;v.textLabel.hidden=YES;
        v.customView=[[UIView alloc] initWithFrame:v.bounds];
        UILabel *nested=[[UILabel alloc] initWithFrame:CGRectMake(10,70,126,36)];
        nested.attributedText=[[NSAttributedString alloc] initWithString:@"已保存到系统相册"];
        [v.customView addSubview:nested];[v addSubview:v.customView];
        [v updateFrame];
        BOOL custom=toastCenter318(toastState318(v).pill,v)&&[toastState318(v).pill.caption.text isEqual:nested.text];
        [v.customView removeFromSuperview];v.customView=nil;
        v.text=@"已保存到系统相册";[v updateFrame];
        BOOL fallback=toastCenter318(toastState318(v).pill,v)&&toastFallback319>0;
        [v removeFromSuperview];

        MMToastView *late=[[MMToastView alloc] initWithFrame:center];
        late.textLabel.text=nil;
        [root addSubview:late];[late layoutIfNeeded];
        late.textLabel.text=@"已保存到系统相册";
        dispatch_async(dispatch_get_main_queue(),^{
            BOOL ready=toastCenter318(toastState318(late).pill,late)&&[toastState318(late).pill.caption.text isEqual:late.textLabel.text];
            CGRect barFrame=CGRectMake(16,root.bounds.size.height-178,width-32,52);
            MMSnackBarView *bar=[[MMSnackBarView alloc] initWithFrame:barFrame];
            UIImage *original=bar.titleImageView.image;
            CGRect button=bar.actionView.frame;
            [root addSubview:bar];[bar layoutIfNeeded];
            WCDToast318 *card=snackState319(bar).pill;
            BOOL material=card&&[card.material isKindOfClass:UIVisualEffectView.class]&&
                [[(UIVisualEffectView *)card.material effect] isKindOfClass:NSClassFromString(@"UIGlassEffect")]&&
                [bar.backgroundColor isEqual:UIColor.clearColor]&&card.radius==26&&
                [bar.titleLabel.textColor isEqual:UIColor.labelColor]&&[bar.actionLabel.textColor isEqual:UIColor.systemBlueColor];
            BOOL pass=!card.userInteractionEnabled&&card.accessibilityElementsHidden&&
                [bar hitTest:CGPointMake(CGRectGetMidX(button),26) withEvent:nil]==bar.actionView;
            NSUInteger start=bar.layouts;
            for(int i=0;i<100;i++)[bar createOrUpdateLayout];
            BOOL stable=bar.layouts==start+100&&snackMade319==1&&snackState319(bar).pill==card;
            bar.frame=CGRectOffset(bar.frame,0,-130);[bar applyLayout];
            BOOL follow=snackState319(bar).pill==card&&CGRectEqualToRect(card.frame,bar.bounds)&&
                CGRectEqualToRect(bar.actionView.frame,button)&&[wsToastRims318 containsObject:card];
            bar.frame=barFrame;
            bar.indicator.animating=YES;[bar applyLayout];
            BOOL clean=!snackState319(bar).pill&&[bar.backgroundColor isEqual:UIColor.darkGrayColor]&&
                [bar.titleLabel.textColor isEqual:UIColor.whiteColor]&&bar.titleImageView.image==original&&
                ![wsToastRims318 containsObject:card];
            bar.indicator.animating=NO;bar.titleLabel.text=@"正在处理";[bar applyLayout];
            BOOL guard=!snackState319(bar).pill;
            bar.titleLabel.text=@"已收藏";[bar applyLayout];
            w.overrideUserInterfaceStyle=UIUserInterfaceStyleDark;
            fixtureEnabled307=NO;toastRefresh318(nil);
            BOOL off=!snackState319(bar).pill&&!toastState318(late).pill&&
                [bar.actionLabel.textColor isEqual:UIColor.lightGrayColor]&&[bar.backgroundColor isEqual:UIColor.darkGrayColor];
            fixtureEnabled307=YES;toastRefresh318(nil);
            BOOL back=snackState319(bar).pill.window==w&&toastState318(late).pill.window==w;
            bar.hidden=YES;BOOL hide=!snackState319(bar).pill;
            bar.hidden=NO;[bar removeFromSuperview];
            hide=hide&&!snackState319(bar)&&[bar.backgroundColor isEqual:UIColor.darkGrayColor];
            [root addSubview:bar];[bar applyLayout];
            SnackStats319 *status=[[SnackStats319 alloc] initWithFrame:CGRectMake(12,250,width-24,260)];
            status.accessibilityIdentifier=@"snackStats";status.numberOfLines=0;
            status.text=[NSString stringWithFormat:@"save=%d loading=%d custom=%d fallback=%d ready=%d material=%d pass=%d stable=%d follow=%d clean=%d guard=%d off=%d back=%d hide=%d errors=%lu",
                save,loading,custom,fallback,ready,material,pass,stable,follow,clean,guard,off,back,hide,toastErrors318+snackErrors319];
            [root addSubview:status];
        });
    });
}
