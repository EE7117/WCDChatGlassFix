// Synthetic operation result. Use the actual UIKit fallback and shared
// weather engine, without reading messages or invoking an app operation.
#undef wcgSearchStyleSurface573
static UIView *wcgSearchStyleSurface573(CGRect frame,CGFloat radius,BOOL *factory){
    if(factory)*factory=NO;
    UIView *view=wcgUIKitMaterial247(frame,radius,0,nil,YES);
    view.userInteractionEnabled=NO;
    return view;
}
#import "WCDToast318.inc"

@interface MMToastView : UIView
@property(nonatomic,strong) UIView *backgroundView,*customView,*activityIndicatorView;
@property(nonatomic,strong) UILabel *textLabel;
@property(nonatomic,copy) NSString *text;
@property(nonatomic) int updates;
- (void)updateFrame;
- (void)updateLayout;
@end
@implementation MMToastView
- (instancetype)initWithFrame:(CGRect)frame {
    if((self=[super initWithFrame:frame])){
        self.clipsToBounds=YES;
        _backgroundView=[[UIView alloc] initWithFrame:self.bounds];
        _backgroundView.backgroundColor=UIColor.blackColor;
        [_backgroundView.layer setCornerRadius:12];
        [self addSubview:_backgroundView];
        _textLabel=[[UILabel alloc] initWithFrame:self.bounds];
        _textLabel.text=@"已复制";
        _textLabel.textColor=UIColor.whiteColor;
        _textLabel.textAlignment=NSTextAlignmentCenter;
        [_backgroundView addSubview:_textLabel];
    }
    return self;
}
- (void)updateLayout {self.updates++;}
- (void)updateFrame {}
@end

static BOOL toastCenter318(WCDToast318 *pill,UIView *host){
    if(!pill)return NO;
    CGRect icon=pill.symbol.frame,text=pill.caption.frame;
    CGRect ink=CGRectIsEmpty(icon)?text:CGRectUnion(icon,text);
    return fabs(CGRectGetMidX(ink)-CGRectGetMidX(pill.bounds))<.6&&
           fabs(CGRectGetMidX(pill.frame)-CGRectGetMidX(host.bounds))<.6&&
           fabs(CGRectGetMidY(pill.frame)-CGRectGetMidY(host.bounds))<.6&&
           CGRectContainsRect(pill.bounds,ink)&&pill.radius==pill.bounds.size.height*.5;
}
static void installToastFixture318(UIWindow *w){
    toastInstall318();toastInstall318();
    UIViewController *home=[UIViewController new];
    w.rootViewController=home;w.overrideUserInterfaceStyle=UIUserInterfaceStyleLight;
    home.view.backgroundColor=UIColor.systemGroupedBackgroundColor;
    [w makeKeyAndVisible];
    dispatch_async(dispatch_get_main_queue(),^{
        CGRect frame=CGRectMake(round(w.bounds.size.width*.5)-45,180,90,38);
        MMToastView *v=[[MMToastView alloc] initWithFrame:frame];
        [home.view addSubview:v];[v layoutIfNeeded];
        WCDToast318 *pill=toastState318(v).pill;
        UIView *glass=pill.material;
        BOOL mount=pill&&[glass isKindOfClass:UIVisualEffectView.class]&&
            [[(UIVisualEffectView *)glass effect] isKindOfClass:NSClassFromString(@"UIGlassEffect")]&&
            pill.symbol.image&&[pill.caption.text isEqual:@"已复制"]&&v.backgroundView.layer.mask;
        BOOL centered=toastCenter318(pill,v);
        BOOL pass=pill.accessibilityElementsHidden&&!pill.userInteractionEnabled&&!v.textLabel.hidden&&
            [v hitTest:CGPointMake(44,18) withEvent:nil]==v.backgroundView;
        for(int i=0;i<100;i++){[v updateLayout];[v setNeedsLayout];[v layoutIfNeeded];}
        BOOL stable=v.updates==100&&toastState318(v).pill==pill&&pill.material==glass&&toastMade318==1;
        CGFloat first=pill.bounds.size.width;
        v.textLabel.text=@"图片已保存到手机相册";[v updateLayout];
        BOOL change=pill==toastState318(v).pill&&pill.bounds.size.width>first&&
            [pill.caption.text isEqual:v.textLabel.text]&&toastCenter318(pill,v);
        w.overrideUserInterfaceStyle=UIUserInterfaceStyleDark;
        v.textLabel.text=@"操作失败";[v updateLayout];
        BOOL dark=toastKind318(v.textLabel.text)<0&&[pill.symbol.tintColor isEqual:UIColor.systemRedColor]&&
            [pill.caption.textColor isEqual:UIColor.labelColor]&&toastCenter318(pill,v);
        v.textLabel.text=@"本地提示";[v updateLayout];
        BOOL neutral=!pill.symbol.image&&toastCenter318(pill,v);
        [UIView animateWithDuration:.18 animations:^{v.alpha=0;}];
        BOOL exit=![wsToastRims318 containsObject:pill]&&(!toastMotion318()||toastExits318>0);
        [v.layer removeAllAnimations];v.alpha=1;
        exit=exit&&[wsToastRims318 containsObject:pill];
        v.activityIndicatorView=[[UIActivityIndicatorView alloc] initWithActivityIndicatorStyle:UIActivityIndicatorViewStyleMedium];
        v.activityIndicatorView.frame=CGRectMake(0,0,24,24);
        [v addSubview:v.activityIndicatorView];v.activityIndicatorView.hidden=NO;
        [v updateLayout];
        BOOL loading=!toastState318(v).pill&&!v.backgroundView.layer.mask&&v.clipsToBounds;
        [v.activityIndicatorView removeFromSuperview];v.activityIndicatorView=nil;
        v.textLabel.text=@"已收藏";[v updateLayout];
        UIButton *action=[[UIButton alloc] initWithFrame:CGRectMake(0,0,28,28)];
        [v addSubview:action];[v updateLayout];
        BOOL guard=!toastState318(v).pill&&!action.layer.mask;
        [action removeFromSuperview];[v updateLayout];
        CALayer *foreign=[CALayer layer];v.backgroundView.layer.mask=foreign;
        [v updateLayout];
        guard=guard&&!toastState318(v).pill&&v.backgroundView.layer.mask==foreign;
        v.backgroundView.layer.mask=nil;[v updateLayout];
        fixtureEnabled307=NO;toastRefresh318(nil);
        BOOL off=v.clipsToBounds&&!toastState318(v).pill&&!v.backgroundView.layer.mask;
        fixtureEnabled307=YES;toastRefresh318(nil);
        BOOL back=toastState318(v).pill!=nil;
        MMToastView *next=[[MMToastView alloc] initWithFrame:frame];
        next.textLabel.text=@"已发送";
        [home.view addSubview:next];[next layoutIfNeeded];[v updateLayout];
        BOOL swap=toastState318(v).pill.hidden&&toastState318(v).retired&&
                  !toastState318(next).pill.hidden&&wsToastRims318.count==1;
        [v removeFromSuperview];[next updateLayout];
        WCDToast318 *live=toastState318(next).pill;
        swap=swap&&live&&!live.hidden&&!toastState318(v)&&!v.backgroundView.layer.mask;
        WCDSnowOverlay291 *snow=[[WCDSnowOverlay291 alloc] initWithFrame:home.view.bounds];
        snow->_baseWindow=w;[home.view addSubview:snow];
        wsManager291=[WCDSnowManager291 new];[wsManager291->_overlays addObject:snow];
        WSWorld *world=snow->_world;
        WSConfig cfg=wsDefaults();cfg.enabled=true;cfg.gravity=false;cfg.weather=WS297_MIXED;
        wsInit(world,318,cfg);
        [snow transition:nil page:home];
        [snow render:CACurrentMediaTime() elapsed:WSN_DT gravity:0 shake:0];
        BOOL landed=NO,rain=NO;
        int slot=-1;
        for(int k=2;k<WSN_SURFACES;k++){
            WSSurface *s=world->surfaces+k;
            if(!s->visible||[snow faceAt:k].anchor!=live)continue;
            slot=k;
            double x=s->x+s->width*.5;
            WSParticle p={.x=x,.previousX=x,.previousY=s->y-14,.y=s->y+3,.active=true,
                .source=-1,.type=WSN_PUFF,.size=4,.mass=16};
            landed=wsLand(world,&p)&&s->loaded&&fabs(s->radius-live.radius)<.6;
            p.active=true;p.type=WSN_RAIN;p.vy=300;p.mass=1;
            rain=wsLand(world,&p)&&s->water.count>0;
        }
        [snow placeSnow:CACurrentMediaTime()];
        BOOL local=slot>=2&&[snow locallyAttached:slot];
        [next removeFromSuperview];
        BOOL clean=slot>=2&&![snow faceAt:slot]&&!world->surfaces[slot].loaded&&
            !world->surfaces[slot].water.count&&!next.backgroundView.layer.mask&&
            !toastState318(next)&&!wsToastRims318.count;
        [wsManager291->_overlays removeAllObjects];wsManager291=nil;[snow removeFromSuperview];
        UILabel *status=[[UILabel alloc] initWithFrame:CGRectMake(12,170,w.bounds.size.width-24,340)];
        status.numberOfLines=0;status.accessibilityIdentifier=@"toastStats";
        status.text=[NSString stringWithFormat:@"mount=%d centered=%d pass=%d stable=%d change=%d dark=%d neutral=%d exit=%d loading=%d guard=%d off=%d back=%d swap=%d snow=%d rain=%d local=%d clean=%d error=%lu",
            mount,centered,pass,stable,change,dark,neutral,exit,loading,guard,off,back,swap,landed,rain,local,clean,toastErrors318];
        [home.view addSubview:status];
    });
}
