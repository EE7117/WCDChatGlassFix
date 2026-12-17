#import "WCDPressPolicy246.h"
// Fallback where a real UIKit bar item is not available. The background is
// a single Apple glass button in place of the passive material. It never
// owns the hit or accessibility, and has no targets or recognizers.
@interface WCDNativeSurface246 : UIView
@property(nonatomic,strong) UIButton *renderer;
@property(nonatomic,weak) UIControl *source;
@property(nonatomic) BOOL separate;
@property(nonatomic,weak) UITableViewCell *row;
@property(nonatomic,weak) UITouch *tracking;
- (void)bind:(UIControl *)source;
@end
static NSMapTable<UIControl *,WCDNativeSurface246 *> *nativeControls246;
static __weak WCDNativeSurface246 *nativeTracking246;
@implementation WCDNativeSurface246
- (void)reset246 {
    if(nativeTracking246==self)nativeTracking246=nil;
    self.renderer.highlighted=NO;
    self.tracking=nil;
    self.row=nil;
}
- (void)bind:(UIControl *)source {
    if(_source==source&&(!source||[nativeControls246 objectForKey:source]==self))return;
    [self reset246];
    if(_source&&[nativeControls246 objectForKey:_source]==self)[nativeControls246 removeObjectForKey:_source];
    _source=source;
    if(source){
        if(!nativeControls246)nativeControls246=[NSMapTable weakToWeakObjectsMapTable];
        [[nativeControls246 objectForKey:source] reset246];
        [nativeControls246 setObject:self forKey:source];
    }
}
- (void)didMoveToWindow {
    [super didMoveToWindow];
    if(!self.window)[self reset246];
}
- (void)setHidden:(BOOL)hidden {
    if(hidden)[self reset246];
    [super setHidden:hidden];
}
@end
static WCDNativeSurface246 *nativeSurface246(CGRect frame,CGFloat radius){
    if(!supportsGlassOS661()||!NSThread.isMainThread||!goodRect(frame))return nil;
    UIButton *backing=nativeBacking246((CGRect){CGPointZero,frame.size},radius);
    if(!backing)return nil;
    WCDNativeSurface246 *view=[[WCDNativeSurface246 alloc] initWithFrame:frame];
    view.userInteractionEnabled=NO;
    view.accessibilityElementsHidden=YES;
    view.isAccessibilityElement=NO;
    view.opaque=NO;
    view.renderer=backing;
    backing.autoresizingMask=UIViewAutoresizingFlexibleWidth|UIViewAutoresizingFlexibleHeight;
    [view addSubview:backing];
    return view;
}
static void nativeBind246(UIView *surface,UIView *source){
    if([surface isKindOfClass:WCDNativeSurface246.class])
        [(WCDNativeSurface246 *)surface bind:[source isKindOfClass:UIControl.class]?(UIControl *)source:nil];
}
// Read UIKit tracking *after* the original event has been delivered. No
// gesture simulation, hit testing, private selectors or duplicate actions.
// Walking up from the touched view only happens on down. All other phases
// consult the one weak, window-bound current owner.
static void nativeAfterEvent246(UIWindow *window,UITouch *touch){
    WCDNativeSurface246 *v=nativeTracking246;
    if(!touch||touch.phase==UITouchPhaseEnded||touch.phase==UITouchPhaseCancelled){
        if(v.window==window)[v reset246];
        return;
    }
    if(touch.phase==UITouchPhaseBegan){
        [v reset246];
        v=nil;
        if(!nativeControls246.count)return;
        UIView *node=touch.view;
        for(unsigned depth=0;node&&node!=window&&depth<10;depth++,node=node.superview){
            if(![node isKindOfClass:UIControl.class])continue;
            v=[nativeControls246 objectForKey:(UIControl *)node];
            if(!v)return;
            v.tracking=touch;
            nativeTracking246=v;
            break;
        }
    }
    if(!v||v.tracking!=touch)return;
    UIControl *source=v.source;
    BOOL same=source&&source.window==window&&v.window==window&&
        [nativeControls246 objectForKey:source]==v;
    BOOL aligned=same&&(v.separate?
        CGRectIntersectsRect([source convertRect:source.bounds toView:v],v.bounds):isWithin(source,v.superview));
    unsigned state=wcdPress246(aligned,source.enabled,!v.hidden&&!v.superview.hidden&&!source.hidden,
                                source.tracking,source.touchInside,source.highlighted);
    if(state==WCDStop246){
        [v reset246];
        return;
    }
    v.renderer.highlighted=state==WCDInside246;
}
