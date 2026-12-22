#import "WCDSnowSurface.h"

static NSString *const wsHostChanged291=@"WCDGlass117.Snow.Host";
static NSMapTable<UIView *,NSArray *> *wsCustom291;
static NSString *const wsGeometryChanged291=@"WCDGlass117.Snow.Geometry";

@interface WCDSnowSurface291 ()
@property(nonatomic) CGRect candidate,placement;
@property(nonatomic) BOOL interior,grouped,toast318;
@property(nonatomic) int role,part,method;
@property(nonatomic) NSUInteger channel325;
@property(nonatomic) CGSize measured;
@property(nonatomic) CGFloat fieldWidth;
@property(nonatomic,weak) UIView *mount,*target;
@property(nonatomic,weak) UIView *viewport;
// Remember the kind of the enclosing dock, never its last screen frame.
@property(nonatomic,assign) Class dockClass328;
@property(nonatomic) BOOL dock328;
@end

// The registries observe only buttons built by this project, and navigation
// controllers already resolved during normal bar layout. Never retain a page.
static NSMapTable<UIView *,NSNumber *> *wsButtons292;
// These are the actual moving hosts we create. The search material can be
// nested several levels below its pill. The list canvas scrolls by bounds.
static NSHashTable<UIView *> *wsSearchRims327;
static char wsCanvas327;
static void wsSearchRim327(UIView *host){
    if(!wsSearchRims327)wsSearchRims327=[NSHashTable weakObjectsHashTable];
    [wsSearchRims327 addObject:host];
}
// Only plugin-created operation capsules. A WeToast presenter can sit outside
// the main root. Map its upper rim into the existing scene's weather world.
static NSHashTable<UIView *> *wsToastRims318;
static BOOL wsToastWindow318(UIView *pill,UIWindow *base){
    UIWindow *w=pill.window;
    return w&&base&&!w.hidden&&w.alpha>.01&&!pill.hidden&&pill.alpha>.01&&
        (w==base||(base.windowScene&&w.windowScene==base.windowScene&&w.windowLevel>=base.windowLevel));
}
static CGRect wsToastBox318(UIView *pill,UIView *target){
    UIWindow *from=pill.window,*to=target.window;
    if(!wsToastWindow318(pill,to))return CGRectNull;
    CGRect box=[pill convertRect:pill.bounds toView:from];
    if(from!=to)box=[from convertRect:box toWindow:to];
    return [target convertRect:box fromView:to];
}
// Device tiles live in a private scrolling sheet. Record the actual glass
// when the plugin creates it instead of inspecting the scroll view contents.
static NSMapTable<UIView *,NSNumber *> *wsDeviceRims316;
static void wsDeviceRim316(UIView *glass,CGFloat radius){
    if(!glass||!NSThread.isMainThread)return;
    if(!wsDeviceRims316)wsDeviceRims316=[NSMapTable weakToStrongObjectsMapTable];
    [wsDeviceRims316 setObject:@(radius) forKey:glass];
}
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
    if([wsNavigation292 objectForKey:window]!=nav){
        [wsNavigation292 setObject:nav forKey:window];
        // A full-screen stack can attach just after the old canvas detached.
        [NSNotificationCenter.defaultCenter postNotificationName:wsHostChanged291 object:window];
    }
}

#import "WCDSnowScope313.inc"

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
static BOOL wsLocalDock328(UIView *v){
    return v&&!v.clipsToBounds&&!v.layer.mask&&![v isKindOfClass:UIVisualEffectView.class]&&
           ![v isKindOfClass:UIScrollView.class];
}
// For a material whose parent moves with it, draw beside the material. Never
// put snow inside an effect's subtree or unmask a clipped glass view.
static void wsDockCarrier328(WCDSnowSurface291 *f,UIView *root){
    UIView *v=f.anchor,*shell=v;
    f.dock328=YES;
    f.mount=wsLocalDock328(v)?v:nil;
    CGSize z=v.bounds.size;
    for(int i=0;i<2;i++){
        UIView *p=shell.superview;
        if(!p||p==root)break;
        if(shell==v&&!f.mount&&[p isKindOfClass:UITabBar.class]&&wsLocalDock328(p))f.mount=p;
        if(fabs(p.bounds.size.width-z.width)>2||fabs(p.bounds.size.height-z.height)>2)break;
        if(shell==v&&!f.mount&&wsLocalDock328(p))f.mount=p;
        shell=p;
    }
    if(shell.class!=UIView.class&&![shell isKindOfClass:UIVisualEffectView.class]&&
       ![shell isKindOfClass:UIControl.class]&&![shell isKindOfClass:UIScrollView.class])
        f.dockClass328=shell.class;
}
static BOOL wsDockOwned328(UIView *v,UIViewController *page,UIView *root){
    UIView *body=page.viewIfLoaded;
    if(!v||!body||!root.window||body.window!=root.window||v.window!=root.window||
       ![v isDescendantOfView:root])return NO;
    if([v isDescendantOfView:body])return YES;
    if(page.hidesBottomBarWhenPushed||[page isKindOfClass:UISearchController.class])return NO;
    UITabBarController *tabs=page.tabBarController;
    UINavigationController *nav=page.navigationController;
    UIViewController *selected=tabs.selectedViewController;
    if(selected&&selected!=page&&selected!=nav&&![body isDescendantOfView:selected.viewIfLoaded])return NO;
    if(tabs.isViewLoaded&&!tabs.tabBar.hidden&&[v isDescendantOfView:tabs.tabBar])return YES;
    // Some hosts expose the real bar as a sibling of the navigation stack
    // instead of UITabBar. Only a verified item row on the root page qualifies.
    if(nav.viewControllers.firstObject!=page||![nav.viewIfLoaded isDescendantOfView:root])return NO;
    UIView *outer=v;
    for(int i=0;i<2&&outer.superview!=root;i++)outer=outer.superview;
    return outer.superview==root&&[NSStringFromClass(outer.class) isEqualToString:@"WCLiquidGlassTabBarView"];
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
static NSArray<WCDSnowSurface291 *> *wsDiscover291(UIView *root,UIViewController *page){
    NSArray *custom=[wsCustom291 objectForKey:root];
    if(custom)return custom;
    NSMutableArray *bars=[NSMutableArray array],*circles=[NSMutableArray array];
    int budget=96;
    wsFind291(root,root,bars,circles,0,&budget);
    UIView *main=nil;
    for(UIView *v in bars){
        if(!wsDockOwned328(v,page,root))continue;
        if(!main||([main isKindOfClass:UITabBar.class]&&[v isDescendantOfView:main]))main=v;
    }
    if(!main)return @[];
    BOOL tab=[main isKindOfClass:UITabBar.class];
    CGFloat radius=main.layer.cornerRadius;
    WCDSnowShape291 shape=radius>0||tab?WCDSnowRounded291:WCDSnowCapsule291;
    NSMutableArray *items=[NSMutableArray arrayWithObject:
        [WCDSnowSurface291 on:main rect:CGRectNull shape:shape radius:radius]];
    wsDockCarrier328(items.firstObject,root);
    CGRect bar=[main convertRect:main.bounds toView:root];
    for(UIView *v in circles){
        if(!wsDockOwned328(v,page,root))continue;
        CGRect r=[v convertRect:v.bounds toView:root];
        if(fabs(CGRectGetMidY(bar)-CGRectGetMidY(r))>.36*bar.size.height||
           r.size.height<.62*bar.size.height||r.size.height>1.5*bar.size.height||
           CGRectIntersectsRect(bar,r)||CGRectGetMinX(r)<CGRectGetMaxX(bar)||
           CGRectGetMinX(r)-CGRectGetMaxX(bar)>1.5*bar.size.height)continue;
        WCDSnowSurface291 *side=[WCDSnowSurface291 on:v rect:CGRectNull shape:WCDSnowCircle291 radius:0];
        wsDockCarrier328(side,root);
        [items addObject:side];
        break;
    }
    return items;
}

static WCDSnowSurface291 *wsInclude292(NSMutableArray<WCDSnowSurface291 *> *items,UIView *view,UIView *root,CGFloat radius){
    if(!view||items.count>=WSN_SURFACES-2||view.window!=root.window||view.hidden||view.alpha<.02)return nil;
    CGRect f=[view convertRect:view.bounds toView:root];
    if(!wsRim292(f.origin.x,f.origin.y,f.size.width,f.size.height,root.bounds.size.width,root.bounds.size.height))return nil;
    UIView *clip=nil,*a=view;
    for(;a&&a!=root;a=a.superview){
        if(a.hidden||a.alpha<.02)return nil;
        if(a!=view&&a.clipsToBounds&&a.bounds.size.height>f.size.height*.6){
            CGRect box=[a convertRect:a.bounds toView:root];
            if(CGRectGetMinY(box)>CGRectGetMinY(f)+.5||!CGRectIntersectsRect(box,f))return nil;
            if(!clip||[a isKindOfClass:UIScrollView.class])clip=a;
        }
    }
    if(a!=root)return nil;
    for(WCDSnowSurface291 *prev in items){
        CGRect b=prev.candidate;
        if(prev.anchor==view||wsSameRim292(f.origin.x,f.origin.y,f.size.width,b.origin.x,b.origin.y,b.size.width))return nil;
    }
    UIView *parent=view.superview;
    BOOL board=[view isKindOfClass:UIVisualEffectView.class]&&
        [NSStringFromClass(parent.class) isEqualToString:@"EmoticonBoardView"]&&
        view.bounds.size.width>=.9*parent.bounds.size.width;
    if(board){
        UIView *content=((UIVisualEffectView *)view).contentView;
        radius=wsBoardRadius296(content.layer.cornerRadius,view.layer.cornerRadius);
    }
    WCDSnowSurface291 *surface=[WCDSnowSurface291 on:view rect:CGRectNull
          shape:(board||radius>0)?WCDSnowRounded291:WCDSnowCapsule291 radius:radius];
    if(board){surface.role=WS296_BOARD;surface.mount=parent;}
    surface.candidate=f; surface.interior=YES; surface.viewport=clip;
    // Only use an unclipped host or our own public list content canvas.
    // A decoration is a sibling of the material, never part of its backdrop.
    if(!parent.clipsToBounds&&!parent.layer.mask&&parent!=root&&
       (objc_getAssociatedObject(parent,&wsCanvas327)||
        (parent.class==UIView.class&&[view isKindOfClass:UIVisualEffectView.class]&&
         CGRectEqualToRect(view.frame,parent.bounds))))surface.mount=parent;
    if(!surface.mount&&[view isKindOfClass:UIControl.class]&&!view.clipsToBounds&&
       !view.layer.mask&&![view isKindOfClass:UITextField.class])surface.mount=view;
    [items addObject:surface];
    return surface;
}

// A pair may share a single system capsule. Only combine on an actual tight
// common host; two separate glass buttons retain two independent curves.
static void wsBarSide292(NSArray<UIBarButtonItem *> *buttons,UIView *root,UINavigationBar *bar,
                         NSMutableArray *items,NSUInteger channel){
    if(buttons.count==2){
        UIView *a=buttons.firstObject.customView,*b=buttons.lastObject.customView;
        if(a&&b&&a!=b&&a.window==root.window&&b.window==root.window){
            CGRect both=CGRectUnion([a convertRect:a.bounds toView:root],[b convertRect:b.bounds toView:root]);
            for(UIView *v=a.superview;v&&v!=bar;v=v.superview){
                if(![b isDescendantOfView:v])continue;
                CGRect f=[v convertRect:v.bounds toView:root];
                if(f.size.height>=30&&fabs(f.size.width-both.size.width)<2&&
                   fabs(f.size.height-both.size.height)<2&&f.size.width<root.bounds.size.width*.6){
                    wsInclude292(items,v,root,0).channel325=channel;return;
                }
                break;
            }
        }
    }
    for(UIBarButtonItem *b in buttons){
        UIView *v=b.customView;
        channel++;
        if(v.bounds.size.height>=28&&[v isDescendantOfView:bar])wsInclude292(items,v,root,0).channel325=channel;
    }
}
// Bar + part owns the field. An individual child only supplies geometry,
// never the lifetime or the parent layer of the stored snow.
static BOOL wsBindRow295(UIView *bar,UIView *root,NSMutableArray *items,
                         const WSBox294 *boxes,NSArray<UIView *> *targets,int method){
    int count=targets.count==4?4:3;
    if((targets&&targets.count!=count)||items.count+count>WSN_SURFACES-2||![bar isDescendantOfView:root])return NO;
    for(int i=0;i<count;i++){
        WSBox294 b=boxes[i];
        CGRect local=CGRectMake(b.x,b.y,b.w,b.h);
        WCDSnowSurface291 *face=[WCDSnowSurface291 on:bar rect:local
            shape:i?WCDSnowCircle291:WCDSnowRounded291 radius:MIN(boxes[1].h,b.h)*.5];
        face.role=i?WS293_SIDE:WS293_INPUT;
        face.part=i+1;face.method=method;face.measured=bar.bounds.size;
        face.grouped=YES;face.interior=YES;face.mount=bar;
        if(targets){
            face.target=targets[i];
            if(!i)face.fieldWidth=targets[i].bounds.size.width;
        }
        face.candidate=[bar convertRect:CGRectOffset(local,bar.bounds.origin.x,bar.bounds.origin.y) toView:root];
        [items addObject:face];
    }
    return YES;
}

static WSBox294 wsBox295(CGRect f,CGRect bounds){
    return (WSBox294){f.origin.x-bounds.origin.x,f.origin.y-bounds.origin.y,f.size.width,f.size.height};
}

static BOOL wsInputGroup294(NSArray<UIView *> *children,UIView *bar,UIView *root,
                            NSMutableArray *items,BOOL *shortField){
    NSUInteger n=children.count;
    if(n<2||n>WS294_CHILDREN)return NO;
    WSBox294 boxes[WS294_CHILDREN]={0};
    CGRect bounds=bar.bounds;
    for(NSUInteger j=0;j<n;j++){
        UIView *child=children[j];
        if(child.hidden||child.alpha<.02)continue;
        boxes[j]=wsBox295([child convertRect:child.bounds toView:bar],bounds);
        if(wsShortField296(boxes[j],bounds.size.width,bounds.size.height))*shortField=YES;
    }
    WSRow294 row;
    if(!wsRow294(boxes,(int)n,bounds.size.width,bounds.size.height,&row))return NO;
    WSBox294 parts[4]={boxes[row.input],boxes[row.left],boxes[row.right]};
    if(row.emoji>=0){
        parts[3]=boxes[row.emoji];
        return wsBindRow295(bar,root,items,parts,
            @[children[row.input],children[row.left],children[row.right],children[row.emoji]],1);
    }
    return wsBindRow295(bar,root,items,parts,@[children[row.input],children[row.left],children[row.right]],1);
}

// Search only within the existing bar. A non-clipping zero-size group or
// a control wrapper must not terminate the search before its children.
static BOOL wsRowTree295(UIView *v,UIView *bar,UIView *root,NSMutableArray *items,
                         int depth,int *budget,WSBox294 *strip,BOOL *shortField){
    if(depth>12||*budget<=0||v.hidden||v.alpha<.02)return NO;
    --*budget;
    NSArray<UIView *> *children=v.subviews;
    if(wsInputGroup294(children,bar,root,items,shortField))return YES;
    if([v isKindOfClass:UITextView.class]||[v isKindOfClass:UITextField.class]||
       [v isKindOfClass:UIScrollView.class])return NO;
    if(!strip->h&&depth<=7){
        int probes=12;
        for(CALayer *l in v.layer.sublayers){
            if(--probes<0)break;
            if(l.hidden||l.opacity<.02||[l.delegate isKindOfClass:UIView.class])continue;
            WSBox294 b=wsBox295([l convertRect:l.bounds toLayer:bar.layer],bar.bounds),parts[3];
            if(wsBottom295(bar.bounds.size.width,bar.bounds.size.height,b,parts)){*strip=b;break;}
        }
    }
    for(UIView *child in children){
        if(*budget<=0)break;
        if(wsRowTree295(child,bar,root,items,depth+1,budget,strip,shortField))return YES;
    }
    return NO;
}

static BOOL wsRowFromBar295(UIView *bar,UIView *root,NSMutableArray *items){
    WSBox294 strip={0},parts[3];
    int budget=64;
    BOOL shortField=NO;
    if(wsRowTree295(bar,bar,root,items,0,&budget,&strip,&shortField))return YES;
    if(shortField)return NO; // Only the measured, individual controls are safe.
    CGSize size=bar.bounds.size;
    if(wsBottom295(size.width,size.height,strip,parts))
        return wsBindRow295(bar,root,items,parts,nil,2);
    // Bound to the chat UI observed in the device trace. A generic horizontal
    // accessory view or an unrelated text editor must not create a ledge.
    BOOL glass=NO;
    for(UIView *child in bar.subviews)
        if(!child.hidden&&child.alpha>=.02&&[NSStringFromClass(child.class) isEqualToString:@"WCGlassEffectTransitionView"]){glass=YES;break;}
    if(!glass)return NO;
    for(UIView *s in bar.superview.subviews){
        if(s.hidden||s.alpha<.02||![NSStringFromClass(s.class) isEqualToString:@"WCPulseToolBarView"])continue;
        CGRect f=[s convertRect:s.bounds toView:bar];
        if(f.size.width>=size.width*.9&&wsTier295(size.width,size.height,f.origin.y-bar.bounds.origin.y,f.size.height,parts))
            return wsBindRow295(bar,root,items,parts,nil,3);
    }
    return NO;
}

// Locate the clipped text capsule and the two round controls without
// assuming SwiftUI host names, or looking inside a text editor.
static void wsInput293(UIView *v,UIView *bar,UIView *root,NSMutableArray *items,int depth,int *budget){
    if(depth>17||*budget<=0)return;
    --*budget;
    if(v.hidden||v.alpha<.02||[v isKindOfClass:UITextView.class]||
       [v isKindOfClass:UITextField.class]||[v isKindOfClass:UIImageView.class]||
       [v isKindOfClass:UILabel.class]||[v isKindOfClass:UICollectionView.class]||
       [v isKindOfClass:UITableView.class])return;
    NSArray<UIView *> *children=v.subviews;
    BOOL button=[v isKindOfClass:UIControl.class];
    CGFloat radius=v.layer.cornerRadius;
    if(v!=bar&&(button||(v.clipsToBounds&&radius>=10))){
        CGRect f=[v convertRect:v.bounds toView:bar];
        int role=wsComposer293(f.origin.x-CGRectGetMinX(bar.bounds),f.origin.y-CGRectGetMinY(bar.bounds),
                               f.size.width,f.size.height,radius,bar.bounds.size.width,
                               bar.bounds.size.height,button,v.clipsToBounds);
        if(role){
            wsInclude292(items,v,root,role==WS293_INPUT?radius:0).role=role;
            return;
        }
    }
    for(UIView *child in children){
        if(*budget<=0)break;
        wsInput293(child,bar,root,items,depth+1,budget);
    }
}

// The shortcut strip is a sibling of the bar. Only individual material
// backings are solid. Air in the gutters must still reach the input row.
static void wsTools293(UIView *v,UIView *root,NSMutableArray *items,int depth,int *budget,BOOL inCell){
    if(depth>6||*budget<=0)return;
    --*budget;
    if(v.hidden||v.alpha<.02||[v isKindOfClass:UILabel.class]||[v isKindOfClass:UIImageView.class])return;
    if([v isKindOfClass:UICollectionViewCell.class])inCell=YES;
    if(inCell&&[v isKindOfClass:UIVisualEffectView.class]){
        CGSize z=v.bounds.size;
        if(((UIVisualEffectView *)v).effect&&z.height>=24&&z.height<=76&&z.width>=z.height*.85){
            WCDSnowSurface291 *tool=wsInclude292(items,v,root,v.layer.cornerRadius);
            tool.role=WS293_TOOL;
            if(!v.superview.clipsToBounds)tool.mount=v.superview;
        }
        return;
    }
    if([v isKindOfClass:UIScrollView.class]&&![v isKindOfClass:UICollectionView.class])return;
    for(UIView *child in v.subviews){
        if(*budget<=0)break;
        wsTools293(child,root,items,depth+1,budget,inCell);
    }
}

static void wsChat293(UIViewController *page,UIView *root,NSMutableArray *items){
    if(!isChat(page)||page.viewIfLoaded.window!=root.window)return;
    UIView *bar=chatInputBar293(page);
    if(!bar||bar.hidden||bar.alpha<.02)return;
    int controls=80,tools=80;
    if(!wsRowFromBar295(bar,root,items))wsInput293(bar,bar,root,items,0,&controls);
    // Reserve the actual glass rim before the general material scan.
    // The board is a sibling of the input container, not part of the row.
    for(UIView *panel in bar.superview.superview.subviews){
        if(panel.hidden||panel.alpha<.02||![NSStringFromClass(panel.class) isEqualToString:@"EmoticonBoardView"])continue;
        for(UIView *back in panel.subviews){
            if(![back isKindOfClass:UIVisualEffectView.class]||!((UIVisualEffectView *)back).effect||
               back.bounds.size.width<.9*panel.bounds.size.width)continue;
            if(wsInclude292(items,back,root,0))break;
        }
        break;
    }
    for(UIView *sibling in bar.superview.subviews){
        if(tools<=0)break;
        if(sibling!=bar&&sibling.bounds.size.height<=100)wsTools293(sibling,root,items,0,&tools,NO);
    }
}

// Limited fallback for other real UIKit glass already on the page. Reuse
// the project's public effect-class check with exactly one node per probe.
// Registered list glass takes priority. A separate bounded pass can also
// find public glass in already attached cells. Never force a list layout.
static void wsOtherGlass292(UIView *v,UIView *root,NSMutableArray *items,int depth,int *remaining,int *cells){
    if(*remaining<=0||items.count>=WSN_SURFACES-2)return;
    --*remaining;
    if(v.hidden||v.alpha<.02||depth>12||
       [v isKindOfClass:UITabBar.class]||[v isKindOfClass:UILabel.class]||
       [v isKindOfClass:UIImageView.class])return;
    if([v isKindOfClass:UIScrollView.class]){
        if(!cells||(![v isKindOfClass:UICollectionView.class]&&![v isKindOfClass:UITableView.class]))return;
        int scanned=0;
        for(UIView *cell in v.subviews){
            if(++scanned>40||*cells<=0)break;
            if((![cell isKindOfClass:UICollectionViewCell.class]&&![cell isKindOfClass:UITableViewCell.class])||
                !CGRectIntersectsRect(cell.frame,v.bounds))continue;
            wsOtherGlass292(cell,root,items,7,cells,NULL);
        }
        return;
    }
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
        wsOtherGlass292(child,root,items,depth+1,remaining,cells);
    }
}
static NSArray<WCDSnowSurface291 *> *wsGlass292(UIView *root,NSArray<WCDSnowSurface291 *> *base,UIViewController *page){
    NSMutableArray *items=[NSMutableArray array];
    for(WCDSnowSurface291 *item in base){
        UIView *v=item.anchor;
        if(v.window!=root.window)continue;
        item.candidate=[v convertRect:v.bounds toView:root];
        [items addObject:item];
    }
    NSUInteger bottom=items.count;
    for(UIView *host in wsSearchRims327){
        if(host.window!=root.window||!wsOwns313(host,page,root))continue;
        WCDSnowSurface291 *face=wsInclude292(items,host,root,0);
        face.channel325=91;
        if(![host isKindOfClass:UIVisualEffectView.class])face.mount=host;
        else if(host.superview!=root)face.mount=host.superview;
    }
    for(UIView *pill in wsToastRims318){
        if(items.count>=WSN_SURFACES-2)break;
        CGRect box=wsToastBox318(pill,root);
        if(CGRectIsEmpty(box)||!CGRectIntersectsRect(root.bounds,box))continue;
        WCDSnowSurface291 *face=[WCDSnowSurface291 on:pill rect:CGRectNull shape:WCDSnowCapsule291 radius:0];
        face.candidate=box;face.interior=YES;face.toast318=YES;face.mount=pill;
        [items addObject:face];
    }
    UINavigationController *nav=page.navigationController;
    if(nav.topViewController==page)wsChat293(nav.topViewController,root,items);
    UINavigationBar *bar=nav.isViewLoaded&&nav.topViewController==page&&
        ![page isKindOfClass:UISearchController.class]?nav.navigationBar:nil;
    if(bar.window==root.window&&!bar.hidden&&sides176()){
        wsBarSide292(bar.topItem.leftBarButtonItems,root,bar,items,30);
        wsBarSide292(bar.topItem.rightBarButtonItems,root,bar,items,60);
    }
    for(WCDTitleSurface289 *title in titleAnchors288.keyEnumerator){
        if(title.window==root.window&&title.material.effect&&wsOwns313(title,page,root))
            wsInclude292(items,title.material,root,0).channel325=90;
    }
    for(UIView *tile in wsDeviceRims316.keyEnumerator){
        if(tile.window==root.window&&wsOwns313(tile,page,root))
            wsInclude292(items,tile,root,[wsDeviceRims316 objectForKey:tile].doubleValue);
    }
    // Registered glass only. The full-screen container that samples grouped
    // cards is not itself a snow surface. No class-name matching or table walk.
    NSMapTable *effects=wcgRegisteredEffects548();
    int budget=160;
    for(UIVisualEffectView *glass in effects.keyEnumerator){
        if(--budget<0||items.count>=WSN_SURFACES-2)break;
        if(glass.window!=root.window||!glass.effect||!wsOwns313(glass,page,root))continue;
        NSNumber *r=objc_getAssociatedObject(glass,&WCGSnapshotRadiusKey551);
        wsInclude292(items,glass,root,r.doubleValue);
    }
    budget=96;
    for(UIView *button in wsButtons292.keyEnumerator){
        if(--budget<0||items.count>=WSN_SURFACES-2)break;
        if(wsOwns313(button,page,root))
            wsInclude292(items,button,root,[wsButtons292 objectForKey:button].doubleValue);
    }
    budget=96;
    int cells=84;
    UIView *body=page.viewIfLoaded;
    if(body&&body.window==root.window)wsOtherGlass292(body,root,items,0,&budget,&cells);
    if(bar.window==root.window&&bar!=body&&budget>0)wsOtherGlass292(bar,root,items,0,&budget,NULL);
    if(bottom)[items removeObjectsInRange:NSMakeRange(0,bottom)];
    return items;
}

// During one synchronous layout sample, adjacent controls share most of
// their ancestor chain. Cache visibility products only for that call. Keys
// are never dereferenced and cannot survive a frame or a window switch.
typedef struct { const void *key; CGFloat opacity; } WSVisibility293;
static CGFloat wsVisibility293(UIView *v,UIView *root,WSVisibility293 *cache){
    WSVisibility293 path[36];
    int count=0;
    CGFloat opacity=1;
    for(;v&&v!=root;v=v.superview){
        const void *key=(__bridge const void *)v;
        WSVisibility293 cached=cache[((uintptr_t)key>>5)&63];
        if(cached.key==key){opacity*=cached.opacity;break;}
        CGFloat value=v.alpha;
        if(v.hidden||value<.01)return 0;
        if(count<36)path[count++]=(WSVisibility293){key,value};
        else opacity*=value;
    }
    if(!v)return 0;
    while(count){
        WSVisibility293 entry=path[--count];
        opacity*=entry.opacity;
        entry.opacity=opacity;
        cache[((uintptr_t)entry.key>>5)&63]=entry;
    }
    return opacity;
}

static CGRect wsPartRect295(WCDSnowSurface291 *item,UIView *bar,CALayer *src){
    UIView *v=item.target;
    CGRect bounds=src?src.bounds:bar.bounds;
    if(v&&[v isDescendantOfView:bar]){
        CALayer *shown=src?v.layer.presentationLayer:nil;
        if(v.hidden||v.alpha<.02)return CGRectNull;
        if(!src||shown){
            CGRect f=shown?[shown convertRect:shown.bounds toLayer:src]:[v convertRect:v.bounds toView:bar];
            if(f.size.width>=18&&f.size.height>=18&&CGRectIntersectsRect(f,bounds))return f;
        }
    }
    if(item.method==1)return CGRectNull; // Never project a retired split/merged host.
    WSBox294 b=wsFit295(wsBox295(item.rect,CGRectZero),item.part,
                        bounds.size.width-item.measured.width,bounds.size.height-item.measured.height);
    return CGRectMake(b.x+bounds.origin.x,b.y+bounds.origin.y,b.w,b.h);
}

// Sample the source, viewport and overlay in the same presentation tree.
// Direct scroll tracking uses model coordinates to avoid a one-tick delay.
static CGRect wsReadRect291(WCDSnowSurface291 *item,UIView *overlay,CALayer *canvas,
                             WSVisibility293 *cache,BOOL moving,CGFloat *radius,CGFloat *opacity,CGRect *clip){
    UIView *v=item.anchor,*root=overlay.superview;
    if(item.toast318){
        if(!root||!v||![wsToastRims318 containsObject:v])return CGRectNull;
        CGRect box=wsToastBox318(v,overlay);
        if(CGRectIsEmpty(box)||!CGRectIntersectsRect(overlay.bounds,box))return CGRectNull;
        *opacity=wsVisibility293(v,v.window,cache);
        if(*opacity<.02)return CGRectNull;
        *clip=overlay.bounds;*radius=MIN(box.size.width,box.size.height)*.5;
        item.placement=v.bounds;
        return box;
    }
    if(!v||!root||v.window!=overlay.window||v.hidden||v.alpha<.01)return CGRectNull;
    CALayer *src=canvas&&(moving||!item.interior)?v.layer.presentationLayer:nil;
    CGRect local=item.part?wsPartRect295(item,v,src):
        (CGRectIsNull(item.rect)?(src?src.bounds:v.bounds):item.rect);
    if(CGRectIsEmpty(local))return CGRectNull;
    *clip=overlay.bounds; *opacity=src?src.opacity:v.alpha;
    CGRect frame=src?[src convertRect:local toLayer:canvas]:[v convertRect:local toView:overlay];
    UIView *mount=item.mount;
    if(mount){
        // Keep the relative transform, never a previous screen origin. With
        // the keyboard, common ancestor travel cancels in this conversion.
        if(mount==v)item.placement=local;
        else if(v.superview==mount){
            CALayer *parent=src.superlayer;
            item.placement=parent?[src convertRect:local toLayer:parent]:[v convertRect:local toView:mount];
        }else item.placement=CGRectNull;
    }
    if(item.interior){
        if(!wsRim292(frame.origin.x,frame.origin.y,frame.size.width,frame.size.height,
                     overlay.bounds.size.width,overlay.bounds.size.height))return CGRectNull;
        UIView *a=item.viewport;
        if(a){
            CALayer *port=src?a.layer.presentationLayer:nil;
            CGRect bounds=port?[port convertRect:port.bounds toLayer:canvas]:[a convertRect:a.bounds toView:overlay];
            *clip=CGRectIntersection(*clip,bounds);
        }
    }
    UIView *a=v.superview;
    if(item.interior){
        *opacity*=wsVisibility293(a,root,cache);
    }else for(;a&&a!=root;a=a.superview){
        if(a.hidden||a.alpha<.01)return CGRectNull;
        *opacity*=a.alpha;
        if(a.clipsToBounds){
            CALayer *port=src?a.layer.presentationLayer:nil;
            CGRect bounds=port?[port convertRect:port.bounds toLayer:canvas]:[a convertRect:a.bounds toView:overlay];
            *clip=CGRectIntersection(*clip,bounds);
        }
    }
    if((!item.interior&&a!=root)||*opacity<.02||!CGRectIntersectsRect(frame,*clip)||frame.size.width<3||frame.size.height<3||
       CGRectGetMinY(*clip)>CGRectGetMinY(frame)+.5)return CGRectNull;
    *clip=CGRectIntersection(overlay.bounds,CGRectInset(*clip,0,-21));
    CGFloat half=MIN(frame.size.width,frame.size.height)/2;
    *radius=item.shape==WCDSnowRounded291?MIN(half,item.radius*frame.size.height/MAX(1,local.size.height)):half;
    return frame;
}

// Find the stacking order at the common container. UIKit may wrap both
// pages. A destination slides over the source on push, under it on pop.
static BOOL wsStack294(UIView *from,UIView *to,BOOL *above){
    UIView *a=from,*b=to;
    while(a.superview&&![b isDescendantOfView:a.superview])a=a.superview;
    UIView *parent=a.superview;
    if(!parent||b==parent)return NO;
    while(b&&b.superview!=parent)b=b.superview;
    if(!b||a==b)return NO;
    if(a.layer.zPosition!=b.layer.zPosition)*above=b.layer.zPosition>a.layer.zPosition;
    else{
        NSArray *siblings=parent.subviews;
        NSUInteger i=[siblings indexOfObjectIdenticalTo:a],j=[siblings indexOfObjectIdenticalTo:b];
        if(i==NSNotFound||j==NSNotFound)return NO;
        *above=j>i;
    }
    return YES;
}

static CGRect wsExitClip294(UIViewController *from,UIViewController *to,UIView *overlay,
                            CALayer *canvas,WSSpan294 *previous){
    if(!canvas||!from||from==to)return CGRectNull;
    UIView *a=from.viewIfLoaded,*b=to.viewIfLoaded;
    BOOL above=NO;
    if(a.window!=overlay.window||b.window!=overlay.window||!wsStack294(a,b,&above))return CGRectNull;
    CALayer *src=a.layer.presentationLayer,*dst=b.layer.presentationLayer;
    if(!src||!dst||src.hidden||src.opacity<.02)return CGRectNull;
    CGRect f=[src convertRect:src.bounds toLayer:canvas],g=[dst convertRect:dst.bounds toLayer:canvas];
    CGRect bounds=overlay.bounds;
    if(CGRectIsEmpty(f)||CGRectIsEmpty(g)||fabs(CGRectGetMinY(f)-CGRectGetMinY(g))>2)return CGRectNull;
    WSSpan294 range=wsExposed294(bounds.size.width,
        (WSBox294){f.origin.x-bounds.origin.x,f.origin.y,f.size.width,f.size.height},
        (WSBox294){g.origin.x-bounds.origin.x,g.origin.y,g.size.width,g.size.height},above);
    WSSpan294 measured=range;
    range=wsClosing294(*previous,measured);
    *previous=measured;
    if(range.hi<=range.lo)return CGRectNull;
    CGRect remaining=CGRectMake(bounds.origin.x+range.lo,f.origin.y,range.hi-range.lo,f.size.height);
    return CGRectIntersection(remaining,bounds);
}
