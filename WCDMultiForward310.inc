// WCDGlass117 0.5.310. Only a verified multi-selection Forward release can
// supply the source. Keep both the original sheet and its targets in WeChat.
static char MultiForwardKey310;
static NSUInteger mfTaps310,mfWindows310,mfMatched310,mfOpened310,mfSingle310,mfMerged310,
    mfCancel310,mfRetired310,mfFailed310,mfStale310;
static NSString *mfStage310;
static void multiForwardReport310(NSMutableString *out){
    [out appendFormat:@"multiForward310 taps=%lu windows=%lu matched=%lu opened=%lu single=%lu merged=%lu cancel=%lu retired=%lu fallback=%lu stale=%lu phase=%@\n",
        (unsigned long)mfTaps310,(unsigned long)mfWindows310,(unsigned long)mfMatched310,(unsigned long)mfOpened310,
        (unsigned long)mfSingle310,(unsigned long)mfMerged310,(unsigned long)mfCancel310,(unsigned long)mfRetired310,
        (unsigned long)mfFailed310,(unsigned long)mfStale310,mfStage310?:@"idle"];
}

typedef NS_ENUM(NSUInteger, WCDForwardMode310) {
    MFUnknown310, MFSingle310, MFMerged310, MFCancel310
};
static WCDForwardMode310 mfRole310(NSString *title){
    if(!title.length||title.length>64)return MFUnknown310;
    NSString *key=[[title stringByTrimmingCharactersInSet:NSCharacterSet.whitespaceAndNewlineCharacterSet] lowercaseString];
    if([@[@"逐条转发",@"逐條轉發",@"逐條轉傳",@"forward individually",@"forward separately",@"forward one by one"] containsObject:key])return MFSingle310;
    if([@[@"合并转发",@"合併轉發",@"合併轉傳",@"combine and forward",@"merge and forward",@"forward as chat history"] containsObject:key])return MFMerged310;
    if([@[@"取消",@"cancel"] containsObject:key])return MFCancel310;
    return MFUnknown310;
}

// A button may have an attributed title, a nested label, or an adjacent
// label painted on top of its hit area. Never infer a role from row order.
static NSArray<UIButton *> *mfCommands310(UIView *panel,NSMutableArray<NSString *> *titles){
    NSMutableArray<UIButton *> *buttons=[NSMutableArray arrayWithCapacity:3];
    NSMutableArray<UILabel *> *labels=[NSMutableArray arrayWithCapacity:4];
    unsigned budget=112;
    if(!panel.window||panel.hidden||!publishParts300(panel,0,&budget,buttons,labels)||buttons.count!=3)return nil;
    CGRect rect[3];
    NSString *name[3]={nil,nil,nil};
    for(unsigned i=0;i<3;i++){
        UIButton *b=buttons[i];
        if(!callEvent652(b)||b.window!=panel.window||!b.userInteractionEnabled)return nil;
        rect[i]=[b convertRect:b.bounds toView:panel];
        if(!goodRect(rect[i]))return nil;
        name[i]=b.currentAttributedTitle.string?:b.currentTitle;
        if(name[i].length&&!mfRole310(name[i]))return nil;
    }
    for(UILabel *label in labels){
        NSString *word=labelText(label);
        WCDForwardMode310 role=mfRole310(word);
        if(!role)return nil;
        NSInteger owner=-1;
        for(int i=0;i<3;i++)if([label isDescendantOfView:buttons[i]]){owner=i;break;}
        if(owner<0){
            CGRect r=[label convertRect:label.bounds toView:panel];
            if(!goodRect(r))return nil;
            CGPoint p=CGPointMake(CGRectGetMidX(r),CGRectGetMidY(r));
            for(int i=0;i<3;i++)if(CGRectContainsPoint(rect[i],p)){
                if(owner>=0)return nil;
                owner=i;
            }
        }
        if(owner<0||(name[owner].length&&mfRole310(name[owner])!=role))return nil;
        name[owner]=word;
    }
    UIButton *ordered[3]={nil,nil,nil};
    NSString *captions[3]={nil,nil,nil};
    for(unsigned i=0;i<3;i++){
        NSString *spoken=buttons[i].accessibilityLabel;
        if(!name[i].length)name[i]=spoken;
        WCDForwardMode310 role=mfRole310(name[i]);
        if(!role||ordered[role-1]||(mfRole310(spoken)&&mfRole310(spoken)!=role))return nil;
        ordered[role-1]=buttons[i];
        captions[role-1]=name[i];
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
@property(nonatomic,weak) UIView *bar,*panel,*shade;
@property(nonatomic,weak) WCDMultiState307 *state;
@property(nonatomic) CFTimeInterval deadline;
@property(nonatomic,copy) NSArray<UIButton *> *buttons;
@property(nonatomic,strong) UIControl *shield;
@property(nonatomic,strong) WCDForwardAnchor310 *anchor;
@property(nonatomic,strong) NSMapTable<UIView *,NSArray *> *masks;
@property(nonatomic) BOOL oldAX,opened,ending,sent,retired;
@property(nonatomic) WCDForwardMode310 choice;
- (BOOL)owned;
- (void)restore;
- (void)finish:(WCDForwardMode310)mode;
- (void)menuEnded;
@end

@implementation WCDForwardAnchor310
- (void)contextMenuInteraction:(UIContextMenuInteraction *)interaction
 willDisplayMenuForConfiguration:(UIContextMenuConfiguration *)configuration
                      animator:(id<UIContextMenuInteractionAnimating>)animator {
    [super contextMenuInteraction:interaction willDisplayMenuForConfiguration:configuration animator:animator];
    WCDForwardChoice310 *menu=self.owner;
    if([menu owned]&&!menu.opened&&!menu.sent){
        menu.opened=YES;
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

@implementation WCDForwardChoice310
- (BOOL)owned {
    return !self.retired&&self.scene&&objc_getAssociatedObject(self.scene,&MultiForwardKey310)==self;
}
- (BOOL)live {
    return [self owned]&&self.scene.activationState==UISceneActivationStateForegroundActive&&
        self.base.windowScene==self.scene&&!self.base.hidden&&self.source.window==self.base&&self.source.enabled&&
        !self.source.hidden&&!self.bar.hidden&&self.bar.window==self.base&&self.state&&
        objc_getAssociatedObject(self.bar,&multiStateKey307)==self.state&&self.source.superview==self.state.host&&
        On176(G_actions_multi)&&On176(G_chat)&&!UIAccessibilityIsReduceTransparencyEnabled();
}
- (BOOL)matches {
    UIWindow *sheet=self.sheet;
    if(![self owned]||!sheet||sheet.hidden||sheet.windowScene!=self.scene||
       self.panel.window!=sheet||self.buttons.count!=3||
       ![self.panel isDescendantOfView:sheet.rootViewController.viewIfLoaded])return NO;
    NSArray *now=mfCommands310(self.panel,nil);
    return now.count==3&&now[0]==self.buttons[0]&&now[1]==self.buttons[1]&&now[2]==self.buttons[2];
}
- (void)conceal {
    // Keep the ownership token until the original window actually closes.
    // Covering the source panel with another glass layer would leave both
    // during the return animation. Only suppress the two verified paints.
    [CATransaction begin];[CATransaction setDisableActions:YES];
    @try{
        for(unsigned i=0;i<2;i++){
            UIView *v=i?self.shade:self.panel;
            if(!v||v.window!=self.sheet)continue;
            NSArray *saved=[self.masks objectForKey:v];
            if(saved&&v.layer.mask==saved[1])continue;
            CALayer *empty=[CALayer layer];
            empty.frame=v.bounds;
            [self.masks setObject:@[v.layer.mask?:NSNull.null,empty] forKey:v];
            v.layer.mask=empty;
        }
    }@finally{[CATransaction commit];}
}
- (void)restore {
    if(self.retired)return;
    self.retired=YES;
    if(self.scene&&objc_getAssociatedObject(self.scene,&MultiForwardKey310)==self)
        objc_setAssociatedObject(self.scene,&MultiForwardKey310,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    self.anchor.owner=nil;
    if(self.opened&&!self.ending)[self.anchor.contextMenuInteraction dismissMenu];
    [CATransaction begin];[CATransaction setDisableActions:YES];
    @try{
        for(UIView *view in self.masks.keyEnumerator){
            NSArray *saved=[self.masks objectForKey:view];
            if(saved&&view.layer.mask==saved[1])view.layer.mask=saved[0]==NSNull.null?nil:saved[0];
        }
        if(self.buttons&&self.panel.accessibilityElementsHidden)self.panel.accessibilityElementsHidden=self.oldAX;
        [self.shield removeFromSuperview];
        if(self.buttons)mfRetired310++;
        self.buttons=nil;self.anchor=nil;self.shield=nil;self.masks=nil;
    }@finally{[CATransaction commit];}
}
- (void)finish:(WCDForwardMode310)mode {
    if(![self owned]||self.sent)return;
    if(mode!=MFCancel310&&(![self live]||!self.opened||mode!=self.choice))mode=MFCancel310;
    if(!mode||![self matches]){mfStale310++;mfStage310=@"changed";[self restore];return;}
    UIButton *control=self.buttons[mode-1];
    UIControlEvents event=callEvent652(control);
    if(!event){[self restore];return;}
    self.sent=YES;
    self.anchor.userInteractionEnabled=NO;
    if(mode==MFCancel310){mfCancel310++;mfStage310=@"cancel";}
    else if(mode==MFSingle310){mfSingle310++;mfStage310=@"single";}
    else {mfMerged310++;mfStage310=@"merged";}
    if(self.opened&&!self.ending)[self.anchor.contextMenuInteraction dismissMenu];
    __weak typeof(self) weak=self;
    // A missing host dismissal must never leave the screen unresponsive.
    dispatch_after(dispatch_time(DISPATCH_TIME_NOW,1000*NSEC_PER_MSEC),dispatch_get_main_queue(),^{
        if([weak owned])[weak restore];
    });
    [control sendActionsForControlEvents:event];
}
- (void)menuEnded {
    @try{[self finish:self.choice?:MFCancel310];}
    @catch(__unused NSException *e){mfFailed310++;[self restore];}
}
- (void)outside {
    if(self.ending||self.sent||![self owned])return;
    if(self.opened)[self.anchor.contextMenuInteraction dismissMenu];
    else [self finish:MFCancel310];
}
- (CGRect)sourceRect {
    if(![self live]||self.sheet.windowScene!=self.scene||!self.shield.window)return CGRectNull;
    CGRect r=[self.source convertRect:self.source.bounds toView:self.base];
    r=[self.shield convertRect:[self.sheet convertRect:r fromWindow:self.base] fromView:self.sheet];
    if(!goodRect(r)||!CGRectContainsRect(self.shield.bounds,r))return CGRectNull;
    return r;
}
- (void)present {
    if(![self owned]||self.sent)return;
    CGRect r=[self sourceRect];
    if(CGRectIsNull(r)||![self matches]||self.sheet.rootViewController.presentedViewController){
        mfStale310++;[self restore];return;
    }
    self.anchor.frame=r;
    // No tap synthesis on a WeChat button. This transparent button belongs
    // solely to the system menu, in the window that already owns the sheet.
    if(@available(iOS 17.4,*)){
        [self.anchor performPrimaryAction];
    }
    __weak typeof(self) weak=self;
    dispatch_after(dispatch_time(DISPATCH_TIME_NOW,650*NSEC_PER_MSEC),dispatch_get_main_queue(),^{
        if([weak owned]&&!weak.opened&&!weak.sent){mfFailed310++;mfStage310=@"unavailable";[weak restore];}
    });
}
- (void)mount:(NSArray<UIButton *> *)buttons titles:(NSArray<NSString *> *)titles
        panel:(UIView *)panel shade:(UIView *)shade root:(UIView *)root {
    self.panel=panel;self.shade=shade;self.buttons=buttons;
    self.oldAX=panel.accessibilityElementsHidden;
    self.masks=[NSMapTable weakToStrongObjectsMapTable];
    self.shield=[[UIControl alloc] initWithFrame:root.bounds];
    self.shield.autoresizingMask=UIViewAutoresizingFlexibleWidth|UIViewAutoresizingFlexibleHeight;
    self.shield.isAccessibilityElement=NO;
    [self.shield addTarget:self action:@selector(outside) forControlEvents:UIControlEventTouchUpInside];
    WCDForwardAnchor310 *anchor=[[WCDForwardAnchor310 alloc] initWithFrame:CGRectZero];
    anchor.owner=self;
    anchor.isAccessibilityElement=NO;
    self.anchor=anchor;
    __weak typeof(self) weak=self;
    NSMutableArray *actions=[NSMutableArray arrayWithCapacity:2];
    for(unsigned i=0;i<2;i++){
        UIImage *image=[UIImage systemImageNamed:i?@"square.stack":@"arrowshape.turn.up.right"];
        WCDForwardMode310 mode=i?MFMerged310:MFSingle310;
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
    [root addSubview:self.shield];
    panel.accessibilityElementsHidden=YES;
    [self conceal];
    mfMatched310++;mfStage310=@"ready";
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
        if(menu.panel.window!=window||menu.shield.window!=window){[menu restore];return NO;}
        [menu conceal];
        return YES;
    }
    if(menu.deadline<CACurrentMediaTime()||![menu live]){[menu restore];return NO;}
    if(objc_getAssociatedObject(window,&CallMenuKey652)||objc_getAssociatedObject(window,&PublishSheet299)||
       objc_getAssociatedObject(window,&ClearSheetSessionKey554))return NO;
    if(menu.sheet&&menu.sheet!=window)return NO;
    if(!menu.sheet){
        menu.sheet=window;mfWindows310++;mfStage310=@"window";
        // Some releases populate rows once after the window is shown.
        __weak WCDForwardChoice310 *weak=menu;
        for(NSNumber *delay in @[@0,@50,@145]){
            dispatch_after(dispatch_time(DISPATCH_TIME_NOW,delay.intValue*NSEC_PER_MSEC),dispatch_get_main_queue(),^{
                if([weak owned]&&!weak.buttons&&weak.sheet)multiForwardObserve310(weak.sheet);
            });
        }
    }
    UIViewController *host=window.rootViewController;
    UIView *root=host.viewIfLoaded;
    if(!root||root.window!=window||host.presentedViewController||host.isBeingDismissed)return NO;
    NSUInteger budget=72;
    UIScrollView *panel=callPanel652(root,0,&budget);
    if(!panel){mfStage310=@"panel";return NO;}
    NSMutableArray *titles=[NSMutableArray arrayWithCapacity:3];
    NSArray *buttons=mfCommands310(panel,titles);
    if(!buttons){mfStage310=@"signature";return NO;}
    UIView *shade=nil;
    if(!publishShade301(panel,window,&shade)){mfStage310=@"backdrop";return NO;}
    [menu mount:buttons titles:titles panel:panel shade:shade root:root];
    return YES;
}

static BOOL multiForwardObserve310(UIWindow *window){
    WCDForwardChoice310 *menu=objc_getAssociatedObject(window.windowScene,&MultiForwardKey310);
    if(!menu)return NO;
    @try{return mfInspect310(menu,window);}
    @catch(__unused NSException *e){mfFailed310++;[menu restore];return NO;}
}
static void multiForwardClosed310(UIWindow *window){
    WCDForwardChoice310 *menu=objc_getAssociatedObject(window.windowScene,&MultiForwardKey310);
    if(menu&&(window==menu.sheet||window==menu.base))[menu restore];
}
static void multiForwardPause310(UIWindowScene *scene,BOOL disconnected){
    WCDForwardChoice310 *menu=objc_getAssociatedObject(scene,&MultiForwardKey310);
    if(!menu)return;
    // Never replay a forward on foreground entry. Only a still verified
    // chooser may receive its own Cancel, at most once before the snapshot.
    @try{
        if(disconnected||!menu.buttons)[menu restore];
        else [menu finish:MFCancel310];
    }@catch(__unused NSException *e){mfFailed310++;[menu restore];}
}
static void multiForwardDetach310(WCDMultiState307 *state){
    UIWindowScene *scene=state.backing.window.windowScene;
    WCDForwardChoice310 *menu=objc_getAssociatedObject(scene,&MultiForwardKey310);
    if(menu.state==state&&!menu.sent)multiForwardPause310(scene,NO);
}
static void multiForwardTap310(WCDMultiState307 *state,UIButton *button){
    if(@available(iOS 17.4,*)){}else return;
    UIWindow *base=button.window;
    UIWindowScene *scene=base.windowScene;
    if(!scene||!NSThread.isMainThread||!button.enabled||button.menu||!state||!state.host||
       scene.activationState!=UISceneActivationStateForegroundActive)return;
    UIView *bar=state.host;
    if(objc_getAssociatedObject(bar,&multiStateKey307)!=state)bar=bar.superview;
    if(!bar||objc_getAssociatedObject(bar,&multiStateKey307)!=state||!multiChat307(bar))return;
    WCDForwardChoice310 *old=objc_getAssociatedObject(scene,&MultiForwardKey310);
    if(old.buttons)return;
    [old restore];
    WCDForwardChoice310 *menu=[WCDForwardChoice310 new];
    menu.scene=scene;menu.base=base;menu.source=button;menu.bar=bar;menu.state=state;
    menu.deadline=CACurrentMediaTime()+.85;
    objc_setAssociatedObject(scene,&MultiForwardKey310,menu,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    mfTaps310++;mfStage310=@"tap";
    // TouchUpInside may be delivered to us either before or after the host
    // target. Catch synchronous presentation before this transaction commits.
    for(UIWindow *window in scene.windows){
        if(!window.hidden&&[window isKindOfClass:NSClassFromString(@"WCActionSheet")]&&
           multiForwardObserve310(window))break;
    }
    __weak WCDForwardChoice310 *weak=menu;
    dispatch_after(dispatch_time(DISPATCH_TIME_NOW,850*NSEC_PER_MSEC),dispatch_get_main_queue(),^{
        if([weak owned]&&!weak.buttons)[weak restore];
    });
}
