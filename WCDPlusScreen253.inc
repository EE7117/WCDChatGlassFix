// Presentation-only alignment for the chat attachment button's UIKit menu.
// UIKit owns both levels, touch handling, sizing and submenu placement.
static NSMapTable<UIWindow *,id> *plusScreens253;
static char plusTranslation258,plusMarked258;
static void (*plusContentWindow258)(UIView *,SEL);

typedef struct { CGFloat icon,text; } WCDPlusColumns258;
// One common icon center, one common title center. Equal outer margins
// enclose the widest icon and longest title, even on short-title rows.
static BOOL plusColumns258(CGFloat width,CGFloat icon,CGFloat text,WCDPlusColumns258 *columns){
    const CGFloat gap=10;
    if(!isfinite(width)||!isfinite(icon)||!isfinite(text)||icon<=0||text<=0||
       width<icon+gap+text+16)return NO;
    CGFloat left=(width-icon-gap-text)*.5;
    columns->icon=left+icon*.5;
    columns->text=left+icon+gap+text*.5;
    return YES;
}
static UIView *plusChild253(UIView *parent,NSString *className){
    UIView *only=nil;
    for(UIView *v in parent.subviews){
        if(v.hidden||![NSStringFromClass(v.class) isEqualToString:className])continue;
        if(only)return nil;
        only=v;
    }
    return only;
}
static CGFloat plusLeft258(UIView *view){
    // center and bounds are independent of our previous translation.
    return view.center.x-view.bounds.size.width*view.layer.anchorPoint.x;
}
static BOOL plusOwned258(UIView *view){
    if(!view)return NO;
    NSValue *prior=objc_getAssociatedObject(view,&plusTranslation258);
    return CGAffineTransformIsIdentity(view.transform)||
        (prior&&CGAffineTransformEqualToTransform(view.transform,prior.CGAffineTransformValue));
}
static BOOL plusTranslate258(UIView *view,CGFloat dx){
    CGAffineTransform t=CGAffineTransformMakeTranslation(dx,0);
    if(!plusOwned258(view)||CGAffineTransformEqualToTransform(view.transform,t))return NO;
    objc_setAssociatedObject(view,&plusTranslation258,[NSValue valueWithCGAffineTransform:t],OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    view.transform=t;
    return YES;
}
static void plusRestoreRow258(UIView *content){
    for(UIView *view in content.subviews){
        NSValue *prior=objc_getAssociatedObject(view,&plusTranslation258);
        if(!prior)continue;
        if(CGAffineTransformEqualToTransform(view.transform,prior.CGAffineTransformValue))
            view.transform=CGAffineTransformIdentity;
        objc_setAssociatedObject(view,&plusTranslation258,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    }
}

#import "WCDPlusLocation259.inc"
@interface WCDPlusScreen253 : NSObject
@property(nonatomic,copy) NSString *locationName;
@property(nonatomic,weak) UIView *sourceRow,*locationHeader,*locationFront,*pendingTitle274;
@property(nonatomic,strong) WCDPlusHandoff259 *handoff;
@property(nonatomic,weak) UITouch *contact275;
@property(nonatomic,weak) UIView *pressedRow275,*releasedRow277;
@property(nonatomic) CFTimeInterval releasedAt277,opened278;
@property(nonatomic) CGPoint down275;
@property(nonatomic) NSTimeInterval stamp275;
@property(nonatomic,weak) WCDPlusBinding252 *binding;
@property(nonatomic,copy) NSArray<NSArray<NSString *> *> *levels;
@property(nonatomic,copy) NSArray<NSString *> *secondary;
@property(nonatomic) NSUInteger generation,revision;
@property(nonatomic) BOOL queued,matched,subpage;
- (BOOL)active;
- (void)begin;
- (BOOL)attached275;
- (void)attachLocation274:(UIView *)header menu:(UIView *)menu;
- (UIView *)activeMenu274;
- (void)schedule;
@end

static void plusEndLocation259(WCDPlusBinding252 *binding){
    WCDPlusScreen253 *screen=binding.base?[plusScreens253 objectForKey:binding.base]:nil;
    if(screen.binding==binding){
        screen.releasedRow277=nil;
        screen.contact275=nil;screen.pressedRow275=nil;
        screen.revision++;screen.queued=NO;
    }
    if(screen.binding==binding)[screen.handoff finish];
}
#import "WCDPlusTap275.inc"

// Coalesce window attachment signals. Never request a layout from a layout
// callback, and never depend on the lifetime of a previous menu container.
static void plusWindow258(UIView *content,SEL cmd){
    plusContentWindow258(content,cmd);
    if(!NSThread.isMainThread)return;
    @try{
        UIWindow *base=content.window;
        if(!base){
            WCDPlusHandoff259 *effect=objc_getAssociatedObject(content,&plusLease259);
            [effect finish];
            plusDisclosure259(content,NO);
            if(objc_getAssociatedObject(content,&plusArrival259)){
                [content.layer removeAnimationForKey:plusTitle261];
                objc_setAssociatedObject(content,&plusArrival259,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
            }
        }
        WCDPlusScreen253 *screen=base?[plusScreens253 objectForKey:base]:nil;
        if(screen.locationName&&[NSStringFromClass(content.superview.class) isEqualToString:@"_UIContextMenuSubmenuTitleView"]&&
           !objc_getAssociatedObject(content,&plusArrival259)){
            objc_setAssociatedObject(content,&plusArrival259,@(CACurrentMediaTime()),OBJC_ASSOCIATION_RETAIN_NONATOMIC);
            if(screen.matched&&[screen active]){
                screen.pendingTitle274=content;
                plusAttachTitle261(screen.sourceRow,content,screen.locationName);
                [screen attachLocation274:content menu:[screen activeMenu274]];
            }
        }
        if(screen)[screen schedule];
        else if(objc_getAssociatedObject(content,&plusMarked258)){
            // UIKit may recycle this row for an unrelated menu. Remove only
            // translations this plugin wrote and only if still unchanged.
            [UIView performWithoutAnimation:^{plusRestoreRow258(content);}];
            objc_setAssociatedObject(content,&plusMarked258,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
        }
    }@catch(__unused NSException *e){}
}

@implementation WCDPlusScreen253
- (BOOL)active{
    WCDPlusBinding252 *binding=self.binding;
    UIWindow *base=binding.base;
    UIButton *button=binding.button;
    return binding&&!binding.retired&&!binding.paused275&&binding.generation==self.generation&&base&&button&&
        [plusScreens253 objectForKey:base]==self&&base==button.window&&button.menu==binding.menu&&
        binding.chat.viewIfLoaded.window==base&&binding.tool.window==base&&
        base.windowScene.activationState==UISceneActivationStateForegroundActive&&On176(G_actions_plus)&&
        (!binding.chat.navigationController||binding.chat.navigationController.topViewController==binding.chat);
}
// A scene transition does not necessarily dismiss the UIKit menu.
// Preserve only the exact title, list, menu and ownership we already verified.
- (BOOL)attached275{
    WCDPlusHandoff259 *effect=self.handoff;
    UIView *header=effect.header,*front=effect.front;
    UICollectionView *list=(UICollectionView *)header.superview.superview;
    return effect.backs&&header&&front&&header.window==self.binding.base&&
        !header.hidden&&!front.hidden&&!front.superview.hidden&&
        [list isKindOfClass:UICollectionView.class]&&list.superview==front&&
        front.superview.superview&&front.superview.superview==[self activeMenu274]&&
        objc_getAssociatedObject(header,&plusLease259)==effect&&
        plusHeader259(list,self.locationName)==header;
}
- (void)alignPage:(UIView *)page parents:(NSMutableArray<UIView *> *)parents{
    UIView *wrapper=plusChild253(page,@"UIView");
    UICollectionView *list=(UICollectionView *)plusChild253(wrapper,@"UICollectionView");
    NSArray<UICollectionViewCell *> *visible=list.visibleCells;
    if(!visible.count||visible.count>7)return;
    NSArray<UICollectionViewCell *> *cells=[visible sortedArrayUsingComparator:
        ^NSComparisonResult(UICollectionViewCell *a,UICollectionViewCell *b){
            return [@(CGRectGetMinY(a.frame)) compare:@(CGRectGetMinY(b.frame))];
        }];
    // Measure the actual foreground, not the full trailing width of UIStackView.
    // A submenu row can contain a second UIImageView for the disclosure glyph.
    NSMutableArray<NSString *> *titles=[NSMutableArray arrayWithCapacity:cells.count];
    NSMutableArray<UIView *> *icons=[NSMutableArray arrayWithCapacity:cells.count];
    NSMutableArray<UIView *> *stacks=[NSMutableArray arrayWithCapacity:cells.count];
    struct { CGFloat icon[7],text[7]; } centers={0};
    CGFloat maxIcon=0,maxText=0,width=CGRectGetWidth(list.bounds);
    for(NSUInteger i=0;i<cells.count;i++){
        UICollectionViewCell *cell=cells[i];
        UIView *content=plusChild253(cell,@"_UIContextMenuCellContentView");
        UIView *stack=plusChild253(content,@"UIStackView");
        UILabel *label=(UILabel *)plusChild253(stack,@"UILabel");
        if(!label.text.length||!label.font||!goodRect(label.bounds)||!goodRect(stack.bounds)||
           content.window!=self.binding.base||fabs(CGRectGetWidth(content.bounds)-width)>1||
           !CGAffineTransformIsIdentity(label.transform)||!plusOwned258(stack)||
           label.effectiveUserInterfaceLayoutDirection!=UIUserInterfaceLayoutDirectionLeftToRight||
           CGRectGetHeight(label.bounds)>label.font.lineHeight*1.5)return;
        UIView *icon=nil;
        for(UIView *v in content.subviews){
            if(v.hidden||![v isKindOfClass:UIImageView.class]||v.center.x>=plusLeft258(stack))continue;
            if(icon)return;
            icon=v;
        }
        if(!plusOwned258(icon)||!goodRect(icon.bounds))return;
        CGFloat glyphs=ceil([label.text sizeWithAttributes:@{NSFontAttributeName:label.font}].width);
        CGFloat room=CGRectGetWidth(label.bounds);
        if(!isfinite(glyphs)||glyphs<1||glyphs>room+1)return;
        CGFloat text=MIN(room,glyphs);
        CGFloat start=plusLeft258(stack)+plusLeft258(label);
        if(label.textAlignment==NSTextAlignmentCenter)start+=(room-text)*.5;
        if(label.textAlignment==NSTextAlignmentRight)start+=room-text;
        centers.icon[i]=plusLeft258(icon)+CGRectGetWidth(icon.bounds)*.5;
        centers.text[i]=start+text*.5;
        if(!isfinite(centers.icon[i])||!isfinite(centers.text[i]))return;
        maxIcon=MAX(maxIcon,CGRectGetWidth(icon.bounds));
        maxText=MAX(maxText,text);
        [titles addObject:label.text];[icons addObject:icon];[stacks addObject:stack];
    }
    // Match whole pages by their labels. Native submenus can overlap or
    // replace their parent while moving between levels. Depth is not identity.
    BOOL location=self.secondary&&[titles isEqualToArray:self.secondary];
    if(!location&&![self.levels containsObject:titles])return;
    if(self.locationName){
        if(location){
            self.locationFront=wrapper;
            self.locationHeader=plusHeader259(list,self.locationName);
            plusDisclosure259(self.locationHeader,YES);
        }else{
            [parents addObject:wrapper];
            for(NSUInteger i=0;i<titles.count;i++){
                UIView *content=stacks[i].superview;
                BOOL target=[titles[i] isEqualToString:self.locationName];
                plusDisclosure259(content,target);
                if(target)self.sourceRow=content;
            }
        }
    }
    WCDPlusColumns258 columns;
    if(!plusColumns258(width,maxIcon,maxText,&columns))return;
    __block BOOL changed=NO;
    [UIView performWithoutAnimation:^{
        for(NSUInteger i=0;i<icons.count;i++){
            UIView *icon=icons[i],*stack=stacks[i];
            objc_setAssociatedObject(stack.superview,&plusMarked258,@YES,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
            if(plusTranslate258(icon,columns.icon-centers.icon[i]))changed=YES;
            if(plusTranslate258(stack,columns.text-centers.text[i]))changed=YES;
        }
    }];
    if(!self.matched){self.matched=YES;plusMatched258++;}
    else if(changed)plusRecenter258++;
    if(location&&!self.subpage){self.subpage=YES;plusSubpages258++;}
    plusCentered258=cells.count;
}
- (UIView *)activeMenu274{
    // On a fast reopen an outgoing container can still be in the window.
    // Inspect only the frontmost active menu, never a cached prior root.
    UIView *root=nil;
    for(UIView *candidate in self.binding.base.subviews.reverseObjectEnumerator){
        if(candidate.hidden||candidate.alpha<.01||
           ![NSStringFromClass(candidate.class) isEqualToString:@"_UIContextMenuContainerView"])continue;
        root=candidate;break;
    }
    UIView *transition=plusChild253(root,@"_UIContextMenuPlatterTransitionView");
    return plusChild253(transition,@"_UIContextMenuView");
}
// Both entry points use the dwell transition, including its real title
// geometry and attachment time. The release marker only labels a completed
// match for the report. It cannot select a target or modify the animation.
- (void)startLocation277:(UIView *)source header:(UIView *)header front:(UIView *)front
                 parents:(NSArray<UIView *> *)parents{
    if(self.handoff.backs)return;
    WCDPlusHandoff259 *effect=plusStart259(source,header,front,parents);
    if(!effect)return;
    self.handoff=effect;
    plusMenuMs278=MAX(0,effect.arrival274-self.opened278)*1000;
    plusLastJoined278=NO;
    // A transition surface is optional. Its absence or a changed UIKit
    // hierarchy must not cancel the already running list handoff.
    @try{plusJoinOpening278(effect,self.binding.button);}
    @catch(__unused NSException *e){plusMorphErrors278++;}
    CFTimeInterval age=effect.arrival274-self.releasedAt277;
    if(source==self.releasedRow277&&age>=0&&age<.4)plusTapMatched277++;
    else plusOtherMatched277++;
    self.releasedRow277=nil;
    // One presentation check tied to this lease, not the coalesced cell
    // batches that can restart when UIKit adds the next submenu action.
    CFTimeInterval now=CACurrentMediaTime();
    CFTimeInterval delay=MAX(.013,effect.arrival274+.044-now);
    if(effect.foldEnd<=now+delay||parents.count!=1)return;
    __weak WCDPlusScreen253 *weak=self;
    __weak WCDPlusHandoff259 *ticket=effect;
    dispatch_after(dispatch_time(DISPATCH_TIME_NOW,(int64_t)(delay*NSEC_PER_SEC)),dispatch_get_main_queue(),^{
        WCDPlusScreen253 *screen=weak;
        WCDPlusHandoff259 *live=ticket;
        if(!live||screen.handoff!=live||!live.backs||live.concealed.count)return;
        @try{
            if([screen active]&&[screen attached275])
                [live guardFold277:live.front.superview at:CACurrentMediaTime()];
        }@catch(__unused NSException *e){}
    });
}
// The previous pass matched the entire primary page. Validate that same
// source and the native Location title without waiting for either action
// cell. No layout requests or visible-cell queries during didMoveToWindow.
- (void)attachLocation274:(UIView *)header menu:(UIView *)menu{
    UIView *source=self.sourceRow;
    if(!menu||!source||!header||self.handoff.backs||!self.matched||!self.locationName||
       ![self.levels.firstObject containsObject:self.locationName]||self.secondary.count!=2||
       UIAccessibilityIsReduceMotionEnabled()||UIAccessibilityIsVoiceOverRunning()||
       source.window!=self.binding.base||header.window!=source.window||
       !objc_getAssociatedObject(source,&plusMarked258)||objc_getAssociatedObject(header,&plusLease259)||
       !objc_getAssociatedObject(header,&plusArrival259))return;
    UICollectionView *list=(UICollectionView *)header.superview.superview;
    UIView *front=list.superview,*top=front.superview;
    UIView *oldList=source.superview.superview,*back=oldList.superview,*page=back.superview;
    if(![list isKindOfClass:UICollectionView.class]||![oldList isKindOfClass:UICollectionView.class]||
       top.superview!=menu||page.superview!=menu||page==top||page.hidden||back.hidden||top.hidden||
       ![NSStringFromClass(top.class) isEqualToString:@"_UIContextMenuListView"]||
       plusChild253(top,@"UIView")!=front||plusChild253(page,@"UIView")!=back||
       plusHeader259(list,self.locationName)!=header)return;
    UILabel *label=(UILabel *)plusChild253(plusChild253(source,@"UIStackView"),@"UILabel");
    if(![label.text isEqualToString:self.locationName])return;
    for(UIView *other in menu.subviews)
        if(other!=top&&other!=page&&!other.hidden&&
           [NSStringFromClass(other.class) isEqualToString:@"_UIContextMenuListView"])return;
    [self startLocation277:source header:header front:front parents:@[back]];
    if(self.handoff){self.pendingTitle274=nil;plusDirect274++;}
}
- (void)alignVisible{
    if(![self active])return;
    UIView *menu=[self activeMenu274];
    // UIKit sometimes attaches the heading before its label is populated.
    // Retry with the existing coalesced batch and the last verified row.
    if(self.pendingTitle274&&self.sourceRow&&!self.handoff.backs)
        [self attachLocation274:self.pendingTitle274 menu:menu];
    self.sourceRow=nil;self.locationHeader=nil;self.locationFront=nil;
    NSMutableArray<UIView *> *parents=[NSMutableArray array];
    for(UIView *page in menu.subviews){
        if(page.hidden||page.alpha<.01||![NSStringFromClass(page.class) isEqualToString:@"_UIContextMenuListView"])continue;
        [self alignPage:page parents:parents];
    }
    if(self.handoff.backs){
        UIView *header=self.handoff.header,*front=self.handoff.front;
        BOOL stillAttached=!self.locationHeader&&header&&menu&&front.superview.superview==menu&&
            !front.hidden&&!front.superview.hidden&&!header.hidden&&!header.superview.hidden&&
            header.window==self.binding.base&&
            [header isDescendantOfView:front]&&objc_getAssociatedObject(header,&plusLease259)==self.handoff;
        if(stillAttached||(header&&self.handoff.header==self.locationHeader&&self.handoff.front==self.locationFront)){
            [self.handoff syncBackdrop];
            return;
        }
        [self.handoff finish];
    }
    if(self.locationFront&&self.locationHeader&&self.sourceRow){
        [self startLocation277:self.sourceRow header:self.locationHeader front:self.locationFront parents:parents];
        if(!self.handoff)plusFallbackCount259++;
    }
}
- (void)schedule{
    if(self.queued)return;
    self.queued=YES;
    NSUInteger revision=++self.revision;
    __weak WCDPlusScreen253 *weak=self;
    // A provider, a fresh cell or an entire submenu may arrive first. Limit
    // checks to one batch per attachment, with no timer or drag-time writes.
    // Reuse the third check as the deadline fallback for a Location
    // handoff. The old 64 ms check preceded the fade, leaving 180 ms next.
    NSNumber *check=(self.pendingTitle274||self.handoff.backs)?@80:@64;
    for(NSNumber *delay in @[@0,@16,check,@180,@400]){
        dispatch_after(dispatch_time(DISPATCH_TIME_NOW,delay.longLongValue*NSEC_PER_MSEC),dispatch_get_main_queue(),^{
            WCDPlusScreen253 *screen=weak;
            if(!screen||screen.revision!=revision)return;
            screen.queued=NO;
            @try{[screen alignVisible];}
            @catch(__unused NSException *e){screen.revision++;}
        });
    }
}
- (void)begin{
    UIWindow *base=self.binding.base;
    if(!base)return;
    if(!plusScreens253)plusScreens253=[NSMapTable weakToWeakObjectsMapTable];
    WCDPlusScreen253 *prior=[plusScreens253 objectForKey:base];
    [prior.handoff finish];
    self.opened278=CACurrentMediaTime();
    [plusScreens253 setObject:self forKey:base];
    plusCentered258=0;
    if(!plusContentWindow258){
        Class cls=NSClassFromString(@"_UIContextMenuCellContentView");
        if(cls&&cls!=UIView.class&&[cls isSubclassOfClass:UIView.class])
            install(cls,@selector(didMoveToWindow),(IMP)plusWindow258,(IMP *)&plusContentWindow258);
    }
    [self schedule];
}
@end
