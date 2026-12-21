// The logged-in devices panel owns one transparent content view inside each
// opaque card. All decorative surfaces stay below that content. Never change
// a native button's title, state, frame, target list or accessibility order.
static char DeviceStyleKey194,DeviceCardOwner196;
static NSHashTable<UIView *> *deviceContents194;
static unsigned long deviceMounts194,deviceRestores194,deviceTaps194,deviceSheets194,deviceFallback194;
static NSString *deviceStage194;
static void deviceObserve194(UIWindow *sheet);
static BOOL deviceAllowed194(void){
    return On176(G_home_device)&&groupRoomAllowed545()&&!flatListMaterials592();
}
static UIViewController *deviceOwner194(UIView *content){
    UIResponder *r=content;
    for(unsigned i=0;r&&i<16;i++,r=r.nextResponder){
        if([r isKindOfClass:UIViewController.class])
            return deviceTitlePage195((UIViewController *)r)?(id)r:nil;
    }
    return nil;
}
static BOOL deviceTiles194(CGRect area,CGRect logout,const CGRect *items,NSUInteger count,CGRect *frames){
    if(!count||count>4||!goodRect(area)||!goodRect(logout)||logout.size.height<44||
       logout.size.height>100||logout.size.width<area.size.width*.65||
       CGRectGetMidY(logout)<CGRectGetMidY(area)||!CGRectContainsRect(CGRectInset(area,-1,-1),logout))return NO;
    CGFloat width=104;
    for(NSUInteger i=0;i<count;i++){
        CGRect r=items[i];
        if(!goodRect(r)||r.size.height<56||r.size.height>108||r.size.width<68||
           !CGRectContainsRect(CGRectInset(area,-1,-1),r))return NO;
        // On the iPad management page the sole action has a 248pt hit
        // region around one centered icon. Keep the regular tile size.
        BOOL singleWide=count==1&&fabs(r.size.width-248)<=1&&
            fabs(CGRectGetMidX(r)-CGRectGetMidX(area))<=1&&r.size.width<=area.size.width-32;
        if(!singleWide&&r.size.width>MAX(172,area.size.width*.6))return NO;
        width=MIN(width,2*MIN(CGRectGetMidX(r)-CGRectGetMinX(area),CGRectGetMaxX(area)-CGRectGetMidX(r))-8);
        for(NSUInteger j=0;j<i;j++){
            if(fabs(CGRectGetMidY(r)-CGRectGetMidY(items[j]))>5)return NO;
            width=MIN(width,fabs(CGRectGetMidX(r)-CGRectGetMidX(items[j]))-10);
        }
    }
    if(width<72)return NO;
    for(NSUInteger i=0;i<count;i++){
        CGFloat height=items[i].size.height+22;
        frames[i]=CGRectMake(CGRectGetMidX(items[i])-width/2,CGRectGetMidY(items[i])-height/2,width,height);
        if(!CGRectContainsRect(area,frames[i])||CGRectGetMaxY(frames[i])+12>CGRectGetMinY(logout))return NO;
    }
    CGFloat w=MIN(176,logout.size.width-28),h=MIN(50,logout.size.height-4);
    frames[count]=CGRectMake(CGRectGetMidX(logout)-w/2,CGRectGetMidY(logout)-h/2,w,h);
    return CGRectContainsRect(area,frames[count]);
}

@interface WCDDeviceStyle194 : NSObject
@property(nonatomic,weak) UIView *card,*content;
@property(nonatomic,weak) UIScrollView *edgeSheet;
@property(nonatomic,weak) UIControl *logout;
@property(nonatomic,weak) UIView *loginButton;
@property(nonatomic) CGFloat nativeRadius,loginRadius;
@property(nonatomic,weak) UILabel *deviceType;
@property(nonatomic,strong) NSArray<UIView *> *plates;
@property(nonatomic,strong) UIColor *saved;
@property(nonatomic) BOOL opaque,cleared,contentOpaque;
@property(nonatomic) CFTimeInterval deadline;
- (void)restore;
@end
// Several cards can share the same sheet. Restore its native edge only after
// the last styled card leaves, including when the material policy changes.
static BOOL setScrollEdgeHidden585(id effect,BOOL hidden,BOOL *changed);
static id tableTopScrollEdge585(UIScrollView *table);
static UIView *topScrollEdgeView196(UIScrollView *table,BOOL backdrop);
static char DeviceEdgeKey196;
@interface WCDDeviceEdge196 : NSObject
@property(nonatomic,strong) NSHashTable<WCDDeviceStyle194 *> *cards;
@property(nonatomic,strong) id effect;
@property(nonatomic,strong) NSMutableArray<UIView *> *muted;
@end
@implementation WCDDeviceEdge196
@end

static BOOL deviceTopOverlap196(CGRect root,CGRect bar,CGRect sheet){
    if(!goodRect(root)||!goodRect(bar)||!goodRect(sheet))return NO;
    CGFloat overlap=CGRectGetMaxY(bar)-CGRectGetMinY(sheet);
    return fabs(CGRectGetMinX(sheet)-CGRectGetMinX(root))<=1&&
        fabs(CGRectGetMaxX(sheet)-CGRectGetMaxX(root))<=1&&
        fabs(CGRectGetMinX(bar)-CGRectGetMinX(root))<=1&&
        fabs(CGRectGetMaxX(bar)-CGRectGetMaxX(root))<=1&&
        CGRectGetMinY(sheet)>=CGRectGetMidY(bar)&&sheet.size.height>=root.size.height*.5&&
        overlap>=-1&&overlap<=24;
}
static void deviceEdgeRelease196(WCDDeviceStyle194 *style){
    UIScrollView *sheet=style.edgeSheet;
    if(!sheet)return;
    style.edgeSheet=nil;
    WCDDeviceEdge196 *edge=objc_getAssociatedObject(sheet,&DeviceEdgeKey196);
    [edge.cards removeObject:style];
    if(!edge||edge.cards.anyObject)return;
    objc_setAssociatedObject(sheet,&DeviceEdgeKey196,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    restoreSources(edge.muted);
    BOOL changed;
    @try{if(edge.effect)setScrollEdgeHidden585(edge.effect,NO,&changed);}
    @catch(__unused NSException *exception){deviceStage194=@"edge-restore";}
}
static void deviceEdgeApply196(WCDDeviceStyle194 *style,UIViewController *owner){
    UIScrollView *sheet=(UIScrollView *)style.card.superview;
    UIView *root=owner.viewIfLoaded;
    UINavigationBar *bar=owner.navigationController.navigationBar;
    // Only expose the existing opaque page color. Never paint a strip over the controls.
    if(!owner||!On176(G_global_background)||!deviceAllowed194()||!style.plates.count||
       ![sheet isKindOfClass:UIScrollView.class]||![NSStringFromClass(sheet.class) isEqualToString:@"WCSheetView"]||
       !sheet.window||root!=sheet.superview||root.layer.contents||sheet.layer.contents||
       !root.backgroundColor||CGColorGetAlpha([root.backgroundColor resolvedColorWithTraitCollection:root.traitCollection].CGColor)<.99||
       (sheet.backgroundColor&&CGColorGetAlpha(sheet.backgroundColor.CGColor)>.02)){
        deviceEdgeRelease196(style);return;
    }
    if(style.edgeSheet!=sheet)deviceEdgeRelease196(style);
    if(bar.window!=sheet.window||bar.hidden||bar.topItem!=owner.navigationItem||
       owner.navigationController.topViewController!=owner)return;
    if(!deviceTopOverlap196(root.bounds,inRoot(bar,root),inRoot(sheet,root))){
        deviceEdgeRelease196(style);return;
    }
    WCDDeviceEdge196 *edge=objc_getAssociatedObject(sheet,&DeviceEdgeKey196);
    if(!edge){
        edge=[WCDDeviceEdge196 new];
        edge.cards=[NSHashTable weakObjectsHashTable];
        edge.muted=[NSMutableArray arrayWithCapacity:2];
        objc_setAssociatedObject(sheet,&DeviceEdgeKey196,edge,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    }
    style.edgeSheet=sheet;
    [edge.cards addObject:style];
    id effect=tableTopScrollEdge585(sheet);
    BOOL changed=NO;
    if(edge.effect&&edge.effect!=effect){
        setScrollEdgeHidden585(edge.effect,NO,&changed);
        edge.effect=nil;
    }
    if(effect&&setScrollEdgeHidden585(effect,YES,&changed)&&changed)edge.effect=effect;

    // The effect and its backdrop can be siblings in separate passthrough hosts.
    // Keep only decorations that still span the top of this exact scroll view.
    NSMutableArray *wanted=[NSMutableArray arrayWithCapacity:2];
    for(int i=0;i<2;i++){
        UIView *part=topScrollEdgeView196(sheet,i==0);
        if(!part)continue;
        if([edge.muted containsObject:part]||(!part.hidden&&part.alpha>.01&&
           !objc_getAssociatedObject(part.layer,&SuppressKey)))[wanted addObject:part];
    }
    reconcileSources(edge.muted,wanted);
}
static void deviceEdgeSync196(WCDDeviceStyle194 *style,UIViewController *owner){
    @try{deviceEdgeApply196(style,owner);}
    @catch(__unused NSException *exception){
        deviceEdgeRelease196(style);
        deviceStage194=@"native-edge";
    }
}
// Preserve the native green fill, title, mask and disabled state. Only round
// the already clipped background, leaving the original control's hit box intact.
static void deviceRoundLogin196(WCDDeviceStyle194 *style,UIView *button){
    UIView *previous=style.loginButton;
    if(previous!=button){
        if(previous&&fabs(previous.layer.cornerRadius-style.loginRadius)<.01)
            previous.layer.cornerRadius=style.nativeRadius;
        style.loginButton=button;
        style.nativeRadius=button.layer.cornerRadius;
    }else if(button&&fabs(button.layer.cornerRadius-style.loginRadius)>.01){
        style.nativeRadius=button.layer.cornerRadius;
    }
    if(!button)return;
    style.loginRadius=button.bounds.size.height/2;
    if(fabs(button.layer.cornerRadius-style.loginRadius)>.01)button.layer.cornerRadius=style.loginRadius;
}
static __weak WCDDeviceStyle194 *devicePending194;
@implementation WCDDeviceStyle194
- (void)restore {
    deviceEdgeRelease196(self);
    deviceRoundLogin196(self,nil);
    if(devicePending194==self)devicePending194=nil;
    self.deadline=0;
    for(UIView *glass in _plates)[glass removeFromSuperview];
    BOOL ownsCard=_card&&objc_getAssociatedObject(_card,&DeviceCardOwner196)==self;
    if(ownsCard)objc_setAssociatedObject(_card,&DeviceCardOwner196,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    if(ownsCard&&_cleared&&[_card.backgroundColor isEqual:UIColor.clearColor]){
        _card.backgroundColor=_saved;
        if(!_card.opaque)_card.opaque=_opaque;
    }
    if(_cleared&&_contentOpaque&&!_content.opaque)_content.opaque=YES;
    if(_plates.count)deviceRestores194++;
    _plates=nil;_saved=nil;_cleared=NO;
    _logout=nil;_deviceType=nil;_card=nil;
}
@end
static void deviceUnstyle194(UIView *content){
    WCDDeviceStyle194 *style=objc_getAssociatedObject(content,&DeviceStyleKey194);
    if(!style)return;
    [style restore];
    objc_setAssociatedObject(content,&DeviceStyleKey194,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
}
static NSUInteger deviceLoginFrames196(CGRect area,CGRect accept,CGRect cancel,CGRect check,CGRect *frames){
    if(!goodRect(area)||!goodRect(accept)||!goodRect(cancel)||
       accept.size.width<100||accept.size.height<40||accept.size.height>72||
       cancel.size.width<32||cancel.size.height<32||cancel.size.height>72||
       CGRectGetMidY(accept)<CGRectGetMidY(area)||
       fabs(CGRectGetMidX(accept)-CGRectGetMidX(area))>4||
       fabs(CGRectGetMidX(cancel)-CGRectGetMidX(accept))>4)return 0;
    frames[0]=CGRectInset(accept,-3,-3);
    CGFloat h=MIN(44,cancel.size.height);
    frames[1]=CGRectMake(cancel.origin.x-16,CGRectGetMidY(cancel)-h/2,cancel.size.width+32,h);
    if(!CGRectContainsRect(area,frames[0])||!CGRectContainsRect(area,frames[1])||
       CGRectGetMaxY(frames[0])+4>CGRectGetMinY(frames[1]))return 0;
    // WeChat can omit the import option. Don't manufacture a substitute.
    if(!goodRect(check))return 2;
    if(CGRectGetMaxY(check)>CGRectGetMinY(frames[0]))return 0;
    frames[2]=CGRectInset(check,-12,-4);
    if(check.size.height<16||check.size.height>44||!CGRectContainsRect(area,frames[2])||
       CGRectGetMaxY(frames[2])+4>CGRectGetMinY(frames[0]))return 2;
    return 3;
}
// The import and automatic login options are independent native controls.
// With two rows use one glass plate, leaving both checkboxes unchanged.
static NSUInteger deviceLoginGroup260(CGRect area,CGRect accept,CGRect cancel,
                                      const CGRect *options,NSUInteger count,CGRect *frames){
    if(count<2)return deviceLoginFrames196(area,accept,cancel,count?options[0]:CGRectNull,frames);
    NSUInteger buttons=deviceLoginFrames196(area,accept,cancel,CGRectNull,frames);
    if(!buttons||count!=2)return buttons;
    CGRect a=options[0],b=options[1];
    if(!goodRect(a)||!goodRect(b))return buttons;
    if(CGRectGetMinY(a)>CGRectGetMinY(b)){CGRect tmp=a;a=b;b=tmp;}
    if(CGRectGetMaxY(b)>CGRectGetMinY(frames[0]))return 0;
    CGFloat gap=CGRectGetMinY(b)-CGRectGetMaxY(a);
    if(gap<0||gap>28||a.size.height<16||b.size.height<16||
       a.size.height>44||b.size.height>44)return buttons;
    CGFloat left=MIN(CGRectGetMinX(a),CGRectGetMinX(b));
    CGFloat right=MAX(CGRectGetMaxX(a),CGRectGetMaxX(b));
    CGRect plate=CGRectMake(left-12,CGRectGetMinY(a)-4,right-left+24,
                            CGRectGetMaxY(b)-CGRectGetMinY(a)+8);
    if(!CGRectContainsRect(area,plate)||CGRectGetMaxY(plate)+4>CGRectGetMinY(frames[0]))return buttons;
    frames[2]=plate;
    return 3;
}
static NSUInteger deviceLoginLayout196(UIView *content,UIView *card,CGRect *frames,UIView **button){
    UIView *login=nil,*cancel=nil;
    CGRect options[2];
    NSUInteger count=0;
    for(UIView *child in content.subviews){
        if(child.hidden||child.alpha<.02||!goodRect(child.bounds))continue;
        NSString *name=NSStringFromClass(child.class);
        if([name isEqualToString:@"FixTitleColorButton"]&&[child isKindOfClass:UIControl.class]){
            if(login||!child.clipsToBounds)return 0;
            login=child;
        }else if(child.class==UIButton.class){
            if(cancel)return 0;
            cancel=child;
        }else if([name isEqualToString:@"WCAgreementCheckBox"]){
            if(count<2)options[count]=inRoot(child,card);
            count++;
        }
    }
    if(!login||!cancel)return 0;
    *button=login;
    return deviceLoginGroup260(card.bounds,inRoot(login,card),inRoot(cancel,card),options,count,frames);
}
static NSUInteger deviceManageLayout194(UIView *content,UIView *card,CGRect *frames,UIControl **action,UILabel **type){
    UIControl *logout=nil;
    UILabel *deviceType=nil;
    CGRect items[4];
    NSUInteger count=0;
    for(UIView *child in content.subviews){
        if(child.hidden||child.alpha<.02)continue;
        NSString *name=NSStringFromClass(child.class);
        if([name isEqualToString:@"MultiDeviceActionButton"]){
            if(count>=4)return 0;
            items[count++]=inRoot(child,card);
        }else if([name isEqualToString:@"MMUIButton"]&&[child isKindOfClass:UIControl.class]){
            NSUInteger budget=16;
            if(groupActionView547(child,@"退出登录",0,&budget)){
                if(logout)return 0;
                logout=(UIControl *)child;
            }else{
                // Top visible label = device kind. Do not read the hostname.
                for(UIView *part in child.subviews){
                    if(![part isKindOfClass:UILabel.class]||part.hidden||!goodRect(part.bounds))continue;
                    if(!deviceType||CGRectGetMinY(part.frame)<CGRectGetMinY(deviceType.frame))deviceType=(UILabel *)part;
                }
            }
        }
    }
    if(!logout||!deviceType||!deviceTiles194(card.bounds,inRoot(logout,card),items,count,frames))return 0;
    *action=logout;
    *type=deviceType;
    return count+1;
}
static BOOL deviceApply194(UIView *content){
    UIView *card=content.superview;
    UIViewController *owner=deviceOwner194(content);
    if(!content.window||!deviceAllowed194()||!owner||
       ![NSStringFromClass(card.class) isEqualToString:@"MultiDeviceCardView"]||
       ![NSStringFromClass(card.superview.class) isEqualToString:@"WCSheetView"]||
       card.layer.contents||content.layer.contents||content.hidden||!goodRect(content.bounds)||
       (content.backgroundColor&&CGColorGetAlpha(content.backgroundColor.CGColor)>.02))return NO;
    CGRect frames[5];
    UIControl *logout=nil;
    UIView *login=nil;
    UILabel *deviceType=nil;
    BOOL confirmation=[NSStringFromClass(content.class) isEqualToString:@"MultiDeviceCardLoginContentView"];
    NSUInteger count=confirmation?deviceLoginLayout196(content,card,frames,&login):
        deviceManageLayout194(content,card,frames,&logout,&deviceType);
    if(!count)return NO;
    WCDDeviceStyle194 *style=objc_getAssociatedObject(content,&DeviceStyleKey194);
    if(!style){
        style=[WCDDeviceStyle194 new];style.content=content;
        objc_setAssociatedObject(content,&DeviceStyleKey194,style,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    }
    BOOL mounting=style.card!=card||style.plates.count!=count;
    if(!mounting&&confirmation){
        for(NSUInteger i=0;i<count;i++){
            if(fabs(style.plates[i].bounds.size.height-frames[i].size.height)>.5){mounting=YES;break;}
        }
    }
    if(mounting){
        NSMutableArray *made=[NSMutableArray arrayWithCapacity:count];
        for(NSUInteger i=0;i<count;i++){
            CGFloat radius=confirmation||i+1==count?frames[i].size.height/2:26;
            if(confirmation&&i==2)radius=MIN(radius,26);
            UIView *glass=contactCardsNewGlass531(frames[i],radius);
            if(!glass)return NO;
            glass.userInteractionEnabled=NO;
            glass.accessibilityElementsHidden=YES;
            wsDeviceRim316(glass,radius);
            [made addObject:glass];
        }
        // A successful login can swap content inside one existing card. Only
        // the frontmost content owns its clear background during that handoff.
        WCDDeviceStyle194 *previous=objc_getAssociatedObject(card,&DeviceCardOwner196);
        if(previous&&previous!=style){
            UIView *peer=previous.content;
            if(peer.superview==card&&!peer.hidden&&peer.alpha>.02){
                NSArray *order=card.subviews;
                if([order indexOfObjectIdenticalTo:peer]>[order indexOfObjectIdenticalTo:content])return NO;
            }
            [previous restore];
        }
        [style restore];
        style.card=card;style.plates=made.copy;
        objc_setAssociatedObject(card,&DeviceCardOwner196,style,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
        deviceMounts194++;
    }
    style.logout=logout;style.deviceType=deviceType;
    if(confirmation)deviceRoundLogin196(style,login);
    for(NSUInteger i=0;i<count;i++){
        UIView *glass=style.plates[i];
        if(!CGRectEqualToRect(glass.frame,frames[i]))glass.frame=frames[i];
        if(glass.superview!=card)[card insertSubview:glass belowSubview:content];
    }
    if(!style.cleared||![card.backgroundColor isEqual:UIColor.clearColor]){
        if(!style.cleared)style.contentOpaque=content.opaque;
        content.opaque=NO;
        style.saved=card.backgroundColor;style.opaque=card.opaque;style.cleared=YES;
        card.opaque=NO;card.backgroundColor=UIColor.clearColor;
    }
    deviceEdgeSync196(style,owner);
    if(mounting){
        // UIKit can attach its decorations after the first card layout.
        __weak WCDDeviceStyle194 *weakStyle=style;
        dispatch_async(dispatch_get_main_queue(),^{
            WCDDeviceStyle194 *live=weakStyle;
            if(!live.content.window||!live.plates.count||live!=objc_getAssociatedObject(live.content,&DeviceStyleKey194))return;
            [UIView performWithoutAnimation:^{
                deviceEdgeSync196(live,deviceOwner194(live.content));
            }];
        });
    }
    return YES;
}
static void deviceSync194(UIView *content){
    static __thread BOOL busy;
    if(!content||busy||!NSThread.isMainThread)return;
    busy=YES;
    [CATransaction begin];[CATransaction setDisableActions:YES];
    @try{
        if(content.window){
            if(!deviceContents194)deviceContents194=[NSHashTable weakObjectsHashTable];
            [deviceContents194 addObject:content];
        }else [deviceContents194 removeObject:content];
        if(!deviceApply194(content))deviceUnstyle194(content);
    }@catch(__unused NSException *e){deviceUnstyle194(content);deviceStage194=@"native-layout";}
    @finally{[CATransaction commit];busy=NO;}
}
static void (*deviceLayoutIMP194)(UIView *,SEL),(*deviceWindowIMP194)(UIView *,SEL);
static void deviceLayout194(UIView *content,SEL cmd){
    deviceLayoutIMP194(content,cmd);
    deviceSync194(content);
}
static void deviceWindow194(UIView *content,SEL cmd){
    deviceWindowIMP194(content,cmd);
    deviceSync194(content);
}
static void (*deviceLoginLayoutIMP196)(UIView *,SEL),(*deviceLoginWindowIMP196)(UIView *,SEL);
static void deviceLoginLayoutHook196(UIView *content,SEL cmd){
    deviceLoginLayoutIMP196(content,cmd);
    homeLoginCover197(content);
    deviceSync194(content);
}
static void deviceLoginWindowHook196(UIView *content,SEL cmd){
    deviceLoginWindowIMP196(content,cmd);
    homeLoginCover197(content);
    deviceSync194(content);
}
static void deviceRefresh194(void){
    for(UIView *content in deviceContents194.allObjects){
        deviceSync194(content);
        if(!deviceAllowed194())for(UIWindow *sheet in content.window.windowScene.windows){
            WCGClearSheetSession554 *session=objc_getAssociatedObject(sheet,&ClearSheetSessionKey554);
            if(session.backdrop.device194&&!session.hidePending)clearSheetEnd555(sheet,session);
        }
    }
}

// The existing event observer runs before WCActionSheet's synchronous layout.
// Remember only a completed touch on this view's own native logout control.
static void deviceTouch194(UIWindow *base,UITouch *touch){
    if(!deviceContents194.count||touch.phase!=UITouchPhaseEnded)return;
    for(UIView *content in deviceContents194){
        if(content.window!=base)continue;
        WCDDeviceStyle194 *style=objc_getAssociatedObject(content,&DeviceStyleKey194);
        UIControl *logout=style.logout;
        if(!logout||!logout.enabled||!isWithin(touch.view,logout)||!visible(logout,base)||
           !CGRectContainsPoint(logout.bounds,[touch locationInView:logout]))continue;
        deviceTaps194++;deviceStage194=@"source";
        devicePending194=style;style.deadline=CACurrentMediaTime()+.80;
        // A sheet can become visible before its buttons receive layout. Only
        // recheck this specific source in its own scene, for a bounded period.
        __weak WCDDeviceStyle194 *weak=style;
        CFTimeInterval deadline=style.deadline;
        const int retryMS[]={16,60,140,290,460};
        for(unsigned i=0;i<sizeof(retryMS)/sizeof(retryMS[0]);i++){
            dispatch_after(dispatch_time(DISPATCH_TIME_NOW,retryMS[i]*NSEC_PER_MSEC),dispatch_get_main_queue(),^{
                WCDDeviceStyle194 *live=weak;
                if(!live||live!=devicePending194||live.deadline!=deadline)return;
                for(UIWindow *candidate in live.logout.window.windowScene.windows){
                    if(!candidate.hidden&&[candidate isKindOfClass:NSClassFromString(@"WCActionSheet")])
                        deviceObserve194(candidate);
                }
            });
        }
        return;
    }
}

// Accept the two controls only with the unabridged question for the same
// device. Do not replace a longer warning, extra choice, or account dialog.
static NSString *deviceWords194(NSString *text){
    return [[text componentsSeparatedByCharactersInSet:NSCharacterSet.whitespaceAndNewlineCharacterSet]
        componentsJoinedByString:@""];
}
static BOOL deviceQuestion194(NSString *title,NSString *device){
    NSString *kind=deviceWords194(device),*question=deviceWords194(title);
    if(!kind.length||kind.length>28)return NO;
    NSString *stem=[@"退出" stringByAppendingString:kind];
    return [question isEqualToString:[stem stringByAppendingString:@"？"]]||
           [question isEqualToString:[stem stringByAppendingString:@"?"]];
}
static BOOL deviceParts194(UIView *node,NSUInteger depth,NSUInteger *budget,NSMutableArray<UIView *> *found){
    if(node.hidden||node.alpha<.02)return YES;
    if(!*budget||depth>7||[node isKindOfClass:UIVisualEffectView.class])return NO;
    --*budget;
    if([node isKindOfClass:UIButton.class]){
        if(![(UIButton *)node isEnabled])return NO;
        [found addObject:node];
        return found.count<=3;
    }
    if([node isKindOfClass:UIControl.class]||[node isKindOfClass:UITextView.class])return NO;
    if([node isKindOfClass:UILabel.class]&&labelText((UILabel *)node).length){
        [found addObject:node];
        return found.count<=3;
    }
    for(UIView *child in node.subviews)if(!deviceParts194(child,depth+1,budget,found))return NO;
    return YES;
}
// Positions stay in the real button bounds. The existing confirmation hit
// guard disallows the old full-width destructive action outside the red pill.
static CGRect deviceConfirmBox194(CGRect safe,CGRect first,CGRect second,CGFloat a,CGFloat b,
                                   CGRect *red,CGRect *gray){
    CGFloat w=MIN(292,safe.size.width-38),x=CGRectGetMidX(safe);
    if(!goodRect(safe)||!goodRect(first)||!goodRect(second)||w<224||
       !isfinite(a)||!isfinite(b)||b-a<50||b-a>90||CGRectIntersectsRect(first,second))return CGRectNull;
    *red=CGRectMake(x-w/2+24,a-22,w-48,44);
    *gray=CGRectMake(x-w/2+24,b-22,w-48,44);
    CGRect box=CGRectMake(x-w/2,a-74,w,b-a+108);
    if(!CGRectContainsRect(first,*red)||!CGRectContainsRect(second,*gray)||
       !CGRectContainsRect(CGRectInset(safe,0,-4),box)||CGRectGetMidY(box)<CGRectGetMidY(safe))return CGRectNull;
    return box;
}
static BOOL devicePosition194(WCGGroupSheetGlass547 *face,UIWindow *sheet){
    UIButton *exit=(UIButton *)face.confirmControl,*cancel=(UIButton *)face.cancelControl;
    UILabel *prompt=face.devicePrompt194;
    UIView *panel=face.sourcePanel;
    if(!panel||panel.window!=sheet||prompt.window!=sheet||exit.window!=sheet||cancel.window!=sheet||
       !isWithin(prompt,panel)||!isWithin(exit,panel)||!isWithin(cancel,panel)||
       !exit.enabled||!cancel.enabled||exit.hidden||cancel.hidden||prompt.hidden||
       ![exit.currentTitle isEqualToString:@"退出"]||![cancel.currentTitle isEqualToString:@"取消"]||
       ![labelText(prompt) isEqualToString:face.prompt653.text])return NO;
    CGRect first=inRoot(exit,sheet),second=inRoot(cancel,sheet),red,gray;
    CGRect a=inRoot(exit.titleLabel,sheet),b=inRoot(cancel.titleLabel,sheet);
    if(!goodRect(a)||!goodRect(b)||a.size.height>36||b.size.height>36)return NO;
    CGRect safe=UIEdgeInsetsInsetRect(sheet.bounds,sheet.safeAreaInsets);
    CGRect box=deviceConfirmBox194(safe,first,second,CGRectGetMidY(a),CGRectGetMidY(b),&red,&gray);
    if(!goodRect(box)||[face.prompt653 sizeThatFits:CGSizeMake(CGFLOAT_MAX,30)].width>box.size.width-24)return NO;
    if(!CGRectEqualToRect(face.frame,sheet.bounds))face.frame=sheet.bounds;
    clearSheetSetVisualFrame556(face.face653,box);
    clearSheetSetVisualFrame556(face.capsuleGlass,face.face653.bounds);
    clearSheetSetVisualFrame556(face.prompt653,CGRectMake(12,15,box.size.width-24,26));
    clearSheetSetVisualFrame556(face.confirmCopy,CGRectOffset(red,-box.origin.x,-box.origin.y));
    clearSheetSetVisualFrame556(face.cancelCopy,CGRectOffset(gray,-box.origin.x,-box.origin.y));
    return YES;
}
static BOOL deviceBind194(UIWindow *sheet,WCDDeviceStyle194 *style,UIScrollView *panel){
    if(!panel||panel.layer.mask||panel.dragging||panel.decelerating||
       !groupSheetShape547(panel,sheet,WCGGroupActionClear547))return NO;
    NSUInteger budget=72;
    NSMutableArray<UIView *> *found=[NSMutableArray arrayWithCapacity:3];
    deviceStage194=@"verify-actions";
    if(!deviceParts194(panel,0,&budget,found)||found.count!=3)return NO;
    UIButton *exit=nil,*cancel=nil;
    UILabel *prompt=nil;
    for(UIView *item in found){
        if([item isKindOfClass:UILabel.class])prompt=(UILabel *)item;
        else if([[(UIButton *)item currentTitle] isEqualToString:@"退出"])exit=(UIButton *)item;
        else if([[(UIButton *)item currentTitle] isEqualToString:@"取消"])cancel=(UIButton *)item;
    }
    if(!exit||!cancel||!prompt||exit.superview!=cancel.superview||
       !deviceQuestion194(labelText(prompt),labelText(style.deviceType)))return NO;
    deviceStage194=@"verify-layout";
    WCGGroupSheetGlass547 *face=[[WCGGroupSheetGlass547 alloc] initWithFrame:sheet.bounds];
    face.device194=YES;face.devicePrompt194=prompt;
    face.sourcePanel=panel;face.confirmControl=exit;face.cancelControl=cancel;
    face.prompt653=clearHeading653(labelText(prompt),NO);
    face.face653=[UIView new];
    face.confirmCopy=clearSheetTitleCopy555(exit.titleLabel);
    face.cancelCopy=clearSheetTitleCopy555(cancel.titleLabel);
    if(!face.confirmCopy||!face.cancelCopy||!devicePosition194(face,sheet))return NO;
    face.capsuleGlass=contactCardsNewGlass531(face.face653.bounds,32);
    if(!face.capsuleGlass)return NO;
    face.capsuleGlass.frame=face.face653.bounds;
    face.accessibilityElementsHidden=YES;
    face.autoresizingMask=UIViewAutoresizingFlexibleWidth|UIViewAutoresizingFlexibleHeight;
    [face addSubview:face.face653];
    [face.face653 addSubview:face.capsuleGlass];
    [face.face653 addSubview:face.prompt653];
    for(UILabel *label in @[face.confirmCopy,face.cancelCopy]){
        BOOL red=label==face.confirmCopy;
        label.attributedText=nil;label.text=red?exit.currentTitle:cancel.currentTitle;
        label.textAlignment=NSTextAlignmentCenter;
        label.textColor=red?UIColor.whiteColor:UIColor.labelColor;
        label.backgroundColor=red?UIColor.systemRedColor:UIColor.systemGray5Color;
        label.layer.cornerRadius=22;label.clipsToBounds=YES;
        [face.face653 addSubview:label];
    }
    face.originWindow653=style.logout.window;
    face.deviceSource194=style.plates.lastObject.bounds.size;
    CGRect source=inRoot(style.logout,style.logout.window);
    face.sourcePoint653=[sheet convertPoint:CGPointMake(CGRectGetMidX(source),CGRectGetMidY(source))
        fromWindow:style.logout.window];
    face.accepting653=UIAccessibilityIsReduceMotionEnabled();
    WCGClearSheetSession554 *session=[WCGClearSheetSession554 new];
    session.owner=deviceOwner194(style.content);session.backdrop=face;
    session.updating=YES;
    objc_setAssociatedObject(sheet,&ClearSheetSessionKey554,session,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    @try{
        [sheet addSubview:face];
        if(face.window!=sheet){clearSheetEnd555(sheet,session);return NO;}
        // The real controls remain in their original hierarchy. No synthetic
        // action, no movement of their container and no delayed sign-out.
        clearSheetMaskPanel557(session,panel);
        clearSheetWatchCancel556(session,cancel);
        if(!face.accepting653)openConfirmation194(session,sheet);
        deviceStage194=@"mounted";deviceSheets194++;
    }@catch(__unused NSException *e){
        clearSheetEnd555(sheet,session);
        return NO;
    }@finally{session.updating=NO;}
    return YES;
}
static BOOL deviceReconcile194(UIWindow *sheet,WCGClearSheetSession554 *session){
    if(session.updating||session.dismissing||sheet.hidden)return YES;
    session.updating=YES;
    @try{
        WCGGroupSheetGlass547 *face=session.backdrop;
        NSArray *mask=face.sourcePanel?[session.panelMasks objectForKey:(UIScrollView *)face.sourcePanel]:nil;
        if(deviceAllowed194()&&session.owner.viewIfLoaded.window.windowScene==sheet.windowScene&&
           face.window==sheet&&mask.count==2&&face.sourcePanel.layer.mask==mask[1]&&
           devicePosition194(face,sheet))return YES;
    }@catch(__unused NSException *e){}
    @finally{session.updating=NO;}
    deviceStage194=@"restored";deviceFallback194++;
    clearSheetEnd555(sheet,session);
    return YES;
}
static void deviceObserve194(UIWindow *sheet){
    static __thread BOOL probing;
    WCDDeviceStyle194 *style=devicePending194;
    if(!style||probing||!NSThread.isMainThread)return;
    if(CACurrentMediaTime()>style.deadline){devicePending194=nil;return;}
    UIWindow *base=style.logout.window;
    UIViewController *owner=deviceOwner194(style.content);
    if(!owner||owner.navigationController.topViewController!=owner||!base.windowScene||base.hidden||
       !visible(style.logout,base)||base.windowScene.activationState!=UISceneActivationStateForegroundActive||
       sheet==base||base.windowScene!=sheet.windowScene||sheet.hidden||!deviceAllowed194()||
       ![sheet isKindOfClass:NSClassFromString(@"WCActionSheet")]||
       objc_getAssociatedObject(sheet,&ClearSheetSessionKey554)||objc_getAssociatedObject(sheet,&CallMenuKey652))return;
    probing=YES;
    @try{
        NSUInteger budget=60;
        UIScrollView *panel=callPanel652(sheet,0,&budget);
        if(deviceBind194(sheet,style,panel))devicePending194=nil;
    }@catch(__unused NSException *e){deviceStage194=@"native-sheet";}
    @finally{probing=NO;}
}
static void deviceReport194(NSMutableString *out){
    NSUInteger count=0;
    for(UIView *view in deviceContents194){
        WCDDeviceStyle194 *s=objc_getAssociatedObject(view,&DeviceStyleKey194);
        if(!view.window)continue;
        count+=s.plates.count;
        UIViewController *page=deviceOwner194(view);
        UIScrollView *sheet=s.edgeSheet;
        WCDDeviceEdge196 *edge=objc_getAssociatedObject(sheet,&DeviceEdgeKey196);
        if([NSStringFromClass(view.class) isEqualToString:@"MultiDeviceCardLoginContentView"]){
            NSUInteger options=0;
            for(UIView *v in view.subviews)
                if(!v.hidden&&v.alpha>=.02&&goodRect(v.bounds)&&[NSStringFromClass(v.class) isEqualToString:@"WCAgreementCheckBox"])options++;
            [out appendFormat:@"deviceLogin260 options=%lu grouped=%d clear=%d\n",
                (unsigned long)options,options==2&&s.plates.count==3,s.cleared];
            [out appendFormat:@"deviceLogin196 plates=%lu rounded=%d edge=%d\n",
                (unsigned long)s.plates.count,s.loginButton!=nil,edge!=nil];
        }
        if(s.plates.count&&!edge){
            [out appendFormat:@"deviceEdge196 inactive background=%d sheet=%d\n",On176(G_global_background),
                [s.card.superview isKindOfClass:UIScrollView.class]];
        }
        if(edge&&s&&edge.cards.anyObject==s){
            UIView *root=page.viewIfLoaded;
            CGRect bar=inRoot(page.navigationController.navigationBar,root),box=inRoot(sheet,root);
            [out appendFormat:@"deviceEdge196 overlap=%.2f owned=%d muted=%lu cards=%lu\n",
                CGRectGetMaxY(bar)-CGRectGetMinY(box),edge.effect!=nil,(unsigned long)edge.muted.count,(unsigned long)edge.cards.count];
        }
        UIView *title=objc_getAssociatedObject(page,&SettingsTitleGlassKey529);
        BOOL mounted=title.window==view.window&&isWithin(title,page.navigationController.navigationBar);
        [out appendFormat:@"deviceTitle195 mounted=%d frame=%@\n",mounted,
            mounted?NSStringFromCGRect([title convertRect:title.bounds toView:view.window]):@"-"];
    }
    [out appendFormat:@"device194 plates=%lu mounts=%lu restored=%lu taps=%lu sheets=%lu fallback=%lu stage=%@\n",
        (unsigned long)count,deviceMounts194,deviceRestores194,deviceTaps194,deviceSheets194,deviceFallback194,deviceStage194?:@"idle"];
}
