// Titles normally expose a label (sometimes just a canvas). Keep the system
// button purely visual. The app's view remains the only event and AX owner.
static NSMapTable<WCDNativeSurface246 *,UIView *> *titleAnchors288;
static __weak WCDNativeSurface246 *titleTracking288;
static NSUInteger titleMounts288,titleDown288,titleOut288,titleBack288,titleEnd288;

static WCDNativeSurface246 *titleBacking288(CGRect frame,CGFloat radius,UIView *anchor){
    if(!anchor||!title176()||!On176(G_master))return nil;
    WCDNativeSurface246 *surface=nativeSurface246(frame,radius);
    if(!surface)return nil;
    if(!titleAnchors288)titleAnchors288=[NSMapTable weakToWeakObjectsMapTable];
    [titleAnchors288 setObject:anchor forKey:surface];
    titleMounts288++;
    return surface;
}

static BOOL titleInside288(CGFloat w,CGFloat h,CGFloat x,CGFloat y){
    if(!(w>0&&h>0&&x>=0&&y>=0&&x<=w&&y<=h))return NO;
    CGFloat radius=MIN(w,h)*.5;
    CGFloat dx=MAX(0,radius-MIN(x,w-x)),dy=MAX(0,radius-MIN(y,h-y));
    return dx*dx+dy*dy<=radius*radius;
}

static void titleReset288(void){
    WCDNativeSurface246 *v=titleTracking288;
    titleTracking288=nil;
    [v reset246];
}

static BOOL titleVisible288(WCDNativeSurface246 *v,UIWindow *window,UIView *hit){
    UIView *anchor=[titleAnchors288 objectForKey:v];
    if(!window||!hit||hit==window||v.window!=window||anchor.window!=window||hit.window!=window)return NO;
    // The visible capsule can extend beyond a very narrow titleView. Permit
    // its own navigation bar's padding, never a sheet presented above it.
    BOOL same=isWithin(hit,anchor)||isWithin(anchor,hit);
    for(UIView *p=v;p;p=p.superview){
        if(p.hidden||p.alpha<.02||p.layer.opacity<.02)return NO;
        if(p==window)return same;
        if(!same&&([p isKindOfClass:UINavigationBar.class]||
           [NSStringFromClass(p.class) isEqualToString:@"MMPageSheetNavigationBar"]))
            same=isWithin(hit,p)&&isWithin(anchor,p)&&![hit isKindOfClass:UIButton.class];
    }
    return NO;
}

static BOOL titleContains288(WCDNativeSurface246 *v,UITouch *touch){
    CGRect b=v.bounds;
    CGPoint pt=[touch locationInView:v];
    return titleInside288(b.size.width,b.size.height,pt.x-b.origin.x,pt.y-b.origin.y);
}

// Called after the existing window event, with no targets, recognizers,
// timers or hit-test changes. Only a down considers other mounted titles.
static void titleAfterEvent288(UIWindow *window,UITouch *touch){
    WCDNativeSurface246 *v=titleTracking288;
    if(!touch||!title176()||!On176(G_master)||touch.phase==UITouchPhaseCancelled||
       touch.phase==UITouchPhaseEnded||UIApplication.sharedApplication.applicationState!=UIApplicationStateActive){
        if(v&&(!v.window||v.window==window)){
            if(touch&&touch.phase==UITouchPhaseEnded&&v.tracking==touch)titleEnd288++;
            titleReset288();
        }
        return;
    }
    if(touch.phase==UITouchPhaseBegan){
        if(v)titleReset288();
        if(!touch.view||nativeTracking246)return;
        for(WCDNativeSurface246 *candidate in titleAnchors288.keyEnumerator){
            if(candidate.window!=window||!titleContains288(candidate,touch)||
               !titleVisible288(candidate,window,touch.view))continue;
            titleTracking288=candidate;
            candidate.tracking=touch;
            candidate.renderer.highlighted=YES;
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
    if(inside!=v.renderer.highlighted){
        v.renderer.highlighted=inside;
        if(inside)titleBack288++;else titleOut288++;
    }
}
