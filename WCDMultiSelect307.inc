// Only the message selection footer owns this decoration. Never proxy a tap,
// replace the button, infer deletion from position, or invoke a WeChat action.
#import "WCDMultiGeometry307.h"
typedef NS_ENUM(NSUInteger, WCDMultiRole307) {
    MultiUnknown307, MultiForward307, MultiFavorite307, MultiMore307, MultiDelete307, MultiCopy309
};
static char multiStateKey307,multiBusyKey307;
static NSHashTable<UIView *> *multiBars307;
static NSUInteger multiFive309,multiLabelled309,multiIcons309,multiCombined309;
static NSUInteger multiReverted308,multiReplaced308;
static NSUInteger multiHooks307,multiMounts307,multiReuses307,multiRestores307,multiPlain307;
static NSUInteger multiCount307,multiMask307,multiSkip307,multiErrors307,multiPress307;

static void multiReport307(NSMutableString *out){
    [out appendFormat:@"multi307 hooks=%lu split=%lu reuse=%lu restored=%lu shared=%lu count=%lu roles=%lu skip=%lu errors=%lu press=%lu\n",
        (unsigned long)multiHooks307,(unsigned long)multiMounts307,(unsigned long)multiReuses307,
        (unsigned long)multiRestores307,(unsigned long)multiPlain307,(unsigned long)multiCount307,
        (unsigned long)multiMask307,(unsigned long)multiSkip307,(unsigned long)multiErrors307,
        (unsigned long)multiPress307];
    [out appendFormat:@"multi309 five=%lu labelled=%lu icons=%lu combined=%lu\n",
        (unsigned long)multiFive309,(unsigned long)multiLabelled309,
        (unsigned long)multiIcons309,(unsigned long)multiCombined309];
    [out appendFormat:@"multi308 reverted=%lu replaced=%lu\n",(unsigned long)multiReverted308,(unsigned long)multiReplaced308];
}

static WCDMultiRole307 multiName307(NSString *text){
    if(!text.length||text.length>72)return MultiUnknown307;
    NSString *s=text.lowercaseString;
    if([@[@"复制",@"拷贝",@"複製",@"拷貝",@"copy",@"复制消息",@"copy messages"] containsObject:s])return MultiCopy309;
    if([@[@"删除",@"刪除",@"delete",@"trash",@"删除消息",@"刪除訊息"] containsObject:s])return MultiDelete307;
    if([@[@"收藏",@"favorite",@"favourite",@"favorites",@"add to favorites",@"添加到收藏"] containsObject:s])return MultiFavorite307;
    if([@[@"转发",@"轉發",@"forward",@"转发消息"] containsObject:s])return MultiForward307;
    if([@[@"更多",@"more",@"更多操作",@"more options"] containsObject:s])return MultiMore307;
    return MultiUnknown307;
}

// Some releases use one generic onBtnClicked: for every button. For these
// bars compare the toolbar's typed button references with its actual children.
// Never read a message, delegate, raw offset or infer semantics from a tag.
static WCDMultiRole307 multiIdentity307(UIView *bar,UIButton *button){
    static const struct { const char *field; WCDMultiRole307 role; } fields[]={
        {"m_btnCopy",MultiCopy309},{"_copyButton",MultiCopy309},{"m_btnCopyMsg",MultiCopy309},
        {"m_btnForward",MultiForward307},{"m_btnFavAdd",MultiFavorite307},
        {"m_btnDelete",MultiDelete307},{"m_btnMore",MultiMore307},
        {"_forwardButton",MultiForward307},{"_favoriteButton",MultiFavorite307},
        {"_deleteButton",MultiDelete307},{"_moreButton",MultiMore307}
    };
    WCDMultiRole307 role=MultiUnknown307;
    for(unsigned i=0;i<sizeof(fields)/sizeof(*fields);++i){
        Ivar field=class_getInstanceVariable(bar.class,fields[i].field);
        const char *encoding=field?ivar_getTypeEncoding(field):NULL;
        if(!encoding||encoding[0]!='@'||object_getIvar(bar,field)!=button)continue;
        if(role&&role!=fields[i].role)return MultiUnknown307;
        role=fields[i].role;
    }
    for(NSString *hint in @[button.accessibilityLabel?:@"",button.currentTitle?:@"",button.accessibilityIdentifier?:@""]){
        WCDMultiRole307 value=multiName307(hint);
        if(value&&role&&role!=value)return MultiUnknown307;
        if(value)role=value;
    }
    for(id target in button.allTargets){
        for(NSString *action in [button actionsForTarget:target forControlEvent:UIControlEventTouchUpInside]){
            WCDMultiRole307 value=MultiUnknown307;
            if([@[@"onCopy:",@"onCopyBtn:",@"onCopyButtonClicked:"] containsObject:action])value=MultiCopy309;
            if([@[@"onForward:",@"onForwardBtn:",@"onForwardButtonClicked:"] containsObject:action])value=MultiForward307;
            if([@[@"onFavAdd:",@"onFavorite:",@"onFavBtn:"] containsObject:action])value=MultiFavorite307;
            if([@[@"onMore:",@"onMoreBtn:",@"onMoreButtonClicked:"] containsObject:action])value=MultiMore307;
            if([@[@"onDelete:",@"onDeleteBtn:",@"onDeleteButtonClicked:"] containsObject:action])value=MultiDelete307;
            if(value&&role&&role!=value)return MultiUnknown307;
            if(value)role=value;
        }
    }
    return role;
}

static CGRect multiRect307(WCDMultiRect307 r){return CGRectMake(r.x,r.y,r.width,r.height);}

@interface WCDMultiItem307 : NSObject
@property(nonatomic,weak) UIButton *button;
@property(nonatomic) WCDMultiRole307 role;
@property(nonatomic) CGRect base,placed;
@property(nonatomic,strong) UIButtonConfiguration *original,*style;
@property(nonatomic,copy) NSString *addedLabel;
@property(nonatomic,strong) UIImage *legacyImage;
@end
@implementation WCDMultiItem307
@end

@interface WCDMultiState307 : NSObject
@property(nonatomic,weak) UIView *host;
@property(nonatomic,strong) UIView *backing;
@property(nonatomic,strong) UIButton *glass;
@property(nonatomic,strong) NSArray<WCDMultiItem307 *> *items;
@property(nonatomic,strong) NSArray<UIView *> *lines;
@property(nonatomic,strong) NSMapTable<UIView *,NSNumber *> *muted;
@property(nonatomic,strong) UIColor *baseColor;
@property(nonatomic,weak) UIButton *press;
@property(nonatomic) BOOL split;
- (void)restore;
@end

static const UIControlEvents multiDownEvents307=UIControlEventTouchDown|UIControlEventTouchDragEnter;
static const UIControlEvents multiEndEvents307=UIControlEventTouchUpInside|UIControlEventTouchUpOutside|
    UIControlEventTouchDragExit|UIControlEventTouchCancel;

static void multiForwardDown312(WCDMultiState307 *state,UIButton *button);
static void multiForwardAbort312(WCDMultiState307 *state,UIButton *button);
static void multiForwardTap310(WCDMultiState307 *state,UIButton *button);
static void multiForwardDetach310(WCDMultiState307 *state);

@implementation WCDMultiState307
- (void)forwardDown312:(UIButton *)button {
    @try{multiForwardDown312(self,button);}@catch(__unused NSException *e){multiErrors307++;}
}
- (void)forwardAbort312:(UIButton *)button {
    @try{multiForwardAbort312(self,button);}@catch(__unused NSException *e){multiErrors307++;}
}
- (void)forward310:(UIButton *)button {
    @try{multiForwardTap310(self,button);}@catch(__unused NSException *e){multiErrors307++;}
}
- (void)down307:(UIButton *)sender {
    if(!sender.enabled||!sender.tracking)return;
    self.press=sender;
    self.glass.highlighted=YES;
    multiPress307++;
}
- (void)end307:(UIButton *)sender {
    if(self.press!=sender)return;
    self.press=nil;
    self.glass.highlighted=NO;
}
- (void)restore {
    multiForwardDetach310(self);
    for(WCDMultiItem307 *item in self.items){
        UIButton *b=item.button;
        if(!b)continue;
        [b removeTarget:self action:@selector(forwardDown312:) forControlEvents:UIControlEventTouchDown];
        [b removeTarget:self action:@selector(forwardAbort312:) forControlEvents:UIControlEventTouchCancel|UIControlEventTouchUpOutside];
        [b removeTarget:self action:@selector(forward310:) forControlEvents:UIControlEventTouchUpInside];
        [b removeTarget:self action:@selector(down307:) forControlEvents:multiDownEvents307];
        [b removeTarget:self action:@selector(end307:) forControlEvents:multiEndEvents307];
        if(self.split&&CGRectEqualToRect(b.frame,item.placed)&&b.superview==self.host)b.frame=item.base;
        if(!item.style)continue;
        // Leave a replacement supplied by the host alone.
        if(item.addedLabel&&[b.accessibilityLabel isEqual:item.addedLabel])b.accessibilityLabel=nil;
        // A configured image can be resolved again by UIKit on every state
        // change. The subtitle transformer survives those value copies. We
        // never supply a subtitle, and the transformer retains no UI object.
        if(b.configuration.subtitleTextAttributesTransformer==item.style.subtitleTextAttributesTransformer){
            b.configuration=item.original;
            if(!item.original&&item.legacyImage&&![item.legacyImage isEqual:[b imageForState:UIControlStateNormal]])
                [b setImage:item.legacyImage forState:UIControlStateNormal];
            multiReverted308++;
        }else multiReplaced308++;
    }
    for(UIView *view in self.muted.keyEnumerator)
        if(view.alpha==0)view.alpha=[self.muted objectForKey:view].doubleValue;
    if([self.host.backgroundColor isEqual:UIColor.clearColor])self.host.backgroundColor=self.baseColor;
    [self.backing removeFromSuperview];
    multiRestores307++;
}
@end

static void multiRemove307(UIView *bar){
    WCDMultiState307 *state=objc_getAssociatedObject(bar,&multiStateKey307);
    if(!state)return;
    objc_setAssociatedObject(bar,&multiStateKey307,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    [state restore];
}

static UIButtonConfiguration *multiStyle307(WCDMultiRole307 role){
    BOOL trash=role==MultiDelete307;
    UIButtonConfiguration *style=trash?nativeStyle246():UIButtonConfiguration.plainButtonConfiguration;
    if(!style||!role)return nil;
    NSString *symbol=@[@"",@"arrowshape.turn.up.right",@"star",@"ellipsis",@"trash",@"doc.on.doc"][role];
    style.image=[UIImage systemImageNamed:symbol withConfiguration:
        [UIImageSymbolConfiguration configurationWithPointSize:trash?21:18 weight:UIImageSymbolWeightRegular]];
    if(!style.image)return nil;
    style.subtitleTextAttributesTransformer=^NSDictionary *(NSDictionary *attributes){
        return attributes;
    };
    style.baseForegroundColor=trash?UIColor.systemRedColor:UIColor.labelColor;
    style.cornerStyle=UIButtonConfigurationCornerStyleCapsule;
    style.contentInsets=NSDirectionalEdgeInsetsZero;
    if(!trash){
        BOOL english=[NSLocale.preferredLanguages.firstObject hasPrefix:@"en"];
        NSArray *titles=english?@[@"",@"Forward",@"Favorite",@"More",@"",@"Copy"]:
            @[@"",@"转发",@"收藏",@"更多",@"",@"复制"];
        style.attributedTitle=[[NSAttributedString alloc] initWithString:titles[role] attributes:@{
            NSFontAttributeName:[UIFont systemFontOfSize:12 weight:UIFontWeightMedium]}];
        style.titleLineBreakMode=NSLineBreakByTruncatingTail;
        style.imagePlacement=NSDirectionalRectEdgeTop;
        style.imagePadding=3;
    }
    return style;
}

// Keep the original diagnostic bits unchanged. The visual order is independent
// from the role values, and never used to identify a destructive action.
static unsigned multiOrder309(WCDMultiRole307 role){
    switch(role){
        case MultiForward307:return 0;
        case MultiCopy309:return 1;
        case MultiFavorite307:return 2;
        case MultiMore307:return 3;
        case MultiDelete307:return 4;
        default:return 5;
    }
}

static BOOL multiChat307(UIView *bar){
    UIResponder *node=bar.nextResponder;
    for(unsigned i=0;node&&i<8;i++,node=node.nextResponder)
        if([node isKindOfClass:UIViewController.class])return isChat((UIViewController *)node);
    return NO;
}

// Bounded to the toolbar and at most one common full-width button holder.
// No window scans. Do not compete with a stack, Auto Layout or a nested menu.
static NSArray<UIButton *> *multiButtons307(UIView *bar,UIView *backing){
    if(bar.subviews.count>22)return nil;
    NSMutableArray<UIButton *> *buttons=[NSMutableArray array];
    for(UIView *v in bar.subviews){
        if(v==backing||v.hidden)continue;
        if([v isKindOfClass:UIButton.class]){[buttons addObject:(UIButton *)v];continue;}
        if([v isKindOfClass:UIControl.class])return nil;
        if([v isKindOfClass:UIVisualEffectView.class]||v.subviews.count>14||
           v.bounds.size.width<bar.bounds.size.width*.88)continue;
        for(UIView *child in v.subviews)
            if(child!=backing&&!child.hidden&&[child isKindOfClass:UIButton.class])[buttons addObject:(UIButton *)child];
    }
    return buttons;
}

static void multiMute307(WCDMultiState307 *state,UIView *bar){
    UIView *host=state.host;
    if(![host.backgroundColor isEqual:UIColor.clearColor]){
        state.baseColor=host.backgroundColor;
        host.backgroundColor=UIColor.clearColor;
    }
    for(UIView *root in host==bar?@[bar]:@[bar,host]){
        for(UIView *v in root.subviews){
            if(v==host||v==state.glass||v.hidden||v.alpha<=0||v.gestureRecognizers.count||
               v.bounds.size.width<root.bounds.size.width*.88)continue;
            BOOL image=[v isKindOfClass:UIImageView.class]&&!v.subviews.count;
            BOOL effect=[v isKindOfClass:UIVisualEffectView.class]&&
                !((UIVisualEffectView *)v).contentView.subviews.count;
            BOOL line=v.class==UIView.class&&!v.subviews.count&&v.bounds.size.height<=1.5;
            if(!image&&!effect&&!line)continue;
            [state.muted setObject:@(v.alpha) forKey:v];
            v.alpha=0;
        }
    }
}

static void multiSync307(UIView *bar){
    if(!bar.window||bar.hidden||!On176(G_actions_multi)||!On176(G_chat)||
       !supportsGlassOS661()||UIAccessibilityIsReduceTransparencyEnabled()||!multiChat307(bar)){
        multiRemove307(bar);return;
    }
    WCDMultiState307 *state=objc_getAssociatedObject(bar,&multiStateKey307);
    NSArray<UIButton *> *buttons=multiButtons307(bar,state.backing);
    UIView *host=buttons.firstObject.superview;
    multiCount307=buttons.count;
    UIEdgeInsets safe=bar.window.safeAreaInsets;
    // Ignore the bar's animated screen origin. A height that already
    // excludes the bottom inset has no room to reserve it a second time.
    CGFloat overlap=bar.bounds.size.height>=44+safe.bottom?
        CGRectGetMaxY([host convertRect:host.bounds toView:bar])-(bar.bounds.size.height-safe.bottom):0;
    CGFloat bottom=MAX(0,MIN(safe.bottom,overlap));
    WCDMultiLayout307 plan;
    if(!host||[host isKindOfClass:UIStackView.class]||!CGPointEqualToPoint(host.bounds.origin,CGPointZero)||
       !multiPlan307(host.bounds.size.width,host.bounds.size.height,safe.left,safe.right,bottom,
            (unsigned)buttons.count,&plan)){
        multiSkip307++;multiRemove307(bar);return;
    }
    BOOL reuse=state&&state.host==host&&state.items.count==buttons.count&&state.backing.superview==host;
    for(UIButton *b in buttons){
        if(b.superview!=host){multiSkip307++;multiRemove307(bar);return;}
        if(!CGAffineTransformIsIdentity(b.transform))return;
        if(!goodRect(b.frame)&&!state)return;
    }
    for(WCDMultiItem307 *item in state.items)
        if(!item.button||![buttons containsObject:item.button])reuse=NO;
    if(reuse&&fabs(state.backing.bounds.size.height-plan.group.height)>.5)reuse=NO;
    if(!reuse){
        multiRemove307(bar);
        state=[WCDMultiState307 new];
        state.host=host;
        state.muted=[NSMapTable weakToStrongObjectsMapTable];
        NSMutableArray<WCDMultiItem307 *> *items=[NSMutableArray array];
        NSUInteger mask=0;
        BOOL canMove=YES,labelled=YES;
        NSUInteger trashCount=0;
        for(UIButton *b in buttons){
            WCDMultiItem307 *item=[WCDMultiItem307 new];
            item.button=b;item.base=b.frame;item.original=b.configuration;
            if(!item.original)item.legacyImage=[b imageForState:UIControlStateNormal];
            item.role=multiIdentity307(bar,b);
            NSUInteger bit=1u<<item.role;
            if(!item.role||(mask&bit))labelled=NO;
            if(item.role==MultiDelete307)trashCount++;
            if(!b.translatesAutoresizingMaskIntoConstraints||b.configurationUpdateHandler)canMove=NO;
            mask|=bit;
            [items addObject:item];
        }
        multiMask307=mask;
        // Some releases expose one generic action and omit names on secondary
        // tools. A verified delete can still stand alone. Keep all other
        // original icons and relative order when any one of them is unknown.
        BOOL five=buttons.count==5;
        BOOL split=canMove&&trashCount==1&&(five||(labelled&&(mask&(1u<<MultiForward307))));
        if(split){
            [items sortUsingComparator:^NSComparisonResult(WCDMultiItem307 *a,WCDMultiItem307 *b){
                if(!labelled){
                    if(a.role==MultiDelete307)return NSOrderedDescending;
                    if(b.role==MultiDelete307)return NSOrderedAscending;
                    CGFloat dx=CGRectGetMidX(a.base)-CGRectGetMidX(b.base);
                    return dx<0?NSOrderedAscending:dx>0?NSOrderedDescending:NSOrderedSame;
                }
                unsigned x=multiOrder309(a.role),y=multiOrder309(b.role);
                return x<y?NSOrderedAscending:x>y?NSOrderedDescending:NSOrderedSame;
            }];
            for(WCDMultiItem307 *item in items){
                if(!labelled&&item.role!=MultiDelete307)continue;
                item.style=multiStyle307(item.role);
                if(!item.style)return;
            }
        }
        state.split=split;
        state.items=items;
        CGRect group=multiRect307(plan.group);
        if(!split){
            group=CGRectUnion(group,multiRect307(plan.trash));
            for(UIButton *b in buttons)if(!CGRectContainsPoint(group,b.center))return;
        }
        state.backing=[[UIView alloc] initWithFrame:group];
        state.backing.userInteractionEnabled=NO;
        state.backing.accessibilityElementsHidden=YES;
        state.glass=nativeBacking246(state.backing.bounds,group.size.height*.5);
        if(!state.glass)return;
        objc_setAssociatedObject(bar,&multiStateKey307,state,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
        state.glass.autoresizingMask=UIViewAutoresizingFlexibleWidth|UIViewAutoresizingFlexibleHeight;
        [state.backing addSubview:state.glass];
        [host insertSubview:state.backing atIndex:0];
        UIButton *forward=nil;
        for(WCDMultiItem307 *item in items)if(item.role==MultiForward307){
            if(forward){forward=nil;break;}
            forward=item.button;
        }
        [forward addTarget:state action:@selector(forwardDown312:) forControlEvents:UIControlEventTouchDown];
        [forward addTarget:state action:@selector(forwardAbort312:) forControlEvents:UIControlEventTouchCancel|UIControlEventTouchUpOutside];
        [forward addTarget:state action:@selector(forward310:) forControlEvents:UIControlEventTouchUpInside];
        if(five){
            multiFive309++;
            if(!split)multiCombined309++;
            else if(labelled)multiLabelled309++;
            else multiIcons309++;
        }
        if(split){
            NSMutableArray *lines=[NSMutableArray array];
            for(WCDMultiItem307 *item in items){
                UIButton *b=item.button;
                if(item.role==MultiDelete307&&!b.accessibilityLabel.length){
                    item.addedLabel=[NSLocale.preferredLanguages.firstObject hasPrefix:@"en"]?@"Delete":@"删除";
                    b.accessibilityLabel=item.addedLabel;
                }
                if(item.style)b.configuration=item.style;
                if(item.role==MultiDelete307)continue;
                [b addTarget:state action:@selector(down307:) forControlEvents:multiDownEvents307];
                [b addTarget:state action:@selector(end307:) forControlEvents:multiEndEvents307];
                if(item==items.firstObject)continue;
                UIView *line=[UIView new];
                line.backgroundColor=UIColor.separatorColor;
                line.userInteractionEnabled=NO;
                [state.backing addSubview:line];[lines addObject:line];
            }
            state.lines=lines;
            multiMounts307++;
        }else{
            // Shared glass still follows the original buttons' press/cancel.
            // No changes to button positions, configurations or target actions.
            for(WCDMultiItem307 *item in items){
                [item.button addTarget:state action:@selector(down307:) forControlEvents:multiDownEvents307];
                [item.button addTarget:state action:@selector(end307:) forControlEvents:multiEndEvents307];
            }
            multiPlain307++;
        }
    }else multiReuses307++;
    CGRect group=multiRect307(plan.group);
    if(!state.split){
        // No reliable identity: keep all actions, labels and hit boxes intact.
        // The shared surface must surround every native button centre.
        group=CGRectUnion(group,multiRect307(plan.trash));
        for(UIButton *b in buttons)if(!CGRectContainsPoint(group,b.center)){multiRemove307(bar);return;}
    }
    if(!CGRectEqualToRect(group,state.backing.frame))state.backing.frame=group;
    multiMute307(state,bar);
    if(state.press&&!state.press.tracking)[state end307:state.press];
    if(!state.split)return;
    CGFloat pixel=1/MAX(1,bar.traitCollection.displayScale);
    for(NSUInteger i=0;i<state.items.count;++i){
        WCDMultiItem307 *item=state.items[i];
        UIButton *button=item.button;
        if(!CGRectEqualToRect(item.placed,button.frame))item.base=button.frame;
        item.placed=multiRect307(plan.hit[i]);
        if(!CGRectEqualToRect(button.frame,item.placed))button.frame=item.placed;
        if(i&&i<=state.lines.count)state.lines[i-1].frame=CGRectMake(
            item.placed.origin.x-group.origin.x,group.size.height*.26,pixel,group.size.height*.48);
    }
}

static void multiUpdate307(UIView *bar){
    if(!NSThread.isMainThread||objc_getAssociatedObject(bar,&multiBusyKey307))return;
    if((!bar.window||bar.hidden)&&!objc_getAssociatedObject(bar,&multiStateKey307))return;
    objc_setAssociatedObject(bar,&multiBusyKey307,@YES,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    @try{
        [UIView performWithoutAnimation:^{multiSync307(bar);}];
    }@catch(__unused NSException *e){
        multiErrors307++;
        multiRemove307(bar);
    }@finally{
        objc_setAssociatedObject(bar,&multiBusyKey307,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    }
}

static void (*multiLayoutIMP307)(UIView *,SEL),(*multiMoveIMP307)(UIView *,SEL);
static void (*multiHiddenIMP307)(UIView *,SEL,BOOL);
static void multiLayout307(UIView *bar,SEL cmd){
    multiLayoutIMP307(bar,cmd);
    multiUpdate307(bar);
}
static void multiMoved307(UIView *bar,SEL cmd){
    multiMoveIMP307(bar,cmd);
    if(!NSThread.isMainThread)return;
    if(bar.window){
        [multiBars307 addObject:bar];
        if(!bar.hidden)[bar setNeedsLayout];
    }else{
        [multiBars307 removeObject:bar];
        multiUpdate307(bar);
    }
}
static void multiHidden307(UIView *bar,SEL cmd,BOOL hidden){
    BOOL changed=bar.hidden!=hidden;
    multiHiddenIMP307(bar,cmd,hidden);
    if(!changed||!NSThread.isMainThread||!bar.window)return;
    if(bar.hidden)multiUpdate307(bar);
    else [bar setNeedsLayout];
}
static void multiRefresh307(void){
    for(UIView *bar in multiBars307.allObjects)if(!bar.hidden)multiUpdate307(bar);
}
static void multiInstall307(void){
    Class cls=NSClassFromString(@"MMMultiSelectToolView");
    if(![cls isSubclassOfClass:UIView.class]||cls==UIView.class||multiHooks307)return;
    multiBars307=[NSHashTable weakObjectsHashTable];
    install(cls,@selector(layoutSubviews),(IMP)multiLayout307,(IMP *)&multiLayoutIMP307);
    install(cls,@selector(didMoveToWindow),(IMP)multiMoved307,(IMP *)&multiMoveIMP307);
    badgeInstallLife(cls,@selector(setHidden:),(IMP)multiHidden307,(IMP *)&multiHiddenIMP307);
    multiHooks307=!!multiLayoutIMP307+!!multiMoveIMP307+!!multiHiddenIMP307;
}
