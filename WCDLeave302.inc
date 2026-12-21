// WeChat presents exit-group as a page sheet in the base window. The clear
// history route uses a separate window with a scroll view. Here the actual
// stack, checkmark and buttons stay in their native parent for the entire
// presentation; the plugin never dispatches a business action.
static char LeaveSource302,LeaveState302;
static NSUInteger leaveOpens302,leaveReturns302,leaveBackdrops302,leaveRestores302,leaveAnchored302;
static void leaveReport302(NSMutableString *out){
    [out appendFormat:@"leave302 opens=%lu anchored=%lu returns=%lu outside=%lu restored=%lu\n",
        (unsigned long)leaveOpens302,(unsigned long)leaveAnchored302,(unsigned long)leaveReturns302,
        (unsigned long)leaveBackdrops302,(unsigned long)leaveRestores302];
}
@interface WCDLeaveSource302 : NSObject
@property(nonatomic,weak) UIViewController *owner;
@property(nonatomic,weak) UITableViewCell *row;
@property(nonatomic) CFTimeInterval time;
@end
@implementation WCDLeaveSource302
@end
static void leaveRemember302(UIViewController *owner,UITableViewCell *cell){
    UIWindow *window=cell.window;
    if(!window||owner.viewIfLoaded.window!=window||!On176(G_actions_clear))return;
    WCDLeaveSource302 *source=[WCDLeaveSource302 new];
    source.owner=owner;source.row=cell;source.time=CACurrentMediaTime();
    objc_setAssociatedObject(window,&LeaveSource302,source,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
}
static BOOL leaveSourceValid302(WCDLeaveSource302 *source,UIWindow *window){
    UITableViewCell *cell=source.row;
    return window&&cell&&cell.window==window&&source.owner.viewIfLoaded.window==window&&
        groupRoomKind545(source.owner)==WCGGroupRoomSettings545&&isWithin(cell,source.owner.viewIfLoaded)&&
        (menuRowHasTitle549(cell,@"退出群聊")||menuRowHasTitle549(cell,@"删除并退出"))&&
        CGRectIntersectsRect([cell convertRect:cell.bounds toView:window],window.bounds);
}
static WCDLeaveRect302 leaveRect302(UIView *v,UIView *sheet){
    CGRect r=v==sheet?v.bounds:[v convertRect:v.bounds toView:sheet];
    return (WCDLeaveRect302){r.origin.x,r.origin.y,r.size.width,r.size.height};
}
static BOOL leaveText302(UIView *root,NSString *expected){
    NSUInteger budget=18;
    return groupActionView547(root,expected,0,&budget)!=nil;
}
static BOOL leaveCheckbox302(UIView *view){
    for(UIView *child in view.subviews){
        if(![child isKindOfClass:UIStackView.class])continue;
        for(UIView *v in ((UIStackView *)child).arrangedSubviews){
            if(v.hidden||![v isKindOfClass:UILabel.class])continue;
            NSString *s=labelText((UILabel *)v);
            if([s containsString:@"退出群聊"]&&[s containsString:@"聊天记录"])return YES;
        }
    }
    return NO;
}
@interface WCDLeaveSheet302 : NSObject
@property(nonatomic,weak) UIView *sheet,*board,*outer,*provider;
@property(nonatomic,weak) UIViewController *controller;
@property(nonatomic,weak) UIControl *cancel,*shade;
@property(nonatomic,strong) WCDLeaveSource302 *source;
@property(nonatomic,strong) UIView *glass;
@property(nonatomic,strong) UIColor *savedFill;
@property(nonatomic,strong) NSArray<WCGMessageClip610 *> *clips;
@property(nonatomic,strong) UIViewPropertyAnimator *exitAnimator;
@property(nonatomic) BOOL savedOpaque,closing,retired,placed;
@property(nonatomic) CGPoint originalCenter,placedCenter;
- (void)restore;
- (void)close:(BOOL)outside;
@end
@implementation WCDLeaveSheet302
- (BOOL)owned {
    return !_retired&&_sheet&&_board&&_outer&&_provider&&
        objc_getAssociatedObject(_sheet,&LeaveState302)==self&&
        objc_getAssociatedObject(_provider,&LeaveState302)==self&&
        _sheet.superview==_board&&_board.superview==_outer&&_outer.superview==_provider;
}
- (void)restore {
    if(_retired)return;
    _retired=YES;
    [_cancel removeTarget:self action:@selector(tapped:) forControlEvents:UIControlEventTouchUpInside];
    [_shade removeTarget:self action:@selector(tapped:) forControlEvents:UIControlEventTouchUpInside];
    if(_exitAnimator.state==UIViewAnimatingStateActive)[_exitAnimator stopAnimation:YES];
    _exitAnimator=nil;
    [UIView performWithoutAnimation:^{
        if(self.closing){
            self.board.transform=CGAffineTransformIdentity;
            self.board.alpha=1;
        }
        for(WCGMessageClip610 *clip in self.clips)[clip restore];
        [self.glass removeFromSuperview];
        if(self.placed&&CGPointEqualToPoint(self.outer.center,self.placedCenter))self.outer.center=self.originalCenter;
        if(self.savedFill&&[self.board.backgroundColor isEqual:UIColor.clearColor]){
            self.board.backgroundColor=self.savedFill;
            self.board.opaque=self.savedOpaque;
        }
    }];
    for(id obj in @[_controller?:NSNull.null,_provider?:NSNull.null,_sheet?:NSNull.null])
        if(obj!=NSNull.null&&objc_getAssociatedObject(obj,&LeaveState302)==self)
            objc_setAssociatedObject(obj,&LeaveState302,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    leaveRestores302++;
}
- (void)fold {
    UIView *board=_board,*outer=_outer;
    CGPoint local=[_glass convertPoint:CGPointMake(CGRectGetMidX(_glass.bounds),CGRectGetMidY(_glass.bounds)) toView:board];
    CGPoint point=[board convertPoint:local toView:outer];
    point.y+=24;
    if(leaveSourceValid302(_source,outer.window)){
        UITableViewCell *row=_source.row;
        point=[row convertPoint:CGPointMake(CGRectGetMidX(row.bounds),CGRectGetMidY(row.bounds)) toView:outer];
    }
    confirmationFold302(board,point,local,.44,.26);
}
- (void)tapped:(UIControl *)sender {
    if(sender==_cancel||sender==_shade)[self close:sender==_shade];
}
- (void)close:(BOOL)outside {
    if(_closing||![self owned]||!_sheet.window||UIAccessibilityIsReduceMotionEnabled())return;
    _closing=YES;leaveReturns302++;
    if(outside)leaveBackdrops302++;
    __weak typeof(self) weak=self;
    _exitAnimator=confirmationReturn302(outside,^{[weak fold];});
    _exitAnimator.userInteractionEnabled=NO;
    [_exitAnimator addCompletion:^(__unused UIViewAnimatingPosition position){
        // Tapping outside is only a hint. If WeChat keeps the page, keep
        // its original controls usable. Never call Cancel or Exit ourselves.
        dispatch_async(dispatch_get_main_queue(),^{
            WCDLeaveSheet302 *live=weak;
            if(![live owned]||!live.closing||!live.sheet.window||live.controller.isBeingDismissed||
               live.controller.navigationController.isBeingDismissed)return;
            live.exitAnimator=nil;live.closing=NO;
            [UIView performWithoutAnimation:^{
                live.board.transform=CGAffineTransformIdentity;live.board.alpha=1;
            }];
        });
    }];
    [_exitAnimator startAnimation];
}
- (void)place:(CGRect)box safe:(CGRect)safe first:(BOOL)first {
    UIView *outer=_outer,*board=_board;
    // Move the outermost constrained ancestor, so visual and native hit
    // regions stay together. Only the inner board owns the spring.
    CGRect local=[_sheet convertRect:box toView:outer];
    CGRect visual=CGRectOffset(local,outer.frame.origin.x-outer.bounds.origin.x,outer.frame.origin.y-outer.bounds.origin.y);
    CGRect target=clearSheetCenteredFrame554(outer.frame,visual,safe);
    CGPoint center=CGPointMake(CGRectGetMidX(target),CGRectGetMidY(target));
    if(!_placed||!CGPointEqualToPoint(outer.center,_placedCenter))_originalCenter=outer.center;
    _placed=YES;_placedCenter=center;
    [UIView performWithoutAnimation:^{
        if(!CGPointEqualToPoint(outer.center,center))outer.center=center;
        if(settingsHasFill530(board)){
            self.savedFill=board.backgroundColor;self.savedOpaque=board.opaque;
            board.backgroundColor=UIColor.clearColor;board.opaque=NO;
        }
        if(self.glass.superview!=self.sheet)[self.sheet insertSubview:self.glass atIndex:0];
        if(!CGRectEqualToRect(self.glass.frame,box))self.glass.frame=box;
        for(WCGMessageClip610 *clip in self.clips)[clip apply];
    }];
    if(!first)return;
    leaveOpens302++;
    if(UIAccessibilityIsReduceMotionEnabled())return;
    [UIView performWithoutAnimation:^{[self fold];}];
    confirmationSpring302(NO,^{board.transform=CGAffineTransformIdentity;board.alpha=1;},nil);
}
@end

static BOOL leaveBind302(UIView *sheet,WCDLeaveSheet302 *live){
    UIWindow *window=sheet.window;
    UIView *board=sheet.superview,*outer=board.superview,*provider=outer.superview;
    if(!window||!On176(G_master)||!On176(G_actions_clear)||!globalGlassEnabled544()||
       provider.class!=NSClassFromString(@"MMPageSheetProviderView")||board.class!=UIView.class||
       outer.class!=UIView.class||outer.clipsToBounds||!goodRect(provider.bounds)||
       !CGAffineTransformIsIdentity(outer.transform)||!CGAffineTransformIsIdentity(board.transform)||
       !CGAffineTransformIsIdentity(sheet.transform)||!addressBookNeutral558(board)||
       !contactCardSameFrame566(sheet.frame,board.bounds)||!contactCardSameFrame566(board.frame,outer.bounds))return NO;
    UIViewController *controller=nil;
    for(UIResponder *p=provider.nextResponder;p;p=p.nextResponder){
        if([p isKindOfClass:UIViewController.class]){controller=(UIViewController *)p;break;}
        if([p isKindOfClass:UIWindow.class])break;
    }
    if(!controller||controller.class!=NSClassFromString(@"MMPageSheetContainerViewController"))return NO;
    if(!live&&(controller.isBeingDismissed||controller.navigationController.isBeingDismissed))return NO;
    UIStackView *stack=nil;
    for(UIView *v in sheet.subviews)if([v isKindOfClass:UIStackView.class]&&!v.hidden){
        if(stack)return NO;
        stack=(UIStackView *)v;
    }
    NSArray<UIView *> *rows=stack.arrangedSubviews;
    if(rows.count<4||rows.count>5||![rows[0] isKindOfClass:UILabel.class]||
       ![rows[1] isKindOfClass:UILabel.class]||![rows[2] isKindOfClass:UIButton.class]||
       ![rows[3] isKindOfClass:UIStackView.class])return NO;
    for(NSUInteger i=0;i<4;i++)if(rows[i].hidden)return NO;
    if(rows.count==5&&rows[4].class!=NSClassFromString(@"MMUISpacer"))return NO;
    // DeleteContactConfirmActionSheet also handles unrelated destructive
    // prompts. Require the group-specific title AND opt-in label.
    if(![labelText((UILabel *)rows[0]) hasPrefix:@"即将退出群聊"]||!leaveCheckbox302(rows[2]))return NO;
    NSArray<UIView *> *buttons=((UIStackView *)rows[3]).arrangedSubviews;
    if(buttons.count!=2||![buttons[0] isKindOfClass:UIButton.class]||![buttons[1] isKindOfClass:UIButton.class]||
       buttons[0].hidden||buttons[1].hidden||!leaveText302(buttons[0],@"取消")||!leaveText302(buttons[1],@"退出"))return NO;
    UIControl *shade=nil;
    for(UIView *v in provider.subviews){
        if(![v isKindOfClass:UIButton.class]||v.hidden||!contactCardSameFrame566(v.frame,provider.bounds))continue;
        if(shade)return NO;
        shade=(UIControl *)v;
    }
    if(!shade)return NO;
    CGRect safe=[window convertRect:UIEdgeInsetsInsetRect(window.bounds,window.safeAreaInsets) toView:provider];
    safe=CGRectIntersection(safe,provider.bounds);
    WCDLeaveRect302 shape;
    if(!goodRect(safe)||!leaveGeometry302(leaveRect302(sheet,sheet),safe.size.width,safe.size.height,
       leaveRect302(rows[0],sheet),leaveRect302(rows[1],sheet),leaveRect302(rows[2],sheet),
       leaveRect302(buttons[0],sheet),leaveRect302(buttons[1],sheet),&shape))return NO;
    CGRect box=CGRectMake(shape.x,shape.y,shape.w,shape.h);
    BOOL first=!live;
    if(first){
        if(objc_getAssociatedObject(provider,&LeaveState302)||objc_getAssociatedObject(controller,&LeaveState302)||
           !settingsHasFill530(board)||board.alpha<.99||!groupRoomNoExistingGlass545(sheet,sheet,44))return NO;
        UIView *glass=contactCardsNewGlass531(box,32);
        if(!glass)return NO;
        glass.userInteractionEnabled=NO;glass.accessibilityElementsHidden=YES;
        live=[WCDLeaveSheet302 new];
        live.sheet=sheet;live.outer=outer;live.board=board;live.provider=provider;live.controller=controller;
        live.cancel=(UIControl *)buttons[0];live.shade=shade;live.glass=glass;
        live.clips=@[messageClip610(buttons[0],MIN(24,buttons[0].bounds.size.height/2),NO),
                     messageClip610(buttons[1],MIN(24,buttons[1].bounds.size.height/2),NO)];
        WCDLeaveSource302 *source=objc_getAssociatedObject(window,&LeaveSource302);
        objc_setAssociatedObject(window,&LeaveSource302,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
        if(source&&CACurrentMediaTime()-source.time<2&&leaveSourceValid302(source,window)){
            live.source=source;leaveAnchored302++;
        }
        for(id obj in @[sheet,provider,controller])
            objc_setAssociatedObject(obj,&LeaveState302,live,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
        [live.cancel addTarget:live action:@selector(tapped:) forControlEvents:UIControlEventTouchUpInside];
        [shade addTarget:live action:@selector(tapped:) forControlEvents:UIControlEventTouchUpInside];
    }else if(![live owned]||live.controller!=controller||live.shade!=shade||live.cancel!=buttons[0]||
             live.clips.lastObject.view!=buttons[1])return NO;
    [live place:box safe:safe first:first];
    return YES;
}
static void leaveSync302(UIView *sheet){
    static __thread BOOL busy;
    if(!sheet||busy||!NSThread.isMainThread||sheet.class!=NSClassFromString(@"DeleteContactConfirmActionSheet"))return;
    WCDLeaveSheet302 *live=objc_getAssociatedObject(sheet,&LeaveState302);
    busy=YES;
    @try{
        if(!sheet.window){[live restore];return;}
        if(live.closing||sheet.window.windowScene.activationState!=UISceneActivationStateForegroundActive)return;
        if(!leaveBind302(sheet,live))[live restore];
    }@catch(__unused NSException *e){
        WCDLeaveSheet302 *state=objc_getAssociatedObject(sheet,&LeaveState302);
        [state restore];
    }@finally{busy=NO;}
}
static void (*leaveLayoutIMP302)(UIView *,SEL),(*leaveMoveIMP302)(UIView *,SEL);
static void (*leaveProviderIMP302)(UIView *,SEL);
static void (*leaveDismissIMP302)(UIViewController *,SEL,BOOL);
static void leaveLayout302(UIView *view,SEL cmd){
    leaveLayoutIMP302(view,cmd);
    leaveSync302(view);
}
static void leaveMove302(UIView *view,SEL cmd){
    leaveMoveIMP302(view,cmd);
    leaveSync302(view);
    if(!NSThread.isMainThread||!view.window)return;
    // The stack can receive its first proper button frames only after
    // didMoveToWindow. Check once when the parent has completed this pass.
    __weak UIView *pending=view;
    __weak UIWindow *window=view.window;
    dispatch_async(dispatch_get_main_queue(),^{
        UIView *sheet=pending;
        if(sheet.window&&sheet.window==window)leaveSync302(sheet);
    });
}
static void leaveProvider302(UIView *provider,SEL cmd){
    leaveProviderIMP302(provider,cmd);
    WCDLeaveSheet302 *state=objc_getAssociatedObject(provider,&LeaveState302);
    if(state)leaveSync302(state.sheet);
}
static void leaveDismiss302(UIViewController *page,SEL cmd,BOOL animated){
    WCDLeaveSheet302 *state=objc_getAssociatedObject(page,&LeaveState302);
    if(state&&(page.isBeingDismissed||page.navigationController.isBeingDismissed))[state close:NO];
    leaveDismissIMP302(page,cmd,animated);
}
static void leaveInstall302(void){
    Class sheet=NSClassFromString(@"DeleteContactConfirmActionSheet");
    Class provider=NSClassFromString(@"MMPageSheetProviderView");
    Class page=NSClassFromString(@"MMPageSheetContainerViewController");
    if(![sheet isSubclassOfClass:UIView.class]||![provider isSubclassOfClass:UIView.class]||
       ![page isSubclassOfClass:UIViewController.class])return;
    install(sheet,@selector(didMoveToWindow),(IMP)leaveMove302,(IMP *)&leaveMoveIMP302);
    install(sheet,@selector(layoutSubviews),(IMP)leaveLayout302,(IMP *)&leaveLayoutIMP302);
    install(provider,@selector(layoutSubviews),(IMP)leaveProvider302,(IMP *)&leaveProviderIMP302);
    badgeInstallLife(page,@selector(viewWillDisappear:),(IMP)leaveDismiss302,(IMP *)&leaveDismissIMP302);
}
