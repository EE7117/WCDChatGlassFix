#import "WCDSnowSurface.h"

static NSMapTable<UIView *,NSArray *> *wsCustom291;
static NSString *const wsGeometryChanged291=@"WCDGlass117.Snow.Geometry";

@interface WCDSnowSurface291 ()
@property(nonatomic) CGRect candidate;
@property(nonatomic) BOOL interior;
@property(nonatomic,weak) UIView *viewport;
@end

// The registries observe only buttons built by this project, and navigation
// controllers already resolved during normal bar layout. Never retain a page.
static NSMapTable<UIView *,NSNumber *> *wsButtons292;
static NSMapTable<UIWindow *,UINavigationController *> *wsNavigation292;
static void wsRememberButton292(UIButton *button,CGFloat radius){
    if(!button||!NSThread.isMainThread)return;
    if(!wsButtons292)wsButtons292=[NSMapTable weakToStrongObjectsMapTable];
    [wsButtons292 setObject:@(radius) forKey:button];
}
static void wsRememberNav292(UINavigationController *nav,UINavigationBar *bar){
    UIWindow *window=bar.window;
    if(!nav||!window||bar.hidden)return;
    if(!wsNavigation292)wsNavigation292=[NSMapTable weakToWeakObjectsMapTable];
    if([wsNavigation292 objectForKey:window]!=nav)[wsNavigation292 setObject:nav forKey:window];
}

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

static void wsInclude292(NSMutableArray<WCDSnowSurface291 *> *items,UIView *view,UIView *root,CGFloat radius){
    if(!view||items.count>=WSN_SURFACES-2||view.window!=root.window||view.hidden||view.alpha<.02)return;
    CGRect f=[view convertRect:view.bounds toView:root];
    if(!wsRim292(f.origin.x,f.origin.y,f.size.width,f.size.height,root.bounds.size.width,root.bounds.size.height))return;
    UIView *clip=nil,*a=view;
    for(;a&&a!=root;a=a.superview){
        if(a.hidden||a.alpha<.02)return;
        if(a!=view&&a.clipsToBounds&&a.bounds.size.height>f.size.height*.6){
            CGRect box=[a convertRect:a.bounds toView:root];
            if(CGRectGetMinY(box)>CGRectGetMinY(f)+.5||!CGRectIntersectsRect(box,f))return;
            if(!clip||[a isKindOfClass:UIScrollView.class])clip=a;
        }
    }
    if(a!=root)return;
    for(WCDSnowSurface291 *prev in items){
        CGRect b=prev.candidate;
        if(prev.anchor==view||wsSameRim292(f.origin.x,f.origin.y,f.size.width,b.origin.x,b.origin.y,b.size.width))return;
    }
    WCDSnowSurface291 *surface=[WCDSnowSurface291 on:view rect:CGRectNull
          shape:radius>0?WCDSnowRounded291:WCDSnowCapsule291 radius:radius];
    surface.candidate=f; surface.interior=YES; surface.viewport=clip;
    [items addObject:surface];
}

// A pair may share a single system capsule. Only combine on an actual tight
// common host; two separate glass buttons retain two independent curves.
static void wsBarSide292(NSArray<UIBarButtonItem *> *buttons,UIView *root,UINavigationBar *bar,
                         NSMutableArray *items){
    if(buttons.count==2){
        UIView *a=buttons.firstObject.customView,*b=buttons.lastObject.customView;
        if(a&&b&&a!=b&&a.window==root.window&&b.window==root.window){
            CGRect both=CGRectUnion([a convertRect:a.bounds toView:root],[b convertRect:b.bounds toView:root]);
            for(UIView *v=a.superview;v&&v!=bar;v=v.superview){
                if(![b isDescendantOfView:v])continue;
                CGRect f=[v convertRect:v.bounds toView:root];
                if(f.size.height>=30&&fabs(f.size.width-both.size.width)<2&&
                   fabs(f.size.height-both.size.height)<2&&f.size.width<root.bounds.size.width*.6){
                    wsInclude292(items,v,root,0);return;
                }
                break;
            }
        }
    }
    for(UIBarButtonItem *b in buttons){
        UIView *v=b.customView;
        if(v.bounds.size.height>=28&&[v isDescendantOfView:bar])wsInclude292(items,v,root,0);
    }
}
// Limited fallback for other real UIKit glass already on the page. Reuse
// the project's public effect-class check with exactly one node per probe.
// List surfaces use the material registry above the cells, not cell traversal.
static void wsOtherGlass292(UIView *v,UIView *root,NSMutableArray *items,int depth,int *remaining){
    if(*remaining<=0||items.count>=WSN_SURFACES-2)return;
    --*remaining;
    if(v.hidden||v.alpha<.02||depth>12||[v isKindOfClass:UIScrollView.class]||
       [v isKindOfClass:UITabBar.class]||[v isKindOfClass:UILabel.class]||
       [v isKindOfClass:UIImageView.class])return;
    if([v isKindOfClass:UIVisualEffectView.class]){
        for(WCDSnowSurface291 *item in items)
            if(!item.interior&&item.anchor==v)return;
        NSUInteger one=1;
        if(cardRealGlass(v,0,&one)){
            wsInclude292(items,v,root,v.layer.cornerRadius);
            return;
        }
    }
    for(UIView *child in v.subviews.reverseObjectEnumerator){
        if(*remaining<=0)break;
        wsOtherGlass292(child,root,items,depth+1,remaining);
    }
}
static NSArray<WCDSnowSurface291 *> *wsGlass292(UIView *root,NSArray<WCDSnowSurface291 *> *base){
    NSMutableArray *items=[NSMutableArray array];
    for(WCDSnowSurface291 *item in base){
        UIView *v=item.anchor;
        if(v.window!=root.window)continue;
        item.candidate=[v convertRect:v.bounds toView:root];
        [items addObject:item];
    }
    NSUInteger bottom=items.count;
    UINavigationController *nav=[wsNavigation292 objectForKey:root.window];
    UINavigationBar *bar=nav.isViewLoaded?nav.navigationBar:nil;
    if(bar.window==root.window&&!bar.hidden&&sides176()){
        wsBarSide292(bar.topItem.leftBarButtonItems,root,bar,items);
        wsBarSide292(bar.topItem.rightBarButtonItems,root,bar,items);
    }
    for(WCDTitleSurface289 *title in titleAnchors288.keyEnumerator){
        if(title.window==root.window&&title.material.effect)wsInclude292(items,title.material,root,0);
    }
    // Registered glass only. The full-screen container that samples grouped
    // cards is not itself a snow surface. No class-name matching or table walk.
    NSMapTable *effects=wcgRegisteredEffects548();
    int budget=160;
    for(UIVisualEffectView *glass in effects.keyEnumerator){
        if(--budget<0||items.count>=WSN_SURFACES-2)break;
        if(glass.window!=root.window||!glass.effect)continue;
        NSNumber *r=objc_getAssociatedObject(glass,&WCGSnapshotRadiusKey551);
        wsInclude292(items,glass,root,r.doubleValue);
    }
    budget=96;
    for(UIView *button in wsButtons292.keyEnumerator){
        if(--budget<0||items.count>=WSN_SURFACES-2)break;
        if(button.window==root.window)
            wsInclude292(items,button,root,[wsButtons292 objectForKey:button].doubleValue);
    }
    budget=96;
    wsOtherGlass292(root,root,items,0,&budget);
    if(bottom)[items removeObjectsInRange:NSMakeRange(0,bottom)];
    return items;
}

// Ordinary scrolls use the current model rect. For a moving bottom bar read
// its presentation rect from the same tree as the overlay, never per ancestor.
static CGRect wsReadRect291(WCDSnowSurface291 *item,UIView *overlay,CGFloat *radius,CGFloat *opacity,CGRect *clip){
    UIView *v=item.anchor,*root=overlay.superview;
    if(!v||!root||v.window!=overlay.window||v.hidden||v.alpha<.01)return CGRectNull;
    CGRect local=CGRectIsNull(item.rect)?v.bounds:item.rect;
    *clip=overlay.bounds; *opacity=v.alpha;
    CGRect frame;
    if(item.interior){
        frame=[v convertRect:local toView:overlay];
        if(!wsRim292(frame.origin.x,frame.origin.y,frame.size.width,frame.size.height,
                     overlay.bounds.size.width,overlay.bounds.size.height))return CGRectNull;
        UIView *a=item.viewport;
        if(a)*clip=CGRectIntersection(*clip,[a convertRect:a.bounds toView:overlay]);
    }else{
        CALayer *dst=overlay.layer.presentationLayer,*src=v.layer.presentationLayer;
        if(src&&dst){
            if(CGRectIsNull(item.rect))local=src.bounds;
            frame=[src convertRect:local toLayer:dst];
            *opacity=src.opacity;
        }else frame=[v convertRect:local toView:overlay];
    }
    for(UIView *a=v.superview;a&&a!=root;a=a.superview){
        if(a.hidden||a.alpha<.01)return CGRectNull;
        *opacity*=a.alpha;
        if(!item.interior&&a.clipsToBounds)*clip=CGRectIntersection(*clip,[a convertRect:a.bounds toView:overlay]);
    }
    if(!CGRectIntersectsRect(frame,*clip)||frame.size.width<3||frame.size.height<3||
       CGRectGetMinY(*clip)>CGRectGetMinY(frame)+.5)return CGRectNull;
    *clip=CGRectIntersection(overlay.bounds,CGRectInset(*clip,0,-21));
    CGFloat half=MIN(frame.size.width,frame.size.height)/2;
    *radius=item.shape==WCDSnowRounded291?MIN(half,item.radius*frame.size.height/MAX(1,local.size.height)):half;
    return frame;
}
