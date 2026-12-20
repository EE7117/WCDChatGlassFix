#import "WCDGeometry299.h"
// Two independent renderers below the original WCListPhotoCellView controls.
// Only the enclosing page owns these records. No actions are added to WeChat.
static NSUInteger publishPairs299,publishTaps299,publishPrivate299,publishSheets299,publishSends299,publishRestores299;
static char PublishHint299,PublishSheet299;
@interface WCDPublishTile299 : NSObject
@property(nonatomic,weak) UIButton *button;
@property(nonatomic,weak) UIViewController *page;
@property(nonatomic,weak) UITableView *table;
@property(nonatomic,weak) UIImageView *icon;
@property(nonatomic,weak) UILabel *caption;
@property(nonatomic,strong) UIImage *oldImage,*replacement;
@property(nonatomic,strong) UIColor *background,*tint,*ink;
@property(nonatomic,strong) WCDNativeSurface246 *glass;
@property(nonatomic) BOOL opaque,secret;
- (void)restore;
@end
static NSMapTable<UIButton *,WCDPublishTile299 *> *publishTiles299;
@implementation WCDPublishTile299
- (void)restore {
    UIButton *b=_button;
    if(_icon.image==_replacement){
        _icon.image=_oldImage;
        if([_icon.tintColor isEqual:UIColor.labelColor])_icon.tintColor=_tint;
    }
    if([_caption.textColor isEqual:UIColor.labelColor])_caption.textColor=_ink;
    if([b.backgroundColor isEqual:UIColor.clearColor]){
        b.backgroundColor=_background;
        b.opaque=_opaque;
    }
    if(b&&[publishTiles299 objectForKey:b]==self)[publishTiles299 removeObjectForKey:b];
    nativeBind246(_glass,nil);
    [_glass removeFromSuperview];
    _button=nil;_icon=nil;_caption=nil;_glass=nil;
}
- (void)dealloc {[self restore];}
@end

static NSString *publishTrim299(NSString *text){
    static NSCharacterSet *trim;
    if(!trim){
        NSMutableCharacterSet *set=[NSCharacterSet.whitespaceAndNewlineCharacterSet mutableCopy];
        [set addCharactersInString:@"\uFFFC\u200B\uFE0F\u00A0"];
        [set addCharactersInRange:NSMakeRange(0xe000,0x1900)];
        trim=[set copy];
    }
    return [text stringByTrimmingCharactersInSet:trim];
}
static BOOL publishPair299(UIViewController *page,WCGSettingsCards530 *state,UIView *parent,UITableView *table){
    if(!parent||parent.hidden||parent.window!=table.window||!On176(G_moments_people))return NO;
    UIButton *buttons[2]={nil,nil};
    UIImageView *icons[2]={nil,nil};
    UILabel *captions[2]={nil,nil};
    for(UIView *v in parent.subviews){
        if(v.class!=UIButton.class||v.hidden||v.alpha<.05)continue;
        UIStackView *stack=(id)remarkChild538(v,@"UIStackView");
        if(!stack||stack.hidden)return NO;
        UILabel *label=(id)remarkChild538(stack,@"UILabel");
        NSString *title=publishTrim299(label.text?:label.attributedText.string);
        BOOL secret=[title isEqualToString:@"私密发表"]||[title isEqualToString:@"私密發表"];
        if(!secret&&![title isEqualToString:@"发表"]&&![title isEqualToString:@"發表"])return NO;
        if(buttons[secret])return NO;
        UIImageView *icon=(id)remarkChild538(remarkChild538(stack,@"UIView"),@"UIImageView");
        if(!icon||icon.hidden)return NO;
        buttons[secret]=(id)v;icons[secret]=icon;captions[secret]=label;
    }
    if(!buttons[0]||!buttons[1])return NO;
    CGRect a=buttons[0].frame,b=buttons[1].frame;
    if(!wcdPair299(a.size.width,b.size.width,a.size.height,b.size.height,
        CGRectGetMinX(b)-CGRectGetMaxX(a),b.origin.y-a.origin.y))return NO;
    NSArray<WCDPublishTile299 *> *tiles=state.publishTiles299;
    if(tiles.count!=2||tiles[0].button!=buttons[0]||tiles[1].button!=buttons[1]||
       tiles[0].icon!=icons[0]||tiles[1].icon!=icons[1]||tiles[0].caption!=captions[0]||tiles[1].caption!=captions[1]){
        NSMutableArray *prepared=[NSMutableArray arrayWithCapacity:2];
        for(int i=0;i<2;i++){
            WCDPublishTile299 *t=[WCDPublishTile299 new];
            t.glass=nativeSurface246(CGRectInset(buttons[i].frame,1.5,2),24);
            t.replacement=[UIImage systemImageNamed:i?@"lock":@"camera" withConfiguration:
                [UIImageSymbolConfiguration configurationWithPointSize:20 weight:UIImageSymbolWeightMedium]];
            if(!t.glass||!t.replacement)return NO;
            [prepared addObject:t];
        }
        for(WCDPublishTile299 *old in tiles)[old restore];
        if(!publishTiles299)publishTiles299=[NSMapTable weakToWeakObjectsMapTable];
        for(int i=0;i<2;i++){
            WCDPublishTile299 *t=prepared[i];
            UIButton *button=buttons[i];
            t.button=button;t.icon=icons[i];t.page=page;t.table=table;t.secret=i==1;
            t.oldImage=t.icon.image;t.tint=t.icon.tintColor;
            t.caption=captions[i];t.ink=t.caption.textColor;
            t.background=button.backgroundColor;t.opaque=button.opaque;
            t.glass.separate=YES;t.glass.tag=CardTag;
            [publishTiles299 setObject:t forKey:button];
            nativeBind246(t.glass,button);
        }
        publishPairs299++;
        state.publishTiles299=prepared;tiles=state.publishTiles299;
    }
    for(WCDPublishTile299 *t in tiles){
        UIButton *b=t.button;
        CGRect frame=CGRectInset(b.frame,1.5,2);
        if(!CGRectEqualToRect(frame,t.glass.frame))t.glass.frame=frame;
        if(t.glass.superview!=parent)[parent insertSubview:t.glass belowSubview:b];
        if(![b.backgroundColor isEqual:UIColor.clearColor]){
            t.background=b.backgroundColor;t.opaque=b.opaque;b.backgroundColor=UIColor.clearColor;b.opaque=NO;
        }
        if(t.icon.image!=t.replacement){t.oldImage=t.icon.image;t.icon.image=t.replacement;}
        if(![t.icon.tintColor isEqual:UIColor.labelColor])t.icon.tintColor=UIColor.labelColor;
        if(![t.caption.textColor isEqual:UIColor.labelColor])t.caption.textColor=UIColor.labelColor;
    }
    return YES;
}

@interface WCDPublishHint299 : NSObject
@property(nonatomic,weak) WCDPublishTile299 *tile;
@property(nonatomic,weak) UITouch *touch;
@property(nonatomic,weak) UIWindow *base;
@property(nonatomic) CFTimeInterval deadline;
@end
@implementation WCDPublishHint299
@end
static BOOL publishLive299(WCDPublishHint299 *hint){
    WCDPublishTile299 *t=hint.tile;
    UIWindow *w=hint.base;
    return t&&w&&!w.hidden&&t.button.window==w&&t.glass.window==w&&t.button.enabled&&!t.button.hidden&&
        t.page.viewIfLoaded.window==w&&!t.page.presentedViewController&&!t.page.isBeingDismissed&&
        (!t.page.navigationController||t.page.navigationController.topViewController==t.page)&&
        On176(G_actions_publish)&&On176(G_moments_people)&&globalGlassEnabled544();
}
static void publishTouch299(UIWindow *window,UITouch *touch){
    if(!touch||!publishTiles299.count||!window.windowScene)return;
    UIWindowScene *scene=window.windowScene;
    WCDPublishHint299 *hint=objc_getAssociatedObject(scene,&PublishHint299);
    if(touch.phase==UITouchPhaseBegan){
        if(hint)objc_setAssociatedObject(scene,&PublishHint299,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
        UIView *v=touch.view;
        for(int i=0;v&&i<7;i++,v=v.superview){
            if(v.class!=UIButton.class)continue;
            WCDPublishTile299 *tile=[publishTiles299 objectForKey:(id)v];
            if(!tile)continue;
            hint=[WCDPublishHint299 new];hint.base=window;hint.tile=tile;hint.touch=touch;
            if(publishLive299(hint))objc_setAssociatedObject(scene,&PublishHint299,hint,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
            break;
        }
    }else if(hint&&hint.touch==touch&&(touch.phase==UITouchPhaseEnded||touch.phase==UITouchPhaseCancelled)){
        UIButton *b=hint.tile.button;
        if(touch.phase!=UITouchPhaseEnded||!publishLive299(hint)||hint.tile.table.dragging||hint.tile.table.decelerating||
           !CGRectContainsPoint(b.bounds,[touch locationInView:b])){
            objc_setAssociatedObject(scene,&PublishHint299,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);return;
        }
        hint.deadline=CACurrentMediaTime()+.85;
        publishTaps299++;if(hint.tile.secret)publishPrivate299++;
    }
}

static NSString *publishLabel299(UIButton *b){
    NSString *text=publishTrim299(b.currentAttributedTitle.string?:b.currentTitle);
    if(!text.length)text=publishTrim299(b.titleLabel.text);
    if(!text.length)text=publishTrim299(callLabel652(b,3));
    if(!text.length){
        for(UIView *v in b.subviews)if([v isKindOfClass:UILabel.class]&&!v.hidden){
            NSString *caption=publishTrim299(((UILabel *)v).text);
            if(caption.length){text=caption;break;}
        }
    }
    return text.length?text:publishTrim299(b.accessibilityLabel);
}
static BOOL publishCommands299(UIView *v,NSUInteger depth,NSUInteger *budget,NSMutableArray<UIButton *> *buttons){
    if(v.hidden)return YES;
    if(!*budget||depth>7)return NO;
    --*budget;
    if([v isKindOfClass:UIButton.class]){
        if(!callEvent652((id)v)||!publishLabel299((id)v).length)return NO;
        [buttons addObject:(id)v];return YES;
    }
    if([v isKindOfClass:UIControl.class])return NO;
    for(UIView *part in v.subviews)if(!publishCommands299(part,depth+1,budget,buttons))return NO;
    return YES;
}
@interface WCDPublishSheet299 : NSObject<UIAdaptivePresentationControllerDelegate>
@property(nonatomic,weak) UIWindow *window;
@property(nonatomic,weak) UIViewController *host;
@property(nonatomic,weak) UIView *panel,*shade;
@property(nonatomic,weak) UIAlertController *alert;
@property(nonatomic,strong) WCDPublishHint299 *hint;
@property(nonatomic,strong) NSMapTable<NSNumber *,UIButton *> *buttons;
@property(nonatomic,copy) NSArray<NSString *> *titles;
@property(nonatomic,strong) NSMapTable<UIView *,NSArray *> *masks;
@property(nonatomic) NSInteger cancelIndex;
@property(nonatomic) BOOL sent,retired,a11y,interactive,selected,presented;
- (void)restore;
- (void)present;
@end
@implementation WCDPublishSheet299
- (void)conceal {
    [CATransaction begin];[CATransaction setDisableActions:YES];
    @try{
        for(UIView *view in _shade?@[_panel,_shade]:@[_panel]){
            NSArray *old=[_masks objectForKey:view];
            if(old&&view.layer.mask==old.lastObject)continue;
            CALayer *blank=[CALayer layer];blank.frame=view.bounds;
            [_masks setObject:@[view.layer.mask?:NSNull.null,blank] forKey:view];
            view.layer.mask=blank;
        }
    }@finally{[CATransaction commit];}
}
- (void)restore {
    if(_retired)return;
    _retired=YES;
    _panel.accessibilityElementsHidden=_a11y;
    _panel.userInteractionEnabled=_interactive;
    for(UIView *v in _masks.keyEnumerator.allObjects){
        NSArray *saved=[_masks objectForKey:v];
        if(v.layer.mask==saved.lastObject)v.layer.mask=saved.firstObject==NSNull.null?nil:saved.firstObject;
    }
    UIAlertController *alert=_alert;
    if(alert.presentingViewController==_host&&!alert.isBeingDismissed&&!alert.presentedViewController)
        [alert dismissViewControllerAnimated:NO completion:nil];
    if(_window&&objc_getAssociatedObject(_window,&PublishSheet299)==self)
        objc_setAssociatedObject(_window,&PublishSheet299,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    publishRestores299++;
}
- (void)send:(NSInteger)index {
    if(_retired||_sent)return;
    _sent=YES;
    UIButton *b=[_buttons objectForKey:@(index)];
    UIControlEvents event=callEvent652(b);
    if(!event||!publishLive299(_hint)||!_window||_window.hidden||_window.windowScene!=_hint.base.windowScene||
       b.window!=_window||!isWithin(b,_panel)||![publishLabel299(b) isEqualToString:_titles[index]]){
        [self restore];return;
    }
    _panel.userInteractionEnabled=_interactive;
    publishSends299++;
    // Send exactly one original action after UIKit has relinquished the sheet.
    __weak typeof(self) weak=self;
    dispatch_after(dispatch_time(DISPATCH_TIME_NOW,800*NSEC_PER_MSEC),dispatch_get_main_queue(),^{[weak restore];});
    [b sendActionsForControlEvents:event];
}
- (void)finish:(NSInteger)index {
    if(_retired||_sent||_selected)return;
    _selected=YES;
    __weak typeof(self) weak=self;
    // A cancelled coordinator or a host removed during dismissal must not
    // strand the invisible original. Recovery never invokes a user command.
    dispatch_after(dispatch_time(DISPATCH_TIME_NOW,1200*NSEC_PER_MSEC),dispatch_get_main_queue(),^{
        if(!weak.sent)[weak restore];
    });
    UIAlertController *alert=_alert;
    if(alert.presentingViewController&&[alert.transitionCoordinator animateAlongsideTransition:nil
        completion:^(id<UIViewControllerTransitionCoordinatorContext> c){if(!c.isCancelled)[weak send:index];}])return;
    if(alert.presentingViewController&&!alert.isBeingDismissed)
        [alert dismissViewControllerAnimated:YES completion:^{[weak send:index];}];
    else dispatch_async(dispatch_get_main_queue(),^{[weak send:index];});
}
- (void)presentationControllerDidDismiss:(UIPresentationController *)controller {
    if(!_selected&&controller.presentedViewController==_alert)[self send:_cancelIndex];
}
- (void)present {
    if(_retired||!publishLive299(_hint)||!_window||_window.hidden||_panel.window!=_window||
       !_host||_host.presentedViewController||_host.isBeingDismissed){[self restore];return;}
    UIAlertController *alert=[UIAlertController alertControllerWithTitle:_hint.tile.secret?@"私密发表":@"发表"
        message:nil preferredStyle:UIAlertControllerStyleActionSheet];
    _alert=alert;
    __weak typeof(self) weak=self;
    for(NSInteger index=0;index<(NSInteger)_titles.count;index++){
        UIAlertActionStyle style=index==_cancelIndex?UIAlertActionStyleCancel:UIAlertActionStyleDefault;
        [alert addAction:[UIAlertAction actionWithTitle:_titles[index] style:style handler:^(__unused UIAlertAction *action){
            [weak finish:index];
        }]];
    }
    UIPopoverPresentationController *pop=alert.popoverPresentationController;
    if(pop){
        UIButton *source=_hint.tile.button;
        CGRect r=[source convertRect:source.bounds toView:_hint.base];
        pop.sourceView=_host.view;
        pop.sourceRect=[_host.view convertRect:[_window convertRect:r fromWindow:_hint.base] fromView:_window];
    }
    alert.presentationController.delegate=self;
    [_host presentViewController:alert animated:YES completion:nil];
    alert.presentationController.delegate=self;
    if(!alert.presentingViewController){[self restore];return;}
    _presented=YES;publishSheets299++;
}
@end
static void publishRelease299(UIWindow *window){
    WCDPublishSheet299 *menu=objc_getAssociatedObject(window,&PublishSheet299);
    [menu restore];
}
static BOOL publishObserve299(UIWindow *sheet){
    WCDPublishSheet299 *active=objc_getAssociatedObject(sheet,&PublishSheet299);
    if(active){
        if(sheet.hidden||!active.panel||active.panel.window!=sheet)[active restore];
        else if(active.presented&&!active.selected&&!active.sent&&!active.alert.presentingViewController){
            // The dismissal callback and the last layout can arrive in either order.
            dispatch_async(dispatch_get_main_queue(),^{
                if(!active.sent&&!active.selected&&!active.alert.presentingViewController)[active restore];
            });
        }
        else [active conceal];
        return YES;
    }
    UIWindowScene *scene=sheet.windowScene;
    WCDPublishHint299 *hint=objc_getAssociatedObject(scene,&PublishHint299);
    if(!hint||hint.deadline<CACurrentMediaTime()||sheet==hint.base||sheet.hidden||hint.base.windowScene!=scene||
       ![sheet isKindOfClass:NSClassFromString(@"WCActionSheet")]||!publishLive299(hint)||
       objc_getAssociatedObject(sheet,&ClearSheetSessionKey554)||objc_getAssociatedObject(sheet,&CallMenuKey652))return NO;
    UIViewController *host=sheet.rootViewController;
    if(!host||host.viewIfLoaded.window!=sheet||host.presentedViewController||host.isBeingDismissed)return NO;
    NSUInteger budget=80;
    UIScrollView *panel=callPanel652(host.viewIfLoaded,0,&budget);
    if(!panel||!panel.userInteractionEnabled)return NO;
    NSMutableArray<UIButton *> *commands=[NSMutableArray array];
    budget=100;
    if(!publishCommands299(panel,0,&budget,commands))return NO;
    [commands sortUsingComparator:^NSComparisonResult(UIButton *a,UIButton *b){
        CGFloat x=[a convertRect:a.bounds toView:panel].origin.y,y=[b convertRect:b.bounds toView:panel].origin.y;
        return x<y?NSOrderedAscending:x>y?NSOrderedDescending:NSOrderedSame;
    }];
    NSMutableArray<NSString *> *titles=[NSMutableArray array];
    WCDPublishSheet299 *menu=[WCDPublishSheet299 new];
    menu.buttons=[NSMapTable strongToWeakObjectsMapTable];
    unsigned cancels=0;BOOL media=NO,dup=NO;
    for(UIButton *button in commands){
        NSString *title=publishLabel299(button);
        if(!title.length||title.length>64)return NO;
        if([titles containsObject:title])dup=YES;
        WCGCallRole652 role=callRole652(title);
        if(role==WCGCallCancel652){cancels++;menu.cancelIndex=titles.count;}
        else if(role==WCGCamera656||role==WCGLibrary656||[title hasPrefix:@"拍摄"]||[title hasPrefix:@"拍攝"]||[title hasPrefix:@"拍照"]||
            [title hasPrefix:@"从相册选择"]||[title hasPrefix:@"从手机相册选择"]||[title hasPrefix:@"從相簿選擇"])media=YES;
        [menu.buttons setObject:button forKey:@(titles.count)];
        [titles addObject:title];
    }
    if(!wcdPublishMenu299((unsigned)titles.count,cancels,media,dup))return NO;
    for(UIView *v in panel.superview.subviews){
        if(v==panel||v.hidden||v.class!=UIView.class||v.subviews.count)continue;
        if(v.bounds.size.width<sheet.bounds.size.width*.92||v.bounds.size.height<sheet.bounds.size.height*.9)continue;
        if(menu.shade)return NO;
        menu.shade=v;
    }
    menu.titles=titles;menu.panel=panel;menu.hint=hint;menu.host=host;menu.window=sheet;
    menu.masks=[NSMapTable weakToStrongObjectsMapTable];
    menu.a11y=panel.accessibilityElementsHidden;menu.interactive=panel.userInteractionEnabled;
    objc_setAssociatedObject(scene,&PublishHint299,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    objc_setAssociatedObject(sheet,&PublishSheet299,menu,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    panel.accessibilityElementsHidden=YES;panel.userInteractionEnabled=NO;
    [menu conceal];
    dispatch_async(dispatch_get_main_queue(),^{
        @try{[menu present];}@catch(__unused NSException *e){[menu restore];}
    });
    return YES;
}
static void publishReport299(NSMutableString *out){
    [out appendFormat:@"publish299 pairs=%lu taps=%lu private=%lu sheets=%lu sent=%lu restored=%lu\n",
        (unsigned long)publishPairs299,(unsigned long)publishTaps299,(unsigned long)publishPrivate299,
        (unsigned long)publishSheets299,(unsigned long)publishSends299,(unsigned long)publishRestores299];
}
