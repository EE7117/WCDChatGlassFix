// Keep a local colour lease. These two headers do not share the same canvas:
// Favorites scrolls over a list, whereas the four category pages meet HTML.
static char HeaderBase336;
static NSUInteger favoriteBase336,categoryBase336,brandTop336,settingFields336,historyHolds336;
@interface WCDHeaderBase336 : NSObject
@property(nonatomic,strong) NSMapTable<UIView *,NSArray *> *fills;
@property(nonatomic,strong) NSMutableArray<UIView *> *muted;
@property(nonatomic,weak) UIView *bar;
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
- (void)restore {
    for(UIView *v in _fills){
        NSArray *pair=[_fills objectForKey:v];
        if([v.backgroundColor isEqual:pair[1]])v.backgroundColor=pair[0]==NSNull.null?nil:pair[0];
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
    if([old isEqual:base])return;
    [state.fills setObject:@[owned?pair[0]:(old?:NSNull.null),base] forKey:view];
    [UIView performWithoutAnimation:^{view.backgroundColor=base;}];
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
static void categoryHeader336(UIViewController *page,UIView *root,UIView *bar){
    if(!On176(G_global_background)){headerClear336(page);return;}
    if(!root.window||bar.superview!=root||bar.window!=root.window)return;
    CGRect field=bar.frame;
    if(!goodRect(field)||fabs(field.size.width-root.bounds.size.width)>1)return;
    // The four observed dark canvases use 25/255. WebKit can report the
    // inherited group grey before rendering the first frame. In light mode
    // use a neutral WebKit colour only when its frame meets this exact bar.
    UITraitCollection *traits=root.traitCollection;
    UIColor *color=rgb176(0x191919);
    if(traits.userInterfaceStyle!=UIUserInterfaceStyleDark){
        color=UIColor.whiteColor;
        NSUInteger budget=32;
        UIView *candidate=addressBookFind558(root,@"WKWebSearchView",3,&budget);
        WKWebView *web=[candidate isKindOfClass:NSClassFromString(@"WKWebView")]?(id)candidate:nil;
        if(web&&web.window==root.window){
            CGRect body=[web convertRect:web.bounds toView:root];
            if(fabs(CGRectGetMinY(body)-CGRectGetMaxY(field))<=2&&fabs(body.size.width-field.size.width)<=1&&
               headerColor336(web.underPageBackgroundColor,traits))color=web.underPageBackgroundColor;
        }
    }
    WCDHeaderBase336 *state=headerOwner336(page,bar);
    if(!state.fills.count)categoryBase336++;
    headerFill336(state,bar,color);
    for(UIView *v in root.subviews){
        if(v.class!=UIView.class||v.hidden||v.subviews.count||v.isAccessibilityElement||v.gestureRecognizers.count)continue;
        if(headerFrame336(v.frame,root.bounds,CGRectGetMaxY(field)))headerFill336(state,v,color);
    }
}
