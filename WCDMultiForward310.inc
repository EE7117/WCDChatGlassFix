// WCDGlass117 0.5.312. Only a verified multi-selection Forward release can
// supply the source. Keep both the original sheet and its targets in WeChat.
static char MultiForwardKey310;
// The scene already knows how to park a UIKit menu, follow a transient
// WCActionSheet hide and reject stale actions. Share that lifecycle only.
static NSUInteger directoryPresent336,directorySelected336,directoryTap336;
static NSUInteger mfTaps310,mfWindows310,mfMatched310,mfOpened310,mfSingle310,mfMerged310,
    mfCancel310,mfRetired310,mfFailed310,mfStale310;
static NSString *mfStage310;
static NSUInteger mfCenters311,mfParked311,mfWoke311,mfWaits311,mfRebound311,mfLate311,
    mfLost311,mfExpired311,mfClose311,mfRefused311;
static CGPoint mfPoint311;
static NSUInteger mfDown312,mfUp312,mfAbort312,mfEarly312,mfRepeat312,mfTransient312,
    mfRecovered312,mfRemask312,mfFast312,mfNoSheet312,mfLookup312,mfHiddenBind312,mfDismiss312,mfModal312;
static CGFloat mfBarY312;
static NSInteger mfLatency312;
static void multiForwardReport310(NSMutableString *out){
    [out appendFormat:@"multiForward310 taps=%lu windows=%lu matched=%lu opened=%lu single=%lu merged=%lu cancel=%lu retired=%lu fallback=%lu stale=%lu phase=%@\n",
        (unsigned long)mfTaps310,(unsigned long)mfWindows310,(unsigned long)mfMatched310,(unsigned long)mfOpened310,
        (unsigned long)mfSingle310,(unsigned long)mfMerged310,(unsigned long)mfCancel310,(unsigned long)mfRetired310,
        (unsigned long)mfFailed310,(unsigned long)mfStale310,mfStage310?:@"idle"];
    [out appendFormat:@"multiForward311 center=%lu point=%.1f,%.1f parked=%lu woke=%lu waited=%lu rebound=%lu late=%lu lost=%lu expired=%lu closed=%lu refused=%lu\n",
        (unsigned long)mfCenters311,mfPoint311.x,mfPoint311.y,(unsigned long)mfParked311,(unsigned long)mfWoke311,
        (unsigned long)mfWaits311,(unsigned long)mfRebound311,(unsigned long)mfLate311,(unsigned long)mfLost311,
        (unsigned long)mfExpired311,(unsigned long)mfClose311,(unsigned long)mfRefused311];
    [out appendFormat:@"multiForward312 down=%lu up=%lu abort=%lu early=%lu repeat=%lu transient=%lu recoveredSheet=%lu remask=%lu fastCancel=%lu missing=%lu lookup=%lu hiding=%lu dismissFirst=%lu modalWait=%lu barY=%.1f releaseMs=%ld\n",
        (unsigned long)mfDown312,(unsigned long)mfUp312,(unsigned long)mfAbort312,(unsigned long)mfEarly312,
        (unsigned long)mfRepeat312,(unsigned long)mfTransient312,(unsigned long)mfRecovered312,
        (unsigned long)mfRemask312,(unsigned long)mfFast312,(unsigned long)mfNoSheet312,(unsigned long)mfLookup312,(unsigned long)mfHiddenBind312,
        (unsigned long)mfDismiss312,(unsigned long)mfModal312,mfBarY312,(long)mfLatency312];
}

typedef NS_ENUM(NSUInteger, WCDForwardMode310) {
    MFUnknown310, MFSingle310, MFMerged310, MFCancel310, MFPrivacy336
};
static WCDForwardMode310 mfRole310(NSString *title){
    if(!title.length||title.length>64)return MFUnknown310;
    NSString *key=[[title stringByTrimmingCharactersInSet:NSCharacterSet.whitespaceAndNewlineCharacterSet] lowercaseString];
    if([@[@"逐条转发",@"逐條轉發",@"逐條轉傳",@"forward individually",@"forward separately",@"forward one by one"] containsObject:key])return MFSingle310;
    if([@[@"合并转发",@"合併轉發",@"合併轉傳",@"combine and forward",@"merge and forward",@"forward as chat history"] containsObject:key])return MFMerged310;
    if([@[@"取消",@"cancel"] containsObject:key])return MFCancel310;
    return MFUnknown310;
}

static WCDForwardMode310 commandRole336(NSString *title,BOOL directory){
    if(!directory)return mfRole310(title);
    if(!title.length||title.length>64)return MFUnknown310;
    NSString *key=[title stringByTrimmingCharactersInSet:NSCharacterSet.whitespaceAndNewlineCharacterSet];
    if([key isEqualToString:@"个人信息与权限管理"]||[key isEqualToString:@"個人資訊與權限管理"]||
       [key isEqualToString:@"個人信息與權限管理"])return MFPrivacy336;
    return mfRole310(key)==MFCancel310?MFCancel310:MFUnknown310;
}
// A button may have an attributed title, a nested label, or an adjacent
// label painted on top of its hit area. Never infer a role from row order.
static NSArray<UIButton *> *mfCommands310(UIView *panel,NSMutableArray<NSString *> *titles,BOOL cancelling,BOOL directory){
    unsigned count=directory?2:3;
    NSMutableArray<UIButton *> *buttons=[NSMutableArray arrayWithCapacity:3];
    NSMutableArray<UILabel *> *labels=[NSMutableArray arrayWithCapacity:4];
    unsigned budget=112;
    if(!panel.window||panel.hidden||!publishParts300(panel,0,&budget,buttons,labels)||(directory?buttons.count!=2:buttons.count!=3))return nil;
    CGRect rect[3];
    NSString *name[3]={nil,nil,nil};
    for(unsigned i=0;i<count;i++){
        UIButton *b=buttons[i];
        if(b.window!=panel.window)return nil;
        if(!cancelling&&(!callEvent652(b)||!b.userInteractionEnabled))return nil;
        rect[i]=[b convertRect:b.bounds toView:panel];
        if(!goodRect(rect[i]))return nil;
        name[i]=b.currentAttributedTitle.string?:b.currentTitle;
        if(name[i].length&&!commandRole336(name[i],directory))return nil;
    }
    for(UILabel *label in labels){
        NSString *word=labelText(label);
        WCDForwardMode310 role=commandRole336(word,directory);
        if(!role)return nil;
        NSInteger owner=-1;
        for(unsigned i=0;i<count;i++)if([label isDescendantOfView:buttons[i]]){owner=i;break;}
        if(owner<0){
            CGRect r=[label convertRect:label.bounds toView:panel];
            if(!goodRect(r))return nil;
            CGPoint p=CGPointMake(CGRectGetMidX(r),CGRectGetMidY(r));
            for(unsigned i=0;i<count;i++)if(CGRectContainsPoint(rect[i],p)){
                if(owner>=0)return nil;
                owner=i;
            }
        }
        if(owner<0||(name[owner].length&&commandRole336(name[owner],directory)!=role))return nil;
        name[owner]=word;
    }
    UIButton *ordered[3]={nil,nil,nil};
    NSString *captions[3]={nil,nil,nil};
    for(unsigned i=0;i<count;i++){
        NSString *spoken=buttons[i].accessibilityLabel;
        if(!name[i].length)name[i]=spoken;
        WCDForwardMode310 role=commandRole336(name[i],directory);
        WCDForwardMode310 accessibility=commandRole336(spoken,directory);
        if(!role||(accessibility&&accessibility!=role))return nil;
        // The two schemas never mix. Slot two is always Cancel internally.
        if(role==MFPrivacy336)role=MFSingle310;
        if(ordered[role-1])return nil;
        ordered[role-1]=buttons[i];
        captions[role-1]=name[i];
    }
    if(!ordered[2].userInteractionEnabled||!callEvent652(ordered[2]))return nil;
    if(directory){
        if(!ordered[0]||!ordered[2])return nil;
        if(titles)[titles addObject:captions[0]];
        return @[ordered[0],ordered[2]];
    }
    if(titles)[titles addObjectsFromArray:@[captions[0],captions[1],captions[2]]];
    return @[ordered[0],ordered[1],ordered[2]];
}

@class WCDForwardChoice310;
@interface WCDForwardAnchor310 : UIButton
@property(nonatomic,weak) WCDForwardChoice310 *owner;
@end

@interface WCDForwardChoice310 : NSObject
@property(nonatomic,weak) UIWindowScene *scene;
@property(nonatomic,weak) UIWindow *base,*sheet;
@property(nonatomic,weak) UIButton *source;
@property(nonatomic,weak) UIView *bar,*panel,*root311,*shade;
@property(nonatomic,weak) WCDMultiState307 *state;
@property(nonatomic,weak) UIViewController *directoryPage336;
@property(nonatomic) BOOL directory336;
@property(nonatomic) CFTimeInterval deadline,release312;
@property(nonatomic) BOOL armed312,interrupted312,presenting312,dismissRequested312;
@property(nonatomic,copy) NSArray<UIButton *> *buttons;
@property(nonatomic,strong) UIControl *shield;
@property(nonatomic,strong) WCDForwardAnchor310 *anchor;
@property(nonatomic,strong) NSMapTable<UIView *,NSArray *> *masks;
@property(nonatomic) BOOL parked311,cancelOnly311,queued311;
@property(nonatomic) unsigned epoch311,attempt311;
@property(nonatomic) BOOL opened,ending,sent,retired;
@property(nonatomic) WCDForwardMode310 choice;
- (BOOL)owned;
- (void)restore;
- (void)finish:(WCDForwardMode310)mode;
- (void)menuEnded;
- (void)park311;
- (void)wake311;
@end

@implementation WCDForwardAnchor310
- (void)contextMenuInteraction:(UIContextMenuInteraction *)interaction
 willDisplayMenuForConfiguration:(UIContextMenuConfiguration *)configuration
                      animator:(id<UIContextMenuInteractionAnimating>)animator {
    [super contextMenuInteraction:interaction willDisplayMenuForConfiguration:configuration animator:animator];
    WCDForwardChoice310 *menu=self.owner;
    if([menu owned]&&!menu.opened&&!menu.sent&&!menu.parked311&&!menu.cancelOnly311){
        menu.opened=YES;
        if(menu.directory336)directoryPresent336++;
        mfLatency312=menu.release312?lround((CACurrentMediaTime()-menu.release312)*1000):-1;
        mfOpened310++;mfStage310=@"menu";
    }
}
- (void)contextMenuInteraction:(UIContextMenuInteraction *)interaction
      willEndForConfiguration:(UIContextMenuConfiguration *)configuration
                     animator:(id<UIContextMenuInteractionAnimating>)animator {
    [super contextMenuInteraction:interaction willEndForConfiguration:configuration animator:animator];
    WCDForwardChoice310 *menu=self.owner;
    if(![menu owned]||menu.ending||menu.sent)return;
    menu.ending=YES;
    __weak WCDForwardChoice310 *weak=menu;
    // UIKit can run the UIAction after willEnd. Complete after the native
    // transition, giving the selection callback precedence over outside tap.
    void (^end)(void)=^{dispatch_async(dispatch_get_main_queue(),^{[weak menuEnded];});};
    if(animator)[animator addCompletion:end];else end();
    dispatch_after(dispatch_time(DISPATCH_TIME_NOW,1200*NSEC_PER_MSEC),dispatch_get_main_queue(),^{
        if([weak owned]&&!weak.sent)[weak menuEnded];
    });
}
@end

static CGRect directoryAnchor336(CGRect slot,CGRect base,CGRect shield,CGRect safe){
    if(!goodRect(slot)||!goodRect(base)||!goodRect(shield)||!goodRect(safe)||
       fabs(base.size.width-shield.size.width)>1||fabs(base.size.height-shield.size.height)>1||
       slot.size.width>84||slot.size.height>72)return CGRectNull;
    CGFloat x=CGRectGetMidX(slot)-CGRectGetMinX(base)+CGRectGetMinX(shield);
    CGFloat y=CGRectGetMidY(slot)-CGRectGetMinY(base)+CGRectGetMinY(shield);
    if(x<CGRectGetMidX(safe)||x>CGRectGetMaxX(safe)+1||y<CGRectGetMinY(safe)-1||
       y>CGRectGetMinY(safe)+84||safe.size.width<150||safe.size.height<132)return CGRectNull;
    x=MIN(x,CGRectGetMaxX(safe)-22);
    y=MAX(y,CGRectGetMinY(safe)+22);
    return CGRectMake(x-22,y-22,44,44);
}
@implementation WCDForwardChoice310
- (BOOL)owned {
    return !self.retired&&self.scene&&objc_getAssociatedObject(self.scene,&MultiForwardKey310)==self;
}
- (BOOL)live {
    if(self.directory336){
        UIViewController *page=self.directoryPage336;
        UINavigationController *nav=page.navigationController;
        return [self owned]&&!self.parked311&&!self.cancelOnly311&&page&&
            self.scene.activationState==UISceneActivationStateForegroundActive&&
            nav.topViewController==page&&nav.navigationBar==self.bar&&nav.navigationBar.topItem==page.navigationItem&&
            self.base.windowScene==self.scene&&!self.base.hidden&&self.bar.window==self.base&&
            self.source.window==self.base&&[self.source isDescendantOfView:self.bar]&&!self.source.hidden&&
            self.source.enabled&&On176(G_contacts_brands)&&!UIAccessibilityIsReduceTransparencyEnabled();
    }
    return [self owned]&&!self.parked311&&!self.cancelOnly311&&self.scene.activationState==UISceneActivationStateForegroundActive&&
        self.base.windowScene==self.scene&&!self.base.hidden&&self.source.window==self.base&&self.source.enabled&&
        !self.source.hidden&&!self.bar.hidden&&self.bar.window==self.base&&self.state&&
        objc_getAssociatedObject(self.bar,&multiStateKey307)==self.state&&self.source.superview==self.state.host&&
        On176(G_actions_multi)&&On176(G_chat)&&!UIAccessibilityIsReduceTransparencyEnabled();
}
- (BOOL)active311 {
    return self.scene.activationState==UISceneActivationStateForegroundActive&&
        UIApplication.sharedApplication.applicationState==UIApplicationStateActive;
}
// UIButton.menu needs a view-controller host. Keep that host visible and
// suppress only the verified panel and its backdrop, not the menu source.
- (void)conceal {
    UIView *root=self.root311;
    UIWindow *sheet=self.sheet;
    if(!sheet||!root||root.window!=sheet||sheet.rootViewController.viewIfLoaded!=root)return;
    if(!self.panel||self.panel.window!=sheet||self.panel.hidden){
        NSUInteger budget=72;
        UIView *panel=callPanel652(root,0,&budget);
        UIView *shade=nil;
        if(panel&&[mfCommands310(panel,nil,YES,self.directory336) count]==(self.directory336?2:3)&&publishShade301(panel,sheet,&shade)){
            self.panel=panel;self.shade=shade;
        }
    }else if(self.panel.superview&&(!self.shade||self.shade.window!=sheet||self.shade.hidden)){
        UIView *shade=nil;
        if(publishShade301(self.panel,sheet,&shade))self.shade=shade;
    }
    [CATransaction begin];[CATransaction setDisableActions:YES];
    @try{
        for(unsigned i=0;i<2;i++){
            UIView *v=i?self.shade:self.panel;
            if(!v||v.window!=sheet||![v isDescendantOfView:root])continue;
            NSArray *saved=[self.masks objectForKey:v];
            NSNumber *ax=saved?saved[2]:@(v.accessibilityElementsHidden);
            if(!v.accessibilityElementsHidden)v.accessibilityElementsHidden=YES;
            // WeChat may replace a corner mask AFTER laying out its window.
            // A second, independent hide on just these two original paints
            // keeps them invisible until the next verified layout.
            BOOL intact=saved&&v.layer.mask==saved[1];
            if(intact&&v.alpha==0)continue;
            NSNumber *alpha=saved&&v.alpha==0?saved[3]:@(v.alpha);
            CALayer *empty=saved?saved[1]:[CALayer layer];
            id previous=intact?saved[0]:(v.layer.mask?:NSNull.null);
            if(saved)mfRemask312++;
            [self.masks setObject:@[previous,empty,ax,alpha] forKey:v];
            if(!intact){empty.frame=v.bounds;v.layer.mask=empty;}
            if(v.alpha!=0)[UIView performWithoutAnimation:^{v.alpha=0;}];
        }
    }@finally{[CATransaction commit];}
}
- (void)restore {
    if(self.retired)return;
    self.retired=YES;self.epoch311++;
    if(self.scene&&objc_getAssociatedObject(self.scene,&MultiForwardKey310)==self)
        objc_setAssociatedObject(self.scene,&MultiForwardKey310,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    self.anchor.owner=nil;
    if(self.opened&&!self.ending)[self.anchor.contextMenuInteraction dismissMenu];
    [CATransaction begin];[CATransaction setDisableActions:YES];
    @try{
        for(UIView *view in self.masks.keyEnumerator){
            NSArray *saved=[self.masks objectForKey:view];
            if(saved&&view.layer.mask==saved[1])view.layer.mask=saved[0]==NSNull.null?nil:saved[0];
            if(saved&&view.alpha==0)view.alpha=[saved[3] doubleValue];
            if(saved&&view.accessibilityElementsHidden)view.accessibilityElementsHidden=[saved[2] boolValue];
        }
        [self.shield removeFromSuperview];
        if(self.buttons)mfRetired310++;
        self.buttons=nil;self.anchor=nil;self.shield=nil;self.masks=nil;
    }@finally{[CATransaction commit];}
}
- (BOOL)sameHost311 {
    UIWindow *sheet=self.sheet;
    return [self owned]&&sheet&&sheet.windowScene==self.scene&&self.root311&&
        self.root311==sheet.rootViewController.viewIfLoaded&&self.buttons.count==(self.directory336?2:3);
}
// Never infer the action from position. A transient frame or disabled Forward
// row must not prevent an independent, still verified Cancel from closing.
- (UIButton *)control311:(WCDForwardMode310)mode {
    UIWindow *sheet=self.sheet;
    if(![self sameHost311]||sheet.hidden||sheet.rootViewController.presentedViewController||
       self.root311.window!=sheet)return nil;
    UIView *panel=self.panel;
    BOOL attached=panel&&panel.window==sheet&&!panel.hidden&&[panel isDescendantOfView:self.root311];
    if(mode==MFCancel310&&attached){
        UIButton *cancel=self.buttons.lastObject;
        NSString *caption=cancel.currentAttributedTitle.string?:cancel.currentTitle;
        if(!caption.length)caption=cancel.accessibilityLabel;
        WCDForwardMode310 spoken=mfRole310(cancel.accessibilityLabel);
        if(cancel.window==sheet&&[cancel isDescendantOfView:panel]&&callEvent652(cancel)&&
           cancel.userInteractionEnabled&&mfRole310(caption)==MFCancel310&&
           (!spoken||spoken==MFCancel310))return cancel;
    }
    if(!attached){
        NSUInteger budget=72;
        panel=callPanel652(self.root311,0,&budget);
    }
    if(!panel||panel.window!=sheet)return nil;
    NSArray<UIButton *> *now=mfCommands310(panel,nil,mode==MFCancel310,self.directory336);
    if(self.directory336){
        if(now.count!=2)return nil;
        if(mode==MFCancel310)return now.lastObject!=self.buttons.firstObject?now.lastObject:nil;
        return mode==MFPrivacy336&&now.firstObject==self.buttons.firstObject?now.firstObject:nil;
    }
    if(now.count!=3||mode<MFSingle310||mode>MFCancel310)return nil;
    BOOL same=now[0]==self.buttons[0]&&now[1]==self.buttons[1]&&now[2]==self.buttons[2];
    if(!same){
        // A freshly built chooser may supply a verified cancellation. Never
        // forward automatically through a new target or a changed source.
        if(mode!=MFCancel310&&now[mode-1]!=self.buttons[mode-1])return nil;
        if(now[2]==self.buttons[0]||now[2]==self.buttons[1])return nil;
        mfRebound311++;
        self.buttons=now;self.panel=panel;
    }
    return now[mode-1];
}
- (void)park311 {
    if(![self owned]||self.parked311)return;
    if(!self.buttons){[self restore];return;}
    self.parked311=YES;self.cancelOnly311=YES;self.choice=MFUnknown310;
    self.epoch311++;self.queued311=NO;self.attempt311=0;
    mfParked311++;mfStage310=@"parked";
    [self conceal];
    if(self.opened&&!self.ending)[self.anchor.contextMenuInteraction dismissMenu];
}
- (void)wake311 {
    if(![self owned]||!self.parked311||![self active311])return;
    self.parked311=NO;self.epoch311++;mfWoke311++;
    // A hidden but retained sheet may be made visible one layout after wake.
    if(!self.sheet){[self restore];return;}
    [self conceal];
    if(self.sent)[self checkClose311];
    else [self finish:MFCancel310];
}
- (void)checkClose311 {
    unsigned epoch=self.epoch311;
    __weak typeof(self) weak=self;
    dispatch_after(dispatch_time(DISPATCH_TIME_NOW,1200*NSEC_PER_MSEC),dispatch_get_main_queue(),^{
        WCDForwardChoice310 *menu=weak;
        if(![menu owned]||epoch!=menu.epoch311||menu.parked311)return;
        if(![menu active311]){[menu park311];return;}
        // Never send a second action if the host did not acknowledge one.
        if(menu.sheet&&!menu.sheet.hidden){mfRefused311++;mfStage310=@"host-timeout";}
        [menu restore];
    });
}
- (void)retry311:(WCDForwardMode310)mode {
    if(self.queued311||self.parked311||self.sent)return;
    static const int delays[]={0,24,48,80,140,220,320};
    if(self.attempt311>=sizeof(delays)/sizeof(delays[0])){
        if(!self.sheet||self.sheet.hidden){[self restore];return;}
        if(mode!=MFCancel310){
            self.cancelOnly311=YES;self.attempt311=0;
            [self finish:MFCancel310];return;
        }
        // The host no longer has a verifiable cancel action. Give interaction
        // back instead of leaving an invisible modal window indefinitely.
        mfStale310++;mfExpired311++;mfStage310=@"unresolved";[self restore];return;
    }
    unsigned epoch=self.epoch311;
    int delay=delays[self.attempt311++];
    self.queued311=YES;mfWaits311++;mfStage310=@"waiting";
    __weak typeof(self) weak=self;
    dispatch_after(dispatch_time(DISPATCH_TIME_NOW,delay*NSEC_PER_MSEC),dispatch_get_main_queue(),^{
        WCDForwardChoice310 *menu=weak;
        if(![menu owned]||epoch!=menu.epoch311||menu.parked311||menu.sent)return;
        menu.queued311=NO;
        @try{[menu finish:mode];}@catch(__unused NSException *e){mfFailed310++;[menu restore];}
    });
}
- (void)resumeVisible312 {
    self.interrupted312=NO;
    // A retry queued while hidden cannot spend the visible close budget.
    self.epoch311++;self.queued311=NO;self.attempt311=0;
    mfRecovered312++;
}
- (void)finish:(WCDForwardMode310)mode {
    if(![self owned]||self.sent||self.parked311)return;
    if(![self active311]){[self park311];return;}
    if(!mode||mode==MFCancel310||![self live]||!self.opened||self.choice!=mode)self.cancelOnly311=YES;
    if(self.cancelOnly311)mode=MFCancel310;
    if(self.sheet.hidden&&self.cancelOnly311){[self retry311:MFCancel310];return;}
    if(self.interrupted312&&self.sheet&&!self.sheet.hidden){
        [self resumeVisible312];
    }
    if(![self sameHost311]){mfLost311++;mfStage310=@"lost-host";[self restore];return;}
    [self conceal];
    // Hiding a key window does not guarantee a UIKit menu dismissal.
    // control311 must not run through a presented controller. Ask our own
    // interaction to dismiss FIRST and let willEnd complete cancellation.
    if(mode==MFCancel310&&self.opened&&!self.ending&&!self.dismissRequested312){
        self.dismissRequested312=YES;mfDismiss312++;
        [self.anchor.contextMenuInteraction dismissMenu];
        if(![self owned]||self.parked311||self.sent)return;
    }
    if(self.sheet.rootViewController.presentedViewController)mfModal312++;
    UIButton *control=[self control311:mode];
    UIControlEvents event=callEvent652(control);
    if(!control||!event){[self retry311:mode];return;}
    if(![self owned]||self.sent||self.parked311)return;
    self.sent=YES;self.epoch311++;
    self.anchor.userInteractionEnabled=NO;
    if(mode==MFCancel310){mfCancel310++;mfStage310=@"cancel";}
    else if(mode==MFPrivacy336){directorySelected336++;}
    else if(mode==MFSingle310){mfSingle310++;mfStage310=@"single";}
    else {mfMerged310++;mfStage310=@"merged";}
    [self checkClose311];
    // UIKit already completed the visible animation. Do not start a second
    // invisible bottom-sheet slide that would eat the next Forward tap.
    void (^deliver)(void)=^{[control sendActionsForControlEvents:event];};
    if(mode==MFCancel310){
        mfFast312++;
        [UIView performWithoutAnimation:deliver];
    }else deliver();
}
- (void)menuEnded {
    @try{[self finish:self.choice?:MFCancel310];}
    @catch(__unused NSException *e){mfFailed310++;[self restore];}
}
- (void)outside {
    if(self.ending||self.sent||self.parked311||![self owned])return;
    if(self.opened)[self.anchor.contextMenuInteraction dismissMenu];
    else [self finish:MFCancel310];
}
- (CGRect)sourceRect {
    if(![self live]||self.sheet.windowScene!=self.scene||!self.shield.window)return CGRectNull;
    CGRect safe=UIEdgeInsetsInsetRect(self.shield.bounds,self.base.safeAreaInsets);
    if(!goodRect(safe)||safe.size.width<150||safe.size.height<132)return CGRectNull;
    if(self.directory336){
        // Normalize the real trailing button in the source window first.
        // A moving sheet panel has a different origin during its slide.
        CGRect slot=[self.source convertRect:self.source.bounds toView:self.base];
        return directoryAnchor336(slot,self.base.bounds,self.shield.bounds,safe);
    }
    // Read the real glass in its OWN window. Only carry the bottom inset
    // into the full-size sheet. The two windows need not share an origin.
    UIView *glass=self.state.backing;
    UIWindow *base=self.base;
    if(!glass||glass.window!=base)return CGRectNull;
    CGRect group=[glass convertRect:glass.bounds toView:base];
    if(!goodRect(group))return CGRectNull;
    CGFloat inset=MAX(base.safeAreaInsets.bottom,CGRectGetMaxY(base.bounds)-CGRectGetMinY(group));
    CGFloat top=MIN(CGRectGetMaxY(safe),CGRectGetMaxY(self.shield.bounds)-inset);
    mfBarY312=top;
    CGFloat row=MAX(42,ceil([UIFont preferredFontForTextStyle:UIFontTextStyleBody
                             compatibleWithTraitCollection:self.base.traitCollection].lineHeight)+21);
    CGFloat bottom=top-10;
    CGFloat h=MIN(bottom-CGRectGetMinY(safe)-8,2*row+20);
    CGFloat w=MIN(safe.size.width-16,250);
    if(h<84)return CGRectNull;
    return CGRectMake(CGRectGetMidX(safe)-w*.5,bottom-h,w,h);
}
- (void)present {
    if(![self owned]||self.sent||self.parked311||self.cancelOnly311||self.presenting312||self.opened)return;
    if(self.armed312||self.sheet.hidden)return;
    if(![self active311]){[self park311];return;}
    CGRect r=[self sourceRect];
    if(CGRectIsNull(r)||![self sameHost311]||self.sheet.hidden||self.sheet.rootViewController.presentedViewController){
        mfLost311++;[self finish:MFCancel310];return;
    }
    if(!CGRectEqualToRect(self.anchor.frame,r))[UIView performWithoutAnimation:^{self.anchor.frame=r;}];
    self.presenting312=YES;
    [self conceal];
    mfCenters311++;mfPoint311=CGPointMake(CGRectGetMidX(r),CGRectGetMidY(r));
    if(@available(iOS 17.4,*))[self.anchor performPrimaryAction];
    unsigned epoch=self.epoch311;
    __weak typeof(self) weak=self;
    dispatch_after(dispatch_time(DISPATCH_TIME_NOW,650*NSEC_PER_MSEC),dispatch_get_main_queue(),^{
        if([weak owned]&&!weak.opened&&!weak.sent&&weak.epoch311==epoch&&!weak.parked311){
            mfFailed310++;mfStage310=@"unavailable";[weak restore];
        }
    });
}
- (void)mount:(NSArray<UIButton *> *)buttons titles:(NSArray<NSString *> *)titles
        panel:(UIView *)panel shade:(UIView *)shade root:(UIView *)root {
    self.panel=panel;self.root311=root;self.buttons=buttons;
    self.shade=shade;self.masks=[NSMapTable weakToStrongObjectsMapTable];
    self.shield=[[UIControl alloc] initWithFrame:root.bounds];
    self.shield.autoresizingMask=UIViewAutoresizingFlexibleWidth|UIViewAutoresizingFlexibleHeight;
    self.shield.isAccessibilityElement=NO;
    [self.shield addTarget:self action:@selector(outside) forControlEvents:UIControlEventTouchUpInside];
    [root addSubview:self.shield];
    CGRect r=[self sourceRect];
    if(CGRectIsNull(r)){mfLost311++;[self restore];return;}
    WCDForwardAnchor310 *anchor=[[WCDForwardAnchor310 alloc] initWithFrame:r];
    anchor.owner=self;
    anchor.isAccessibilityElement=NO;
    self.anchor=anchor;
    __weak typeof(self) weak=self;
    NSMutableArray *actions=[NSMutableArray arrayWithCapacity:2];
    for(unsigned i=0;i<(self.directory336?1U:2U);i++){
        UIImage *image=[UIImage systemImageNamed:self.directory336?@"hand.raised":i?@"square.stack":@"arrowshape.turn.up.right"];
        WCDForwardMode310 mode=self.directory336?MFPrivacy336:i?MFMerged310:MFSingle310;
        UIAction *action=[UIAction actionWithTitle:titles[i] image:image identifier:nil handler:^(__unused UIAction *a){
            WCDForwardChoice310 *menu=weak;
            if([menu owned]&&menu.opened&&!menu.sent&&!menu.choice&&[menu live])menu.choice=mode;
        }];
        [actions addObject:action];
    }
    anchor.menu=[UIMenu menuWithTitle:@"" children:actions];
    if(@available(iOS 16.0,*))anchor.preferredMenuElementOrder=UIContextMenuConfigurationElementOrderFixed;
    anchor.showsMenuAsPrimaryAction=YES;
    [self.shield addSubview:anchor];

    [self conceal];
    mfMatched310++;mfStage310=@"ready";
    if(self.armed312){mfEarly312++;return;}
    dispatch_async(dispatch_get_main_queue(),^{
        @try{[weak present];}@catch(__unused NSException *e){mfFailed310++;[weak restore];}
    });
}
@end

static BOOL mfInspect310(WCDForwardChoice310 *menu,UIWindow *window){
    if(![menu owned]||!window||window.hidden||window.windowScene!=menu.scene||window==menu.base||
       ![window isKindOfClass:NSClassFromString(@"WCActionSheet")])return NO;
    if(menu.buttons){
        if(menu.sheet!=window)return NO;
        if(![menu sameHost311]){
            if(menu.parked311||![menu active311])return YES;
            mfLost311++;[menu restore];return NO;
        }
        if(menu.shield&&!menu.shield.superview&&menu.root311.window==window)
            [menu.root311 addSubview:menu.shield];
        [menu conceal];
        if(menu.interrupted312&&[menu active311]&&!menu.parked311){
            [menu resumeVisible312];
            __weak WCDForwardChoice310 *weak=menu;
            dispatch_async(dispatch_get_main_queue(),^{
                @try{
                    if(![weak owned]||weak.sheet.hidden||weak.parked311||weak.sent)return;
                    if(weak.cancelOnly311)[weak finish:MFCancel310];
                    else [weak present];
                }@catch(__unused NSException *e){mfFailed310++;[weak restore];}
            });
        }
        return YES;
    }
    if((!menu.armed312&&menu.deadline<CACurrentMediaTime())||![menu live]){[menu restore];return NO;}
    if(objc_getAssociatedObject(window,&CallMenuKey652)||objc_getAssociatedObject(window,&PublishSheet299)||
       objc_getAssociatedObject(window,&ClearSheetSessionKey554))return NO;
    if(menu.sheet&&menu.sheet!=window)return NO;
    if(!menu.sheet){
        menu.sheet=window;mfWindows310++;mfStage310=@"window";
    }
    UIViewController *host=window.rootViewController;
    UIView *root=host.viewIfLoaded;
    if(!root||root.window!=window||host.presentedViewController||host.isBeingDismissed)return NO;
    NSUInteger budget=72;
    UIScrollView *panel=callPanel652(root,0,&budget);
    if(!panel){mfStage310=@"panel";return NO;}
    NSMutableArray *titles=[NSMutableArray arrayWithCapacity:3];
    NSArray *buttons=mfCommands310(panel,titles,NO,menu.directory336);
    if(!buttons){mfStage310=@"signature";return NO;}
    UIView *shade=nil;
    if(!publishShade301(panel,window,&shade)){mfStage310=@"backdrop";return NO;}
    [UIView performWithoutAnimation:^{[menu mount:buttons titles:titles panel:panel shade:shade root:root];}];
    return YES;
}

static BOOL multiForwardObserve310(UIWindow *window){
    WCDForwardChoice310 *menu=objc_getAssociatedObject(window.windowScene,&MultiForwardKey310);
    if(!menu)return NO;
    @try{return mfInspect310(menu,window);}
    @catch(__unused NSException *e){mfFailed310++;[menu restore];return NO;}
}
// makeKeyAndVisible can bypass a subclass setter and there may be no new
// layout. Inspect the outgoing view only for an existing Forward intent,
// before it is detached. The exact three-action signature is still required.
static void multiForwardWillHide312(UIWindow *window){
    if(window.hidden||!NSThread.isMainThread)return;
    WCDForwardChoice310 *menu=objc_getAssociatedObject(window.windowScene,&MultiForwardKey310);
    if(!menu||menu.buttons||menu.parked311||menu.sent)return;
    if(multiForwardObserve310(window)&&menu.buttons)mfHiddenBind312++;
}
// A single short, cancellable series per transition, never a display link.
// Bound the search to this window once its commands are known. Stop as soon
// as an ordinary visibility or layout notification has resolved the gap.
static void mfFind312(WCDForwardChoice310 *menu,unsigned index){
    static const unsigned delayMS[]={0,18,36,65,96,160,250};
    if(index>=sizeof(delayMS)/sizeof(delayMS[0])||![menu owned]||menu.sent||menu.parked311||
       (menu.buttons&&!menu.interrupted312))return;
    unsigned epoch=menu.epoch311;
    __weak WCDForwardChoice310 *weak=menu;
    dispatch_after(dispatch_time(DISPATCH_TIME_NOW,delayMS[index]*NSEC_PER_MSEC),dispatch_get_main_queue(),^{
        WCDForwardChoice310 *current=weak;
        if(![current owned]||current.epoch311!=epoch||current.parked311||current.sent||
           (current.buttons&&!current.interrupted312))return;
        if(![current active311]){[current park311];return;}
        if(current.sheet&&!current.sheet.hidden){
            if(multiForwardObserve310(current.sheet))mfLookup312++;
        }else if(!current.buttons){
            for(UIWindow *candidate in current.scene.windows){
                if(candidate.hidden||candidate==current.base||![candidate isKindOfClass:NSClassFromString(@"WCActionSheet")])continue;
                if(multiForwardObserve310(candidate)){mfLookup312++;break;}
            }
        }
        mfFind312(current,index+1);
    });
}
static void multiForwardClosed310(UIWindow *window){
    WCDForwardChoice310 *menu=objc_getAssociatedObject(window.windowScene,&MultiForwardKey310);
    if(!menu||(window!=menu.sheet&&window!=menu.base))return;
    if(!menu.buttons){
        if(window==menu.sheet){menu.sheet=nil;return;}
        [menu restore];return;
    }
    if(menu.parked311||![menu active311]){[menu park311];return;}
    if(window==menu.sheet&&menu.sent){mfClose311++;[menu restore];return;}
    // Hidden is not a cancellation receipt. An unsolicited hide may be
    // followed by another show of the SAME sheet several run loops later.
    // Do not surrender the mask on the next dispatch, or replay a choice.
    if(window==menu.sheet&&menu.interrupted312)return;
    if(window==menu.sheet){
        menu.interrupted312=YES;mfTransient312++;
        mfFind312(menu,0);
        if(!menu.opened&&!menu.presenting312&&!menu.ending&&!menu.cancelOnly311){
            __weak WCDForwardChoice310 *weak=menu;
            dispatch_after(dispatch_time(DISPATCH_TIME_NOW,850*NSEC_PER_MSEC),dispatch_get_main_queue(),^{
                if([weak owned]&&weak.interrupted312&&!weak.parked311&&!weak.sent&&(!weak.sheet||weak.sheet.hidden))
                    [weak restore];
            });
            return;
        }
    }
    menu.cancelOnly311=YES;menu.choice=MFUnknown310;
    __weak WCDForwardChoice310 *weak=menu;
    dispatch_async(dispatch_get_main_queue(),^{
        WCDForwardChoice310 *current=weak;
        if(![current owned]||current.parked311||current.sent)return;
        if(![current active311]){[current park311];return;}
        mfLate311++;
        [current menuEnded];
    });
}
static void multiForwardPause310(UIWindowScene *scene,BOOL disconnected){
    WCDForwardChoice310 *menu=objc_getAssociatedObject(scene,&MultiForwardKey310);
    if(!menu)return;
    @try{if(disconnected)[menu restore];else [menu park311];}
    @catch(__unused NSException *e){mfFailed310++;[menu restore];}
}
static void multiForwardWake311(UIWindowScene *scene){
    WCDForwardChoice310 *menu=objc_getAssociatedObject(scene,&MultiForwardKey310);
    if(!menu.parked311)return;
    __weak WCDForwardChoice310 *weak=menu;
    dispatch_async(dispatch_get_main_queue(),^{
        @try{[weak wake311];}@catch(__unused NSException *e){mfFailed310++;[weak restore];}
    });
}
static void multiForwardDetach310(WCDMultiState307 *state){
    UIWindowScene *scene=state.backing.window.windowScene;
    WCDForwardChoice310 *menu=objc_getAssociatedObject(scene,&MultiForwardKey310);
    if(menu.state!=state||menu.sent)return;
    if(!menu.buttons){[menu restore];return;}
    menu.cancelOnly311=YES;
    __weak WCDForwardChoice310 *weak=menu;
    dispatch_async(dispatch_get_main_queue(),^{[weak menuEnded];});
}
// Register the source before the host's TouchUpInside target presents a
// synchronous window. Do not open a menu or send commands on touch-down.
static WCDForwardChoice310 *mfSource312(WCDMultiState307 *state,UIButton *button,BOOL down){
    if(@available(iOS 17.4,*)){}else return nil;
    UIWindow *base=button.window;
    UIWindowScene *scene=base.windowScene;
    if(!scene||!NSThread.isMainThread||!button.enabled||button.menu||!state||!state.host||
       scene.activationState!=UISceneActivationStateForegroundActive)return nil;
    UIView *bar=state.host;
    if(objc_getAssociatedObject(bar,&multiStateKey307)!=state)bar=bar.superview;
    if(!bar||objc_getAssociatedObject(bar,&multiStateKey307)!=state||!multiChat307(bar))return nil;
    WCDForwardChoice310 *old=objc_getAssociatedObject(scene,&MultiForwardKey310);
    if(!down&&old.armed312&&old.source==button&&old.state==state)return old;
    if(old.buttons&&old.sheet&&!old.sheet.hidden){mfRepeat312++;return nil;}
    [old restore];
    WCDForwardChoice310 *menu=[WCDForwardChoice310 new];
    menu.scene=scene;menu.base=base;menu.source=button;menu.bar=bar;menu.state=state;
    menu.armed312=down;
    objc_setAssociatedObject(scene,&MultiForwardKey310,menu,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    return menu;
}
static void multiForwardDown312(WCDMultiState307 *state,UIButton *button){
    if(!button.tracking)return;
    WCDForwardChoice310 *menu=mfSource312(state,button,YES);
    if(!menu)return;
    mfDown312++;
    __weak WCDForwardChoice310 *weak=menu;
    dispatch_after(dispatch_time(DISPATCH_TIME_NOW,1500*NSEC_PER_MSEC),dispatch_get_main_queue(),^{
        if([weak owned]&&weak.armed312)[weak restore];
    });
}
static void multiForwardAbort312(WCDMultiState307 *state,UIButton *button){
    WCDForwardChoice310 *menu=objc_getAssociatedObject(button.window.windowScene,&MultiForwardKey310);
    if(menu.armed312&&menu.state==state&&menu.source==button){mfAbort312++;[menu restore];}
}
static void multiForwardTap310(WCDMultiState307 *state,UIButton *button){
    mfUp312++;
    WCDForwardChoice310 *menu=mfSource312(state,button,NO);
    if(!menu)return;
    menu.armed312=NO;
    menu.release312=CACurrentMediaTime();
    menu.deadline=menu.release312+.85;
    mfTaps310++;mfStage310=@"tap";
    __weak WCDForwardChoice310 *weak=menu;
    if(menu.buttons){
        dispatch_async(dispatch_get_main_queue(),^{
            @try{[weak present];}@catch(__unused NSException *e){mfFailed310++;[weak restore];}
        });
    }else{
        for(UIWindow *window in menu.scene.windows){
            if(!window.hidden&&[window isKindOfClass:NSClassFromString(@"WCActionSheet")]&&
               multiForwardObserve310(window))break;
        }
        if(!menu.buttons)mfFind312(menu,0);
    }
    dispatch_after(dispatch_time(DISPATCH_TIME_NOW,850*NSEC_PER_MSEC),dispatch_get_main_queue(),^{
        if([weak owned]&&!weak.buttons){mfNoSheet312++;[weak restore];}
    });
}
