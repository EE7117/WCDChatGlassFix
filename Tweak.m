#import <UIKit/UIKit.h>
#import <QuartzCore/QuartzCore.h>
#import <objc/runtime.h>
#import <objc/message.h>
#import <math.h>
#import <string.h>

// WCDChatGlassFix 0.2.1: independent, visual-only companion to WCDuoStyle.
// No messages, accounts, network calls or storage are modified.
// Set to 1 for local class/frame logging (never logs title or unread text).
#ifndef WCG_DEBUG
#define WCG_DEBUG 0
#endif
static const NSInteger GlassTag = 0x57434746;
static const NSInteger PinnedGlassTag = 0x57434750;
static char GlassKey;
static char PinnedKey;
static char PinnedBackgroundKey;
static __thread BOOL busy;
static void (*originalBarLayout)(UINavigationBar *, SEL);
static void (*originalChatLayout)(UIViewController *, SEL);

static BOOL named(id v, NSString *part) {
    return v && [NSStringFromClass([v class]) rangeOfString:part options:NSCaseInsensitiveSearch].location != NSNotFound;
}
static BOOL isChat(UIViewController *vc) {
    Class cls = NSClassFromString(@"BaseMsgContentViewController");
    return cls && [vc isKindOfClass:cls];
}
static BOOL visible(UIView *v, UIView *root) {
    for (UIView *p = v; p; p = p.superview) {
        if (p.hidden || p.alpha < 0.02 || p.tag == GlassTag || p.tag == PinnedGlassTag) return NO;
        if (p == root) return YES;
    }
    return NO;
}
static BOOL goodRect(CGRect r) {
    return isfinite(r.origin.x) && isfinite(r.origin.y) && isfinite(r.size.width) && isfinite(r.size.height) && r.size.width > 0 && r.size.height > 0;
}
static CGRect inBar(UIView *v, UINavigationBar *bar) {
    return [v convertRect:v.bounds toView:bar];
}
static CGRect inRoot(UIView *v, UIView *root) {
    return [v convertRect:v.bounds toView:root];
}
static void collect(UIView *root, UIView *v, NSMutableArray<UIView *> *out, NSUInteger depth) {
    if (!v || depth > 10 || out.count >= 650 || !visible(v, root)) return;
    [out addObject:v];
    for (UIView *sub in v.subviews) collect(root, sub, out, depth + 1);
}
static BOOL isNumericBadge(UILabel *label) {
    NSString *s = [label.text stringByTrimmingCharactersInSet:NSCharacterSet.whitespaceAndNewlineCharacterSet];
    if (!s.length || s.length > 8) return NO;
    NSCharacterSet *allowed = [NSCharacterSet characterSetWithCharactersInString:@"0123456789+()（）"];
    return [s rangeOfCharacterFromSet:allowed.invertedSet].location == NSNotFound && [s rangeOfCharacterFromSet:NSCharacterSet.decimalDigitCharacterSet].location != NSNotFound;
}
static BOOL isWithin(UIView *v, UIView *ancestor) {
    return v && ancestor && (v == ancestor || [v isDescendantOfView:ancestor]);
}
static BOOL labelsContainKeyword(UIView *root, NSArray<NSString *> *keywords) {
    if (!root || !keywords.count) return NO;
    NSMutableArray<UIView *> *views = [NSMutableArray array];
    collect(root, root, views, 0);
    for (UIView *v in views) {
        if (![v isKindOfClass:UILabel.class]) continue;
        NSString *t = [((UILabel *)v).text stringByTrimmingCharactersInSet:NSCharacterSet.whitespaceAndNewlineCharacterSet];
        if (!t.length) continue;
        for (NSString *k in keywords) {
            if ([t rangeOfString:k options:NSCaseInsensitiveSearch].location != NSNotFound) return YES;
        }
    }
    return NO;
}
static NSInteger directLabelCount(UIView *v) {
    NSInteger count = 0;
    for (UIView *sub in v.subviews) if ([sub isKindOfClass:UILabel.class]) count++;
    return count;
}
static BOOL hasLeadingAccent(UIView *v) {
    for (UIView *sub in v.subviews) {
        if (sub.hidden || sub.alpha < 0.1) continue;
        CGRect r = sub.frame;
        if (r.size.width <= 8 && r.size.height >= 18 && r.origin.x <= 10) return YES;
    }
    return NO;
}
static UIView *findTitle(UINavigationBar *bar, NSArray<UIView *> *views) {
    UIView *custom = bar.topItem.titleView;
    if (visible(custom, bar) && goodRect(inBar(custom, bar))) return custom;
    UIView *best = nil; CGFloat bestScore = -CGFLOAT_MAX;
    CGFloat mid = CGRectGetMidX(bar.bounds), width = CGRectGetWidth(bar.bounds);
    for (UIView *v in views) {
        if (!(named(v, @"TitleView") || named(v, @"TitleControl") || named(v, @"TitleLabel"))) continue;
        CGRect r = inBar(v, bar);
        if (!goodRect(r) || r.size.width < 12 || r.size.width > width * .78 || r.size.height < 12 || r.size.height > 65 || fabs(CGRectGetMidX(r)-mid) > width*.18) continue;
        CGFloat score = (named(v,@"TitleView") ? 40 : 0) - fabs(CGRectGetMidX(r)-mid) - fabs(r.size.height-36)*.3;
        if (score > bestScore) { bestScore=score; best=v; }
    }
    if (!best && bar.topItem.title.length) {
        for (UIView *v in views) {
            if (![v isKindOfClass:UILabel.class] || ![((UILabel *)v).text isEqualToString:bar.topItem.title]) continue;
            CGRect r=inBar(v,bar);
            if (goodRect(r) && fabs(CGRectGetMidX(r)-mid)<width*.15 && r.size.height>=12 && r.size.height<=60) { best=v; break; }
        }
    }
    return best;
}
static BOOL hasGlass(UIView *v, NSUInteger depth) {
    if (!v || depth>6 || v.hidden || v.alpha<0.02 || v.tag==GlassTag || v.tag==PinnedGlassTag) return NO;
    if ([v isKindOfClass:UIVisualEffectView.class] && ((UIVisualEffectView *)v).effect) return YES;
    if (named(v,@"GlassEffectView") || named(v,@"FauxGlassView")) return YES;
    for (UIView *child in v.subviews) {
        if (child.tag == GlassTag || child.tag == PinnedGlassTag) continue;
        if (hasGlass(child,depth+1)) return YES;
    }
    return NO;
}
static void removeGlass(UINavigationBar *bar) {
    UIView *old=objc_getAssociatedObject(bar,&GlassKey);
    [old removeFromSuperview];
    objc_setAssociatedObject(bar,&GlassKey,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
}
static UIVisualEffectView *newGlass(NSInteger tag) {
    UIVisualEffect *effect=nil;
    Class cls=NSClassFromString(@"UIGlassEffect");
    SEL factory=NSSelectorFromString(@"effectWithStyle:");
    if (cls && [cls respondsToSelector:factory]) {
        id value=((id(*)(id,SEL,NSInteger))objc_msgSend)(cls,factory,0);
        if ([value isKindOfClass:UIVisualEffect.class]) effect=value;
    }
    BOOL native=effect!=nil;
    if (!effect) effect=[UIBlurEffect effectWithStyle:UIBlurEffectStyleSystemUltraThinMaterial];
    UIVisualEffectView *view=[[UIVisualEffectView alloc] initWithEffect:effect];
    view.tag=tag; view.userInteractionEnabled=NO; view.accessibilityElementsHidden=YES;
    view.clipsToBounds=YES; view.layer.cornerCurve=kCACornerCurveContinuous;
    if (!native) view.layer.borderWidth=0.5;
    return view;
}
static void applyRadiusConfig(UIVisualEffectView *glass, CGFloat radius) {
    glass.layer.cornerRadius=radius;
    Class rClass=NSClassFromString(@"UICornerRadius"), cClass=NSClassFromString(@"UICornerConfiguration");
    SEL makeR=NSSelectorFromString(@"fixedRadius:"), makeC=NSSelectorFromString(@"configurationWithRadius:"), apply=NSSelectorFromString(@"setCornerConfiguration:");
    if ([rClass respondsToSelector:makeR] && [cClass respondsToSelector:makeC] && [glass respondsToSelector:apply]) {
        id r=((id(*)(id,SEL,CGFloat))objc_msgSend)(rClass,makeR,radius);
        id c=r?((id(*)(id,SEL,id))objc_msgSend)(cClass,makeC,r):nil;
        if (c) ((void(*)(id,SEL,id))objc_msgSend)(glass,apply,c);
    }
    if (glass.layer.borderWidth>0) glass.layer.borderColor=[UIColor colorWithWhite:1 alpha:glass.traitCollection.userInterfaceStyle==UIUserInterfaceStyleDark?.19:.65].CGColor;
}
static void updateGlass(UINavigationBar *bar, UIView *title, NSArray<UIView *> *views) {
    if (!title || !title.superview || hasGlass(title,0) || (hasGlass(title.superview,0) && (named(title.superview,@"GlassEffect") || named(title.superview,@"FauxGlass")))) { removeGlass(bar); return; }
    CGRect tr=inBar(title,bar);
    CGRect b=bar.bounds;
    if (!goodRect(tr) || tr.size.width> b.size.width*.78 || tr.size.height>65) { removeGlass(bar); return; }
    CGFloat h=MAX(36,MIN(48,tr.size.height+4));
    CGFloat w=MAX(52,MIN(b.size.width*.70,tr.size.width+24));
    CGFloat x=CGRectGetMidX(tr), y=CGRectGetMidY(tr);
    CGFloat left=CGRectGetMinX(b)+4, right=CGRectGetMaxX(b)-4;
    for (UIView *v in views) {
        if (isWithin(v,title) || isWithin(title,v)) continue;
        if (!(named(v,@"BarButton") || named(v,@"BarItem") || named(v,@"RightTopMenu") || [v isKindOfClass:UIButton.class])) continue;
        CGRect r=inBar(v,bar);
        if (!goodRect(r) || r.size.width>120 || r.size.height>65 || fabs(CGRectGetMidY(r)-y)>30) continue;
        if (CGRectGetMidX(r)<x && CGRectGetMaxX(r)<=x) left=MAX(left,CGRectGetMaxX(r)+5);
        if (CGRectGetMidX(r)>x && CGRectGetMinX(r)>=x) right=MIN(right,CGRectGetMinX(r)-5);
    }
    w=MIN(w,2*MIN(x-left,right-x));
    if (w<32 || w+1<tr.size.width) { removeGlass(bar); return; }
    CGRect desired=CGRectMake(x-w/2,y-h/2,w,h);
    UIView *host=title.superview;
    CGRect frame=[bar convertRect:desired toView:host];
    if (host.clipsToBounds) frame=CGRectIntersection(frame,host.bounds);
    if (!goodRect(frame) || frame.size.height<24 || frame.size.width<32) { removeGlass(bar); return; }
    UIVisualEffectView *glass=objc_getAssociatedObject(bar,&GlassKey);
    if (!glass || glass.superview!=host) {
        removeGlass(bar); glass=newGlass(GlassTag);
        [host insertSubview:glass belowSubview:title];
        objc_setAssociatedObject(bar,&GlassKey,glass,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    }
    if (!CGRectEqualToRect(glass.frame,frame)) glass.frame=frame;
    applyRadiusConfig(glass, MIN(frame.size.height,frame.size.width)*.5);
}
static UIView *findBadge(UINavigationBar *bar, UIView *title, NSArray<UIView *> *views) {
    CGFloat limit=CGRectGetMinX(bar.bounds)+CGRectGetWidth(bar.bounds)*.36;
    UIView *best=nil; NSInteger score=-1;
    UIView *left=bar.topItem.leftBarButtonItem.customView;
    for (UIView *v in views) {
        if (![v isKindOfClass:UILabel.class] || !isNumericBadge((UILabel *)v) || isWithin(v,title)) continue;
        CGRect r=inBar(v,bar);
        if (!goodRect(r) || r.size.width>100 || r.size.height>48 || CGRectGetMidX(r)>limit || CGRectGetMidX(r)<-30) continue;
        UIView *candidate=v; NSInteger s=1;
        for (UIView *p=v; p && p!=bar; p=p.superview) {
            if (named(p,@"Badge") || named(p,@"Unread")) {
                CGRect q=inBar(p,bar);
                if (goodRect(q) && q.size.width<=110 && q.size.height<=52) { candidate=p; s=10; }
                break;
            }
        }
        if (isWithin(v,left)) s+=5;
        if (s>score) { score=s; best=candidate; }
    }
    return best;
}
static void fixBadge(UINavigationBar *bar, UIView *title, NSArray<UIView *> *views) {
    UIView *badge=findBadge(bar,title,views);
    if (!badge || !badge.superview || !CGAffineTransformIsIdentity(badge.transform)) return;
    CGRect b=bar.bounds, r=inBar(badge,bar);
    if (!goodRect(r)) return;
    UIView *left=bar.topItem.leftBarButtonItem.customView;
    UIView *arrow=nil; CGFloat best=-CGFLOAT_MAX;
    for (UIView *v in views) {
        if (![v isKindOfClass:UIImageView.class] || isWithin(v,badge) || isWithin(v,title)) continue;
        CGRect q=inBar(v,bar);
        if (!goodRect(q) || q.size.width<6 || q.size.width>34 || q.size.height<9 || q.size.height>42 || CGRectGetMidX(q)>CGRectGetWidth(b)*.22) continue;
        CGFloat s=-fabs(CGRectGetMidX(q)-CGRectGetMinX(b)-23)-fabs(CGRectGetMidY(q)-CGRectGetMidY(b));
        if (isWithin(v,left)) s+=45;
        if (named(v,@"Back") || named(v.superview, @"Back")) s+=45;
        if (s>best) { best=s; arrow=v; }
    }
    CGFloat y=CGRectGetMidY(b), x=r.origin.x;
    CGFloat minX=CGRectGetMinX(b)+5;
    if (arrow) {
        CGRect a=inBar(arrow,bar);
        y=CGRectGetMidY(a); minX=CGRectGetMaxX(a)+4;
        if (x<minX || x>minX+18) x=minX;
    } else if (left && isWithin(badge,left)) {
        CGRect a=inBar(left,bar); if (goodRect(a)) y=CGRectGetMidY(a);
    } else if (!title) return;
    CGFloat right=title?CGRectGetMinX(inBar(title,bar))-6:CGRectGetWidth(b)*.35;
    if (right-r.size.width<minX) return;
    x=MAX(minX,MIN(x,right-r.size.width));
    CGPoint center=CGPointMake(x+r.size.width*.5,y);
    CGPoint local=[bar convertPoint:center toView:badge.superview];
    if (!isfinite(local.x)||!isfinite(local.y)) return;
    CGRect parent=badge.superview.bounds;
    if (badge.superview.clipsToBounds && !CGRectContainsRect(parent,CGRectMake(local.x-r.size.width/2,local.y-r.size.height/2,r.size.width,r.size.height))) return;
    if (fabs(badge.center.x-local.x)>0.5 || fabs(badge.center.y-local.y)>0.5) badge.center=local;
#if WCG_DEBUG
    NSLog(@"[WCDChatGlassFix] badge %@ -> %@",NSStringFromClass(badge.class),NSStringFromCGPoint(local));
#endif
}
static UIView *findPinnedContainer(UIViewController *chatVC) {
    UIView *root = chatVC.view;
    if (!root || CGRectGetWidth(root.bounds) < 200) return nil;
    NSMutableArray<UIView *> *views = [NSMutableArray array];
    collect(root, root, views, 0);
    UIView *best = nil; CGFloat bestScore = -CGFLOAT_MAX;
    UINavigationBar *bar = chatVC.navigationController.navigationBar;
    CGFloat topMin = MAX(0.0, root.safeAreaInsets.top - 8.0);
    if (bar.window && root.window == bar.window) {
        CGRect navRect = [bar convertRect:bar.bounds toView:root];
        if (goodRect(navRect)) topMin = MAX(0.0, CGRectGetMaxY(navRect) - 8.0);
    }
    CGFloat topMax = MIN(CGRectGetHeight(root.bounds) * 0.35, topMin + 110.0);
    CGFloat minWidth = CGRectGetWidth(root.bounds) * 0.70;
    for (UIView *v in views) {
        if (v == root || v.tag == GlassTag || v.tag == PinnedGlassTag) continue;
        if (named(v, @"Navigation") || named(v, @"Input") || named(v, @"Tool") || named(v, @"Keyboard")) continue;
        CGRect r = inRoot(v, root);
        if (!goodRect(r)) continue;
        if (r.origin.y < topMin || r.origin.y > topMax) continue;
        if (r.size.width < minWidth || r.size.height < 28 || r.size.height > 84) continue;
        if (r.origin.x < -1 || CGRectGetMaxX(r) > CGRectGetWidth(root.bounds) + 1) continue;
        if ([v isKindOfClass:UITableView.class] || [v isKindOfClass:UICollectionView.class] || named(v, @"Table") || named(v, @"Collection")) continue;
        BOOL textHint = labelsContainKeyword(v, @[@"置顶消息", @"置頂訊息", @"Pinned message", @"Pinned Message"]);
        if (!textHint) continue;
        BOOL accentHint = hasLeadingAccent(v);
        NSInteger labels = directLabelCount(v);
        CGFloat score = 0;
        if (textHint) score += 120;
        if (accentHint) score += 40;
        score += MIN(labels, 4) * 8;
        score += MAX(0, 50 - fabs(r.origin.y - (topMin + 20)));
        score -= fabs(r.size.height - 46) * 0.8;
        score -= fabs(r.size.width - CGRectGetWidth(root.bounds) * 0.94) * 0.06;
        if (named(v, @"Top") || named(v, @"Pinned") || named(v, @"Notice")) score += 25;
        if (score > bestScore) { bestScore = score; best = v; }
    }
#if WCG_DEBUG
    if (best) NSLog(@"[WCDChatGlassFix] pinned candidate: %@ %@", NSStringFromClass(best.class), NSStringFromCGRect(best.frame));
#endif
    return bestScore >= 55 ? best : nil;
}
static void clearPinnedGlass(UIView *container) {
    if (!container) return;
    for (UIView *sub in [container.subviews copy]) {
        if (sub.tag == PinnedGlassTag) [sub removeFromSuperview];
    }
    id previous = objc_getAssociatedObject(container, &PinnedBackgroundKey);
    if (previous) {
        container.backgroundColor = previous == NSNull.null ? nil : previous;
        objc_setAssociatedObject(container, &PinnedBackgroundKey, nil, OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    }
}
static void updatePinnedGlass(UIViewController *chatVC) {
    UIView *container = findPinnedContainer(chatVC);
    UIView *previous = objc_getAssociatedObject(chatVC, &PinnedKey);
    if (previous != container) {
        clearPinnedGlass(previous);
        objc_setAssociatedObject(chatVC, &PinnedKey, nil, OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    }
    if (!container || !container.superview || hasGlass(container, 0)) {
        clearPinnedGlass(container);
        objc_setAssociatedObject(chatVC, &PinnedKey, nil, OBJC_ASSOCIATION_RETAIN_NONATOMIC);
        return;
    }
    CGRect bounds = container.bounds;
    if (!goodRect(bounds) || bounds.size.height < 28 || bounds.size.width < 100) return;
    UIVisualEffectView *glass = nil;
    for (UIView *sub in container.subviews) {
        if (sub.tag == PinnedGlassTag && [sub isKindOfClass:UIVisualEffectView.class]) { glass = (UIVisualEffectView *)sub; break; }
    }
    if (!glass) {
        glass = newGlass(PinnedGlassTag);
        objc_setAssociatedObject(container, &PinnedBackgroundKey, container.backgroundColor ?: (id)NSNull.null, OBJC_ASSOCIATION_RETAIN_NONATOMIC);
        glass.autoresizingMask = UIViewAutoresizingFlexibleWidth | UIViewAutoresizingFlexibleHeight;
        [container insertSubview:glass atIndex:0];
    }
    if (!CGRectEqualToRect(glass.frame, bounds)) glass.frame = bounds;
    CGFloat radius = MIN(16.0, MAX(12.0, bounds.size.height * 0.34));
    applyRadiusConfig(glass, radius);
    if (container.backgroundColor && CGColorGetAlpha(container.backgroundColor.CGColor) > 0.01) {
        container.backgroundColor = UIColor.clearColor;
    }
    if (container.subviews.firstObject != glass) [container sendSubviewToBack:glass];
    objc_setAssociatedObject(chatVC, &PinnedKey, container, OBJC_ASSOCIATION_RETAIN_NONATOMIC);
}
static UINavigationController *navForBar(UINavigationBar *bar) {
    id d=bar.delegate;
    if ([d isKindOfClass:UINavigationController.class]) return d;
    for (UIResponder *r=bar.nextResponder; r; r=r.nextResponder) {
        if ([r isKindOfClass:UINavigationController.class]) return (id)r;
        if ([r isKindOfClass:UIViewController.class]) {
            UINavigationController *n=((UIViewController *)r).navigationController;
            if (n.navigationBar==bar) return n;
        }
    }
    return nil;
}
static void apply(UINavigationBar *bar, UIViewController *chat) {
    if (!bar || busy || !NSThread.isMainThread) return;
    if (!isChat(chat) || bar.topItem!=chat.navigationItem) { removeGlass(bar); return; }
    if (bar.hidden || !bar.window || CGRectGetWidth(bar.bounds)<200) return;
    busy=YES;
    @try {
        NSMutableArray *views=[NSMutableArray array]; collect(bar,bar,views,0);
        UIView *title=findTitle(bar,views);
        fixBadge(bar,title,views);
        updateGlass(bar,title,views);
        updatePinnedGlass(chat);
#if WCG_DEBUG
        NSLog(@"[WCDChatGlassFix] title class: %@",title?NSStringFromClass(title.class):@"not found");
#endif
    } @finally { busy=NO; }
}
static void barLayout(UINavigationBar *self, SEL cmd) {
    originalBarLayout(self,cmd);
    UINavigationController *nav=navForBar(self);
    if (nav) apply(self,nav.topViewController);
}
static void chatLayout(UIViewController *self, SEL cmd) {
    originalChatLayout(self,cmd);
    UINavigationController *nav=self.navigationController;
    if (nav.topViewController==self) apply(nav.navigationBar,self);
}
static BOOL install(Class cls, SEL sel, IMP replacement, IMP *original) {
    if (!cls || *original) return NO;
    Method m=class_getInstanceMethod(cls,sel);
    if (!m || method_getNumberOfArguments(m)!=2) return NO;
    char type[16]={0}; method_getReturnType(m,type,sizeof(type)); if (strcmp(type,"v")) return NO;
    *original=method_getImplementation(m);
    if (!class_addMethod(cls,sel,replacement,method_getTypeEncoding(m))) method_setImplementation(m,replacement);
    return YES;
}
static void setup(void) {
    install(UINavigationBar.class,@selector(layoutSubviews),(IMP)barLayout,(IMP *)&originalBarLayout);
    install(NSClassFromString(@"BaseMsgContentViewController"),@selector(viewDidLayoutSubviews),(IMP)chatLayout,(IMP *)&originalChatLayout);
}
__attribute__((constructor)) static void start(void) {
    @autoreleasepool {
        if (![NSBundle.mainBundle.bundleIdentifier isEqualToString:@"com.tencent.xin"]) return;
        dispatch_async(dispatch_get_main_queue(),^{ setup(); });
        [NSNotificationCenter.defaultCenter addObserverForName:UIApplicationDidFinishLaunchingNotification object:nil queue:NSOperationQueue.mainQueue usingBlock:^(__unused NSNotification *n){ setup(); }];
    }
}
