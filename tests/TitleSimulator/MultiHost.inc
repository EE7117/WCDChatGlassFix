// Standalone toolbar fixture. No messages, device data or WeChat code.
#undef nativeBacking246
#undef On176
static BOOL fixtureEnabled307=YES;
#define On176(key) fixtureEnabled307
#import "MultiFunctions.inc"
#import "WCDMultiSelect307.inc"

@interface BaseMsgContentViewController : UIViewController @end
@implementation BaseMsgContentViewController @end

@interface MMMultiSelectToolView : UIView {
    UIButton *m_btnForward,*m_btnFavAdd,*m_btnDelete,*m_btnMore;
}
@property(nonatomic,strong) NSArray<UIButton *> *keys;
@property(nonatomic,strong) UIView *background;
@property(nonatomic,strong) UIButton *duplicate;
@property(nonatomic) unsigned copied;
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
- (void)hit307:(UIButton *)b {
    if(b==m_btnForward){self.forwarded++;m_btnFavAdd.enabled=YES;}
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
