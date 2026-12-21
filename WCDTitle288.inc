#import "WCDTitleLift306.inc"
#import "WCDTitleButton305.inc"
static UIView *homeTitleHost(UILabel *label);

// Only our title artwork may live inside the interactive material. WeChat's
// labels, controls, gestures and accessibility hierarchy stay in place.
@interface WCDTitleSurface289 : UIView
@property(nonatomic,strong) UIVisualEffectView *material;
@property(nonatomic,strong) UIButton *control303; // passive, WeChat owns the original action
@property(nonatomic,strong) UIButton *button305;  // direct, UIKit owns the complete sequence
@property(nonatomic,readonly) UIView *receiver305;
@property(nonatomic,strong) WCDTitleLift306 *lift306;
@property(nonatomic,weak) UIView *ink;
@property(nonatomic,weak) UIView *caption290;
@property(nonatomic) CGFloat bias290;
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
static NSUInteger titleBar290,titleLocal290,titlePanel290,titleNarrow290;
static NSUInteger titleRouted303,titleProtected303,titleOverlap303,titleNarrowDirect303,titleControlDown303;
static __thread const void *titleQueryBar303;
static NSUInteger titleEmpty304,titleLayout304,titleSlot304,titleMenuHeld304,titleActionHeld304;
static NSUInteger titleGestureHeld304,titleScrollHeld304,titleMiss304,titleFailed304;
static NSUInteger titleDirectOut304,titleDirectBack304,titleDirectEnd304,titleDirectCancel304;
static BOOL titleCaptionPoint290(WCDTitleSurface289 *surface,CGPoint point);
static BOOL titleLabel303(UIView *v){
    return [v isKindOfClass:UILabel.class]||[NSStringFromClass(v.class) isEqualToString:@"RichTextView"];
}

#import "WCDTitlePolicy303.h"
static BOOL titleInside288(CGFloat w,CGFloat h,CGFloat x,CGFloat y){
    return wcdTitleHit303(w,h,x,y);
}

// The outer frame is also the hit boundary. Only the live glass can grow,
// never the navigation title, a source view or the user's touch target.
static CGRect titleMaterialFrame289(CGRect b,BOOL pressed,BOOL reduced){
    if(!pressed||reduced)return b;
    CGFloat lift=MIN(3,b.size.height*.075);
    return CGRectInset(b,-MIN(6,lift*2),-lift);
}

// Only the material follows the finger when the original control owns
// the touch. Keep both the title ink and the hit area stationary.
static CGRect titlePressedFrame290(CGRect b,BOOL pressed,BOOL reduced,CGFloat bias){
    CGRect frame=titleMaterialFrame289(b,pressed,reduced);
    CGFloat dx=(b.origin.x-frame.origin.x)*.55*MAX(-1,MIN(1,bias));
    return CGRectOffset(frame,dx,0);
}

static void titleRelease289(BOOL animated){
    WCDTitleSurface289 *v=titleTracking288;
    titleTracking288=nil;
    if(animated)[v.lift306 lower306:v.inside&&v.tracking.phase==UITouchPhaseEnded];
    else [v.lift306 reset306];
    v.tracking=nil;
    v.inside=NO;
    v.direct=NO;
    v.bias290=0;
    [v press289:NO animated:animated];
}
static void titleReset288(void){titleRelease289(NO);}

@implementation WCDTitleSurface289
- (UIView *)receiver305 {
    return (UIView *)_button305?:_material;
}
- (void)applyGeometry289 {
    // A configured button follows normal autoresizing. In particular, never
    // write its frame while UIKit is applying an interactive transform.
    if(_button305||_control303)return;
    CGRect b=self.bounds;
    CGRect box=titlePressedFrame290(b,_expanded,UIAccessibilityIsReduceMotionEnabled(),_bias290);
    if(!CGRectEqualToRect(_material.frame,box))_material.frame=box;
    // Offset the copied ink by exactly the change in the material's origin.
    CGRect inner=CGRectOffset(b,-box.origin.x,-box.origin.y);
    if(_ink&&!CGRectEqualToRect(_ink.frame,inner))_ink.frame=inner;
}
- (BOOL)pointInside:(CGPoint)point withEvent:(UIEvent *)event {
    if(![super pointInside:point withEvent:event])return NO;
    // A copied title has already been checked by its enclosing shell.
    return self.ink!=nil||titleCaptionPoint290(self,point);
}
- (void)layoutSubviews {
    [super layoutSubviews];
    [self applyGeometry289];
}
- (void)press289:(BOOL)pressed animated:(BOOL)animated {
    if(_button305||_expanded==pressed)return;
    _expanded=pressed;
    if(_control303){
        [_control303 setHighlighted:pressed];
        return;
    }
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
    else if(hidden)[_lift306 reset306];
    [super setHidden:hidden];
}
@end

static BOOL titleHasAction290(UIView *v);
static BOOL titleMenu303(UINavigationBar *bar){
    if(![bar isKindOfClass:UINavigationBar.class])return NO;
    UINavigationItem *item=bar.topItem;
    SEL provider=NSSelectorFromString(@"titleMenuProvider");
    return [item respondsToSelector:provider]&&((id(*)(id,SEL))objc_msgSend)(item,provider)!=nil;
}

// If a title already has a menu or a real tap/long-press owner, keep the
// original interactive branch. Alignment wrappers do not own the capsule.
static BOOL titleRetainsTouch303(UIView *anchor){
    if(!anchor)return NO;
    if(titleHasAction290(anchor)&&titleLabel303(anchor))return YES;
    for(UIView *p=anchor;p;p=p.superview){
        if([p isKindOfClass:UINavigationBar.class])return titleMenu303((UINavigationBar *)p);
        if([p isKindOfClass:UIButton.class])return YES;
        if(p.bounds.size.width>2&&[NSStringFromClass(p.class) isEqualToString:@"MMTitleView"]&&
           titleHasAction290(p))return YES;
        if([p isKindOfClass:UIWindow.class])break;
    }
    return NO;
}

// A tab switch or Flutter canvas must keep the actual touch. Use one
// targetless system glass renderer, mirroring only down/exit/re-entry/end.
// Never swap the material during a press or stack two kinds of glass.
static WCDTitleSurface289 *titleBuild303(CGRect frame,CGFloat radius,UIView *anchor,BOOL retainTouch){
    if(!anchor||!title176()||!On176(G_master)||!supportsGlassOS661()||
       UIAccessibilityIsReduceTransparencyEnabled())return nil;
    CGRect bounds=(CGRect){CGPointZero,frame.size};
    // MFTitleView already gets a working local interaction. Preserve it
    // and keep original gesture owners separate from plain bar titles.
    BOOL home=[anchor isKindOfClass:UILabel.class]&&homeTitleHost((UILabel *)anchor)!=nil;
    BOOL wantsButton=!retainTouch&&!home;
    UIButton *button=wantsButton?titleButton305(bounds):nil;
    if(wantsButton&&!button)titleFallback305++;
    UIButton *renderer=retainTouch?nativeBacking246(bounds,radius):nil;
    UIVisualEffectView *live=(button||renderer)?nil:nativeHost246(bounds,radius);
    BOOL direct=button!=nil||(!retainTouch&&live!=nil);
    if(!button&&!renderer&&!live)live=(UIVisualEffectView *)wcgBuildSearchStyle661(bounds,radius,NULL,NULL,NO);
    if(!button&&!renderer&&![live isKindOfClass:UIVisualEffectView.class]){titleUnavailable289++;return nil;}
    WCDTitleSurface289 *surface=[[WCDTitleSurface289 alloc] initWithFrame:frame];
    surface.userInteractionEnabled=NO;
    surface.isAccessibilityElement=NO;
    surface.accessibilityElementsHidden=YES;
    surface.opaque=NO;
    surface.interactiveMaterial=direct;
    surface.material=live;
    surface.control303=renderer;
    surface.button305=button;
    if(button||renderer){
        WCDTitleLift306 *lift=[[WCDTitleLift306 alloc] initWithFrame:bounds];
        lift.userInteractionEnabled=button!=nil;
        lift.accessibilityElementsHidden=YES;
        lift.autoresizingMask=UIViewAutoresizingFlexibleWidth|UIViewAutoresizingFlexibleHeight;
        UIButton *glass=button?:renderer;
        glass.autoresizingMask=lift.autoresizingMask;
        [lift addSubview:glass];
        [surface addSubview:lift];
        surface.lift306=lift;
    }else{
        live.accessibilityElementsHidden=YES;
        [surface addSubview:live];
    }
    if(!titleAnchors288)titleAnchors288=[NSMapTable weakToWeakObjectsMapTable];
    [titleAnchors288 setObject:anchor forKey:surface];
    titleMounts288++;
    return surface;
}

static WCDTitleSurface289 *titleBacking288(CGRect frame,CGFloat radius,UIView *anchor){
    return titleBuild303(frame,radius,anchor,titleRetainsTouch303(anchor));
}
static WCDTitleSurface289 *titleControlBacking303(CGRect frame,CGFloat radius,UIView *anchor){
    return titleBuild303(frame,radius,anchor,YES);
}

// Preserve the known working same-parent text path on the home page.
// Bar-mounted shells and independent captions have separate checks below.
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

// The nav bar owns most text shells. In Contacts the alignment view is
// only 1pt wide, so its bounds cannot serve as the visible touch region.
// Inspect the source chain and only branches at this point, never replay
// the touch or ask the window to dispatch it a second time.
static BOOL titleHasAction290(UIView *v){
    if(!v.userInteractionEnabled)return NO;
    if([v isKindOfClass:UIControl.class]){
        UIControl *control=(UIControl *)v;
        if(![NSStringFromClass(v.class) isEqualToString:@"_UINavigationBarTitleControl"]||
           control.allControlEvents||control.allTargets.count)return YES;
    }
    for(UIGestureRecognizer *g in v.gestureRecognizers)if(g.enabled)return YES;
    return NO;
}
static BOOL titleOccupied290(UIView *parent,UIView *shell,CGPoint point,NSUInteger *budget){
    for(UIView *child in parent.subviews){
        if(child==shell||child.hidden||child.alpha<.02||!child.userInteractionEnabled)continue;
        if(!*budget)return YES;
        (*budget)--;
        CGPoint local=[child convertPoint:point fromView:parent];
        if(!CGRectContainsPoint(child.bounds,local))continue;
        if(titleHasAction290(child)||titleOccupied290(child,shell,local,budget))return YES;
    }
    return NO;
}
static BOOL titleBarPoint290(UIView *host,UIView *anchor,UIView *shell,CGPoint point){
    if(titleQueryBar303==(__bridge const void *)host)return NO;
    if(![host isKindOfClass:UINavigationBar.class]||![anchor isKindOfClass:UILabel.class]||
       !host.window||anchor.window!=host.window||!isWithin(anchor,host)||anchor.userInteractionEnabled)return NO;
    if(titleMenu303((UINavigationBar *)host))return NO;
    for(UIView *v=anchor.superview;v&&v!=host;v=v.superview){
        if(v.hidden||v.alpha<.02||titleHasAction290(v))return NO;
    }
    NSUInteger budget=64;
    return !titleOccupied290(host,shell,[host convertPoint:point fromView:shell],&budget);
}

// These backings stay below the original label in its own title host.
// A button, a segmented switch or a canvas never opts into this path.
static void titleCaption290(UIView *view,UIView *label,UIView *anchor){
    if(![view isKindOfClass:WCDTitleSurface289.class])return;
    WCDTitleSurface289 *v=(WCDTitleSurface289 *)view;
    // UIKit can replace a system title label without replacing its host.
    if(anchor&&[titleAnchors288 objectForKey:v]!=anchor){
        if(v==titleTracking288)titleReset288();
        [titleAnchors288 setObject:anchor forKey:v];
    }
    BOOL enabled=v.interactiveMaterial&&titleLabel303(label)&&!titleHasAction290(label)&&
        label.superview&&label.superview==v.superview;
    UIView *next=enabled?label:nil;
    if(v.caption290!=next)v.caption290=next;
    if(v.userInteractionEnabled!=enabled)v.userInteractionEnabled=enabled;
}
static BOOL titleCaptionPoint290(WCDTitleSurface289 *surface,CGPoint point){
    UIView *label=surface.caption290,*host=surface.superview;
    if(!label||!host||label.superview!=host||label.userInteractionEnabled||label.hidden||label.alpha<.02||
       !title176()||!On176(G_master))return NO;
    CGRect b=surface.bounds;
    if(!titleInside288(b.size.width,b.size.height,point.x-b.origin.x,point.y-b.origin.y))return NO;
    UIView *bar=host;
    while(bar&&![bar isKindOfClass:UINavigationBar.class]&&
          ![NSStringFromClass(bar.class) isEqualToString:@"MMPageSheetNavigationBar"])bar=bar.superview;
    if(!bar||titleQueryBar303==(__bridge const void *)bar)return NO;
    if([bar isKindOfClass:UINavigationBar.class])return titleBarPoint290(bar,label,surface,point);
    NSUInteger budget=32;
    return !titleOccupied290(host,surface,[host convertPoint:point fromView:surface],&budget);
}

static BOOL titleVisible288(WCDTitleSurface289 *v,UIWindow *window,UIView *hit){
    UIView *anchor=[titleAnchors288 objectForKey:v];
    if(!window||!hit||hit==window||v.window!=window||anchor.window!=window||hit.window!=window)return NO;
    BOOL same=isWithin(hit,v.receiver305)||isWithin(hit,anchor)||isWithin(anchor,hit);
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

// A transition may briefly leave more than one registered title under
// the point. Prefer the actual UIKit recipient over weak-map iteration
// order, and never start a second animation for an ambiguous fallback.
static WCDTitleSurface289 *titleRecipient304(UIWindow *window,UITouch *touch){
    WCDTitleSurface289 *only=nil;
    BOOL ambiguous=NO;
    for(WCDTitleSurface289 *candidate in titleAnchors288.keyEnumerator){
        if(candidate.window!=window||!titleContains288(candidate,touch))continue;
        if(!titleVisible288(candidate,window,touch.view)){titleMiss289++;continue;}
        if(candidate.interactiveMaterial&&isWithin(touch.view,candidate.receiver305))return candidate;
        // A protected WeChat control won. Never synthesize a button press.
        if(candidate.button305){titleBypass305++;continue;}
        if(only)ambiguous=YES;
        only=candidate;
    }
    return ambiguous?nil:only;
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
            if(v.direct&&v.tracking==touch){
                if(ending)titleDirectEnd304++;
                else if(touch.phase==UITouchPhaseCancelled)titleDirectCancel304++;
            }
            titleRelease289(ending||touch.phase==UITouchPhaseCancelled);
        }
        return;
    }
    if(touch.phase==UITouchPhaseBegan){
        if(v)titleReset288();
        if(!touch.view||nativeTracking246)return;
        WCDTitleSurface289 *candidate=titleRecipient304(window,touch);
        if(candidate){
            titleTracking288=candidate;
            candidate.tracking=touch;
            candidate.inside=YES;
            candidate.direct=candidate.interactiveMaterial&&isWithin(touch.view,candidate.receiver305);
            if(candidate.direct){
                titleDirect289++;
                if(candidate.caption290){
                    titlePanel290++;
                    if(candidate.superview.bounds.size.width+1<candidate.bounds.size.width)titleNarrowDirect303++;
                }
                else if([candidate.superview.superview isKindOfClass:UINavigationBar.class])titleBar290++;
                else titleLocal290++;
            }else{
                if(candidate.control303)titleControlDown303++;
                else titleBridge289++;
                CGRect b=candidate.bounds;
                if(candidate.caption290&&candidate.superview.bounds.size.width+1<b.size.width)titleNarrow290++;
                CGPoint p=[touch locationInView:candidate];
                candidate.bias290=(p.x-CGRectGetMidX(b))/MAX(1,b.size.width*.5);
                if(candidate.control303)[candidate.lift306 raise306:p];
                [candidate press289:YES animated:YES];
            }
            titleDown288++;
        }
        return;
    }
    if(!v)return;
    if(!v.window){titleReset288();return;}
    if(v.window!=window)return;
    if(v.tracking!=touch||!titleVisible288(v,window,touch.view)){titleReset288();return;}
    // UIButton allows extra drag slop. Follow the fixed, visible capsule
    // for early exits and re-entry, never its enlarged presentation frame.
    if(v.button305&&!v.button305.tracking){titleRelease289(YES);return;}
    BOOL inside=titleContains288(v,touch);
    if(inside!=v.inside){
        v.inside=inside;
        if(inside&&v.lift306)[v.lift306 raise306:[touch locationInView:v]];
        else if(!inside)[v.lift306 lower306:NO];
        if(!v.direct)[v press289:inside animated:YES];
        else if(inside)titleDirectBack304++;else titleDirectOut304++;
        if(inside)titleBack288++;else titleOut288++;
    }
}
