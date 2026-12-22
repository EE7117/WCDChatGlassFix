// The WCSearchController guide and the embedded category bars have separate
// lifetimes. Only share material/geometry, never their editor or action targets.
static char HistoryBar313,HistoryBusy313,HistoryCancel313,HistoryCorner313;
static NSHashTable<UIView *> *historyTiles313;
static NSHashTable<UISearchBar *> *historyBars313;
static NSUInteger historyFields313,historyCancels313,historyProxy313,historyImages313,
    historyEmoji313,historyResizes313,historyRestores313,historyErrors313;

static BOOL historyBrowser313(UIViewController *page){
    if(!page)return NO;
    NSString *name=NSStringFromClass(page.class);
    return [name isEqualToString:@"IntelligentMsgImgBrowseViewController"]||
        ([name hasPrefix:@"MsgBrowser"]&&[name hasSuffix:@"ViewController"]);
}
static UIViewController *historyPage313(UIView *view){
    UIResponder *r=view;
    for(unsigned i=0;r&&i<16;i++,r=r.nextResponder)
        if([r isKindOfClass:UIViewController.class])return (UIViewController *)r;
    return nil;
}

@interface WCDHistoryCancel313 : NSObject
@property(nonatomic,weak) UIButton *button,*proxy;
@property(nonatomic,strong) WCDNativeSurface246 *plate;
@property(nonatomic,strong) NSMutableArray<UIView *> *paint;
@end
@implementation WCDHistoryCancel313
- (void)clear313 {
    [self.plate bind:nil];
    [self.plate removeFromSuperview];
    restoreSources(self.paint);
    [self.paint removeAllObjects];
}
@end
static void historyCancelClear313(UISearchBar *bar){
    WCDHistoryCancel313 *record=objc_getAssociatedObject(bar,&HistoryCancel313);
    if(!record)return;
    [record clear313];
    objc_setAssociatedObject(bar,&HistoryCancel313,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
}
static void historyPlace313(UISearchBar *bar,UITextField *field,UISearchController *search,UIButton *button){
    UIView *tray=field.superview;
    WCDHistoryCancel313 *current=objc_getAssociatedObject(bar,&HistoryCancel313);
    BOOL keep=search&&search.searchBar==bar&&bar.window&&current.plate.superview==tray&&
        current.button.window==bar.window&&isWithin(current.button,bar)&&sides176();
    if(![button isKindOfClass:UIButton.class]){if(!keep)historyCancelClear313(bar);return;}
    CGRect input=field?[field convertRect:field.bounds toView:bar]:CGRectZero;
    CGRect slot=[button convertRect:button.bounds toView:bar];
    CGRect frame=readerSearchActionFrame620(input,bar.bounds,NO);
    if(!bar.window||button.window!=bar.window||
       !isWithin(tray,bar)||button.hidden||button.alpha<.02||!goodRect(slot)||!goodRect(input)||
       input.size.height<26||input.size.height>52||!CGRectIntersectsRect(frame,slot)||
       CGRectGetMinX(frame)<CGRectGetMaxX(input)+2||!sides176()){
        if(!keep||current.button!=button)historyCancelClear313(bar);
        return;
    }
    WCDHistoryCancel313 *record=objc_getAssociatedObject(bar,&HistoryCancel313);
    if(record&&(record.button!=button||record.plate.superview!=tray||
       fabs(record.plate.bounds.size.height-frame.size.height)>.5)){
        historyCancelClear313(bar);record=nil;
    }
    CGRect local=[bar convertRect:frame toView:tray];
    if(!record){
        NSUInteger budget=28;
        if(contactHasPlateGlass541(button,button,NSClassFromString(@"UIGlassEffect"),0,&budget))return;
        UIImage *symbol=[UIImage systemImageNamed:@"xmark" withConfiguration:
            [UIImageSymbolConfiguration configurationWithPointSize:16 weight:UIImageSymbolWeightMedium]];
        WCDNativeSurface246 *plate=nativeSurface246(local,frame.size.height*.5);
        if(!plate||!symbol)return;
        UIButtonConfiguration *style=plate.renderer.configuration;
        style.image=symbol;
        style.baseForegroundColor=UIColor.labelColor;
        plate.renderer.configuration=style;
        plate.tag=CardTag;
        record=[WCDHistoryCancel313 new];record.plate=plate;record.button=button;
        record.paint=[NSMutableArray arrayWithCapacity:2];
        objc_setAssociatedObject(bar,&HistoryCancel313,record,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
        [tray addSubview:plate];historyCancels313++;
    }
    if(!CGRectEqualToRect(record.plate.frame,local))record.plate.frame=local;
    // A larger transparent button can sit above the visible Cancel. Observe
    // its tracking only, without forwarding, replacing or simulating actions.
    UIView *outer=search.viewIfLoaded.superview;
    UIButton *proxy=nil;
    for(UIView *v in outer.subviews){
        if(v.class!=UIButton.class||v.hidden||v.alpha<.02||!v.userInteractionEnabled||
           v.bounds.size.width>90||v.bounds.size.height>60||v.bounds.size.width<slot.size.width)continue;
        UIButton *b=(UIButton *)v;
        if(b.currentImage||b.currentTitle.length||!CGRectContainsPoint([b convertRect:b.bounds toView:bar],
           CGPointMake(CGRectGetMidX(slot),CGRectGetMidY(slot))))continue;
        if(proxy){proxy=nil;break;}
        proxy=b;
    }
    if(proxy!=record.proxy){
        if(proxy)historyProxy313++;
        record.proxy=proxy;
    }
    record.plate.separate=proxy!=nil;
    nativeBind246(record.plate,proxy?:button);
    NSMutableArray *paint=[NSMutableArray arrayWithCapacity:2];
    for(UIView *v in button.subviews){
        if([NSStringFromClass(v.class) isEqualToString:@"_UISystemBackgroundView"]){
            UIView *caption=remarkChild538(remarkChild538(v,@"UIView"),@"UILabel");
            if(caption&&(!objc_getAssociatedObject(caption.layer,&SuppressKey)||[record.paint containsObject:caption]))
                [paint addObject:caption];
            continue;
        }
        if(![v isKindOfClass:UILabel.class]&&![v isKindOfClass:UIImageView.class])continue;
        if(!objc_getAssociatedObject(v.layer,&SuppressKey)||[record.paint containsObject:v])[paint addObject:v];
    }
    reconcileSources(record.paint,paint);
}
static void historyCancelSync313(UISearchBar *bar,UITextField *field,UISearchController *search){
    UIButton *button=(UIButton *)remarkChild538(field.superview,@"UINavigationButton");
    historyPlace313(bar,field,search,button);
}
#import "WCDHistoryBase314.inc"
static void historyFieldClear313(UISearchBar *bar){
    historyBaseClear314(bar);
    WCGSettingsCards530 *state=objc_getAssociatedObject(bar,&HistoryBar313);
    if(!state)return;
    historyCancelClear313(bar);
    commonRoomSearchClear542(state);
    objc_setAssociatedObject(bar,&HistoryBar313,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
}
static BOOL historyField313(UISearchBar *bar){
    if(!bar.window||!NSThread.isMainThread)return NO;
    if(objc_getAssociatedObject(bar,&HistoryBusy313))return YES;
    WCGSettingsCards530 *state=objc_getAssociatedObject(bar,&HistoryBar313);
    UIViewController *page=historyPage313(bar);
    UISearchController *search=[page isKindOfClass:UISearchController.class]?(id)page:nil;
    UIViewController *owner=search?search.presentingViewController:page;
    if([owner isKindOfClass:UINavigationController.class])owner=((UINavigationController *)owner).topViewController;
    if(!historyBrowser313(owner)||!isWithin(bar,page.viewIfLoaded)){
        if(state)historyFieldClear313(bar);
        return NO;
    }
    if(!historyBars313)historyBars313=[NSHashTable weakObjectsHashTable];
    [historyBars313 addObject:bar];
    objc_setAssociatedObject(bar,&HistoryBusy313,@YES,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    @try{
        if(!On176(G_chat_search)||!groupRoomAllowed545()||bar.hidden){
            historyFieldClear313(bar);return YES;
        }
        if(!state){
            state=[WCGSettingsCards530 new];
            state.keepReaderFieldGlass605=YES;
            state.roomSearchBar=bar;
            objc_setAssociatedObject(bar,&HistoryBar313,state,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
        }
        state.page566=owner;
        UITextField *field=bar.searchTextField;
        UIView *old=state.roomSearchGlass;
        if(old&&fabs(old.bounds.size.height-field.bounds.size.height)>.5&&field.bounds.size.height>=26)
            commonRoomSearchClear542(state);
        roomSearchFieldSync545(state,bar,field);
        if(old!=state.roomSearchGlass&&state.roomSearchGlass)historyFields313++;
        if(state.roomSearchGlass.superview==field&&field){
            listSearchBaseApply601(state,bar,YES);
            if(search)paintSearchShell598(bar);
            else historyMountBase314(bar,page.viewIfLoaded);
        }else historyBaseClear314(bar);
        historyCancelSync313(bar,field,search);
    }@catch(__unused NSException *e){historyErrors313++;historyFieldClear313(bar);}
    @finally{objc_setAssociatedObject(bar,&HistoryBusy313,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);}
    return YES;
}

// Keep the grid, video controls and emoji selection badge outside the clip.
// WeChat can change column count without replacing the thumbnail object.
@interface WCDHistoryClip313 : NSObject
@property(nonatomic) CGFloat initial,applied;
@property(nonatomic) BOOL clipped;
@property(nonatomic,copy) CALayerCornerCurve curve;
@end
@implementation WCDHistoryClip313 @end
static void historyClip313(UIView *image,BOOL emoji,BOOL enabled){
    WCDHistoryClip313 *old=objc_getAssociatedObject(image,&HistoryCorner313);
    CGFloat side=MIN(image.bounds.size.width,image.bounds.size.height);
    CALayer *layer=image.layer;
    if(!enabled||!(side>=12&&side<=500)){
        if(!old)return;
        [CATransaction begin];[CATransaction setDisableActions:YES];
        if(fabs(layer.cornerRadius-old.applied)<.01)layer.cornerRadius=old.initial;
        if([layer.cornerCurve isEqualToString:kCACornerCurveContinuous])layer.cornerCurve=old.curve;
        if(image.clipsToBounds)image.clipsToBounds=old.clipped;
        [CATransaction commit];
        objc_setAssociatedObject(image,&HistoryCorner313,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
        historyRestores313++;return;
    }
    CGFloat scale=MAX(1,image.traitCollection.displayScale);
    CGFloat radius=round(MIN(14,MAX(3,side*(emoji?.17:.125)))*scale)/scale;
    if(!old){
        old=[WCDHistoryClip313 new];old.initial=layer.cornerRadius;
        old.clipped=image.clipsToBounds;old.curve=layer.cornerCurve;
        objc_setAssociatedObject(image,&HistoryCorner313,old,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
        if(emoji)historyEmoji313++;else historyImages313++;
    }else if(fabs(old.applied-radius)>.01)historyResizes313++;
    old.applied=radius;
    if(image.clipsToBounds&&fabs(layer.cornerRadius-radius)<.01&&
       [layer.cornerCurve isEqualToString:kCACornerCurveContinuous])return;
    [CATransaction begin];[CATransaction setDisableActions:YES];
    layer.cornerCurve=kCACornerCurveContinuous;
    layer.cornerRadius=radius;image.clipsToBounds=YES;
    [CATransaction commit];
}
static BOOL historyAncestor313(UIView *node,NSString *name){
    UIView *v=node.superview;
    for(unsigned d=0;v&&d<8;d++,v=v.superview)
        if([NSStringFromClass(v.class) isEqualToString:name])return YES;
    return NO;
}
static char HistoryTileBusy313;
static void historyTile313(UIView *tile){
    if(!NSThread.isMainThread||objc_getAssociatedObject(tile,&HistoryTileBusy313))return;
    objc_setAssociatedObject(tile,&HistoryTileBusy313,@YES,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    @try{
        BOOL emoji=[NSStringFromClass(tile.class) isEqualToString:@"EmojiCell"];
        BOOL single=[NSStringFromClass(tile.class) isEqualToString:@"WCC2CMsgImageSquareThumbView"];
        BOOL scoped=tile.window&&historyAncestor313(tile,emoji?@"EmojiBrowseView":@"IntelligentMsgBrowseView");
        if(single&&![NSStringFromClass(tile.superview.class) isEqualToString:@"IntelligenGridImageView"])scoped=NO;
        if(scoped){
            if(!historyTiles313)historyTiles313=[NSHashTable weakObjectsHashTable];
            [historyTiles313 addObject:tile];
        }else [historyTiles313 removeObject:tile];
        BOOL enabled=scoped&&On176(G_chat_search);
        if(single){historyClip313(tile,NO,enabled);return;}
        UIView *body=tile;
        if(emoji&&[tile isKindOfClass:UICollectionViewCell.class])body=((UICollectionViewCell *)tile).contentView;
        for(UIView *image in body.subviews){
            NSString *name=NSStringFromClass(image.class);
            BOOL match=emoji?([name isEqualToString:@"MMWebImageView"]||[name isEqualToString:@"MMEmoticonView"]):
                [name isEqualToString:@"WCC2CMsgImageSquareThumbView"];
            if(match)historyClip313(image,emoji,enabled);
        }
    }@catch(__unused NSException *e){historyErrors313++;}
    @finally{objc_setAssociatedObject(tile,&HistoryTileBusy313,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);}
}
static unsigned historyHooks313;
static void historyInstall313(void){
    NSArray *names=@[@"IntelligenGridImageView",@"WCC2CMsgImageSquareThumbView",@"EmojiCell",@"EmojiBrowseView"];
    const SEL selectors[]={@selector(layoutSubviews),@selector(didMoveToWindow)};
    for(unsigned i=0;i<names.count;i++){
        Class cls=NSClassFromString(names[i]);
        if(!cls||![cls isSubclassOfClass:(i==2?UICollectionViewCell.class:UIView.class)])continue;
        for(unsigned j=0;j<(i==3?1:2);j++){
            unsigned mask=1u<<(2*i+j);
            if(historyHooks313&mask)continue;
            SEL selector=selectors[j];
            Method method=class_getInstanceMethod(cls,selector);
            char result[12]={0};
            if(method)method_getReturnType(method,result,sizeof(result));
            if(!method||strcmp(result,"v")||method_getNumberOfArguments(method)!=2)continue;
            IMP prior=method_getImplementation(method);
            IMP hook=imp_implementationWithBlock(^(UIView *tile){
                ((void(*)(UIView *,SEL))prior)(tile,selector);
                if(tile.class!=cls)return;
                if(i==3)historyListLayout314(tile);
                else historyTile313(tile);
            });
            if(!class_addMethod(cls,selector,hook,method_getTypeEncoding(method)))method_setImplementation(method,hook);
            historyHooks313|=mask;
        }
    }
}
static void historyRefresh313(void){
    for(UISearchBar *bar in historyBars313.allObjects)if(bar.window)historyField313(bar);
    for(UIView *tile in historyTiles313.allObjects)historyTile313(tile);
}
static void historyReport313(NSMutableString *out){
    historyBaseReport314(out);
    [out appendFormat:@"history313 fields=%lu cancel=%lu proxy=%lu images=%lu emoji=%lu resize=%lu restore=%lu errors=%lu hooks=%x\n",
        (unsigned long)historyFields313,(unsigned long)historyCancels313,(unsigned long)historyProxy313,
        (unsigned long)historyImages313,(unsigned long)historyEmoji313,(unsigned long)historyResizes313,
        (unsigned long)historyRestores313,(unsigned long)historyErrors313,historyHooks313];
}
