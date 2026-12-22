// Only the NewEmoticonSearchViewController sheet has this editor/plate/web
// arrangement. The actual editor, its hit region and its animations stay native.
@interface WCDStickerCapsule340 : UIView
@property(nonatomic,strong) NSMapTable<CALayer *,CALayer *> *covers;
+ (instancetype)capsule:(CGRect)frame;
- (void)protectPlate:(UIView *)plate duplicate:(UIView *)duplicate;
@end

@implementation WCDStickerCapsule340
+ (instancetype)capsule:(CGRect)frame {
    CGFloat radius=frame.size.height/2;
    CGRect bounds=(CGRect){CGPointZero,frame.size};
    // Keep the effect out of the row of WCGlassEffectView siblings that
    // WeChat reconfigures when the first responder changes.
    UIView *glass=wcgUIKitMaterial247(bounds,radius,wcgGlassStyle548(NO),nil,NO)?:
                  wcgWeChatBuild661(bounds,radius,wcgGlassStyle548(NO),nil,NULL,NO);
    if(!glass)return nil;
    WCDStickerCapsule340 *clip=[[self alloc] initWithFrame:frame];
    clip.tag=CardTag;
    clip.userInteractionEnabled=NO;
    clip.accessibilityElementsHidden=YES;
    clip.opaque=NO;
    clip.backgroundColor=UIColor.clearColor;
    clip.clipsToBounds=YES;
    clip.layer.cornerCurve=kCACornerCurveCircular;
    clip.layer.cornerRadius=radius;
    objc_setAssociatedObject(clip,&ContactSelectionRadius560,@(radius),OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    glass.autoresizingMask=UIViewAutoresizingFlexibleWidth|UIViewAutoresizingFlexibleHeight;
    glass.userInteractionEnabled=NO;
    glass.accessibilityElementsHidden=YES;
    glass.opaque=NO;
    [clip addSubview:glass];
    return clip;
}
- (void)layoutSubviews {
    [super layoutSubviews];
    CGFloat radius=self.bounds.size.height/2;
    if(self.layer.cornerRadius!=radius)self.layer.cornerRadius=radius;
    if(!self.clipsToBounds)self.clipsToBounds=YES;
}
// An opacity of zero on the model layer did not suffice in the 339 captures.
// Cover only the two matching, empty backings. Never mask the editor, the
// sheet, a foreign mask or a view which now has content.
- (void)protectPlate:(UIView *)plate duplicate:(UIView *)duplicate {
    if(plate.isAccessibilityElement||plate.gestureRecognizers.count||plate.layer.sublayers.count)plate=nil;
    CALayer *targets[]={plate.layer,duplicate.layer};
    if(_covers.count==2&&targets[0].mask&&targets[1].mask&&
       targets[0].mask==[_covers objectForKey:targets[0]]&&
       targets[1].mask==[_covers objectForKey:targets[1]])return;
    for(CALayer *layer in _covers.keyEnumerator.allObjects){
        CALayer *mask=[_covers objectForKey:layer];
        if((layer==targets[0]||layer==targets[1])&&layer.mask==mask)continue;
        if(layer.mask==mask)layer.mask=nil;
        [_covers removeObjectForKey:layer];
    }
    for(int i=0;i<2;i++){
        CALayer *layer=targets[i];
        if(!layer||layer.mask)continue;
        if(!_covers)_covers=[NSMapTable weakToStrongObjectsMapTable];
        CALayer *mask=[CALayer layer];
        mask.frame=layer.bounds;
        mask.backgroundColor=UIColor.clearColor.CGColor;
        [_covers setObject:mask forKey:layer];
        layer.mask=mask;
    }
}
- (void)willMoveToSuperview:(UIView *)parent {
    if(parent!=self.superview&&_covers.count)[self protectPlate:nil duplicate:nil];
    [super willMoveToSuperview:parent];
}
@end

// The resting content offset on a 3x device can be a third of a point.
// Start at full opacity and ease into the same 16%/84% ramp as Recent Forwards.
static CGFloat stickerBand340(CGFloat offset,CGFloat inset,CGFloat height){
    CGFloat y=offset+inset;
    if(!isfinite(y)||!isfinite(height)||height<64||y<=.5)return 0;
    CGFloat t=MIN(1,(y-.5)/32);
    return MIN(30,height*.15)*t*t*(3-2*t);
}
static char StickerOffset340;
@interface WCDStickerFade340 : NSObject
@property(nonatomic,weak) WKWebView *web;
@property(nonatomic,weak) UIScrollView *scroll;
@property(nonatomic,strong) CAGradientLayer *gradient;
- (void)bind:(WKWebView *)web;
@end
@implementation WCDStickerFade340
- (void)removeFade {
    CALayer *layer=_web.layer;
    if(_gradient&&layer.mask==_gradient){
        [CATransaction begin];[CATransaction setDisableActions:YES];
        layer.mask=nil;
        [CATransaction commit];
    }
}
- (void)update {
    WKWebView *web=_web;
    UIScrollView *scroll=_scroll;
    if(!web.window||!scroll||web.hidden||!goodRect(web.bounds)){
        [self removeFade];return;
    }
    CALayer *layer=web.layer;
    if(layer.mask&&layer.mask!=_gradient)return;
    CGRect bounds=web.bounds;
    CGFloat band=stickerBand340(scroll.contentOffset.y,scroll.adjustedContentInset.top,bounds.size.height);
    if(band<.25){[self removeFade];return;}
    CGPoint end=CGPointMake(.5,band/bounds.size.height);
    if(_gradient&&layer.mask==_gradient&&CGRectEqualToRect(_gradient.frame,bounds)&&
       CGPointEqualToPoint(_gradient.endPoint,end))return;
    [CATransaction begin];[CATransaction setDisableActions:YES];
    @try{
        // The web viewport is stationary. Only the document moves through
        // this top edge. The cards, search field and fixed link stay opaque.
        if(!_gradient){
            _gradient=[CAGradientLayer layer];
            _gradient.startPoint=CGPointMake(.5,0);
            _gradient.locations=@[@0,@.25,@.75,@1];
            _gradient.colors=@[(__bridge id)UIColor.clearColor.CGColor,
                (__bridge id)[UIColor colorWithWhite:0 alpha:.16].CGColor,
                (__bridge id)[UIColor colorWithWhite:0 alpha:.84].CGColor,
                (__bridge id)UIColor.blackColor.CGColor];
        }
        if(!CGRectEqualToRect(_gradient.frame,bounds))_gradient.frame=bounds;
        _gradient.endPoint=end;
        if(layer.mask!=_gradient)layer.mask=_gradient;
    }@finally{[CATransaction commit];}
}
- (void)bind:(WKWebView *)web {
    UIScrollView *scroll=web.scrollView;
    if(_web!=web||_scroll!=scroll||!web){
        if(_scroll)[_scroll removeObserver:self forKeyPath:@"contentOffset" context:&StickerOffset340];
        [self removeFade];_web=nil;_scroll=nil;
        if(!scroll)return;
        @try{[scroll addObserver:self forKeyPath:@"contentOffset" options:0 context:&StickerOffset340];}
        @catch(__unused NSException *e){return;}
        _web=web;_scroll=scroll;
    }
    [self update];
}
- (void)observeValueForKeyPath:(NSString *)key ofObject:(id)object change:(NSDictionary *)change context:(void *)context {
    if(context!=&StickerOffset340){
        [super observeValueForKeyPath:key ofObject:object change:change context:context];return;
    }
    if(NSThread.isMainThread&&object==_scroll)[self update];
}
- (void)dealloc {[self bind:nil];}
@end
