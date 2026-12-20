#import "WCDSnowSurface.h"

static NSMapTable<UIView *,NSArray *> *wsCustom291;
static NSString *const wsGeometryChanged291=@"WCDGlass117.Snow.Geometry";

@implementation WCDSnowSurface291
+ (instancetype)on:(UIView *)view rect:(CGRect)rect shape:(WCDSnowShape291)shape radius:(CGFloat)radius {
    WCDSnowSurface291 *a=[self new];
    a.anchor=view; a.rect=rect; a.shape=shape; a.radius=radius;
    return a;
}
+ (void)setSurfaces:(NSArray<WCDSnowSurface291 *> *)items forRoot:(UIView *)root {
    if(!root||!NSThread.isMainThread)return;
    if(items){
        if(!wsCustom291)wsCustom291=[NSMapTable weakToStrongObjectsMapTable];
        [wsCustom291 setObject:[items copy] forKey:root];
    }else [wsCustom291 removeObjectForKey:root];
    [NSNotificationCenter.defaultCenter postNotificationName:wsGeometryChanged291 object:root];
}
@end

// Geometry only. Do not use private names, touch delivery, or search list cells.
// A material spanning an item row qualifies. A search field or chat input alone
// does not. Never treat the lens behind an individual tab as a circular button.
static BOOL wsItemRow291(UIView *back,CGFloat width,CGFloat height){
    UIView *node=back;
    for(int level=0;node&&level<3;level++,node=node.superview){
        if([node isKindOfClass:UITabBar.class])return YES;
        if(fabs(node.bounds.size.width-width)>width*.12||node.bounds.size.height>1.5*height)break;
        NSUInteger items=0;
        for(UIView *v in node.subviews){
            if(v.hidden||[v isKindOfClass:UILabel.class]||[v isKindOfClass:UIImageView.class])continue;
            CGSize z=v.bounds.size;
            if(z.height>=.52*height&&z.height<=1.2*height&&z.width>=.11*width&&z.width<=.52*width)items++;
        }
        if(items>=2)return YES;
    }
    return NO;
}
static void wsFind291(UIView *node,UIView *root,NSMutableArray<UIView *> *bars,
                      NSMutableArray<UIView *> *circles,int depth,int *budget){
    if(depth>6||*budget<=0||node.hidden||node.alpha<.015)return;
    (*budget)--;
    if([node isKindOfClass:UIScrollView.class]||[node isKindOfClass:UINavigationBar.class]||
       [node isKindOfClass:UITextField.class]||[node isKindOfClass:UISearchBar.class])return;
    CGRect rect=[node convertRect:node.bounds toView:root];
    CGFloat w=rect.size.width,h=rect.size.height;
    CGFloat gap=CGRectGetMaxY(root.bounds)-CGRectGetMaxY(rect);
    if(h<22||w<22||!CGRectIntersectsRect(rect,root.bounds)||gap>root.safeAreaInsets.bottom+112)return;
    BOOL material=[node isKindOfClass:UIVisualEffectView.class];
    BOOL tab=[node isKindOfClass:UITabBar.class];
    if(node!=root&&h>=30&&h<=110&&gap<=root.safeAreaInsets.bottom+h){
        if(w>=2.12*h && (tab||material||node.layer.cornerRadius>=.39*h) &&
           (tab||wsItemRow291(node,w,h))){
            if(!tab){[bars addObject:node];return;}
            [bars addObject:node];
        }else if(fabs(w-h)<.15*h&&(material||[node isKindOfClass:UIButton.class]||
                                          node.layer.cornerRadius>=.44*h)){
            [circles addObject:node]; return;
        }
    }
    if(material||[node isKindOfClass:UIControl.class])return;
    for(UIView *v in node.subviews.reverseObjectEnumerator){
        if(*budget<=0)break;
        wsFind291(v,root,bars,circles,depth+1,budget);
    }
}
static NSArray<WCDSnowSurface291 *> *wsDiscover291(UIView *root){
    NSArray *custom=[wsCustom291 objectForKey:root];
    if(custom)return custom;
    NSMutableArray *bars=[NSMutableArray array],*circles=[NSMutableArray array];
    int budget=96;
    wsFind291(root,root,bars,circles,0,&budget);
    UIView *main=nil;
    for(UIView *v in bars){
        if(!main||([main isKindOfClass:UITabBar.class]&&[v isDescendantOfView:main]))main=v;
    }
    if(!main)return @[];
    BOOL tab=[main isKindOfClass:UITabBar.class];
    CGFloat radius=main.layer.cornerRadius;
    WCDSnowShape291 shape=radius>0||tab?WCDSnowRounded291:WCDSnowCapsule291;
    NSMutableArray *items=[NSMutableArray arrayWithObject:
        [WCDSnowSurface291 on:main rect:CGRectNull shape:shape radius:radius]];
    CGRect bar=[main convertRect:main.bounds toView:root];
    for(UIView *v in circles){
        CGRect r=[v convertRect:v.bounds toView:root];
        if(fabs(CGRectGetMidY(bar)-CGRectGetMidY(r))>.36*bar.size.height||
           r.size.height<.62*bar.size.height||r.size.height>1.5*bar.size.height||
           CGRectIntersectsRect(bar,r)||CGRectGetMinX(r)<CGRectGetMaxX(bar)||
           CGRectGetMinX(r)-CGRectGetMaxX(bar)>1.5*bar.size.height)continue;
        [items addObject:[WCDSnowSurface291 on:v rect:CGRectNull shape:WCDSnowCircle291 radius:0]];
        break;
    }
    return items;
}

// Read both layers from the same presentation tree during transitions.
static CGRect wsReadRect291(WCDSnowSurface291 *item,UIView *overlay,CGFloat *radius,CGFloat *opacity,CGRect *clip){
    UIView *v=item.anchor,*root=overlay.superview;
    if(!v||!root||v.window!=overlay.window||![v isDescendantOfView:root])return CGRectNull;
    CALayer *dst=overlay.layer.presentationLayer,*src=v.layer.presentationLayer;
    BOOL live=src&&dst;
    if(!live){src=v.layer; dst=overlay.layer;}
    CGRect local=CGRectIsNull(item.rect)?src.bounds:item.rect;
    CGRect frame=[src convertRect:local toLayer:dst];
    *clip=overlay.bounds; *opacity=1;
    for(UIView *a=v;a&&a!=root;a=a.superview){
        CALayer *p=live?a.layer.presentationLayer:a.layer;
        if(!p||p.hidden||p.opacity<.01)return CGRectNull;
        *opacity*=p.opacity;
        if(p.masksToBounds&&a!=v)*clip=CGRectIntersection(*clip,[p convertRect:p.bounds toLayer:dst]);
    }
    if(!CGRectIntersectsRect(frame,*clip)||frame.size.width<3||frame.size.height<3||
       CGRectGetMinY(*clip)>CGRectGetMinY(frame)+.5)return CGRectNull;
    // An ancestor may clip the control to its own rim. The mantle is above
    // that visible rim, in the overlay, not inside the material's mask.
    *clip=CGRectIntersection(overlay.bounds,CGRectInset(*clip,0,-21));
    CGFloat half=MIN(frame.size.width,frame.size.height)/2;
    *radius=item.shape==WCDSnowRounded291?MIN(half,item.radius*frame.size.height/MAX(1,local.size.height)):half;
    return frame;
}
