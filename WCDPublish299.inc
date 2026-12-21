#import "WCDGeometry299.h"
#import "WCDPublishRules300.h"
#import "WCDPublishLifecycle301.h"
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

// An intent survives an album-cell relayout. Never hold a view, touch or
// controller alive while waiting for the native action-sheet window.
static char PublishWindow300;
static NSUInteger publishWindows300,publishRetries300,publishInPlace300,publishPrivateSheets300;
static unsigned publishCount300,publishWords300,publishEvents300;
static NSString *publishStage300;
@interface WCDPublishHint299 : NSObject
@property(nonatomic,weak) WCDPublishTile299 *tile;
@property(nonatomic,weak) UITouch *touch;
@property(nonatomic,weak) UIWindow *base;
@property(nonatomic,weak) UIViewController *page;
@property(nonatomic) CGRect anchor;
@property(nonatomic) CFTimeInterval deadline;
@property(nonatomic) BOOL tapped,secret;
@property(nonatomic) unsigned attempt;
@end
@implementation WCDPublishHint299
@end
static BOOL publishLive299(WCDPublishHint299 *hint){
    UIWindow *w=hint.base;
    UIViewController *page=hint.page;
    return w&&!w.hidden&&w.windowScene.activationState==UISceneActivationStateForegroundActive&&
        page.class==NSClassFromString(@"WCListViewController")&&page.viewIfLoaded.window==w&&
        !page.presentedViewController&&!page.isBeingDismissed&&!page.isMovingFromParentViewController&&
        (!page.navigationController||page.navigationController.topViewController==page)&&
        On176(G_actions_publish)&&On176(G_moments_people)&&globalGlassEnabled544();
}
static WCDPublishTile299 *publishHit300(UIWindow *window,UITouch *touch){
    // The 340pt parent UIButton can receive the touch for either child.
    // In that case use the actual two non-overlapping bounds, not an index.
    if(!touch.view||touch.view.window!=window)return nil;
    WCDPublishTile299 *match=nil;
    for(UIButton *b in publishTiles299.keyEnumerator){
        if(b.window!=window||b.hidden||!b.enabled||!b.superview||!isWithin(touch.view,b.superview)||
           !CGRectContainsPoint(b.bounds,[touch locationInView:b]))continue;
        WCDPublishTile299 *tile=[publishTiles299 objectForKey:b];
        if(!tile||tile.glass.window!=window||tile.table.dragging||tile.table.decelerating)continue;
        if(match)return nil;
        match=tile;
    }
    return match;
}
static void publishTouch299(UIWindow *window,UITouch *touch){
    if(!touch||!publishTiles299.count||!window.windowScene)return;
    UIWindowScene *scene=window.windowScene;
    WCDPublishHint299 *hint=objc_getAssociatedObject(scene,&PublishHint299);
    if(touch.phase==UITouchPhaseBegan){
        if(hint)objc_setAssociatedObject(scene,&PublishHint299,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
        WCDPublishTile299 *tile=publishHit300(window,touch);
        if(!tile)return;
        hint=[WCDPublishHint299 new];hint.base=window;hint.tile=tile;hint.touch=touch;
        hint.secret=tile.secret;hint.page=tile.page;
        if(publishLive299(hint))objc_setAssociatedObject(scene,&PublishHint299,hint,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    }else if(hint&&hint.touch==touch&&(touch.phase==UITouchPhaseEnded||touch.phase==UITouchPhaseCancelled)){
        WCDPublishTile299 *end=publishHit300(window,touch);
        if(touch.phase!=UITouchPhaseEnded||!publishLive299(hint)||!end||end.page!=hint.page||end.secret!=hint.secret){
            objc_setAssociatedObject(scene,&PublishHint299,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);return;
        }
        hint.tile=end;hint.tapped=YES;hint.touch=nil;
        hint.anchor=[end.button convertRect:end.button.bounds toView:window];
        hint.deadline=CACurrentMediaTime()+.85;
        publishTaps299++;if(hint.secret)publishPrivate299++;
    }
}

static WCDPublishHint299 *publishSource300(UIWindow *sheet){
    UIWindowScene *scene=sheet.windowScene;
    if(!scene||sheet.hidden||![sheet isKindOfClass:NSClassFromString(@"WCActionSheet")]||
       objc_getAssociatedObject(sheet,&ClearSheetSessionKey554)||objc_getAssociatedObject(sheet,&CallMenuKey652))return nil;
    CFTimeInterval now=CACurrentMediaTime();
    WCDPublishHint299 *hint=objc_getAssociatedObject(sheet,&PublishWindow300);
    if(hint)return hint.deadline>=now&&publishLive299(hint)?hint:nil;
    hint=objc_getAssociatedObject(scene,&PublishHint299);
    if(!hint.tapped||hint.deadline<now||!publishLive299(hint)){
        // Also cover VoiceOver and rebuilt controls. Only a newly visible
        // window on this album and the full media/cancel signature qualify.
        WCGCallTap652 *probe=objc_getAssociatedObject(sheet,&MenuProbeKey658);
        if(!probe||probe.kind!=WCGMoments656||probe.deadline<now)return nil;
        hint=[WCDPublishHint299 new];hint.base=probe.base;hint.page=probe.page;hint.deadline=probe.deadline;
        if(!publishLive299(hint))return nil;
    }
    if(hint.base==sheet||hint.base.windowScene!=scene)return nil;
    objc_setAssociatedObject(sheet,&PublishWindow300,hint,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    if(hint.tapped)objc_setAssociatedObject(scene,&PublishHint299,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    publishWindows300++;publishStage300=@"window";
    return hint;
}
static void publishRetry300(UIWindow *sheet,WCDPublishHint299 *hint){
    if(hint.attempt||!hint)return;
    // A window can be visible before the first usable layout or before the
    // targets are connected. Retry just this incarnation, never poll the scene.
    __weak UIWindow *weakSheet=sheet;
    hint.attempt=1;
    for(unsigned i=0;i<3;i++){
        int64_t delay=(i==0?0:i==1?40:140)*NSEC_PER_MSEC;
        dispatch_after(dispatch_time(DISPATCH_TIME_NOW,delay),dispatch_get_main_queue(),^{
            UIWindow *w=weakSheet;
            if(!w||w.hidden||objc_getAssociatedObject(w,&PublishWindow300)!=hint||
               objc_getAssociatedObject(w,&PublishSheet299)||objc_getAssociatedObject(w,&CallMenuKey652)||
               hint.deadline<CACurrentMediaTime()||!publishLive299(hint))return;
            hint.attempt=i+2;publishRetries300++;
            callObserve652(w);
        });
    }
}

static unsigned publishWordsFor300(NSString *text){
    if(!text.length||text.length>96)return text.length?WCDUnknown300:0;
    static NSCharacterSet *separators;
    static dispatch_once_t once;
    dispatch_once(&once,^{
        NSMutableCharacterSet *set=[NSCharacterSet.whitespaceAndNewlineCharacterSet mutableCopy];
        [set addCharactersInString:@"\uFFFC\u200B\uFE0F\u00A0,，、"];
        [set addCharactersInRange:NSMakeRange(0xe000,0x1900)];
        separators=[set copy];
    });
    NSString *key=[[text componentsSeparatedByCharactersInSet:separators] componentsJoinedByString:@""];
    return wcdPublishText300(key.UTF8String);
}
static BOOL publishParts300(UIView *v,NSUInteger depth,unsigned *budget,
                            NSMutableArray<UIButton *> *buttons,NSMutableArray<UILabel *> *labels){
    if(v.hidden||cardOwned(v))return YES;
    if(!*budget||depth>10)return NO;
    --*budget;
    if([v isKindOfClass:UIButton.class]){
        [buttons addObject:(id)v];
        if(buttons.count>3)return NO;
    }else if([v isKindOfClass:UILabel.class]){
        if(labelText((id)v).length)[labels addObject:(id)v];
        return YES;
    }else if([v isKindOfClass:UIControl.class]||[v isKindOfClass:UITextView.class])return NO;
    for(UIView *child in v.subviews)if(!publishParts300(child,depth+1,budget,buttons,labels))return NO;
    return YES;
}
@interface WCDPublishScan300 : NSObject
@property(nonatomic,copy) NSArray<UIButton *> *buttons;
@property(nonatomic,copy) NSArray<NSString *> *titles;
@property(nonatomic) unsigned route,header;
@end
@implementation WCDPublishScan300
@end
static WCDPublishScan300 *publishScan300(UIView *panel,WCDPublishHint299 *hint){
    NSMutableArray<UIButton *> *buttons=[NSMutableArray arrayWithCapacity:3];
    NSMutableArray<UILabel *> *labels=[NSMutableArray arrayWithCapacity:6];
    unsigned budget=112;
    BOOL supported=publishParts300(panel,0,&budget,buttons,labels);
    publishCount300=(unsigned)buttons.count;publishWords300=0;publishEvents300=0;
    if(!supported||buttons.count!=3){publishStage300=@"buttons";return nil;}
    [buttons sortUsingComparator:^NSComparisonResult(UIButton *a,UIButton *b){
        CGFloat x=[a convertRect:a.bounds toView:panel].origin.y,y=[b convertRect:b.bounds toView:panel].origin.y;
        return x<y?NSOrderedAscending:x>y?NSOrderedDescending:NSOrderedSame;
    }];
    WCDPublishRow300 rows[3]={0};
    CGRect rects[3];
    unsigned header=0;
    for(unsigned i=0;i<3;i++){
        UIButton *b=buttons[i];
        CGRect r=rects[i]=[b convertRect:b.bounds toView:panel];
        if(!goodRect(r)||!b.enabled||b.window!=panel.window){publishStage300=@"layout";return nil;}
        rows[i]=(WCDPublishRow300){0,r.origin.x-panel.bounds.origin.x,r.origin.y-panel.bounds.origin.y,
            r.size.width,r.size.height,callEvent652(b)!=0};
        rows[i].words=publishWordsFor300(b.currentAttributedTitle.string?:b.currentTitle);
        if(rows[i].event)publishEvents300|=1u<<i;
    }
    // Photo and subtitle may be nested in a stack or painted as siblings
    // of an otherwise empty UIButton. Use ancestry first, then row bounds.
    for(UILabel *label in labels){
        unsigned token=publishWordsFor300(labelText(label));
        if(!token)continue;
        CGRect r=[label convertRect:label.bounds toView:panel];
        CGPoint mid=CGPointMake(CGRectGetMidX(r),CGRectGetMidY(r));
        int owner=-1;
        for(int j=0;j<3;j++)if([label isDescendantOfView:buttons[j]]){owner=j;break;}
        if(owner<0&&goodRect(r)){
            for(int j=0;j<3;j++)if(CGRectContainsPoint(rects[j],mid)){owner=j;break;}
        }
        if(owner<0)header|=token;
        else rows[owner].words|=token;
    }
    for(unsigned i=0;i<3;i++){
        if(!(rows[i].words&(WCDCamera300|WCDLibrary300|WCDCancel300))){
            unsigned spoken=publishWordsFor300(buttons[i].accessibilityLabel);
            if(spoken!=WCDUnknown300)rows[i].words|=spoken;
        }
        publishWords300|=rows[i].words<<(6*i);
    }
    publishWords300|=header<<18;
    unsigned route=wcdPublishRoute300(rows,3,panel.bounds.size.width,panel.bounds.size.height,
        panel.window.safeAreaInsets.bottom,hint.tapped,hint.secret,header);
    if(!route){publishStage300=@"signature";return nil;}
    WCDPublishScan300 *scan=[WCDPublishScan300 new];
    scan.route=route;scan.buttons=buttons;scan.header=header;
    scan.titles=@[(rows[0].words&WCDDetail300)?@"拍摄（照片或视频）":@"拍摄",@"从手机相册选择",@"取消"];
    return scan;
}
static NSUInteger publishParks301,publishKept301,publishReopen301,publishRebind301,publishStale301;
static NSHashTable<UIWindow *> *publishWindows301;
static BOOL publishShade301(UIView *panel,UIWindow *sheet,UIView **shade){
    for(UIView *v in panel.superview.subviews){
        if(v==panel||v.hidden||v.class!=UIView.class||v.subviews.count)continue;
        if(v.bounds.size.width<sheet.bounds.size.width*.92||v.bounds.size.height<sheet.bounds.size.height*.9)continue;
        if(*shade)return NO;
        *shade=v;
    }
    return YES;
}
@interface WCDPublishSheet299 : NSObject<UIAdaptivePresentationControllerDelegate> {
    WCDPublishLife301 _life301;
}
@property(nonatomic,weak) UIWindowScene *scene301;
@property(nonatomic) NSUInteger presentation301;
@property(nonatomic,weak) UIWindow *window;
@property(nonatomic,weak) UIViewController *host;
@property(nonatomic,weak) UIView *panel,*shade;
@property(nonatomic,weak) UIAlertController *alert;
@property(nonatomic,strong) WCDPublishHint299 *hint;
@property(nonatomic,strong) NSMapTable<NSNumber *,UIButton *> *buttons;
@property(nonatomic,copy) NSArray<NSString *> *titles;
@property(nonatomic,strong) NSMapTable<UIView *,NSArray *> *masks;
@property(nonatomic) NSInteger cancelIndex;
@property(nonatomic) unsigned header;
@property(nonatomic) BOOL inPlace,updating;
@property(nonatomic,strong) NSMapTable<UIView *,NSArray *> *fills;
@property(nonatomic,strong) NSMutableArray<WCDNativeSurface246 *> *faces;
@property(nonatomic) BOOL sent,retired,a11y,interactive,selected,presented;
- (void)restore;
- (void)present301:(BOOL)resuming;
- (void)schedule301:(BOOL)retry;
- (BOOL)park301;
- (BOOL)defer301;
@end
@implementation WCDPublishSheet299
// Some versions own the tap with an internal gesture or attach targets
// late. In that case keep the live controls and the entire native transition.
// Only the paint behind the controls is replaced, with no event dispatch.
- (void)clearFill300:(UIView *)view {
    if(!view||cardOwned(view)||(!view.opaque&&!settingsHasFill530(view)))return;
    if(![_fills objectForKey:view])
        [_fills setObject:@[view.backgroundColor?:NSNull.null,@(view.opaque)] forKey:view];
    view.backgroundColor=UIColor.clearColor;view.opaque=NO;
}
- (BOOL)styleLive300 {
    UIView *panel=_panel;
    if(_retired||!panel||panel.window!=_window||!publishLive299(_hint))return NO;
    if(!_fills)_fills=[NSMapTable weakToStrongObjectsMapTable];
    if(!_faces)_faces=[NSMutableArray arrayWithCapacity:3];
    CGFloat normal=[_buttons objectForKey:@1].bounds.size.height;
    for(NSUInteger i=0;i<3;i++){
        UIButton *b=[_buttons objectForKey:@(i)];
        if(!b||b.window!=_window||!isWithin(b,panel)||b.hidden)return NO;
        CGRect rect=[b convertRect:b.bounds toView:panel];
        if(!goodRect(rect)||rect.size.width<160||rect.size.height<32)return NO;
        if(i==2)rect.size.height=MIN(rect.size.height,normal);
        rect=CGRectInset(rect,14,3);
        WCDNativeSurface246 *face=i<_faces.count?_faces[i]:nil;
        if(!face){
            face=nativeSurface246(rect,MIN(27,rect.size.height/2));
            if(!face)return NO;
            face.separate=YES;face.tag=CardTag;
            [_faces addObject:face];nativeBind246(face,b);
            [panel insertSubview:face atIndex:0];
        }else if(!CGRectEqualToRect(face.frame,rect))face.frame=rect;
        for(UIView *p=b;p&&p!=panel;p=p.superview)[self clearFill300:p];
        for(UIView *v in b.subviews){
            if(v.hidden||v.subviews.count||![v isKindOfClass:UIImageView.class]||
               v.bounds.size.width<b.bounds.size.width*.9||v.bounds.size.height<b.bounds.size.height*.82)continue;
            [self maskPaint300:v];
        }
        for(UIView *line in b.superview.subviews)
            if(line.class==UIView.class&&!line.subviews.count&&line.bounds.size.height<=12&&
               line.bounds.size.width>=b.bounds.size.width*.88)[self clearFill300:line];
    }
    [self clearFill300:panel];
    return YES;
}
- (void)maskPaint300:(UIView *)view {
    if(!view)return;
    NSArray *old=[_masks objectForKey:view];
    if(old&&view.layer.mask==old.lastObject)return;
    CALayer *blank=[CALayer layer];blank.frame=view.bounds;
    [_masks setObject:@[view.layer.mask?:NSNull.null,blank] forKey:view];
    view.layer.mask=blank;
}
- (void)conceal {
    [CATransaction begin];[CATransaction setDisableActions:YES];
    @try{
        [self maskPaint300:_panel];[self maskPaint300:_shade];
    }@finally{[CATransaction commit];}
}
- (void)unmask300 {
    for(UIView *v in _masks.keyEnumerator.allObjects){
        NSArray *saved=[_masks objectForKey:v];
        if(v.layer.mask==saved.lastObject)v.layer.mask=saved.firstObject==NSNull.null?nil:saved.firstObject;
    }
    [_masks removeAllObjects];
}
- (void)useLive300 {
    if(_retired||_sent)return;
    if(!_inPlace){
        _inPlace=YES;
        [self unmask300];
        _panel.accessibilityElementsHidden=_a11y;
        _panel.userInteractionEnabled=_interactive;
    }
    BOOL first=!_faces.count;
    if(![self styleLive300]){[self restore];return;}
    if(first){publishInPlace300++;publishStage300=@"live";}
}
- (void)restore {
    if(_retired)return;
    _retired=YES;
    publishInvalidate301(&_life301);
    if(_window&&objc_getAssociatedObject(_window,&PublishSheet299)==self)[publishWindows301 removeObject:_window];
    if(!_inPlace){
        _panel.accessibilityElementsHidden=_a11y;
        _panel.userInteractionEnabled=_interactive;
    }
    for(WCDNativeSurface246 *face in _faces){
        nativeBind246(face,nil);[face removeFromSuperview];
    }
    for(UIView *v in _fills.keyEnumerator.allObjects){
        NSArray *saved=[_fills objectForKey:v];
        if(![v.backgroundColor isEqual:UIColor.clearColor])continue;
        v.backgroundColor=saved.firstObject==NSNull.null?nil:saved.firstObject;
        if(!v.opaque)v.opaque=[saved.lastObject boolValue];
    }
    [self unmask300];
    UIAlertController *alert=_alert;
    if(alert.presentingViewController==_host&&!alert.isBeingDismissed&&!alert.presentedViewController)
        [alert dismissViewControllerAnimated:NO completion:nil];
    if(_window&&objc_getAssociatedObject(_window,&PublishSheet299)==self)
        objc_setAssociatedObject(_window,&PublishSheet299,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    publishRestores299++;
}
- (BOOL)matches300 {
    if(_retired||_inPlace||!publishLive299(_hint)||!_window||_window.hidden||
       _window.windowScene!=_hint.base.windowScene||_panel.window!=_window||
       objc_getAssociatedObject(_window,&PublishSheet299)!=self)return NO;
    WCDPublishScan300 *now=publishScan300(_panel,_hint);
    if(now.route!=WCDSystem300||now.header!=_header||![now.titles isEqualToArray:_titles])return NO;
    for(NSUInteger i=0;i<3;i++)if(now.buttons[i]!=[_buttons objectForKey:@(i)])return NO;
    return YES;
}
- (BOOL)owned301 {
    return !_retired&&_window&&objc_getAssociatedObject(_window,&PublishSheet299)==self;
}
- (BOOL)active301 {
    return _scene301&&_scene301.activationState==UISceneActivationStateForegroundActive&&
        UIApplication.sharedApplication.applicationState==UIApplicationStateActive;
}
- (BOOL)park301 {
    BOOL first=!_life301.parked;
    if(!publishPark301(&_life301,[self owned301],_selected,_sent))return NO;
    if(first){publishParks301++;publishStage300=@"parked";}
    return YES;
}
- (BOOL)defer301 {
    return _life301.parked||(![self active301]&&[self park301]);
}
// The native window can replace its scroll view on activation. Adopt only
// the exact three commands and privacy heading in the same original host.
// Nothing on this path invokes a control or replays a pending selection.
- (BOOL)source301:(BOOL)attached {
    UIWindow *w=_window;
    if(!w||w.hidden||w.windowScene!=_scene301||_hint.base.windowScene!=_scene301||
       !_host||_host!=w.rootViewController||_host.isBeingDismissed||
       (_host.presentedViewController&&_host.presentedViewController!=_alert)||
       !publishLive299(_hint))return NO;
    UIView *panel=_panel;
    // A retained presentation can precede the first layout of the underlying
    // rows. Do not tear it down because their frames or labels are transient.
    // The action path always checks all three signatures again before dispatch.
    if(attached&&panel.window==w&&(!_shade||_shade.window==w)){
        BOOL intact=YES;
        for(NSUInteger i=0;i<3;i++){
            UIButton *button=[_buttons objectForKey:@(i)];
            if(button.window!=w||!isWithin(button,panel)){intact=NO;break;}
        }
        if(intact){
            panel.accessibilityElementsHidden=YES;
            panel.userInteractionEnabled=NO;
            [self conceal];
            return YES;
        }
    }
    if(panel.window!=w){
        if(_inPlace)return NO;
        NSUInteger budget=80;
        panel=callPanel652(_host.viewIfLoaded,0,&budget);
    }
    if(!panel||panel.window!=w)return NO;
    WCDPublishScan300 *now=publishScan300(panel,_hint);
    if(!now.route||now.header!=_header||![now.titles isEqualToArray:_titles]||
       (!_inPlace&&now.route!=WCDSystem300))return NO;
    BOOL changed=panel!=_panel;
    for(NSUInteger i=0;i<3;i++)if(now.buttons[i]!=[_buttons objectForKey:@(i)])changed=YES;
    if(_inPlace)return !changed;
    UIView *shade=nil;
    if(!publishShade301(panel,w,&shade))return NO;
    if(panel!=_panel||shade!=_shade){
        [self unmask300];
        if(panel!=_panel){
            _panel.accessibilityElementsHidden=_a11y;
            _panel.userInteractionEnabled=_interactive;
            _panel=panel;_a11y=panel.accessibilityElementsHidden;_interactive=panel.userInteractionEnabled;
        }
        _shade=shade;changed=YES;
    }
    if(changed){
        for(NSUInteger i=0;i<3;i++)[_buttons setObject:now.buttons[i] forKey:@(i)];
        publishRebind301++;
    }
    _panel.accessibilityElementsHidden=YES;
    _panel.userInteractionEnabled=NO;
    [self conceal];
    return YES;
}
- (BOOL)attached301 {
    UIAlertController *alert=_alert;
    UIWindow *visible=alert.viewIfLoaded.window;
    return alert&&_host&&_scene301&&linkAttached219(_window.windowScene==_scene301,_host==_window.rootViewController,
        _host.presentedViewController==alert||alert.presentingViewController==_host,
        visible.windowScene==_scene301||(alert.presentingViewController==_host&&_host.presentedViewController==alert),
        _host.presentedViewController&&_host.presentedViewController!=alert,
        visible&&visible.windowScene!=_scene301,alert.isBeingDismissed||_host.isBeingDismissed);
}
- (void)resume301:(BOOL)retry {
    if(![self owned301]||!_life301.parked||![self active301])return;
    UIAlertController *alert=_alert;
    BOOL attached=[self attached301];
    BOOL detached=!_host.presentedViewController&&!alert.presentingViewController&&!alert.viewIfLoaded.window&&
        !alert.isBeingPresented&&!alert.isBeingDismissed;
    BOOL source=[self source301:attached];
    BOOL canReopen=source&&detached&&!_inPlace;
    int choice=publishDecision301([self owned301],_selected,_sent,[self active301],source,
        canReopen,_inPlace,attached,detached,retry);
    if(choice==LinkLeave218)return;
    if(choice==LinkWait218){
        if(retry&&[self active301])[self schedule301:NO];
        return;
    }
    if(choice==LinkRelease218){
        publishStale301++;publishStage300=@"resume-changed";[self restore];return;
    }
    publishInvalidate301(&_life301);
    if(choice==LinkKeep218){
        publishKept301++;publishStage300=@"retained";
        if(_inPlace)[self useLive300];
        return;
    }
    // UIKit fully detached our alert. The original window, page, private
    // header and actions all still match. Recreate once without entrance motion.
    _presented=NO;_alert=nil;
    publishReopen301++;[self present301:YES];
}
- (void)schedule301:(BOOL)retry {
    if(!publishQueue301(&_life301,[self owned301]))return;
    unsigned epoch=_life301.epoch;
    __weak typeof(self) weak=self;
    void (^wake)(void)=^{
        WCDPublishSheet299 *menu=weak;
        if(!menu||!publishWake301(&menu->_life301,epoch,[menu active301]))return;
        menu.updating=YES;
        @try{[menu resume301:retry];}@catch(__unused NSException *e){[menu restore];}
        @finally{menu.updating=NO;}
    };
    if(retry){dispatch_async(dispatch_get_main_queue(),wake);return;}
    // One settled layout for a temporary UIKit detachment. No timers or polling.
    id<UIViewControllerTransitionCoordinator> transition=_alert.transitionCoordinator?:_host.transitionCoordinator;
    if(transition&&[transition animateAlongsideTransition:nil completion:^(__unused id<UIViewControllerTransitionCoordinatorContext> ctx){
        wake();
    }])return;
    [CATransaction begin];[CATransaction setCompletionBlock:wake];
    [_host.viewIfLoaded setNeedsLayout];[CATransaction commit];
}
- (void)checkDismiss301 {
    // A layout queued just before deactivation cannot retire the resumed alert.
    unsigned epoch=_life301.epoch;
    __weak typeof(self) weak=self;
    dispatch_async(dispatch_get_main_queue(),^{
        WCDPublishSheet299 *menu=weak;
        if(!menu||menu->_life301.epoch!=epoch||![menu owned301]||[menu defer301])return;
        if(!menu.sent&&!menu.selected&&menu.presented&&!menu.alert.presentingViewController&&![menu attached301])[menu restore];
    });
}
- (void)send:(NSInteger)index {
    if(_retired||_sent||_inPlace||![self active301]||[self defer301])return;
    _sent=YES;
    UIButton *b=[_buttons objectForKey:@(index)];
    UIControlEvents event=callEvent652(b);
    if(!event||b.window!=_window||!isWithin(b,_panel)||![self matches300]){
        publishStage300=@"stale";[self restore];return;
    }
    publishStage300=@"sent";publishSends299++;
    __weak typeof(self) weak=self;
    dispatch_after(dispatch_time(DISPATCH_TIME_NOW,800*NSEC_PER_MSEC),dispatch_get_main_queue(),^{[weak restore];});
    // sendActions does not require making a masked, touchable panel live.
    [b sendActionsForControlEvents:event];
}
- (void)finish:(NSInteger)index {
    if(_retired||_sent||_selected||[self defer301])return;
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
    if(!_selected&&_alert&&controller.presentedViewController==_alert&&![self defer301])[self send:_cancelIndex];
}
- (void)present301:(BOOL)resuming {
    if(_retired||_sent||_selected||_presented||_inPlace||[self defer301])return;
    if(![self matches300]||
       !_host||_host.presentedViewController||_host.isBeingDismissed){[self restore];return;}
    UIAlertController *alert=[UIAlertController alertControllerWithTitle:_hint.secret?@"发表私密朋友圈":nil
        message:nil preferredStyle:UIAlertControllerStyleActionSheet];
    _alert=alert;
    NSUInteger presentation=++_presentation301;
    __weak typeof(self) weak=self;
    for(NSInteger index=0;index<(NSInteger)_titles.count;index++){
        UIAlertActionStyle style=index==_cancelIndex?UIAlertActionStyleCancel:UIAlertActionStyleDefault;
        [alert addAction:[UIAlertAction actionWithTitle:_titles[index] style:style handler:^(__unused UIAlertAction *action){
            if(weak.presentation301==presentation)[weak finish:index];
        }]];
    }
    UIPopoverPresentationController *pop=alert.popoverPresentationController;
    if(pop){
        CGRect r=_hint.anchor;
        if(!goodRect(r)||!CGRectIntersectsRect(r,_hint.base.bounds)){
            [self useLive300];return;
        }
        pop.sourceView=_host.view;
        pop.sourceRect=[_host.view convertRect:[_window convertRect:r fromWindow:_hint.base] fromView:_window];
    }
    alert.presentationController.delegate=self;
    [_host presentViewController:alert animated:!resuming completion:nil];
    alert.presentationController.delegate=self;
    if(!alert.presentingViewController){[self useLive300];return;}
    _presented=YES;publishSheets299++;publishStage300=@"system";
}
@end
static void publishScene301(UIWindowScene *scene,BOOL disconnect){
    for(UIWindow *window in publishWindows301.allObjects){
        WCDPublishSheet299 *menu=objc_getAssociatedObject(window,&PublishSheet299);
        if(!menu||(scene&&menu.scene301!=scene))continue;
        if(disconnect)[menu restore];
        else [menu schedule301:YES];
    }
}
static void publishRelease299(UIWindow *window){
    objc_setAssociatedObject(window,&PublishWindow300,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    WCDPublishSheet299 *menu=objc_getAssociatedObject(window,&PublishSheet299);
    [menu restore];
}
static BOOL publishObserve299(UIWindow *sheet){
    WCDPublishSheet299 *active=objc_getAssociatedObject(sheet,&PublishSheet299);
    if(active){
        if(active.retired||active.updating)return YES;
        active.updating=YES;
        @try{
            if([active defer301]){
                if(!active.inPlace&&active.panel.window==sheet)[active conceal];
            }else if(sheet.hidden||!active.panel||active.panel.window!=sheet)[active restore];
            else if(active.inPlace)[active useLive300];
            else if(active.presented&&!active.selected&&!active.sent&&!active.alert.presentingViewController){
                // The dismissal callback and the last layout can arrive in either order.
                [active checkDismiss301];
            }else [active conceal];
        }@finally{active.updating=NO;}
        return YES;
    }
    WCDPublishHint299 *hint=publishSource300(sheet);
    if(!hint)return NO;
    UIViewController *host=sheet.rootViewController;
    if(!host||host.viewIfLoaded.window!=sheet||host.presentedViewController||host.isBeingDismissed){
        publishStage300=@"host";publishRetry300(sheet,hint);return NO;
    }
    NSUInteger budget=80;
    UIScrollView *panel=callPanel652(host.viewIfLoaded,0,&budget);
    if(!panel){publishStage300=@"panel";publishRetry300(sheet,hint);return NO;}
    WCDPublishScan300 *scan=publishScan300(panel,hint);
    if(!scan){
        if(hint.tapped||publishCount300==3)publishRetry300(sheet,hint);
        return NO;
    }
    if(!panel.userInteractionEnabled&&hint.attempt<4){
        publishStage300=@"opening";publishRetry300(sheet,hint);return YES;
    }
    WCDPublishSheet299 *menu=[WCDPublishSheet299 new];
    menu.buttons=[NSMapTable strongToWeakObjectsMapTable];
    for(NSUInteger i=0;i<3;i++)[menu.buttons setObject:scan.buttons[i] forKey:@(i)];
    menu.cancelIndex=2;menu.header=scan.header;
    if(scan.header==WCDPrivate300)hint.secret=YES;
    if(hint.secret)publishPrivateSheets300++;
    UIView *shade=nil;
    if(!publishShade301(panel,sheet,&shade))scan.route=WCDInPlace300;
    menu.shade=shade;
    menu.titles=scan.titles;menu.panel=panel;menu.hint=hint;menu.host=host;menu.window=sheet;
    menu.masks=[NSMapTable weakToStrongObjectsMapTable];
    menu.a11y=panel.accessibilityElementsHidden;menu.interactive=panel.userInteractionEnabled;
    objc_setAssociatedObject(sheet,&PublishWindow300,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    objc_setAssociatedObject(sheet,&MenuProbeKey658,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    menu.scene301=sheet.windowScene;
    if(!publishWindows301)publishWindows301=[NSHashTable weakObjectsHashTable];
    [publishWindows301 addObject:sheet];
    objc_setAssociatedObject(sheet,&PublishSheet299,menu,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    menu.updating=YES;
    @try{
        if(scan.route==WCDInPlace300||!menu.interactive){[menu useLive300];return YES;}
        panel.accessibilityElementsHidden=YES;panel.userInteractionEnabled=NO;
        [menu conceal];publishStage300=@"ready";
    }@finally{menu.updating=NO;}
    dispatch_async(dispatch_get_main_queue(),^{
        @try{[menu present301:NO];}@catch(__unused NSException *e){publishStage300=@"error";[menu restore];}
    });
    return YES;
}
static void publishReport299(NSMutableString *out){
    [out appendFormat:@"publish299 pairs=%lu taps=%lu private=%lu sheets=%lu sent=%lu restored=%lu\n",
        (unsigned long)publishPairs299,(unsigned long)publishTaps299,(unsigned long)publishPrivate299,
        (unsigned long)publishSheets299,(unsigned long)publishSends299,(unsigned long)publishRestores299];
    [out appendFormat:@"publish300 windows=%lu private=%lu retries=%lu live=%lu phase=%@ rows=%u words=%u events=%u\n",
        (unsigned long)publishWindows300,(unsigned long)publishPrivateSheets300,(unsigned long)publishRetries300,
        (unsigned long)publishInPlace300,publishStage300?:@"idle",publishCount300,publishWords300,publishEvents300];
    [out appendFormat:@"publish301 parked=%lu kept=%lu reopened=%lu rebound=%lu stale=%lu\n",
        (unsigned long)publishParks301,(unsigned long)publishKept301,(unsigned long)publishReopen301,
        (unsigned long)publishRebind301,(unsigned long)publishStale301];
}
