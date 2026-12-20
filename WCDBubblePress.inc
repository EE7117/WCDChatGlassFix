// Only the touched, already-backed bubble can own a lease. A transient
// selection skin can be a second image, a gray fill or a layer shadow.
// Observe model changes only on this local set. No delegate or menu changes.
static NSUInteger WCD184Touches,WCD184Images,WCD184Fills,WCD184Shadows;
static char WCD184LayerKey;
@class WCD184Bubble;
static WCD184Bubble *WCD184Held;
static void WCD184EndBubble(void);
@interface WCD184Ink : NSObject
@property(nonatomic,strong) CALayer *layer,*savedMask,*blank;
@property(nonatomic,weak) WCGMessagePaint608 *paint;
@property(nonatomic,strong) NSMutableArray<NSString *> *keys;
@property(nonatomic,strong) UIColor *base;
@property(nonatomic) float shadow;
@property(nonatomic) BOOL extra,changedShadow,changedFill,busy;
@end
static NSUInteger contactPresses299;
@interface WCD184Bubble : NSObject
@property(nonatomic,strong) CALayer *contactInk299;
@property(nonatomic,weak) UIWindow *window;
@property(nonatomic,weak) UITableViewCell *cell;
@property(nonatomic,weak) WCGMessageSurface608 *surface;
@property(nonatomic,strong) NSMutableArray<WCD184Ink *> *inks;
@property(nonatomic) BOOL queued,checking;
@property(nonatomic) NSTimeInterval began;
- (void)scan;
- (void)queue;
@end

static BOOL WCD184Neutral(CGColorRef color){
    if(!color||CGColorGetAlpha(color)<.008)return NO;
    CGFloat r=0,g=0,b=0,a=0;
    UIColor *c=[UIColor colorWithCGColor:color];
    return [c getWhite:&r alpha:&a]||([c getRed:&r green:&g blue:&b alpha:&a]&&
        MAX(r,MAX(g,b))-MIN(r,MIN(g,b))<=.10);
}
@implementation WCD184Ink
- (void)watch:(NSString *)key {
    @try{
        [_layer addObserver:self forKeyPath:key options:0 context:&WCD184LayerKey];
        [_keys addObject:key];
    }@catch(__unused NSException *e){}
}
- (void)repair {
    if(_busy||!_layer||!WCD184Held||!NSThread.isMainThread)return;
    _busy=YES;
    [CATransaction begin];[CATransaction setDisableActions:YES];
    @try{
        if(_paint.hidesImage&&_paint.imageMask&&_layer.mask!=_paint.imageMask){
            [_paint clear];WCD184Images++;
        }else if(_extra&&_layer.mask!=_blank){
            _savedMask=_layer.mask;
            _layer.mask=_blank;
            WCD184Images++;
        }
        if(_layer.shadowOpacity>.001){
            _layer.shadowOpacity=0;_changedShadow=YES;WCD184Shadows++;
            [_layer removeAnimationForKey:@"shadowOpacity"];
        }
        if(WCD184Neutral(_layer.backgroundColor)){
            _layer.backgroundColor=nil;
            _changedFill=YES;WCD184Fills++;
            [_layer removeAnimationForKey:@"backgroundColor"];
        }
    }@finally{[CATransaction commit];_busy=NO;}
}
- (void)observeValueForKeyPath:(NSString *)key ofObject:(id)obj change:(NSDictionary *)change context:(void *)context{
    if(context!=&WCD184LayerKey){[super observeValueForKeyPath:key ofObject:obj change:change context:context];return;}
    if(!NSThread.isMainThread||obj!=_layer||_busy)return;
    if([key isEqualToString:@"sublayers"])[WCD184Held queue];
    else [self repair];
}
- (void)restore {
    _busy=YES;
    for(NSString *key in _keys)[_layer removeObserver:self forKeyPath:key context:&WCD184LayerKey];
    [_keys removeAllObjects];
    objc_setAssociatedObject(_layer,&WCD184RetiredLayer,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    if(_blank&&_layer.mask==_blank)_layer.mask=_savedMask;
    if(_changedShadow&&_layer.shadowOpacity==0)_layer.shadowOpacity=_shadow;
    if(_changedFill&&!_layer.backgroundColor&&_base)_layer.backgroundColor=_base.CGColor;
    _layer=nil;
}
@end

@implementation WCD184Bubble
- (void)cover:(CALayer *)layer paint:(WCGMessagePaint608 *)paint image:(BOOL)image tree:(BOOL)tree{
    if(!layer||layer==_surface.glass.layer)return;
    for(WCD184Ink *ink in _inks)if(ink.layer==layer){[ink repair];return;}
    if(_inks.count>=14)return;
    WCD184Ink *ink=[WCD184Ink new];
    ink.layer=layer;ink.keys=[NSMutableArray array];ink.paint=paint;
    ink.shadow=layer.shadowOpacity;
    if(layer.backgroundColor)ink.base=[UIColor colorWithCGColor:layer.backgroundColor];
    if(image&&!paint){
        ink.extra=YES;ink.blank=[CALayer layer];ink.blank.frame=layer.bounds;
    }
    [_inks addObject:ink];
    objc_setAssociatedObject(layer,&WCD184RetiredLayer,@YES,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    [ink watch:@"backgroundColor"];[ink watch:@"shadowOpacity"];
    if(image)[ink watch:@"mask"];
    if(tree)[ink watch:@"sublayers"];
    [ink repair];
}
- (void)inspect:(UIView *)host depth:(unsigned)depth budget:(unsigned *)budget {
    if(!depth||!*budget)return;
    WCGMessageSurface608 *s=_surface;
    for(CALayer *layer in host.layer.sublayers){
        if(!*budget)return;
        (*budget)--;
        if(layer==s.glass.layer||layer==s.anchor.layer)continue;
        id owner=layer.delegate;
        UIView *v=[owner isKindOfClass:UIView.class]?(UIView *)owner:nil;
        if(v&&(v.layer!=layer||cardOwned(v)||[v isKindOfClass:UIControl.class]||
               messageTextNode608(v)||[v isKindOfClass:UIVisualEffectView.class]))continue;
        CGRect skin=[layer convertRect:layer.bounds toLayer:s.anchor.layer];
        if(!messageWholePaint610(skin,s.glass.frame)){
            // The pressed contact skin can include the bubble tail and its
            // outer highlight. Cover only a same-size, centred paint layer.
            CGRect bounds=s.glass.frame;
            if(s.kind!=WCGMessageContact299||!goodRect(skin)||
               !CGRectContainsRect(CGRectInset(bounds,-8,-6),skin)||
               !CGRectContainsRect(skin,CGRectInset(bounds,3,3)))continue;
        }
        if(!v){
            if(!owner&&layer.class==CALayer.class&&!layer.sublayers.count){
                BOOL stretch=layer.contents&&layer.contentsCenter.size.width<.9&&layer.contentsCenter.size.height<.9;
                if(!layer.contents||stretch)[self cover:layer paint:nil image:stretch tree:NO];
            }
            continue;
        }
        if(messageImageView610(v)&&!v.subviews.count&&!v.gestureRecognizers.count&&!v.isAccessibilityElement){
            UIImage *im=messageBackdropImage608(v);
            if([v isKindOfClass:NSClassFromString(@"YYAsyncImageView")]||
               (im&&!UIEdgeInsetsEqualToEdgeInsets(im.capInsets,UIEdgeInsetsZero))||
               ([v isKindOfClass:UIImageView.class]&&((UIImageView *)v).highlightedImage))
                [self cover:layer paint:nil image:YES tree:NO];
        }else if(!layer.contents&&(v.class==UIView.class||(s.kind==WCGMessageContact299&&named(v,@"Card"))||
                 [v isKindOfClass:NSClassFromString(@"AppFileMessageCellContentView")]||
                 [v isKindOfClass:NSClassFromString(@"TingSharedAudioView")])){
            [self cover:layer paint:nil image:NO tree:YES];
            [self inspect:v depth:depth-1 budget:budget];
        }
    }
}
- (void)scan {
    if(self!=WCD184Held||_checking||!NSThread.isMainThread)return;
    WCGMessageSurface608 *s=_surface;
    UIView *body=s.anchor;
    if(!On176(G_bubble)||!body||!_window||body.window!=_window||s.glass.superview!=body||
       !_cell.contentView||![body isDescendantOfView:_cell.contentView]||
       ![(NSArray *)objc_getAssociatedObject(_cell,&MessageGlassKey608) containsObject:s]){
        WCD184EndBubble();return;
    }
    _checking=YES;
    @try{
        for(WCGMessagePaint608 *p in s.paints){
            if(p.sourceBand||p.preservesPaymentPaint||!p.view||![p.view isDescendantOfView:body])continue;
            [self cover:p.view.layer paint:p image:p.hidesImage tree:!p.hidesImage];
        }
        if(messageWholePaint610(s.glass.frame,body.bounds)&&!body.layer.contents)
            [self cover:body.layer paint:nil image:NO tree:YES];
        unsigned budget=36;
        [self inspect:body depth:3 budget:&budget];
        // Some long-press skins are siblings of the body, with the 5pt
        // tail outside its bounds. Observe insertion, never mask the row.
        UIView *row=body.superview;
        if(row&&messageRowKind608(row)){
            if(![_inks count]||((WCD184Ink *)_inks.lastObject).layer!=row.layer){
                BOOL watched=NO;
                for(WCD184Ink *i in _inks)if(i.layer==row.layer){watched=YES;break;}
                if(!watched&&_inks.count<14){
                    WCD184Ink *ink=[WCD184Ink new];ink.layer=row.layer;ink.keys=[NSMutableArray array];
                    [_inks addObject:ink];[ink watch:@"sublayers"];
                }
            }
            [self inspect:row depth:1 budget:&budget];
        }
    }@finally{_checking=NO;}
}
- (void)queue {
    if(_queued||_checking)return;
    _queued=YES;
    __weak typeof(self) weak=self;
    dispatch_async(dispatch_get_main_queue(),^{
        WCD184Bubble *current=weak;
        if(current&&current==WCD184Held){
            current.queued=NO;
            @try{[current scan];}@catch(__unused NSException *e){WCD184EndBubble();}
        }
    });
}
@end
static void WCD184EndBubble(void){
    WCD184Bubble *old=WCD184Held;
    if(!old)return;
    [old.contactInk299 removeFromSuperlayer];
    WCD184Held=nil;WCD184Watching=NO;
    [CATransaction begin];[CATransaction setDisableActions:YES];
    @try{for(WCD184Ink *ink in old.inks)[ink restore];}
    @finally{[CATransaction commit];}
}
static void WCD184BubbleEvent(UIWindow *window,UITouch *touch){
    if(!touch){if(WCD184Held.window==window)WCD184EndBubble();return;}
    if(touch.phase!=UITouchPhaseBegan){
        WCD184Bubble *held=WCD184Held;
        if(held.contactInk299&&held.window==window){
            UIView *glass=held.surface.glass;
            CGPoint p=[touch locationInView:glass];
            [CATransaction begin];[CATransaction setDisableActions:YES];
            held.contactInk299.hidden=touch.phase==UITouchPhaseCancelled||touch.phase==UITouchPhaseEnded||
                !wcdInside299(p.x,p.y,glass.bounds.size.width,glass.bounds.size.height,held.surface.radius);
            [CATransaction commit];
        }
        return;
    }
    WCD184EndBubble();
    if(!On176(G_bubble))return;
    UIView *v=touch.view;
    for(unsigned n=0;v&&n<14;n++,v=v.superview){
        if([v isKindOfClass:UITableView.class]){
            UITableView *t=(UITableView *)v;
            NSIndexPath *path=[t indexPathForRowAtPoint:[touch locationInView:t]];
            v=path?[t cellForRowAtIndexPath:path]:nil;
        }
        if(![v isKindOfClass:UITableViewCell.class])continue;
        UITableViewCell *cell=(UITableViewCell *)v;
        NSArray *surfaces=objc_getAssociatedObject(cell,&MessageGlassKey608);
        if(!surfaces.count||cell.editing||cell.window!=window)return;
        UITableView *table=pressTable651(cell);
        if(table.dragging||table.decelerating||table.editing)return;
        for(WCGMessageSurface608 *s in surfaces){
            if(!s.anchor||s.glass.superview!=s.anchor||messagePayment613(s.kind)||
               !CGRectContainsPoint(CGRectInset(s.glass.frame,-5,-2),[touch locationInView:s.anchor]))continue;
            WCD184Bubble *b=[WCD184Bubble new];
            b.window=window;b.cell=cell;b.surface=s;b.inks=[NSMutableArray array];
            if(s.kind==WCGMessageContact299){
                CGPoint p=[touch locationInView:s.glass];
                CGRect bounds=s.glass.bounds;
                if(!wcdInside299(p.x,p.y,bounds.size.width,bounds.size.height,s.radius))continue;
                CALayer *ink=[CALayer layer];
                ink.frame=CGRectInset(bounds,1,1);
                ink.cornerRadius=MAX(0,s.radius-1);ink.cornerCurve=kCACornerCurveContinuous;
                ink.masksToBounds=YES;
                ink.backgroundColor=[UIColor.labelColor colorWithAlphaComponent:.085].CGColor;
                [s.glass.layer addSublayer:ink];b.contactInk299=ink;contactPresses299++;
            }
            b.began=touch.timestamp;
            WCD184Held=b;WCD184Watching=YES;WCD184Touches++;
            [b scan];[b queue];
            // UIKit does not promise KVO for sublayer insertion. Check once
            // after the hold, only if this same touch still owns the bubble.
            __weak WCD184Bubble *weak=b;
            dispatch_after(dispatch_time(DISPATCH_TIME_NOW,550*NSEC_PER_MSEC),dispatch_get_main_queue(),^{
                WCD184Bubble *active=weak;
                if(active&&active==WCD184Held)[active queue];
            });
            return;
        }
        return;
    }
}
static void WCD184BubbleCheck(UIWindow *window,UITouch *touch){
    WCD184Bubble *held=WCD184Held;
    if(!held||held.window!=window)return;
    [held scan];
    if(!touch||touch.phase==UITouchPhaseCancelled||touch.phase==UITouchPhaseEnded){
        if(!touch||touch.timestamp-held.began<.24){
            __weak WCD184Bubble *weak=held;
            dispatch_async(dispatch_get_main_queue(),^{
                WCD184Bubble *old=weak;
                if(old&&old==WCD184Held)WCD184EndBubble();
            });
        }else [held queue];
    }
}
