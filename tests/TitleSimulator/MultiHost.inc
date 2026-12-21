// Standalone toolbar fixture. No messages, device data or WeChat code.
#undef nativeBacking246
#undef On176
static BOOL fixtureEnabled307=YES;
#define On176(key) fixtureEnabled307
#import "MultiFunctions.inc"
#import "WCDMultiSelect307.inc"
static BOOL multiForwardObserve310(UIWindow *window);
#import "WCDMultiForward310.inc"

// A separate window with live original targets. No message content or WeChat binary.
@interface WCActionSheet : UIWindow @end
@implementation WCActionSheet
- (void)layoutSubviews {
    [super layoutSubviews];
    if(!self.hidden)multiForwardObserve310(self);
}
- (void)setHidden:(BOOL)hidden {
    [super setHidden:hidden];
    if(hidden)multiForwardClosed310(self);
    else multiForwardObserve310(self);
}
@end

@interface BaseMsgContentViewController : UIViewController @end
@implementation BaseMsgContentViewController @end

@interface MMMultiSelectToolView : UIView {
    UIButton *m_btnForward,*m_btnFavAdd,*m_btnDelete,*m_btnMore;
}
@property(nonatomic,strong) NSArray<UIButton *> *keys;
@property(nonatomic,strong) UIView *background;
@property(nonatomic,strong) UIButton *duplicate;
@property(nonatomic) unsigned copied;
@property(nonatomic,strong) WCActionSheet *sheet310;
@property(nonatomic) unsigned singles,merges,cancels;
@property(nonatomic) BOOL recovered;
@property(nonatomic) unsigned initialConfigs;
@property(nonatomic,strong) NSArray<UIImage *> *initialIcons;
@property(nonatomic) unsigned forwarded,saved,removed,more;
@end
@implementation MMMultiSelectToolView
- (instancetype)initWithFrame:(CGRect)frame {
    if((self=[super initWithFrame:frame])){
        BOOL five=[NSProcessInfo.processInfo.arguments containsObject:@"-Five309"];
        if(five){
            _background=[[UIVisualEffectView alloc] initWithEffect:[UIBlurEffect effectWithStyle:UIBlurEffectStyleSystemMaterial]];
            _background.frame=self.bounds;
        }else{
            _background=[[UIImageView alloc] initWithFrame:self.bounds];
            _background.backgroundColor=UIColor.secondarySystemBackgroundColor;
        }
        [self addSubview:_background];
        NSMutableArray *list=[NSMutableArray array];
        NSArray *ids=five?@[@"forward",@"duplicate",@"save",@"remove",@"options"]:@[@"forward",@"save",@"remove",@"options"];
        for(NSString *identifier in ids){
            UIButton *b=[UIButton buttonWithType:UIButtonTypeCustom];
            b.accessibilityIdentifier=identifier;
            [b setImage:[UIImage systemImageNamed:@"circle"] forState:UIControlStateNormal];
            [b addTarget:self action:@selector(hit307:) forControlEvents:UIControlEventTouchUpInside];
            [self addSubview:b];
            [list addObject:b];
        }
        _keys=list;
        m_btnForward=list[0];m_btnFavAdd=list[list.count-3];m_btnDelete=list[list.count-2];m_btnMore=list.lastObject;
        if(five){
            _duplicate=list[1];
            _duplicate.accessibilityLabel=@"复制";
        }
        m_btnFavAdd.enabled=NO;
        NSMutableArray *icons=[NSMutableArray array];
        for(UIButton *b in _keys){
            _initialConfigs+=b.configuration!=nil;
            [icons addObject:[b imageForState:UIControlStateNormal]];
        }
        _initialIcons=icons;
    }
    return self;
}
- (void)original310:(UIButton *)b {
    if(b.tag==1)self.singles++;
    else if(b.tag==2)self.merges++;
    else self.cancels++;
    WCActionSheet *w=self.sheet310;
    UIView *panel=w.rootViewController.view.subviews[1];
    UIView *shade=w.rootViewController.view.subviews.firstObject;
    w.hidden=YES;
    self.recovered=!panel.layer.mask&&!shade.layer.mask&&!panel.accessibilityElementsHidden&&
        w.rootViewController.view.subviews.count==2;
    [self.window makeKeyWindow];
    self.sheet310=nil;
}
- (void)present310 {
    if(self.sheet310||!self.window.windowScene)return;
    WCActionSheet *w=[[WCActionSheet alloc] initWithWindowScene:self.window.windowScene];
    self.sheet310=w;
    w.frame=self.window.frame;
    w.windowLevel=UIWindowLevelNormal+1;
    w.rootViewController=[UIViewController new];
    UIView *root=w.rootViewController.view;
    root.frame=w.bounds;
    root.backgroundColor=UIColor.clearColor;
    UIView *shade=[[UIView alloc] initWithFrame:root.bounds];
    shade.backgroundColor=[UIColor colorWithWhite:0 alpha:.4];
    [root addSubview:shade];
    UIScrollView *panel=[[UIScrollView alloc] initWithFrame:CGRectMake(0,root.bounds.size.height-213,root.bounds.size.width,213)];
    panel.backgroundColor=UIColor.systemBackgroundColor;
    [root addSubview:panel];
    // Switch the row order on alternate presentations. Use both sibling
    // UILabels and attributed titles. Last presentation is not a forward.
    BOOL unrelated=self.forwarded==5;
    NSArray *names=@[@"逐条转发",unrelated?@"其他操作":@"合并转发",@"取消"];
    for(unsigned i=0;i<3;i++){
        unsigned slot=(i<2&&self.forwarded%2==0)?(1-i):i;
        UIButton *b=[UIButton buttonWithType:UIButtonTypeCustom];
        b.frame=CGRectMake(0,slot*58,panel.bounds.size.width,54);
        b.tag=i+1;
        b.accessibilityIdentifier=[NSString stringWithFormat:@"original%u",i];
        [b addTarget:self action:@selector(original310:) forControlEvents:UIControlEventTouchUpInside];
        [panel addSubview:b];
        if(i==1){
            UILabel *label=[[UILabel alloc] initWithFrame:b.frame];
            label.text=names[i];label.textAlignment=NSTextAlignmentCenter;
            [panel addSubview:label];
        }else{
            [b setAttributedTitle:[[NSAttributedString alloc] initWithString:names[i]] forState:UIControlStateNormal];
        }
    }
    [w makeKeyAndVisible];
}
- (void)hit307:(UIButton *)b {
    if(b==m_btnForward){
        self.forwarded++;m_btnFavAdd.enabled=YES;
        if([NSProcessInfo.processInfo.arguments containsObject:@"-Forward310"]){
            if(self.forwarded==2)dispatch_async(dispatch_get_main_queue(),^{[self present310];});
            else [self present310];
        }
    }
    if(b==self.duplicate)self.copied++;
    if(b==m_btnFavAdd)self.saved++;
    if(b==m_btnMore)self.more++;
    if(b==m_btnDelete)self.removed++;
}
- (void)layoutSubviews {
    [super layoutSubviews];
    self.background.frame=self.bounds;
    if(self.keys.count==5){
        // Observed 440 x 96 2/3 pt bar, five 36 pt targets, 28 pt glyphs.
        CGFloat dx=self.bounds.size.width*(79+1./3.)/440.;
        for(unsigned i=0;i<5;++i)self.keys[i].frame=CGRectMake(
            self.bounds.size.width*.5+((int)i-2)*dx-18,13+1./3.,36,36);
        return;
    }
    CGFloat w=self.bounds.size.width/4;
    for(unsigned i=0;i<4;++i)self.keys[i].frame=CGRectMake(i*w,4,w,46);
}
- (void)uncertain309 {
    self.hidden=YES;
    if([self.duplicate.accessibilityLabel isEqual:@"复制"])self.duplicate.accessibilityLabel=@"Unknown";
    else m_btnDelete.accessibilityLabel=@"复制"; // conflict with its button reference
    self.hidden=NO;
}
- (void)toggle307 {
    fixtureEnabled307=!fixtureEnabled307;
    multiRefresh307();
}
- (void)hide307 {
    self.hidden=!self.hidden;
}
@end

@interface MultiStats307 : UILabel
@property(nonatomic,weak) MMMultiSelectToolView *bar;
@end
@implementation MultiStats307
- (NSString *)accessibilityLabel {
    MMMultiSelectToolView *v=self.bar;
    NSMutableString *line=[NSMutableString string];
    multiReport307(line);
    multiForwardReport310(line);
    [line appendFormat:@"singles=%u merges=%u cancels=%u recovered=%d scene=%d showing=%d ",
        v.singles,v.merges,v.cancels,v.recovered,v.window.windowScene!=nil,v.sheet310!=nil];
    WCDMultiState307 *state=objc_getAssociatedObject(v,&multiStateKey307);
    unsigned configs=0,originals=0,labels=0;
    for(unsigned i=0;i<v.keys.count;i++){
        UIButton *b=v.keys[i];
        configs+=b.configuration!=nil;
        originals+=[[b imageForState:UIControlStateNormal] isEqual:v.initialIcons[i]];
        labels+=b.configuration.attributedTitle.length>0;
    }
    [line appendFormat:@"copied=%u glass=%d ",v.copied,state.glass.window!=nil];
    [line appendFormat:@"initial=%u originals=%u labels=%u ",v.initialConfigs,originals,labels];
    [line appendFormat:@"configs=%u bg=%d active=%d held=%d forward=%u save=%u remove=%u more=%u",
        configs,v.background.alpha>.9,state.split,state.glass.highlighted,v.forwarded,v.saved,v.removed,v.more];
    return [line stringByReplacingOccurrencesOfString:@"\n" withString:@" "];
}
@end

// Simulator-only reference: measure the two native rows, not the invisible button.
static void measureMenu311(UIView *root){
    NSArray *args=NSProcessInfo.processInfo.arguments;
    if(![args containsObject:@"-Geometry311"])return;
    for(int i=0;i<6;i++){
        UIButton *trigger=[UIButton buttonWithType:UIButtonTypeSystem];
        trigger.frame=CGRectMake(10+63*i,160,58,44);
        trigger.accessibilityIdentifier=[NSString stringWithFormat:@"probe%d",i];
        [trigger setTitle:[NSString stringWithFormat:@"%d",i] forState:UIControlStateNormal];
        __weak UIView *weak=root;
        [trigger addAction:[UIAction actionWithHandler:^(__unused UIAction *a){
            UIView *view=weak;
            CGRect safe=UIEdgeInsetsInsetRect(view.bounds,view.safeAreaInsets);
            CGFloat w=i==0||i==3?2:i==5?180:250,h=i==2?104:2;
            CGFloat x=CGRectGetMidX(safe),y=CGRectGetMidY(safe)+(i==2?0:i==3||i==4?56:-56);
            UIButton *anchor=[[WCDForwardAnchor310 alloc] initWithFrame:CGRectMake(x-w/2,y-h/2,w,h)];
            anchor.isAccessibilityElement=NO;
            NSMutableArray *actions=[NSMutableArray array];
            for(unsigned j=0;j<2;j++){
                [actions addObject:[UIAction actionWithTitle:j?@"合并转发":@"逐条转发"
                    image:[UIImage systemImageNamed:j?@"square.stack":@"arrowshape.turn.up.right"]
                    identifier:nil handler:^(__unused UIAction *item){}]];
            }
            anchor.menu=[UIMenu menuWithTitle:@"" children:actions];
            anchor.preferredMenuElementOrder=UIContextMenuConfigurationElementOrderFixed;
            anchor.showsMenuAsPrimaryAction=YES;
            [view addSubview:anchor];
            dispatch_async(dispatch_get_main_queue(),^{[anchor performPrimaryAction];});
        }] forControlEvents:UIControlEventTouchUpInside];
        [root addSubview:trigger];
    }
}

static void installMultiFixture307(UIWindow *w){
    multiInstall307();
    w.rootViewController=[BaseMsgContentViewController new];
    [w makeKeyAndVisible];
    UIView *root=w.rootViewController.view;
    root.backgroundColor=UIColor.systemGroupedBackgroundColor;
    CGRect box=root.bounds;
    MMMultiSelectToolView *bar=[[MMMultiSelectToolView alloc] initWithFrame:
        CGRectMake(0,box.size.height-97,box.size.width,97)];
    [root addSubview:bar];
    measureMenu311(root);
    if([NSProcessInfo.processInfo.arguments containsObject:@"-Forward310"]){
        [NSNotificationCenter.defaultCenter addObserverForName:UIApplicationWillResignActiveNotification
            object:nil queue:NSOperationQueue.mainQueue usingBlock:^(__unused NSNotification *n){
                multiForwardPause310(w.windowScene,NO);
            }];
    }
    MultiStats307 *stats=[[MultiStats307 alloc] initWithFrame:CGRectMake(10,120,box.size.width-20,50)];
    stats.bar=bar;
    stats.text=@"Toolbar diagnostics";
    stats.accessibilityIdentifier=@"multiStats";
    stats.isAccessibilityElement=YES;
    [root addSubview:stats];
    if(bar.duplicate){
        UIButton *probe=[UIButton buttonWithType:UIButtonTypeSystem];
        probe.accessibilityIdentifier=@"uncertain";
        [probe setTitle:@"Vary metadata" forState:UIControlStateNormal];
        [probe addTarget:bar action:@selector(uncertain309) forControlEvents:UIControlEventTouchUpInside];
        probe.frame=CGRectMake(20,278,180,52);
        [root addSubview:probe];
    }
    for(unsigned i=0;i<2;++i){
        UIButton *b=[UIButton buttonWithType:UIButtonTypeSystem];
        b.accessibilityIdentifier=i?@"hide":@"toggle";
        [b setTitle:i?@"Hide / show":@"Toggle" forState:UIControlStateNormal];
        [b addTarget:bar action:i?@selector(hide307):@selector(toggle307) forControlEvents:UIControlEventTouchUpInside];
        b.frame=CGRectMake(20+i*150,200,140,52);
        [root addSubview:b];
    }
}
