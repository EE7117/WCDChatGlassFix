// The bar belongs to both pages. Its full-width chat readability gradient
// must only cover the part of the chat that's still on screen. Leave the
// original blur, opacity animation and the gradient's own mask untouched.
static NSUInteger edgeSwipes330,edgeBinds330,edgeFrames330,edgeTail330,edgeCancels330,edgeConflicts330;
static void homeReport330(NSMutableString *out){
    [out appendFormat:@"home330 swipes=%lu binds=%lu clips=%lu tail=%lu cancels=%lu conflicts=%lu\n",
        (unsigned long)edgeSwipes330,(unsigned long)edgeBinds330,(unsigned long)edgeFrames330,
        (unsigned long)edgeTail330,(unsigned long)edgeCancels330,(unsigned long)edgeConflicts330];
}

// A small feather goes into the outgoing chat, never over the revealed home.
// Keep the mask fully open while resting, including a reversal back to x=0.
static CGRect homeClip330(CGRect bounds,CGFloat left){
    CGFloat travel=MIN(bounds.size.width,MAX(0,left-CGRectGetMinX(bounds)));
    CGFloat feather=MIN(8,bounds.size.width/8);
    bounds.origin.x+=travel-MAX(0,feather-travel);
    bounds.size.width+=feather;
    return bounds;
}

@interface WCDHomeEdge330 : NSObject
@property(nonatomic,weak) NSObject *owner;
@property(nonatomic,weak) UINavigationBar *bar;
@property(nonatomic,weak) UIView *source;
@property(nonatomic,weak) UIView *edge;
@property(nonatomic,weak) CADisplayLink *clock;
@property(nonatomic,strong) CAGradientLayer *clip;
- (void)bind;
- (void)finish:(BOOL)cancelled;
@end

@implementation WCDHomeEdge330
- (void)detach {
    CALayer *layer=_edge.layer;
    if(_clip&&layer.mask==_clip){
        [CATransaction begin];[CATransaction setDisableActions:YES];
        layer.mask=nil;
        [CATransaction commit];
    }
    _clip=nil;
    _edge=nil;
}
- (void)finish:(BOOL)cancelled {
    if(cancelled&&_owner)edgeCancels330++;
    [_clock invalidate];
    _clock=nil;
    _owner=nil;
    [self detach];
}
- (void)bind {
    UINavigationBar *bar=_bar;
    if(!_owner||!bar.window)return;
    if(_edge.superview==bar&&fabs(_edge.bounds.size.width-bar.bounds.size.width)<=1)return;
    [self detach];
    UIView *edge=remarkChild538(bar,@"MMNavigationBarEdgeEffectView");
    if(!edge||edge.subviews.count>1||
       (edge.subviews.count&&!remarkChild538(edge,@"MMNavigationBarSoftEdgeEffectView")))return;
    if(edge.layer.mask){
        edgeConflicts330++;
        [self finish:NO];
        return;
    }
    CGRect box=[edge convertRect:edge.bounds toView:bar];
    if(!goodRect(box)||!goodRect(edge.bounds)||fabs(box.origin.x-bar.bounds.origin.x)>1||
       fabs(box.size.width-bar.bounds.size.width)>1||fabs(edge.bounds.size.width-box.size.width)>1||
       box.origin.y>bar.bounds.origin.y||CGRectGetMaxY(box)>CGRectGetMaxY(bar.bounds)+1)return;
    _edge=edge;
    edgeBinds330++;
}
- (void)project:(CGRect)page {
    UIView *edge=_edge;
    if(!edge||!goodRect(page))return;
    CALayer *layer=edge.layer;
    if(layer.mask!=_clip){
        // A later owner always wins, including replacement with nil.
        edgeConflicts330++;
        [self finish:NO];
        return;
    }
    CGRect bounds=edge.bounds;
    if(!goodRect(bounds)||fabs(page.size.width-bounds.size.width)>2)return;
    CGRect box=homeClip330(bounds,CGRectGetMinX(page));
    if(!_clip&&CGRectGetMinX(page)<=CGRectGetMinX(bounds))return;
    if(_clip&&CGRectEqualToRect(_clip.frame,box))return;
    [CATransaction begin];[CATransaction setDisableActions:YES];
    if(!_clip){
        _clip=[CAGradientLayer layer];
        _clip.colors=@[(__bridge id)UIColor.clearColor.CGColor,(__bridge id)UIColor.blackColor.CGColor];
        _clip.startPoint=CGPointMake(0,.5);
        _clip.endPoint=CGPointMake((box.size.width-bounds.size.width)/box.size.width,.5);
        _clip.frame=box;
        layer.mask=_clip;
    }else _clip.frame=box;
    [CATransaction commit];
    edgeFrames330++;
}
- (void)tick:(CADisplayLink *)clock {
    UINavigationBar *bar=_bar;
    UIView *source=_source;
    if(!_owner||!bar.window||objc_getAssociatedObject(bar,&ChatVisualHoldBarKey)!=_owner||
       (source.window&&source.window!=bar.window)){
        [self finish:NO];
        return;
    }
    UIView *edge=_edge;
    if(!edge||edge.superview!=bar)return; // bar layout handles replacement
    // The model can already be a full screen away while a finger is at 10%.
    // Only compare two layers from the same presentation tree.
    CALayer *to=edge.layer.presentationLayer;
    if(!to)return;
    @try{
        CALayer *from=source.layer.presentationLayer;
        if(source.window&&from){
            [self project:[from convertRect:from.bounds toLayer:to]];
        }else if(!source.window){
            [self project:CGRectOffset(edge.bounds,edge.bounds.size.width,0)];
        }
        if(_clip&&CGRectGetMinX(_clip.frame)>=CGRectGetMaxX(edge.bounds)-1&&to.opacity>.01)
            edgeTail330++;
    }@catch(__unused NSException *exception){[self finish:NO];}
}
@end

static WCDHomeEdge330 *homeEdgeStart330(NSObject *owner,UINavigationBar *bar,UIViewController *chat,
                                       UIViewController *home,BOOL interactive){
    if(!interactive||!On176(G_home)||!owner||!isChat(chat)||!cardKind(home)||
       !bar.window||chat.viewIfLoaded.window!=bar.window||home.navigationController.navigationBar!=bar||
       (home.viewIfLoaded.window&&home.viewIfLoaded.window!=bar.window)||
       ![NSStringFromClass(bar.class) isEqualToString:@"WCCustomNavigationBar"]||
       objc_getAssociatedObject(bar,&ChatVisualHoldBarKey)!=owner)return nil;
    WCDHomeEdge330 *state=[WCDHomeEdge330 new];
    state.owner=owner;
    state.bar=bar;
    state.source=chat.viewIfLoaded;
    [state bind];
    if(!state.owner)return nil;
    edgeSwipes330++;
    CADisplayLink *clock=[CADisplayLink displayLinkWithTarget:state selector:@selector(tick:)];
    state.clock=clock;
    [clock addToRunLoop:NSRunLoop.mainRunLoop forMode:NSRunLoopCommonModes];
    return state;
}
