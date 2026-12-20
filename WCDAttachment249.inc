// Chat attachments. Keep the native input button, accessibility and gesture recognizers.
#import "WCDPlusLayout250.inc"
static char plusKey252;
static void (*plusBarLayout252)(UIView *,SEL);
static NSUInteger plusBindings252,plusStops252,plusMenus252,plusPrepared252,plusDetached252,
    plusLocations252,plusChoices252,plusSent252,plusStale252,plusFailed252,plusNative252;
static NSString *plusPhase252;
static NSUInteger plusMatched258,plusCentered258,plusRecenter258,plusSubpages258;
static NSUInteger plusChevronCount259,plusTransitionCount259,plusReturnCount259,plusFallbackCount259;
static NSUInteger plusCollapsed260,plusRestored260;
static NSUInteger plusFolds261,plusTitles261,plusLate261;
static NSUInteger plusDirect274,plusElapsed274,plusFadeStops274;
static double plusMatchMs274,plusHideMs274;
static unsigned long plusTapCount275,plusTapMatched277,plusOtherMatched277;
static unsigned long plusGuards277,plusInterrupted277;
static unsigned long plusParked275,plusResumed275,plusLost275;
static unsigned long plusMorphRoots278,plusMorphLeaves278,plusMorphPairs278,plusMorphJoined278,plusMorphAmbiguous278,plusMorphErrors278;
static double plusMenuMs278;
static BOOL plusLastJoined278;
static void attachmentReport249(NSMutableString *out){
    [out appendFormat:@"location278 roots=%lu leaves=%lu pairs=%lu joined=%lu ambiguous=%lu errors=%lu menuMs=%.1f lastJoined=%d\n",
        plusMorphRoots278,plusMorphLeaves278,plusMorphPairs278,plusMorphJoined278,plusMorphAmbiguous278,plusMorphErrors278,
        plusMenuMs278,!!plusLastJoined278];
    [out appendFormat:@"location277 shared=%lu tap=%lu other=%lu guarded=%lu interrupted=%lu\n",
        plusTapMatched277+plusOtherMatched277,plusTapMatched277,plusOtherMatched277,plusGuards277,plusInterrupted277];
    [out appendFormat:@"location275 taps=%lu parked=%lu resumed=%lu lost=%lu\n",
        plusTapCount275,plusParked275,plusResumed275,plusLost275];
    [out appendFormat:@"location274 direct=%lu elapsed=%lu fadeStops=%lu matchMs=%.1f hideMs=%.1f\n",
        (unsigned long)plusDirect274,(unsigned long)plusElapsed274,(unsigned long)plusFadeStops274,
        plusMatchMs274,plusHideMs274];
    [out appendFormat:@"location261 folds=%lu titles=%lu late=%lu\n",
        (unsigned long)plusFolds261,(unsigned long)plusTitles261,(unsigned long)plusLate261];
    [out appendFormat:@"location260 collapsed=%lu restored=%lu\n",
        (unsigned long)plusCollapsed260,(unsigned long)plusRestored260];
    [out appendFormat:@"location259 arrows=%lu handoff=%lu restored=%lu native=%lu\n",
        (unsigned long)plusChevronCount259,(unsigned long)plusTransitionCount259,
        (unsigned long)plusReturnCount259,(unsigned long)plusFallbackCount259];
    [out appendFormat:@"attachment258 matched=%lu centered=%lu reapplied=%lu nativePages=%lu\n",
        (unsigned long)plusMatched258,(unsigned long)plusCentered258,
        (unsigned long)plusRecenter258,(unsigned long)plusSubpages258];
    [out appendFormat:@"attachment252 layout=%d enabled=%d binds=%lu stops=%lu menus=%lu prepared=%lu detached=%lu submenus=%lu choices=%lu routed=%lu sent=%lu stale=%lu failed=%lu explicitGrid=%lu phase=%@\n",
        plusBarLayout252!=NULL,!!On176(G_actions_plus),(unsigned long)plusBindings252,(unsigned long)plusStops252,
        (unsigned long)plusMenus252,(unsigned long)plusPrepared252,(unsigned long)plusDetached252,
        (unsigned long)plusLocations252,(unsigned long)plusChoices252,(unsigned long)plusChoiceCount252,
        (unsigned long)plusSent252,(unsigned long)plusStale252,(unsigned long)plusFailed252,
        (unsigned long)plusNative252,plusPhase252?:@"-"];
}

static BOOL plusSignature249(Method method,char result,char arg){
    if(!method||method_getNumberOfArguments(method)!=(arg?3:2))return NO;
    char ret[24]={0};
    method_getReturnType(method,ret,sizeof(ret));
    if(ret[0]!=result||ret[1])return NO;
    if(!arg)return YES;
    char type[24]={0};
    method_getArgumentType(method,2,type,sizeof(type));
    return type[0]==arg&&!type[1];
}
static BOOL plusAllowed249(UIViewController *chat,UIView *tool){
    UIWindow *base=tool.window;
    return base&&base.windowScene.activationState==UISceneActivationStateForegroundActive&&
        isChat(chat)&&chat.viewIfLoaded.window==base&&tool.superview==chat.viewIfLoaded&&
        !chat.isBeingDismissed&&!chat.isMovingFromParentViewController&&!chat.presentedViewController&&
        !chat.navigationController.transitionCoordinator&&diagCurrent(base)==chat&&
        !objc_getAssociatedObject(base,&AttachmentDeck662)&&On176(G_actions_plus);
}
// Bound traversal to the attachment panel. Skip artwork, labels and unrelated controls.
static UIScrollView *plusScroll249(UIView *node,NSUInteger depth,NSUInteger *budget){
    if(!depth||!*budget)return nil;
    (*budget)--;
    if([node isKindOfClass:UIScrollView.class])
        return [NSStringFromClass(node.class) isEqualToString:@"MMScrollView"]?(UIScrollView *)node:nil;
    for(UIView *v in node.subviews){
        if(!*budget)break;
        UIScrollView *scroll=plusScroll249(v,depth-1,budget);
        if(scroll)return scroll;
    }
    return nil;
}
static BOOL plusControl249(UIControl *button,id owner){
    if(![button isKindOfClass:UIControl.class]||button.hidden||button.alpha<.01)return NO;
    NSArray *actions=[button actionsForTarget:owner forControlEvent:UIControlEventTouchUpInside];
    return actions.count==1&&[actions.firstObject isEqualToString:@"OnAttachmentClicked:"];
}

// A complete, one-to-one set is required. A tag identifies an existing UI
// control only. No action, sender or title is manufactured from an index.
enum { WCDPlusLimit249=32 };
static BOOL plusSlot249(NSInteger tag,NSUInteger count,uint64_t *seen){
    if(!count||count>WCDPlusLimit249||tag<18000||tag>=18000+(NSInteger)count)return NO;
    uint64_t bit=UINT64_C(1)<<(tag-18000);
    if(*seen&bit)return NO;
    *seen|=bit;
    return YES;
}
static NSArray<UIControl *> *plusButtons249(UIView *panel,UIViewController *owner){
    if(!panel||!owner||owner.viewIfLoaded!=panel)return nil;
    SEL countSel=NSSelectorFromString(@"numberOfAttachment");
    NSUInteger count=((NSUInteger(*)(id,SEL))objc_msgSend)(owner,countSel);
    if(!count||count>WCDPlusLimit249)return nil;
    NSUInteger budget=40;
    UIScrollView *scroll=plusScroll249(panel,6,&budget);
    if(!scroll||scroll.subviews.count>WCDPlusLimit249+12)return nil;
    Class item=NSClassFromString(@"AttachmentButton");
    NSMutableArray<UIControl *> *buttons=[NSMutableArray arrayWithCapacity:count];
    uint64_t seen=0;
    for(UIControl *button in scroll.subviews){
        if(![button isKindOfClass:item])continue;
        if(!plusSlot249(button.tag,count,&seen)||!plusControl249(button,owner))return nil;
        [buttons addObject:button];
    }
    if(buttons.count!=count)return nil;
    [buttons sortUsingComparator:^NSComparisonResult(UIControl *a,UIControl *b){
        return a.tag<b.tag?NSOrderedAscending:(a.tag>b.tag?NSOrderedDescending:NSOrderedSame);
    }];
    return buttons;
}
static NSString *plusTitle249(UIControl *button,UIViewController *owner){
    SEL titleSel=NSSelectorFromString(@"getTextAtIndex:");
    id value=((id(*)(id,SEL,unsigned int))objc_msgSend)(owner,titleSel,(unsigned int)(button.tag-18000));
    NSString *title=[value isKindOfClass:NSString.class]?value:nil;
    if(!title.length){
        UILabel *label=(UILabel *)remarkChild538(button,@"MMUILabel");
        if([label isKindOfClass:UILabel.class])title=label.text;
    }
    return title.length&&title.length<=96?[title copy]:nil;
}
static UIImage *plusIcon249(UIControl *button,UIViewController *owner){
    SEL imageSel=NSSelectorFromString(@"getImageAtIndex:");
    if(plusSignature249(class_getInstanceMethod(owner.class,imageSel),'@','I')){
        id icon=((id(*)(id,SEL,unsigned int))objc_msgSend)(owner,imageSel,(unsigned int)(button.tag-18000));
        if([icon isKindOfClass:UIImage.class])return icon;
    }
    for(UIView *v in button.subviews){
        if(![v isKindOfClass:UIImageView.class]||v.hidden||v.alpha<.01||
           v.bounds.size.width>button.bounds.size.width*.75)continue;
        UIImage *icon=((UIImageView *)v).image;
        if(icon)return icon;
    }
    return nil;
}
static UIViewController *plusOwner249(UIView *panel){
    SEL source=NSSelectorFromString(@"dataSource");
    if(!plusSignature249(class_getInstanceMethod(panel.class,source),'@',0))return nil;
    UIViewController *owner=((id(*)(id,SEL))objc_msgSend)(panel,source);
    Class cls=NSClassFromString(@"SelectAttachmentViewController");
    if(!cls||![cls isSubclassOfClass:UIViewController.class]||![owner isKindOfClass:cls]||
       owner.viewIfLoaded!=panel)return nil;
    if(!plusSignature249(class_getInstanceMethod(owner.class,NSSelectorFromString(@"numberOfAttachment")),'Q',0)||
       !plusSignature249(class_getInstanceMethod(owner.class,NSSelectorFromString(@"getTextAtIndex:")),'@','I')||
       !plusSignature249(class_getInstanceMethod(owner.class,NSSelectorFromString(@"OnAttachmentClicked:")),'v','@'))return nil;
    return owner;
}

static BOOL plusCanChoose249(BOOL finishing,BOOL cancelled,NSInteger index,NSUInteger count,BOOL disabled){
    return !finishing&&!cancelled&&!disabled&&index>=0&&count<=WCDPlusLimit249&&(NSUInteger)index<count;
}

#import "WCDPlusNative252.inc"
