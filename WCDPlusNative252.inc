// Native menu tree. A tap opens the menu. UIKit owns subsequent touches,
// drag highlighting, submenu navigation, cancellation and accessibility.
// UIContextMenuConfigurationElementOrderFixed is the third NSInteger case.
// Use it only when the iOS 16 getter and setter signatures both match.
enum { WCDOrderFixed252 = 2 };
static SEL plusToggle252(void){return NSSelectorFromString(@"onAttachmentModeChangeButtonClicked:");}
static BOOL plusHasToggle252(UIButton *button,UIView *tool){
    return tool&&plusSignature249(class_getInstanceMethod(tool.class,plusToggle252()),'v','@')&&
        [[button actionsForTarget:tool forControlEvent:UIControlEventTouchUpInside]
            containsObject:NSStringFromSelector(plusToggle252())];
}
static UIButton *plusButton252(UIView *tool,UIView *bar,UIButton *reserved){
    SEL get=NSSelectorFromString(@"attachmentButton");
    UIButton *button=nil;
    if(plusSignature249(class_getInstanceMethod(tool.class,get),'@',0))
        button=((id(*)(id,SEL))objc_msgSend)(tool,get);
    if(![button isKindOfClass:UIButton.class]||![button isDescendantOfView:bar]){
        NSUInteger budget=100;
        button=(UIButton *)attachmentButton662(bar,bar,18,&budget);
        // A replacement in the trailing slot could be a send button.
        if(![button isKindOfClass:UIButton.class]||(button!=reserved&&!plusHasToggle252(button,tool)))return nil;
    }
    return button.window==tool.window&&[button isKindOfClass:NSClassFromString(@"MMUIButton")]?button:nil;
}
static UIView *plusPanel252(UIView *tool){
    Class cls=NSClassFromString(@"SelectAttachmentView");
    for(UIView *view in tool.subviews)if([view isKindOfClass:cls])return view;
    return nil;
}
static BOOL plusOffscreen252(UIView *panel){
    return panel.hidden||panel.alpha<.01||!panel.window||
        !CGRectIntersectsRect([panel convertRect:panel.bounds toView:panel.window],panel.window.bounds);
}
// Ask the input tool to build its own data source once, on demand. This is
// separate from changing content mode or opening/collapsing the keyboard.
static UIView *plusPrepare252(UIView *tool){
    UIView *panel=plusPanel252(tool);
    if(!panel){
        SEL build=NSSelectorFromString(@"initAttachmentView");
        SEL visible=NSSelectorFromString(@"setAttachmentViewVisible:");
        if(!plusSignature249(class_getInstanceMethod(tool.class,build),'v',0)||
           !plusSignature249(class_getInstanceMethod(tool.class,visible),'v','B'))return nil;
        [UIView performWithoutAnimation:^{
            @try{((void(*)(id,SEL))objc_msgSend)(tool,build);}
            @finally{
                if(plusPanel252(tool))((void(*)(id,SEL,BOOL))objc_msgSend)(tool,visible,NO);
            }
        }];
        panel=plusPanel252(tool);
        if(panel)plusPrepared252++;
    }
    return panel&&plusOffscreen252(panel)?panel:nil;
}
// A never-presented panel need not have laid out its scroll view. Use the
// data source's original factory, without attaching or retagging any view.
static NSArray<UIControl *> *plusControls252(UIView *panel,UIViewController *owner){
    NSArray *loaded=plusButtons249(panel,owner);
    if(loaded.count)return loaded;
    SEL make=NSSelectorFromString(@"viewForAttachmentAtIndex:");
    if(!plusSignature249(class_getInstanceMethod(owner.class,make),'@','I'))return nil;
    NSUInteger count=((NSUInteger(*)(id,SEL))objc_msgSend)(owner,NSSelectorFromString(@"numberOfAttachment"));
    if(!count||count>WCDPlusLimit249)return nil;
    NSMutableArray *result=[NSMutableArray arrayWithCapacity:count];
    uint64_t seen=0;
    Class cls=NSClassFromString(@"AttachmentButton");
    for(unsigned int i=0;i<count;i++){
        UIControl *button=((id(*)(id,SEL,unsigned int))objc_msgSend)(owner,make,i);
        if(![button isKindOfClass:cls]||!plusControl249(button,owner)||button.tag!=18000+i||
           !plusSlot249(button.tag,count,&seen)||button.superview)return nil;
        [result addObject:button];
    }
    plusDetached252++;
    return result;
}
// Leave space for menu chrome and one "More" item. No scrolling table or
// competing recognizer, even with the full 16-entry group layout.
static NSUInteger plusCapacity252(CGFloat room,CGFloat line){
    if(!isfinite(room)||!isfinite(line)||line<1||room<1)return 4;
    CGFloat fit=floor((room-88)/MAX(50,ceil(line)+24));
    return (NSUInteger)MIN(7,MAX(4,fit));
}
static NSUInteger plusTake252(NSUInteger left,NSUInteger capacity){
    if(left>WCDPlusLimit249||capacity<4||capacity>7)return 0;
    return left<=capacity?left:capacity-1;
}
static NSArray<UIMenuElement *> *plusPages252(NSArray<UIMenuElement *> *items,NSUInteger capacity){
    NSUInteger take=plusTake252(items.count,capacity);
    if(!take||take==items.count)return items;
    NSMutableArray *page=[[items subarrayWithRange:NSMakeRange(0,take)] mutableCopy];
    NSArray *rest=[items subarrayWithRange:NSMakeRange(take,items.count-take)];
    [page addObject:[UIMenu menuWithTitle:@"更多" image:[UIImage systemImageNamed:@"ellipsis.circle"]
        identifier:nil options:0 children:plusPages252(rest,capacity)]];
    return page;
}

@interface WCDPlusBinding252 : NSObject
@property(nonatomic,weak) UIViewController *chat;
@property(nonatomic,weak) UIView *tool,*bar;
@property(nonatomic,weak) UIWindow *base;
@property(nonatomic,weak) UIButton *button;
@property(nonatomic,strong) UIMenu *menu;
@property(nonatomic) BOOL oldPrimary,oldContext,removed,preparing,retired,paused275;
@property(nonatomic) NSInteger oldOrder;
@property(nonatomic) BOOL fixedOrder;
@property(nonatomic) NSUInteger generation;
- (BOOL)current:(NSUInteger)generation;
- (void)detach;
- (void)bind;
- (void)reserve;
@end

#import "WCDPlusScreen253.inc"
@interface WCDPlusSelection252 : NSObject
@property(nonatomic,strong) WCDPlusScreen253 *screen;
@property(nonatomic,weak) WCDPlusBinding252 *binding;
@property(nonatomic,weak) UIViewController *owner;
@property(nonatomic,weak) UIView *panel;
@property(nonatomic,copy) NSArray<UIControl *> *controls;
@property(nonatomic,copy) NSArray<NSString *> *titles;
@property(nonatomic,copy) NSArray<NSNumber *> *rows;
@property(nonatomic) NSUInteger generation;
@property(nonatomic) BOOL used,detached;
@end

static BOOL plusLocationName252(NSString *name){
    return [name isEqualToString:@"位置"]||[name isEqualToString:@"Location"]||
        [name isEqualToString:@"傳送位置"]||[name isEqualToString:@"位置資訊"];
}
// Match the input tool's own real-time location availability check.
// Unsupported chats keep the single WeChat location action.
static BOOL plusMayShare252(UIView *tool){
    SEL entries=NSSelectorFromString(@"entrys"),flag=NSSelectorFromString(@"location_real_time");
    if(!On176(G_actions_location)||!homeAllowed()||NSProcessInfo.processInfo.lowPowerModeEnabled||
       !plusSignature249(class_getInstanceMethod(tool.class,entries),'@',0))return NO;
    id flags=((id(*)(id,SEL))objc_msgSend)(tool,entries);
    return [flags isKindOfClass:NSClassFromString(@"MsgSendOpEntry")]&&
        plusSignature249(class_getInstanceMethod([flags class],flag),'B',0)&&
        ((BOOL(*)(id,SEL))objc_msgSend)(flags,flag);
}
static BOOL plusLocationSheet252(UIWindow *window,UIView *tool){
    SEL getter=NSSelectorFromString(@"delegate");
    return tool&&window&&!window.hidden&&window.tag==16800&&window.windowScene==tool.window.windowScene&&
        [window isKindOfClass:NSClassFromString(@"WCActionSheet")]&&
        plusSignature249(class_getInstanceMethod(window.class,getter),'@',0)&&
        ((id(*)(id,SEL))objc_msgSend)(window,getter)==tool;
}
static BOOL plusClaim252(NSUInteger live,NSUInteger generation,BOOL valid,BOOL used,
                         NSUInteger index,NSUInteger count,BOOL disabled){
    return live==generation&&plusCanChoose249(used,!valid,(NSInteger)index,count,disabled);
}
static UIWindow *plusVisibleSheet252(UIWindowScene *scene){
    UIWindow *only=nil;
    Class cls=NSClassFromString(@"WCActionSheet");
    for(UIWindow *window in scene.windows){
        if(window.hidden||![window isKindOfClass:cls])continue;
        if(only)return nil;
        only=window;
    }
    return only;
}
@implementation WCDPlusSelection252
- (UIControl *)liveCommand249:(NSUInteger)index{
    WCDPlusBinding252 *binding=self.binding;
    UIView *panel=self.panel,*tool=binding.tool;
    UIViewController *owner=self.owner;
    if(![binding current:self.generation]||!owner||!panel||panel.superview!=tool||
       plusPanel252(tool)!=panel||!plusOffscreen252(panel)||plusOwner249(panel)!=owner||
       index>=self.titles.count||![self.rows containsObject:@(index)]||
       ![plusRows250(self.titles) isEqualToArray:self.rows])return nil;
    SEL delegate=NSSelectorFromString(@"m_delegate");
    if(!plusSignature249(class_getInstanceMethod(owner.class,delegate),'@',0)||
       ((id(*)(id,SEL))objc_msgSend)(owner,delegate)!=tool)return nil;
    NSUInteger count=((NSUInteger(*)(id,SEL))objc_msgSend)(owner,NSSelectorFromString(@"numberOfAttachment"));
    if(count!=self.titles.count||count!=self.controls.count)return nil;
    NSArray<UIControl *> *items=self.detached?self.controls:plusButtons249(panel,owner);
    if(items.count!=count)return nil;
    for(NSUInteger i=0;i<count;i++){
        UIControl *c=items[i];
        if(c.tag!=18000+(NSInteger)i||!plusControl249(c,owner)||(self.detached&&c.superview)||
           ![self.titles[i] isEqualToString:plusTitle249(c,owner)])return nil;
    }
    UIControl *control=items[index];
    return control.enabled&&control.userInteractionEnabled?control:nil;
}
- (void)select:(NSUInteger)index choice:(WCGCallRole652)choice{
    WCDPlusBinding252 *binding=self.binding;
    if(!NSThread.isMainThread||!plusClaim252(binding.generation,self.generation,binding&&!binding.retired,
       self.used,index,self.titles.count,index>=self.controls.count||!self.controls[index].enabled))return;
    self.used=YES;
    UIViewController *owner=self.owner;
    UIControl *control=nil;
    @try{control=[self liveCommand249:index];}@catch(__unused NSException *ex){}
    if(!control||!owner){plusStale252++;plusPhase252=@"stale";return;}
    UIWindow *base=binding.base;
    UIWindowScene *scene=base.windowScene;
    WCGCallTap652 *tap=nil;
    if(choice!=WCGCallUnknown652){
        if((choice!=WCGSendPlace663&&choice!=WCGSharePlace663)||!plusMayShare252(binding.tool)||
           !plusLocationName252(self.titles[index]))return;
        // Never pass a choice to an existing or later, unrelated action sheet.
        for(UIWindow *w in scene.windows)
            if(!w.hidden&&[w isKindOfClass:NSClassFromString(@"WCActionSheet")])return;
        UIButton *source=binding.button;
        CGRect rect=[source convertRect:source.bounds toView:base];
        WCGCallTap652 *prior=objc_getAssociatedObject(scene,&CallTapKey652);
        plusLocation251(binding.chat,base,rect);
        tap=objc_getAssociatedObject(scene,&CallTapKey652);
        if(tap==prior||tap.kind!=WCGLocation663||tap.page!=binding.chat)tap=nil;
        plusChoices252++;
    }
    plusSent252++;plusPhase252=@"action";
    [control sendAction:NSSelectorFromString(@"OnAttachmentClicked:") to:owner forEvent:nil];
    // The presentation observer runs on the next main turn. Only permit
    // delivery to the single new window returned by this exact invocation.
    UIWindow *sheet=tap?plusVisibleSheet252(scene):nil;
    if(plusLocationSheet252(sheet,binding.tool)&&[binding current:self.generation]){
        __weak WCDPlusBinding252 *weakBinding=binding;
        NSUInteger generation=self.generation;
        tap.choiceSheet252=sheet;
        tap.choice252=choice;
        __weak UIWindow *weakSheet=sheet;
        tap.current252=^BOOL{return [weakBinding current:generation]&&plusLocationSheet252(weakSheet,weakBinding.tool);};
    }
}
- (UIAction *)action:(NSString *)title image:(UIImage *)image index:(NSUInteger)i
              choice:(WCGCallRole652)choice disabled:(BOOL)disabled{
    UIAction *action=[UIAction actionWithTitle:title image:image identifier:nil handler:^(__unused UIAction *sender){
        [self select:i choice:choice];
    }];
    if(disabled)action.attributes=UIMenuElementAttributesDisabled;
    return action;
}
- (NSArray<UIMenuElement *> *)elements{
    NSMutableArray *items=[NSMutableArray array];
    WCDPlusScreen253 *screen=[WCDPlusScreen253 new];
    screen.generation=self.generation;
    screen.binding=self.binding;
    self.screen=screen;
    UIWindow *base=self.binding.base;
    UIButton *button=self.binding.button;
    CGRect rect=[button convertRect:button.bounds toView:base];
    CGRect safe=UIEdgeInsetsInsetRect(base.bounds,base.safeAreaInsets);
    CGFloat room=MAX(CGRectGetMinY(rect)-CGRectGetMinY(safe),CGRectGetMaxY(safe)-CGRectGetMaxY(rect));
    NSUInteger capacity=plusCapacity252(room,[UIFont preferredFontForTextStyle:UIFontTextStyleBody].lineHeight);
    BOOL usable=NO;
    for(NSNumber *slot in self.rows){
        NSUInteger i=slot.unsignedIntegerValue;
        UIControl *button=self.controls[i];
        NSString *name=self.titles[i];
        BOOL disabled=!button.enabled||!button.userInteractionEnabled;
        if(!disabled)usable=YES;
        UIImage *icon=plusIcon249(button,self.owner);
        if(!disabled&&plusLocationName252(name)&&plusMayShare252(self.binding.tool)){
            BOOL en=[name isEqualToString:@"Location"];
            BOOL trad=!en&&![name isEqualToString:@"位置"];
            UIAction *send=[self action:en?@"Send Location":trad?@"傳送位置":@"发送位置"
                image:[UIImage systemImageNamed:@"mappin.and.ellipse"] index:i choice:WCGSendPlace663 disabled:NO];
            UIAction *share=[self action:en?@"Share Real-Time Location":trad?@"分享即時位置":@"共享实时位置"
                image:[UIImage systemImageNamed:@"location"] index:i choice:WCGSharePlace663 disabled:NO];
            // A real submenu lets UIKit handle the attachment, highlight,
            // selection and dismissal, including navigation via More.
            [items addObject:[UIMenu menuWithTitle:name image:icon identifier:nil options:0 children:@[send,share]]];
            screen.locationName=name;
            screen.secondary=@[send.title,share.title];
            plusLocations252++;
        }else{
            [items addObject:[self action:name image:icon index:i choice:WCGCallUnknown652 disabled:disabled]];
        }
    }
    if(!usable)return nil;
    NSArray<UIMenuElement *> *page=plusPages252(items,capacity);
    // Remember the title order for each native More level, including
    // layouts where the user moved Location past the first page.
    NSMutableArray *levels=[NSMutableArray array];
    NSArray<UIMenuElement *> *level=page;
    while(level.count&&levels.count<12){
        NSMutableArray *names=[NSMutableArray arrayWithCapacity:level.count];
        for(UIMenuElement *item in level)[names addObject:item.title];
        [levels addObject:names];
        UIMenu *more=(UIMenu *)level.lastObject;
        if(![more isKindOfClass:UIMenu.class]||![more.title isEqualToString:@"更多"])break;
        level=more.children;
    }
    screen.levels=levels;
    [screen begin];
    return page;
}
@end

@implementation WCDPlusBinding252
- (BOOL)current:(NSUInteger)generation{
    UIButton *button=self.button;
    UIView *tool=self.tool;
    return !self.retired&&!self.paused275&&self.generation==generation&&self.base&&self.base==tool.window&&
        button.window==self.base&&button.menu==self.menu&&button.showsMenuAsPrimaryAction&&
        button.enabled&&!button.hidden&&button.alpha>.01&&button.userInteractionEnabled&&
        [button isDescendantOfView:self.bar]&&self.bar.superview.superview==tool&&
        objc_getAssociatedObject(self.chat,&plusKey252)==self&&plusAllowed249(self.chat,tool);
}
- (void)invalidate:(NSNotification *)note{
    if(self.retired)return;
    WCDPlusScreen253 *screen=self.base?[plusScreens253 objectForKey:self.base]:nil;
    if([note.name isEqualToString:UISceneWillDeactivateNotification]&&
       screen.binding==self&&screen.generation==self.generation&&[screen attached275]){
        // The system keeps this menu alive in the app switcher. Releasing
        // the old list here would expose it beneath the active location page.
        self.paused275=YES;screen.revision++;screen.queued=NO;
        screen.contact275=nil;screen.pressedRow275=nil;screen.releasedRow277=nil;
        screen.handoff.foldEnd=0;
        [screen.handoff syncBackdrop];
        plusParked275++;
        return;
    }
    self.paused275=NO;
    plusEndLocation259(self);
    self.generation++;
}
- (void)activate275:(NSNotification *)note{
    if(!self.paused275||self.retired||note.object!=self.base.windowScene)return;
    self.paused275=NO;
    WCDPlusScreen253 *screen=[plusScreens253 objectForKey:self.base];
    if(screen.binding==self&&objc_getAssociatedObject(self.chat,&plusKey252)==self&&
       [screen active]&&[screen attached275]){
        [screen.handoff syncBackdrop];
        [screen schedule];
        plusResumed275++;
        return;
    }
    plusLost275++;
    [self invalidate:note];
}
- (NSArray<UIMenuElement *> *)commands:(NSUInteger)generation{
    UIView *panel=plusPrepare252(self.tool);
    if(!panel){plusPhase252=@"panel";return nil;}
    UIViewController *owner=plusOwner249(panel);
    SEL delegate=NSSelectorFromString(@"m_delegate");
    if(!owner||!plusSignature249(class_getInstanceMethod(owner.class,delegate),'@',0)||
       ((id(*)(id,SEL))objc_msgSend)(owner,delegate)!=self.tool){plusPhase252=@"owner";return nil;}
    NSArray<UIControl *> *controls=plusControls252(panel,owner);
    if(!controls.count){plusPhase252=@"controls";return nil;}
    NSMutableArray<NSString *> *titles=[NSMutableArray arrayWithCapacity:controls.count];
    for(UIControl *button in controls){
        NSString *title=plusTitle249(button,owner);
        if(!title||[titles containsObject:title]){plusPhase252=@"title";return nil;}
        [titles addObject:title];
    }
    WCDPlusSelection252 *select=[WCDPlusSelection252 new];
    select.binding=self;select.owner=owner;select.panel=panel;select.generation=generation;
    select.controls=controls;select.detached=controls.firstObject.superview==nil;
    select.titles=titles;select.rows=plusRows250(titles);
    if(!select.rows.count){plusPhase252=@"empty";return nil;}
    return [select elements];
}
- (NSArray<UIMenuElement *> *)provide{
    if(!NSThread.isMainThread||self.preparing||![self current:self.generation])return nil;
    self.preparing=YES;
    NSUInteger generation=++self.generation;
    NSArray<UIMenuElement *> *commands=nil;
    @try{commands=[self commands:generation];}
    @catch(__unused NSException *e){plusPhase252=@"exception";}
    @finally{self.preparing=NO;}
    if(![self current:generation])return nil;
    if(commands.count){plusMenus252++;plusPhase252=@"menu";return commands;}
    // No automatic fallthrough, not even during fast re-open or dismissal.
    // Permit manual recovery only through a known original toggle.
    plusFailed252++;
    if(!self.removed)return nil;
    __weak WCDPlusBinding252 *weakBinding=self;
    return @[[UIAction actionWithTitle:@"使用微信面板" image:[UIImage systemImageNamed:@"square.grid.2x2"]
        identifier:nil handler:^(__unused UIAction *action){
            WCDPlusBinding252 *binding=weakBinding;
            if(![binding current:generation]||!binding.removed)return;
            binding.generation++;
            plusNative252++;
            [binding.button sendAction:plusToggle252() to:binding.tool forEvent:nil];
        }]];
}
- (void)reserve{
    UIButton *button=self.button;
    if(self.retired||!self.menu||button.menu!=self.menu)return;
    if(!button.showsMenuAsPrimaryAction)button.showsMenuAsPrimaryAction=YES;
    // Some button subclasses also deliver touchUpInside during a second
    // tap. Suspend just the input tool's verified toggle, never all targets.
    if(plusHasToggle252(button,self.tool)){
        [button removeTarget:self.tool action:plusToggle252() forControlEvents:UIControlEventTouchUpInside];
        self.removed=YES;
    }
}
- (void)bind{
    UIButton *button=self.button;
    self.oldPrimary=button.showsMenuAsPrimaryAction;
    self.oldContext=button.contextMenuInteractionEnabled;
    SEL getOrder=NSSelectorFromString(@"preferredMenuElementOrder");
    SEL setOrder=NSSelectorFromString(@"setPreferredMenuElementOrder:");
    self.fixedOrder=plusSignature249(class_getInstanceMethod(button.class,getOrder),'q',0)&&
        plusSignature249(class_getInstanceMethod(button.class,setOrder),'v','q');
    if(self.fixedOrder)self.oldOrder=((NSInteger(*)(id,SEL))objc_msgSend)(button,getOrder);
    __weak WCDPlusBinding252 *weakBinding=self;
    UIDeferredMenuElement *items=[UIDeferredMenuElement elementWithUncachedProvider:
        ^(void (^completion)(NSArray<UIMenuElement *> *)){
            NSArray *commands=nil;
            @try{commands=[weakBinding provide];}
            @catch(__unused NSException *e){plusFailed252++;plusPhase252=@"provider";}
            completion(commands?:@[]);
        }];
    UIMenu *menu=[UIMenu menuWithTitle:@"" children:@[items]];
    self.menu=menu;
    button.menu=menu;
    if(!button.menu){[self detach];return;}
    self.menu=button.menu;
    if(self.fixedOrder)((void(*)(id,SEL,NSInteger))objc_msgSend)(button,setOrder,WCDOrderFixed252);
    [self reserve];
    [NSNotificationCenter.defaultCenter addObserver:self selector:@selector(invalidate:)
        name:UISceneWillDeactivateNotification object:self.base.windowScene];
    [NSNotificationCenter.defaultCenter addObserver:self selector:@selector(activate275:)
        name:UISceneDidActivateNotification object:self.base.windowScene];
    [NSNotificationCenter.defaultCenter addObserver:self selector:@selector(invalidate:)
        name:UISceneDidDisconnectNotification object:self.base.windowScene];
    plusBindings252++;plusPhase252=@"bound";
}
- (void)detach{
    if(self.retired)return;
    plusEndLocation259(self);
    self.retired=YES;self.generation++;
    [NSNotificationCenter.defaultCenter removeObserver:self];
    UIButton *button=self.button;
    UIView *tool=self.tool;
    if(self.menu&&button&&(!button.menu||button.menu==self.menu)){
        button.menu=nil;
        button.showsMenuAsPrimaryAction=self.oldPrimary;
        button.contextMenuInteractionEnabled=self.oldContext;
        if(self.fixedOrder){
            SEL getOrder=NSSelectorFromString(@"preferredMenuElementOrder");
            if(((NSInteger(*)(id,SEL))objc_msgSend)(button,getOrder)==WCDOrderFixed252)
                ((void(*)(id,SEL,NSInteger))objc_msgSend)(button,NSSelectorFromString(@"setPreferredMenuElementOrder:"),self.oldOrder);
        }
    }
    if(self.removed&&tool&&button&&!plusHasToggle252(button,tool))
        [button addTarget:tool action:plusToggle252() forControlEvents:UIControlEventTouchUpInside];
    self.menu=nil;
    if(self.chat&&objc_getAssociatedObject(self.chat,&plusKey252)==self)
        objc_setAssociatedObject(self.chat,&plusKey252,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    plusStops252++;
}
@end

static void attachmentStop249(UIViewController *chat){
    WCDPlusBinding252 *binding=objc_getAssociatedObject(chat,&plusKey252);
    [binding detach];
}
static void plusSync252(UIViewController *chat,UIView *tool,UIView *bar){
    if(!isChat(chat))return;
    WCDPlusBinding252 *old=objc_getAssociatedObject(chat,&plusKey252);
    if(old.preparing||old.retired)return;
    if(!On176(G_actions_plus)||!tool.window||tool.superview!=chat.viewIfLoaded||
       !bar||bar.superview.superview!=tool||!bar.window){
        [old detach];return;
    }
    if(![UIDeferredMenuElement respondsToSelector:@selector(elementWithUncachedProvider:)])return;
    UIButton *button=plusButton252(tool,bar,old.tool==tool&&old.removed?old.button:nil);
    if(old&&button&&old.button==button&&old.base==tool.window&&old.tool==tool&&old.bar==bar&&old.menu){
        // A host can clear menu during reconfiguration but leave primary
        // action enabled. Repair our binding without rearming the grid.
        if(!button.menu){
            old.preparing=YES;
            old.generation++;
            @try{button.menu=old.menu;}
            @finally{old.preparing=NO;}
        }
        if(button.menu==old.menu){[old reserve];return;}
    }
    [old detach];
    if(!button||button.menu||button.showsMenuAsPrimaryAction||chat.isMovingFromParentViewController||
       chat.isBeingDismissed||objc_getAssociatedObject(chat,&EmptyChatLeavingKey)||
       (chat.navigationController&&chat.navigationController.topViewController!=chat))return;
    WCDPlusBinding252 *binding=[WCDPlusBinding252 new];
    binding.chat=chat;binding.tool=tool;binding.base=tool.window;binding.button=button;binding.bar=bar;
    binding.preparing=YES;
    objc_setAssociatedObject(chat,&plusKey252,binding,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    @try{[binding bind];}
    @catch(__unused NSException *e){[binding detach];plusPhase252=@"bind-error";}
    @finally{binding.preparing=NO;}
}
static void plusRefresh252(UIViewController *chat){
    @try{
        UIView *tool=remarkChild538(chat.viewIfLoaded,@"MMInputToolView");
        UIView *container=remarkChild538(tool,@"InputToolContainerView");
        plusSync252(chat,tool,remarkChild538(container,@"InputToolViewBar"));
    }@catch(__unused NSException *e){plusPhase252=@"refresh";}
}
static void plusBar252(UIView *bar){
    UIView *tool=bar.superview.superview;
    if(![tool isKindOfClass:NSClassFromString(@"MMInputToolView")])return;
    UIResponder *candidate=tool.superview.nextResponder;
    if([candidate isKindOfClass:UIViewController.class])plusSync252((UIViewController *)candidate,tool,bar);
}
static void plusLayout252(UIView *bar,SEL cmd){
    plusBarLayout252(bar,cmd);
    if(!NSThread.isMainThread||!bar.window||!On176(G_actions_plus))return;
    @try{plusBar252(bar);}@catch(__unused NSException *e){plusPhase252=@"layout";}
}
// Recheck a replacement SwiftUI host before the existing event observer
// forwards touch-down. Never wait for release, move a menu, or consume touches.
static void plusTouch252(UIWindow *base,UITouch *touch){
    if(touch.window!=base||!On176(G_actions_plus))return;
    UIView *v=touch.view;
    Class barClass=NSClassFromString(@"InputToolViewBar");
    if(!barClass)return;
    for(NSUInteger i=0;v&&i<16;i++,v=v.superview){
        if([v isKindOfClass:UITableViewCell.class])break;
        if(![v isKindOfClass:barClass])continue;
        UIView *tool=v.superview.superview;
        if([tool isKindOfClass:NSClassFromString(@"MMInputToolView")])
            plusSync252(diagCurrent(base),tool,v);
        break;
    }
}
static void attachmentInstall250(void){
    Class cls=NSClassFromString(@"InputToolViewBar");
    if(cls&&cls!=UIView.class&&[cls isSubclassOfClass:UIView.class])
        install(cls,@selector(layoutSubviews),(IMP)plusLayout252,(IMP *)&plusBarLayout252);
}
