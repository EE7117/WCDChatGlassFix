// Keep a local colour lease. These two headers do not share the same canvas:
// Favorites scrolls over a list, whereas the four category pages meet HTML.
static char HeaderBase336,WebChange337;
static NSUInteger canvas337,bandHits337,canvasRestores337;
static NSUInteger favoriteBase336,categoryBase336,brandTop336,settingFields336,historyHolds336;
@interface WCDHeaderBase336 : NSObject
@property(nonatomic,strong) NSMapTable<UIView *,NSArray *> *fills;
@property(nonatomic,strong) NSMutableArray<UIView *> *muted;
@property(nonatomic,weak) UIView *bar,*shell,*wrapper;
@property(nonatomic,weak) WKWebView *web;
@property(nonatomic,weak) UIScrollView *scroll;
@property(nonatomic) BOOL shared;
- (void)watch:(WKWebView *)web;
- (void)restore;
@end
@implementation WCDHeaderBase336
- (instancetype)init {
    if((self=[super init])){
        _fills=[NSMapTable weakToStrongObjectsMapTable];
        _muted=[NSMutableArray arrayWithCapacity:1];
    }
    return self;
}
// WebKit can commit the page after the controller's last layout. Invalidate
// only this header when the web document or the keyboard changes geometry.
// setNeedsLayout coalesces updates without a display link or a delayed scan.
- (void)refresh337:(NSNotification *)note {
    if(NSThread.isMainThread&&_web.window&&_web.window==_bar.window)[_bar setNeedsLayout];
}
- (void)observeValueForKeyPath:(NSString *)key ofObject:(id)object change:(NSDictionary *)change context:(void *)context {
    if(context!=&WebChange337){
        [super observeValueForKeyPath:key ofObject:object change:change context:context];return;
    }
    if(object==_web||object==_scroll)[self refresh337:nil];
}
- (void)watch:(WKWebView *)web {
    if(web&&_web==web&&_scroll==web.scrollView)return;
    [_web removeObserver:self forKeyPath:@"loading" context:&WebChange337];
    [_scroll removeObserver:self forKeyPath:@"contentSize" context:&WebChange337];
    [NSNotificationCenter.defaultCenter removeObserver:self name:UIKeyboardDidChangeFrameNotification object:nil];
    _web=web;_scroll=web.scrollView;
    if(!web)return;
    [web addObserver:self forKeyPath:@"loading" options:0 context:&WebChange337];
    [_scroll addObserver:self forKeyPath:@"contentSize" options:0 context:&WebChange337];
    [NSNotificationCenter.defaultCenter addObserver:self selector:@selector(refresh337:)
        name:UIKeyboardDidChangeFrameNotification object:nil];
}
- (void)restore {
    if(_shared||_web||_scroll)[self watch:nil];
    if(_shared)canvasRestores337++;
    _shared=NO;_shell=nil;_wrapper=nil;
    for(UIView *v in _fills){
        NSArray *pair=[_fills objectForKey:v];
        if([v.backgroundColor isEqual:pair[1]]){
            v.backgroundColor=pair[0]==NSNull.null?nil:pair[0];
            if(pair.count==3&&!v.opaque)v.opaque=[pair[2] boolValue];
        }
    }
    [_fills removeAllObjects];
    restoreSources(_muted);[_muted removeAllObjects];
}
- (void)dealloc {[self restore];}
@end
static NSHashTable<UIViewController *> *headerPages336;
static void headerClear336(UIViewController *page){
    WCDHeaderBase336 *state=objc_getAssociatedObject(page,&HeaderBase336);
    if(!state)return;
    [state restore];
    [headerPages336 removeObject:page];
    objc_setAssociatedObject(page,&HeaderBase336,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
}
static WCDHeaderBase336 *headerOwner336(UIViewController *page,UIView *bar){
    WCDHeaderBase336 *state=objc_getAssociatedObject(page,&HeaderBase336);
    if(state.bar!=bar){headerClear336(page);state=nil;}
    if(!state){
        state=[WCDHeaderBase336 new];state.bar=bar;
        if(!headerPages336)headerPages336=[NSHashTable weakObjectsHashTable];
        [headerPages336 addObject:page];
        objc_setAssociatedObject(page,&HeaderBase336,state,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    }
    return state;
}
static BOOL headerNeutral336(CGFloat r,CGFloat g,CGFloat b,CGFloat a,BOOL dark){
    CGFloat lo=MIN(r,MIN(g,b)),hi=MAX(r,MAX(g,b));
    return a>=.99&&hi-lo<=.05&&(dark?hi<=.26:lo>=.82);
}
static BOOL headerColor336(UIColor *color,UITraitCollection *traits){
    CGFloat r,g,b,a;
    return [[color resolvedColorWithTraitCollection:traits] getRed:&r green:&g blue:&b alpha:&a]&&
        headerNeutral336(r,g,b,a,traits.userInterfaceStyle==UIUserInterfaceStyleDark);
}
static void headerFill336(WCDHeaderBase336 *state,UIView *view,UIColor *base){
    if(!view||!base||view.layer.contents||view.layer.mask||view.layer.cornerRadius>1)return;
    UIColor *old=view.backgroundColor;
    NSArray *pair=[state.fills objectForKey:view];
    BOOL owned=pair&&[old isEqual:pair[1]];
    if(!owned&&old&&CGColorGetAlpha(old.CGColor)>.01&&!headerColor336(old,view.traitCollection))return;
    BOOL clear=CGColorGetAlpha(base.CGColor)<.01;
    if([old isEqual:base]&&(!clear||!view.opaque))return;
    id saved=owned?pair[0]:(old?:NSNull.null);
    NSNumber *opaque=owned&&pair.count==3?pair[2]:@(view.opaque);
    [state.fills setObject:clear?@[saved,base,opaque]:@[saved,base] forKey:view];
    [UIView performWithoutAnimation:^{
        view.backgroundColor=base;
        if(clear)view.opaque=NO;
    }];
}
static BOOL headerFrame336(CGRect rect,CGRect bounds,CGFloat end){
    return goodRect(rect)&&goodRect(bounds)&&fabs(CGRectGetMinX(rect)-CGRectGetMinX(bounds))<=1&&
        fabs(rect.size.width-bounds.size.width)<=1&&fabs(CGRectGetMinY(rect)-CGRectGetMinY(bounds))<=1&&
        end>CGRectGetMinY(bounds)+42&&end<=CGRectGetMaxY(bounds)&&fabs(CGRectGetMaxY(rect)-end)<=1;
}
static void favoriteHeader336(UIViewController *page,UIView *bar,UIView *filter){
    UIView *root=page.viewIfLoaded;
    UIView *shell=remarkChild538(root,@"MMUIView");
    UIVisualEffectView *blur=(id)remarkChild538(shell,@"UIVisualEffectView");
    if(!On176(G_global_background)||!bar||bar.superview!=root||!shell||shell.hidden||
       ![blur isKindOfClass:UIVisualEffectView.class]||shell.subviews.count!=1||
       blur.contentView.subviews.count||blur.layer.mask||shell.layer.mask||shell.layer.contents||
       !contactCardSameFrame566(blur.frame,shell.bounds)||
       !headerFrame336(shell.frame,root.bounds,CGRectGetMaxY((filter?:bar).frame))||
       (objc_getAssociatedObject(blur.layer,&SuppressKey)&&
        ![((WCDHeaderBase336 *)objc_getAssociatedObject(page,&HeaderBase336)).muted containsObject:blur])){
        headerClear336(page);return;
    }
    WCDHeaderBase336 *state=headerOwner336(page,shell);
    if(![state.muted containsObject:blur]){[state restore];favoriteBase336++;}
    // Keep a solid occluder for rows moving under the header. The native
    // effect contentView has its own 86%-opaque tint even with effect=nil.
    UIColor *base=sharedPageBase586(root.traitCollection);
    headerFill336(state,shell,base);
    if([shell.backgroundColor isEqual:base])suppress(blur,state.muted);
    else headerClear336(page);
}
static BOOL webJoin337(CGRect body,CGRect field){
    return goodRect(body)&&goodRect(field)&&fabs(CGRectGetMinX(body)-CGRectGetMinX(field))<=1&&
        fabs(body.size.width-field.size.width)<=1&&fabs(CGRectGetMinY(body)-CGRectGetMaxY(field))<=1&&
        body.size.height>80;
}
static BOOL bandFrame337(CGRect frame,CGRect bounds){
    return goodRect(frame)&&goodRect(bounds)&&fabs(frame.size.height-24)<=.5&&
        fabs(frame.size.width-bounds.size.width)<=1&&fabs(CGRectGetMinX(frame)-CGRectGetMinX(bounds))<=1&&
        fabs(CGRectGetMinY(frame)-CGRectGetMinY(bounds))<=1;
}
// Only the masked 24 pt backdrop directly below the native header. Do not
// hide its compositing parent, its painted sibling or any web content.
static BOOL topBand337(UIView *leaf,WKWebView *web){
    UIView *host=leaf.superview;
    if(!leaf||leaf.class!=NSClassFromString(@"WKBackdropView")||leaf.hidden||leaf.subviews.count||
       leaf.isAccessibilityElement||leaf.gestureRecognizers.count||leaf.layer.contents||leaf.layer.mask||
       !host.layer.mask||host.layer.mask.class!=NSClassFromString(@"WKCompositingLayer")||
       host.class!=NSClassFromString(@"WKCompositingView")||host.superview.class!=host.class||
       host.superview.superview.class!=NSClassFromString(@"WKTransformView")||
       !contactCardSameFrame566(leaf.frame,host.bounds)||!isWithin(leaf,web.scrollView))return NO;
    return bandFrame337(inRoot(leaf,web),web.bounds);
}
static UIView *findBand337(UIView *view,WKWebView *web,unsigned depth,unsigned *left){
    if(!view||!*left||!depth)return nil;
    --*left;
    if(view.hidden||view.tag==CardTag)return nil;
    if(view.class==NSClassFromString(@"WKBackdropView"))return topBand337(view,web)?view:nil;
    for(UIView *child in view.subviews){
        UIView *match=findBand337(child,web,depth-1,left);
        if(match||!*left)return match;
    }
    return nil;
}
static void syncBand337(WCDHeaderBase336 *state,WKWebView *web){
    UIView *existing=state.muted.firstObject;
    if(existing&&topBand337(existing,web)){suppress(existing,state.muted);return;}
    if(existing){restoreSources(state.muted);[state.muted removeAllObjects];}
    unsigned left=48;
    UIView *leaf=findBand337(web.scrollView,web,16,&left);
    if(!leaf||objc_getAssociatedObject(leaf.layer,&SuppressKey))return;
    suppress(leaf,state.muted);bandHits337++;
}
static void categoryHeader336(UIViewController *page,UIView *root,UIView *bar){
    if(!On176(G_global_background)){headerClear336(page);return;}
    if(!root.window||bar.superview!=root||bar.window!=root.window)return;
    CGRect field=bar.frame;
    if(!goodRect(field)||fabs(field.size.width-root.bounds.size.width)>1)return;
    UIView *shell=nil,*wrapper=nil;
    WKWebView *web=nil;
    for(UIView *v in root.subviews){
        if(v.class!=UIView.class||v.hidden||v.layer.mask||v.layer.contents||v.layer.cornerRadius>1)continue;
        if(!v.subviews.count&&!v.isAccessibilityElement&&!v.gestureRecognizers.count&&
           headerFrame336(v.frame,root.bounds,CGRectGetMaxY(field))){
            if(shell){headerClear336(page);return;}
            shell=v;
        }else if(webJoin337(v.frame,field)){
            UIView *candidate=remarkChild538(v,@"WKWebSearchView");
            if(![candidate isKindOfClass:NSClassFromString(@"WKWebView")]||candidate.window!=root.window||
               !contactCardSameFrame566(candidate.frame,v.bounds))continue;
            if(web){headerClear336(page);return;}
            web=(id)candidate;wrapper=v;
        }
    }
    UITraitCollection *traits=root.traitCollection;
    UIColor *color=rgb176(0x191919);
    if(traits.userInterfaceStyle!=UIUserInterfaceStyleDark){
        UIColor *reported=web.underPageBackgroundColor;
        color=headerColor336(reported,traits)?reported:UIColor.whiteColor;
    }
    WCDHeaderBase336 *state=headerOwner336(page,bar);
    if((state.shared&&state.web!=web)||state.shell!=shell||state.wrapper!=wrapper){
        [state restore];state.shell=shell;state.wrapper=wrapper;
    }
    if(!state.fills.count)categoryBase336++;
    // One opaque canvas under the status area, search controls and body.
    // During initial assembly match just the header until the seam is verified.
    if(shell&&web){
        headerFill336(state,root,color);
        if([root.backgroundColor isEqual:color]){
            headerFill336(state,wrapper,color);
            headerFill336(state,shell,UIColor.clearColor);
            headerFill336(state,bar,UIColor.clearColor);
            if(!state.shared){state.shared=YES;canvas337++;}
            [state watch:web];
            syncBand337(state,web);
            return;
        }
    }
    if(state.shared)[state restore];
    headerFill336(state,bar,color);
    headerFill336(state,shell,color);
}
