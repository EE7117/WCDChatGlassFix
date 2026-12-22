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

// Match the 408 x 51 pt snack from the trace, adapting its width to the host.
// WeChat leaves the action views attached but hidden for a sticker result.
static NSUInteger stickerFixture321(UIView *root){
    CGFloat w=root.bounds.size.width-32;
    MMSnackBarView *bar=[[MMSnackBarView alloc] initWithFrame:CGRectMake(16,root.bounds.size.height-193,w,51)];
    bar.opaque=YES;
    bar.titleLabel.text=@"已添加表情";
    CGRect text=CGRectMake(51,16,w-91,19),icon=CGRectMake(16,12,27,27);
    bar.titleLabel.frame=text;bar.titleImageView.frame=icon;
    bar.indicator.hidden=YES;
    [bar addSubview:bar.actionImageView];[bar addSubview:bar.actionLabel];
    bar.actionLabel.frame=CGRectZero;
    bar.actionLabel.hidden=bar.actionImageView.hidden=bar.actionView.hidden=YES;
    UIColor *ink=bar.actionLabel.textColor;
    CAShapeLayer *mask=[CAShapeLayer layer];mask.frame=bar.bounds;
    mask.path=[UIBezierPath bezierPathWithRoundedRect:bar.bounds cornerRadius:8].CGPath;
    bar.layer.mask=mask;
    bar.alpha=0;bar.transform=CGAffineTransformMakeScale(.9,.9);
    unsigned long actions=snackAction319,made=snackMade319;
    [root addSubview:bar];[bar applyLayout];
    WCDToast318 *p=snackState319(bar).pill;
    NSUInteger flags=0;
    if(p&&p.radius==25.5&&CGRectEqualToRect(p.frame,bar.bounds)&&
       [p.material isKindOfClass:UIVisualEffectView.class]&&
       [[(UIVisualEffectView *)p.material effect] isKindOfClass:NSClassFromString(@"UIGlassEffect")]&&
       !p.userInteractionEnabled&&p.accessibilityElementsHidden&&[wsToastRims318 containsObject:p])flags|=1;
    bar.alpha=1;bar.transform=CGAffineTransformIdentity;
    bar.backgroundColor=UIColor.darkGrayColor;
    for(int i=0;i<100;i++)[bar createOrUpdateLayout];
    if(snackMade319==made+1&&snackState319(bar).pill==p&&bar.layer.mask==mask&&
       [bar.backgroundColor isEqual:UIColor.clearColor]&&!bar.opaque&&
       CGRectEqualToRect(text,bar.titleLabel.frame)&&CGRectEqualToRect(icon,bar.titleImageView.frame)&&
       [bar.titleImageView.tintColor isEqual:UIColor.systemGreenColor]&&[bar.titleLabel.textColor isEqual:UIColor.labelColor])flags|=2;
    if(bar.actionView.hidden&&bar.actionImageView.hidden&&bar.actionLabel.hidden&&
       [bar.actionLabel.textColor isEqual:ink]&&snackAction319==actions)flags|=4;
    bar.titleLabel.text=@"已添加到表情";[bar applyLayout];
    if(snackState319(bar).pill==p&&toastKind318(@"表情添加失败")<0)flags|=8;
    bar.titleLabel.text=@"正在发送";[bar applyLayout];
    if(!snackState319(bar).pill&&[bar.backgroundColor isEqual:UIColor.darkGrayColor]&&bar.opaque&&
       ![wsToastRims318 containsObject:p]&&bar.layer.mask==mask&&toastKind318(@"已添加表情包")==0)flags|=16;
    bar.titleLabel.text=@"已添加表情";[bar applyLayout];
    WCDToast318 *next=snackState319(bar).pill;
    [bar removeFromSuperview];
    if(next&&next!=p&&!snackState319(bar)&&![wsToastRims318 containsObject:next]&&
       [bar.backgroundColor isEqual:UIColor.darkGrayColor]&&bar.layer.mask==mask)flags|=32;
    return flags;
}

#import "GlassHost322.inc"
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
            NSUInteger sticker=stickerFixture321(root);
            NSUInteger adding=addingFixture322(root),clear=bubbleFixture322(root);
            [root addSubview:bar];[bar applyLayout];
            SnackStats319 *status=[[SnackStats319 alloc] initWithFrame:CGRectMake(12,250,width-24,260)];
            status.accessibilityIdentifier=@"snackStats";status.numberOfLines=0;
            NSString *checks=[NSString stringWithFormat:@"style=%d pristine=%d fill=%d layer=%d tint=%d native=%d clearObject=%d",
                styleOK322,systemTint322,glassFill322,layerFill322,tintAlpha322,refAlpha322,clearObject322];
            status.text=[NSString stringWithFormat:@"save=%d loading=%d custom=%d fallback=%d ready=%d material=%d pass=%d stable=%d follow=%d clean=%d guard=%d off=%d back=%d hide=%d sticker=%lu adding=%lu clear=%lu errors=%lu",
                save,loading,custom,fallback,ready,material,pass,stable,follow,clean,guard,off,back,hide,(unsigned long)sticker,(unsigned long)adding,(unsigned long)clear,toastErrors318+snackErrors319];
            status.text=[status.text stringByAppendingFormat:@" %@ request=%d reported=%d reference=%d",checks,requested322,reported322,reference322];
            [root addSubview:status];
        });
    });
}
