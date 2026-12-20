// Only our title artwork may live inside the interactive material. WeChat's
// labels, controls, gestures and accessibility hierarchy stay in place.
@interface WCDTitleSurface289 : UIView
@property(nonatomic,strong) UIVisualEffectView *material;
@property(nonatomic,weak) UIView *ink;
@property(nonatomic,weak) UITouch *tracking;
@property(nonatomic) BOOL interactiveMaterial;
@property(nonatomic) BOOL direct;
@property(nonatomic) BOOL inside;
@property(nonatomic) BOOL expanded;
- (void)applyGeometry289;
- (void)press289:(BOOL)pressed animated:(BOOL)animated;
@end
static NSMapTable<WCDTitleSurface289 *,UIView *> *titleAnchors288;
static __weak WCDTitleSurface289 *titleTracking288;
static NSUInteger titleMounts288,titleDown288,titleOut288,titleBack288,titleEnd288;
static NSUInteger titleDirect289,titleBridge289,titleMiss289,titleUnavailable289;

static BOOL titleInside288(CGFloat w,CGFloat h,CGFloat x,CGFloat y){
    if(!(w>0&&h>0&&x>=0&&y>=0&&x<=w&&y<=h))return NO;
    CGFloat radius=MIN(w,h)*.5;
    CGFloat dx=MAX(0,radius-MIN(x,w-x)),dy=MAX(0,radius-MIN(y,h-y));
    return dx*dx+dy*dy<=radius*radius;
}

// The outer frame is also the hit boundary. Only the live glass can grow,
// never the navigation title, a source view or the user's touch target.
static CGRect titleMaterialFrame289(CGRect b,BOOL pressed,BOOL reduced){
    if(!pressed||reduced)return b;
    CGFloat lift=MIN(2.5,b.size.height*.055);
    return CGRectInset(b,-MIN(4,lift*1.6),-lift);
}

static void titleRelease289(BOOL animated){
    WCDTitleSurface289 *v=titleTracking288;
    titleTracking288=nil;
    v.tracking=nil;
    v.inside=NO;
    v.direct=NO;
    [v press289:NO animated:animated];
}
static void titleReset288(void){titleRelease289(NO);}

@implementation WCDTitleSurface289
- (void)applyGeometry289 {
    CGRect b=self.bounds;
    CGRect box=titleMaterialFrame289(b,_expanded,UIAccessibilityIsReduceMotionEnabled());
    if(!CGRectEqualToRect(_material.frame,box))_material.frame=box;
    // Offset the copied ink by exactly the change in the material's origin.
    CGRect inner=CGRectOffset(b,-box.origin.x,-box.origin.y);
    if(_ink&&!CGRectEqualToRect(_ink.frame,inner))_ink.frame=inner;
}
- (void)layoutSubviews {
    [super layoutSubviews];
    [self applyGeometry289];
}
- (void)press289:(BOOL)pressed animated:(BOOL)animated {
    if(_expanded==pressed)return;
    _expanded=pressed;
    if(animated&&self.window&&!UIAccessibilityIsReduceMotionEnabled()){
        [UIView animateWithDuration:pressed?.18:.32 delay:0 usingSpringWithDamping:pressed?1:.84 initialSpringVelocity:0
            options:UIViewAnimationOptionBeginFromCurrentState|UIViewAnimationOptionAllowUserInteraction
            animations:^{[self applyGeometry289];} completion:nil];
        return;
    }
    [UIView performWithoutAnimation:^{[self applyGeometry289];}];
}
- (void)didMoveToWindow {
    [super didMoveToWindow];
    if(!self.window&&self==titleTracking288)titleReset288();
}
- (void)setHidden:(BOOL)hidden {
    if(hidden&&self==titleTracking288)titleReset288();
    [super setHidden:hidden];
}
@end

static WCDTitleSurface289 *titleBacking288(CGRect frame,CGFloat radius,UIView *anchor){
    if(!anchor||!title176()||!On176(G_master)||!supportsGlassOS661()||
       UIAccessibilityIsReduceTransparencyEnabled())return nil;
    CGRect bounds=(CGRect){CGPointZero,frame.size};
    UIVisualEffectView *live=nativeHost246(bounds,radius);
    BOOL direct=live!=nil;
    if(!live)live=(UIVisualEffectView *)wcgBuildSearchStyle661(bounds,radius,NULL,NULL,NO);
    if(![live isKindOfClass:UIVisualEffectView.class]){titleUnavailable289++;return nil;}
    WCDTitleSurface289 *surface=[[WCDTitleSurface289 alloc] initWithFrame:frame];
    surface.userInteractionEnabled=NO;
    surface.isAccessibilityElement=NO;
    surface.accessibilityElementsHidden=YES;
    surface.opaque=NO;
    surface.interactiveMaterial=direct;
    surface.material=live;
    live.accessibilityElementsHidden=YES;
    [surface addSubview:live];
    if(!titleAnchors288)titleAnchors288=[NSMapTable weakToWeakObjectsMapTable];
    [titleAnchors288 setObject:anchor forKey:surface];
    titleMounts288++;
    return surface;
}

// Direct touches are safe only inside an inert text host. A bar-mounted
// sibling, action, menu, canvas, or segmented header keeps its normal hit.
static BOOL titleDirectHost289(UIView *host,UIView *anchor,UIView *shell){
    if(!host||anchor.superview!=host||![anchor isKindOfClass:UILabel.class]||
       anchor.userInteractionEnabled||[host isKindOfClass:UIControl.class]||!host.userInteractionEnabled)return NO;
    NSString *name=NSStringFromClass(host.class);
    if(![name isEqualToString:@"MFTitleView"]&&![name isEqualToString:@"MMTitleView"])return NO;
    for(UIView *v in host.subviews){
        if(v!=shell&&v.userInteractionEnabled&&!v.hidden&&v.alpha>.02&&CGRectIntersectsRect(v.frame,shell.frame))return NO;
    }
    return YES;
}

static BOOL titleVisible288(WCDTitleSurface289 *v,UIWindow *window,UIView *hit){
    UIView *anchor=[titleAnchors288 objectForKey:v];
    if(!window||!hit||hit==window||v.window!=window||anchor.window!=window||hit.window!=window)return NO;
    BOOL same=isWithin(hit,v.material)||isWithin(hit,anchor)||isWithin(anchor,hit);
    for(UIView *p=v;p;p=p.superview){
        if(p.hidden||p.alpha<.02||p.layer.opacity<.02)return NO;
        if(p==window)return same;
        if(!same&&([p isKindOfClass:UINavigationBar.class]||
           [NSStringFromClass(p.class) isEqualToString:@"MMPageSheetNavigationBar"]))
            same=isWithin(hit,p)&&isWithin(anchor,p)&&![hit isKindOfClass:UIButton.class];
    }
    return NO;
}
static BOOL titleContains288(WCDTitleSurface289 *v,UITouch *touch){
    CGRect b=v.bounds;
    CGPoint pt=[touch locationInView:v];
    return titleInside288(b.size.width,b.size.height,pt.x-b.origin.x,pt.y-b.origin.y);
}

// The event has already been delivered to the original owner. A direct
// material hit uses UIKit's interaction alone. Where another control must
// own the hit, animate the material bounds, without replaying the event.
static void titleAfterEvent288(UIWindow *window,UITouch *touch){
    WCDTitleSurface289 *v=titleTracking288;
    if(!touch||!title176()||!On176(G_master)||touch.phase==UITouchPhaseCancelled||
       touch.phase==UITouchPhaseEnded||UIApplication.sharedApplication.applicationState!=UIApplicationStateActive){
        if(v&&(!v.window||v.window==window)){
            BOOL ending=touch&&v.tracking==touch&&touch.phase==UITouchPhaseEnded;
            if(ending)titleEnd288++;
            titleRelease289(ending||touch.phase==UITouchPhaseCancelled);
        }
        return;
    }
    if(touch.phase==UITouchPhaseBegan){
        if(v)titleReset288();
        if(!touch.view||nativeTracking246)return;
        for(WCDTitleSurface289 *candidate in titleAnchors288.keyEnumerator){
            if(candidate.window!=window||!titleContains288(candidate,touch))continue;
            if(!titleVisible288(candidate,window,touch.view)){titleMiss289++;continue;}
            titleTracking288=candidate;
            candidate.tracking=touch;
            candidate.inside=YES;
            candidate.direct=candidate.interactiveMaterial&&isWithin(touch.view,candidate.material);
            if(candidate.direct)titleDirect289++;
            else{titleBridge289++;[candidate press289:YES animated:YES];}
            titleDown288++;
            break;
        }
        return;
    }
    if(!v)return;
    if(!v.window){titleReset288();return;}
    if(v.window!=window)return;
    if(v.tracking!=touch||!titleVisible288(v,window,touch.view)){titleReset288();return;}
    BOOL inside=titleContains288(v,touch);
    if(inside!=v.inside){
        v.inside=inside;
        if(!v.direct)[v press289:inside animated:YES];
        if(inside)titleBack288++;else titleOut288++;
    }
}
