#import <UIKit/UIKit.h>
#import <QuartzCore/QuartzCore.h>
#import <objc/runtime.h>
#import <objc/message.h>
#import <math.h>
#import <string.h>

// WCDChatGlassFix 0.3.0: independent, visual-only companion to WCDuoStyle.
// No messages, accounts, network calls or storage are modified.
// Set to 1 for local class/frame logging (never logs title or unread text).
#ifndef WCG_DEBUG
#define WCG_DEBUG 0
#endif
static const NSInteger GlassTag = 0x57434746;
static const NSInteger PinnedGlassTag = 0x57434750;
static char GlassKey;
static char BadgeKey, BadgeSourceKey, TitleOwnerKey, MainRootGlassKey;
static const NSInteger BadgeTag = 0x57434742;
@interface WCGUnreadState : NSObject
@property(nonatomic, weak) UIView *source;
@property(nonatomic, weak) UILabel *label;
@property(nonatomic, strong) UILabel *display;
@property(nonatomic) float originalOpacity;
@end
@implementation WCGUnreadState
@end
static char PinnedKey;
static char PinnedBackgroundKey;
static __thread BOOL busy;
static void (*originalBarLayout)(UINavigationBar *, SEL);
static void (*originalChatLayout)(UIViewController *, SEL);
static NSMutableDictionary<NSString *,NSValue *> *mainLayoutIMPs;

static BOOL named(id v, NSString *part) {
    return v && [NSStringFromClass([v class]) rangeOfString:part options:NSCaseInsensitiveSearch].location != NSNotFound;
}
static BOOL isChat(UIViewController *vc) {
    Class cls = NSClassFromString(@"BaseMsgContentViewController");
    return cls && [vc isKindOfClass:cls];
}
static BOOL isMainPage(UIViewController *vc) {
    if (!vc || isChat(vc)) return NO;
    UINavigationController *nav = vc.navigationController;
    if (nav && nav.viewControllers.firstObject != vc) return NO;
    NSArray *names = @[@"MainFrameViewController", @"ContactsViewController", @"FindFriendEntryViewController", @"MoreViewController"];
    for (NSString *name in names) {
        Class cls = NSClassFromString(name);
        if ((cls && [vc isKindOfClass:cls]) || named(vc, name)) return YES;
    }
    UITabBarController *tab = vc.tabBarController;
    if (tab && tab.viewControllers.count == 4 && nav && tab.selectedViewController == nav && nav.viewControllers.firstObject == vc) return YES;
    return NO;
}
static BOOL visible(UIView *v, UIView *root) {
    for (UIView *p = v; p; p = p.superview) {
        if (p.hidden || (p.alpha < 0.02 && !objc_getAssociatedObject(p, &BadgeSourceKey)) || p.tag == GlassTag || p.tag == PinnedGlassTag || p.tag == BadgeTag) return NO;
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
// Use actual rendered title text rather than the often full-width wrapper.
static CGRect measuredTitle(UIView *title, UIView *root) {
    NSMutableArray<UIView *> *views=[NSMutableArray array]; collect(title,title,views,0);
    CGRect result=CGRectNull;
    for (UIView *v in views) {
        if (![v isKindOfClass:UILabel.class]) continue;
        UILabel *l=(UILabel *)v;
        if (!l.text.length && !l.attributedText.length) continue;
        CGRect r=[l textRectForBounds:l.bounds limitedToNumberOfLines:l.numberOfLines];
        if (!goodRect(r)) continue;
        // UILabel returns an aligned text rect; use sizeThatFits to avoid a full-width textRect.
        CGSize fit=[l sizeThatFits:l.bounds.size];
        if (isfinite(fit.width) && fit.width>0 && fit.width<r.size.width) {
            r.size.width=fit.width;
        }
        if (l.textAlignment==NSTextAlignmentCenter) r.origin.x=CGRectGetMidX(l.bounds)-r.size.width/2;
        else if (l.textAlignment==NSTextAlignmentRight) r.origin.x=CGRectGetMaxX(l.bounds)-r.size.width;
        r=[l convertRect:r toView:root];
        if (goodRect(r)) result=CGRectIsNull(result)?r:CGRectUnion(result,r);
    }
    return CGRectIsNull(result)?[title convertRect:title.bounds toView:root]:result;
}
static UIView *fallbackMainTitle(UIViewController *vc, UINavigationBar *bar, NSArray<UIView *> *views) {
    UIView *best=nil; CGFloat score=-CGFLOAT_MAX;
    CGFloat mid=CGRectGetMidX(bar.bounds), width=CGRectGetWidth(bar.bounds);
    for (UIView *v in views) {
        if (![v isKindOfClass:UILabel.class]) continue;
        UILabel *l=(UILabel *)v;
        if (!l.text.length && !l.attributedText.length) continue;
        CGRect r=inBar(v,bar);
        if (!goodRect(r)||r.size.height<12||r.size.height>55||fabs(CGRectGetMidX(r)-mid)>width*.18||CGRectGetMidY(r)<0||CGRectGetMidY(r)>CGRectGetHeight(bar.bounds)) continue;
        if (l.font.pointSize<15) continue;
        CGFloat sc=l.font.pointSize*2-fabs(CGRectGetMidX(r)-mid)-fabs(CGRectGetMidY(r)-CGRectGetMidY(bar.bounds));
        if (sc>score) {score=sc;best=v;}
    }
    return best;
}
static void updateGlass(UINavigationBar *bar, UIView *title, NSArray<UIView *> *views) {
    if (!title || !title.superview) return; // transient layout: keep previous glass
    if (hasGlass(title,0) || (named(title.superview,@"GlassEffect") || named(title.superview,@"FauxGlass"))) { removeGlass(bar); return; }
    CGRect b=bar.bounds, tr=measuredTitle(title,bar);
    if (!goodRect(tr)||tr.size.width>b.size.width*.9||tr.size.height>65) return;
    CGFloat h=MAX(38,MIN(52,tr.size.height+14));
    CGFloat x=CGRectGetMidX(tr), y=CGRectGetMidY(tr);
    CGFloat left=CGRectGetMinX(b)+7, right=CGRectGetMaxX(b)-7;
    for (UIView *v in views) {
        if (isWithin(v,title)||isWithin(title,v)) continue;
        if (!(named(v,@"BarButton")||named(v,@"BarItem")||named(v,@"RightTopMenu")||[v isKindOfClass:UIButton.class])) continue;
        CGRect r=inBar(v,bar);
        if (!goodRect(r)||r.size.width>130||r.size.height>75||fabs(CGRectGetMidY(r)-y)>34) continue;
        if (CGRectGetMidX(r)<x && CGRectGetMaxX(r)<=x) left=MAX(left,CGRectGetMaxX(r)+5);
        if (CGRectGetMidX(r)>x && CGRectGetMinX(r)>=x) right=MIN(right,CGRectGetMinX(r)-5);
    }
    CGFloat available=2*MIN(x-left,right-x);
    CGFloat w=MIN(MAX(h,tr.size.width+30),available);
    if (w<32 || w<tr.size.width) { removeGlass(bar); return; }
    CGRect desired=CGRectMake(x-w/2,y-h/2,w,h);
    // Climb beyond a tight title wrapper when it clips the padding.
    UIView *anchor=title,*host=title.superview;
    while(host && host!=bar) {
        CGRect local=[bar convertRect:desired toView:host];
        if (CGRectContainsRect(host.bounds,local) || !host.clipsToBounds) break;
        anchor=host; host=host.superview;
    }
    if (!host || !isWithin(host,bar) || anchor.superview!=host) return;
    CGRect frame=[bar convertRect:desired toView:host];
    if (!goodRect(frame)) return;
    UIVisualEffectView *glass=objc_getAssociatedObject(bar,&GlassKey);
    if (!glass) {
        glass=newGlass(GlassTag);
        objc_setAssociatedObject(bar,&GlassKey,glass,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    }
    if (glass.superview!=host) [host insertSubview:glass belowSubview:anchor];
    else if ([host.subviews indexOfObjectIdenticalTo:glass]>[host.subviews indexOfObjectIdenticalTo:anchor]) [host insertSubview:glass belowSubview:anchor];
    if (!CGRectEqualToRect(glass.frame,frame)) glass.frame=frame;
    CGFloat radius=MIN(frame.size.height,frame.size.width)*.5;
    if (fabs(glass.layer.cornerRadius-radius)>.25) applyRadiusConfig(glass,radius);
}
static void restoreBadge(UINavigationBar *bar) {
    WCGUnreadState *state=objc_getAssociatedObject(bar,&BadgeKey);
    if (!state) return;
    UIView *source=state.source;
    if (source && objc_getAssociatedObject(source,&BadgeSourceKey)==state) {
        if (source.layer.opacity<.02) source.layer.opacity=state.originalOpacity;
        objc_setAssociatedObject(source,&BadgeSourceKey,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    }
    [state.display removeFromSuperview];
    objc_setAssociatedObject(bar,&BadgeKey,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
}
static UILabel *findBadgeLabel(UINavigationBar *bar, UIView *title, NSArray<UIView *> *views) {
    UIView *left=bar.topItem.leftBarButtonItem.customView;
    CGFloat limit=CGRectGetMinX(bar.bounds)+CGRectGetWidth(bar.bounds)*.29;
    UILabel *best=nil; NSInteger score=-1;
    for (UIView *v in views) {
        if (![v isKindOfClass:UILabel.class]||!isNumericBadge((UILabel *)v)||isWithin(v,title)) continue;
        CGRect r=inBar(v,bar);
        if (!goodRect(r)||r.size.width>65||r.size.height>40||CGRectGetMidX(r)>limit||CGRectGetMidX(r)<-15) continue;
        NSInteger sc=isWithin(v,left)?25:0;
        for (UIView *p=v;p&&p!=bar;p=p.superview) if (named(p,@"Badge")||named(p,@"Unread")) {sc+=40;break;}
        if (sc==0 && (r.size.width>30||r.size.height>30)) continue;
        if (sc>score) {score=sc;best=(UILabel *)v;}
    }
    return best;
}
static UIView *badgeSource(UILabel *label, UINavigationBar *bar) {
    UIView *source=label;
    for (UIView *p=label.superview;p&&p!=bar;p=p.superview) {
        CGRect r=inBar(p,bar);
        if (!goodRect(r)||r.size.width>65||r.size.height>34||[p isKindOfClass:UIControl.class]) break;
        BOOL other=NO;
        for (UIView *v in p.subviews) if (v!=source && !v.hidden && ([v isKindOfClass:UILabel.class]||[v isKindOfClass:UIImageView.class]||[v isKindOfClass:UIControl.class])) {other=YES;break;}
        if (other) break;
        if (named(p,@"Badge")||named(p,@"Unread")||p.layer.cornerRadius>2) source=p; else break;
    }
    return source;
}
static UIView *backArrow(UINavigationBar *bar,UIView *title,UIView *source,NSArray<UIView *> *views) {
    UIView *left=bar.topItem.leftBarButtonItem.customView,*best=nil;
    CGFloat score=-CGFLOAT_MAX;
    for (UIView *v in views) {
        if (![v isKindOfClass:UIImageView.class]||isWithin(v,source)||isWithin(v,title)) continue;
        CGRect r=inBar(v,bar);
        if (!goodRect(r)||r.size.width<6||r.size.width>34||r.size.height<9||r.size.height>42||CGRectGetMidX(r)>CGRectGetWidth(bar.bounds)*.22) continue;
        CGFloat sc=-fabs(CGRectGetMidX(r)-CGRectGetMinX(bar.bounds)-23)-fabs(CGRectGetMidY(r)-CGRectGetMidY(bar.bounds));
        if (isWithin(v,left)) sc+=45;
        if (named(v,@"Back")||named(v.superview,@"Back")) sc+=45;
        if (sc>score) {score=sc;best=v;}
    }
    return best;
}
static void fixBadge(UINavigationBar *bar, UIView *title, NSArray<UIView *> *views) {
    UILabel *label=findBadgeLabel(bar,title,views);
    if (!label) {restoreBadge(bar);return;}
    UIView *source=badgeSource(label,bar);
    WCGUnreadState *state=objc_getAssociatedObject(bar,&BadgeKey);
    if (state && state.source!=source) {restoreBadge(bar);state=nil;}
    UIView *arrow=backArrow(bar,title,source,views);
    UIView *left=bar.topItem.leftBarButtonItem.customView;
    CGRect a=arrow?inBar(arrow,bar):(left?inBar(left,bar):CGRectNull);
    if (!goodRect(a)) {restoreBadge(bar);return;}
    CGFloat h=18.0;
    UIFont *font=[UIFont systemFontOfSize:12 weight:UIFontWeightSemibold];
    CGFloat w=MAX(h,ceil([label.text sizeWithAttributes:@{NSFontAttributeName:font}].width)+8);
    // Fixed anchor relative to the arrow, not the original badge's changing frame.
    CGFloat x=CGRectGetMaxX(a)+5, y=CGRectGetMidY(a)-h/2;
    CGFloat right=title?CGRectGetMinX(measuredTitle(title,bar))-6:CGRectGetWidth(bar.bounds)*.36;
    if (x+w>right) {restoreBadge(bar);return;}
    if (!state) {
        state=[WCGUnreadState new]; state.source=source; state.label=label; state.originalOpacity=source.layer.opacity;
        UILabel *display=[UILabel new]; display.tag=BadgeTag; display.userInteractionEnabled=NO;
        display.isAccessibilityElement=NO; display.accessibilityElementsHidden=YES;
        display.textAlignment=NSTextAlignmentCenter; display.font=font; display.clipsToBounds=YES;
        display.backgroundColor=UIColor.labelColor; display.textColor=UIColor.systemBackgroundColor;
        display.layer.cornerRadius=h/2; display.layer.cornerCurve=kCACornerCurveContinuous;
        state.display=display;
        objc_setAssociatedObject(bar,&BadgeKey,state,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
        objc_setAssociatedObject(source,&BadgeSourceKey,state,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
        [bar addSubview:display];
    }
    if (![state.display.text isEqualToString:label.text]) state.display.text=label.text;
    CGRect frame=CGRectMake(x,y,w,h);
    if (!CGRectEqualToRect(state.display.frame,frame)) state.display.frame=frame;
    if (bar.subviews.lastObject!=state.display) [bar bringSubviewToFront:state.display];
    // Original continues to receive count/size updates, but never move its frame.
    if (source.layer.opacity>.01) source.layer.opacity=0;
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
    if (fabs(glass.layer.cornerRadius-radius)>.25) applyRadiusConfig(glass, radius);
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
static void clearMainRootGlass(UIViewController *vc) {
    UIView *glass=objc_getAssociatedObject(vc,&MainRootGlassKey);
    [glass removeFromSuperview];
    objc_setAssociatedObject(vc,&MainRootGlassKey,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
}
static void updateMainRootGlass(UIViewController *vc) {
    if (!isMainPage(vc)||!vc.isViewLoaded||!vc.view.window||busy) return;
    UINavigationBar *bar=vc.navigationController.navigationBar;
    if (bar && objc_getAssociatedObject(bar,&GlassKey)) {clearMainRootGlass(vc);return;}
    UIView *root=vc.view;
    NSMutableArray *views=[NSMutableArray array];collect(root,root,views,0);
    NSArray *titles=@[@"wechat",@"chats",@"微信",@"contacts",@"通讯录",@"通訊錄",@"discover",@"发现",@"發現",@"me",@"我"];
    UILabel *best=nil; CGFloat score=-CGFLOAT_MAX;
    for (UIView *v in views) {
        if (![v isKindOfClass:UILabel.class]) continue;
        UILabel *l=(UILabel *)v;
        NSString *raw=l.text ?: l.attributedText.string ?: @"";
        NSString *word=[[[raw precomposedStringWithCompatibilityMapping] stringByTrimmingCharactersInSet:NSCharacterSet.whitespaceAndNewlineCharacterSet] lowercaseString];
        if (![titles containsObject:word]||l.font.pointSize<16) continue;
        CGRect r=inRoot(l,root);
        CGFloat maxY=MAX(85,root.safeAreaInsets.top+55);
        if (!goodRect(r)||r.size.height>55||CGRectGetMidY(r)<0||CGRectGetMidY(r)>maxY||fabs(CGRectGetMidX(r)-CGRectGetMidX(root.bounds))>CGRectGetWidth(root.bounds)*.18) continue;
        CGFloat sc=l.font.pointSize*2-fabs(CGRectGetMidX(r)-CGRectGetMidX(root.bounds));
        if (sc>score) {score=sc;best=l;}
    }
    if (!best||!best.superview) {clearMainRootGlass(vc);return;}
    if (hasGlass(best,0)||named(best.superview,@"GlassEffect")||named(best.superview,@"FauxGlass")) {clearMainRootGlass(vc);return;}
    CGRect tr=measuredTitle(best,root);
    CGFloat h=MAX(38,MIN(52,tr.size.height+14)),w=MAX(h,tr.size.width+30);
    CGRect desired=CGRectMake(CGRectGetMidX(tr)-w/2,CGRectGetMidY(tr)-h/2,w,h);
    if (!goodRect(desired)||!CGRectContainsRect(root.bounds,desired)) return;
    UIView *anchor=best,*host=best.superview;
    while (host&&host!=root) {
        if (!host.clipsToBounds||CGRectContainsRect(host.bounds,[root convertRect:desired toView:host])) break;
        anchor=host;host=host.superview;
    }
    if (!host||anchor.superview!=host) return;
    [CATransaction begin];[CATransaction setDisableActions:YES];
    busy=YES;
    @try {
        [UIView performWithoutAnimation:^{
            UIVisualEffectView *glass=objc_getAssociatedObject(vc,&MainRootGlassKey);
            if (!glass) {glass=newGlass(GlassTag);objc_setAssociatedObject(vc,&MainRootGlassKey,glass,OBJC_ASSOCIATION_RETAIN_NONATOMIC);}
            if (glass.superview!=host) [host insertSubview:glass belowSubview:anchor];
            CGRect frame=[root convertRect:desired toView:host];
            if (!CGRectEqualToRect(glass.frame,frame)) glass.frame=frame;
            if (fabs(glass.layer.cornerRadius-h/2)>.25) applyRadiusConfig(glass,h/2);
        }];
    } @finally {[CATransaction commit];busy=NO;}
}
static void apply(UINavigationBar *bar, UIViewController *vc) {
    if (!bar || busy || !NSThread.isMainThread) return;
    BOOL chat=isChat(vc), main=isMainPage(vc);
    if ((!chat&&!main) || bar.topItem!=vc.navigationItem) {removeGlass(bar);restoreBadge(bar);objc_setAssociatedObject(bar,&TitleOwnerKey,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);return;}
    if (bar.hidden||!bar.window||CGRectGetWidth(bar.bounds)<200) return;
    busy=YES;
    [CATransaction begin]; [CATransaction setDisableActions:YES];
    @try {
        [UIView performWithoutAnimation:^{
            // Store the navigation item, not the controller, to avoid retaining its view tree.
            if (objc_getAssociatedObject(bar,&TitleOwnerKey)!=vc.navigationItem) {
                removeGlass(bar);restoreBadge(bar);
                objc_setAssociatedObject(bar,&TitleOwnerKey,vc.navigationItem,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
            }
            NSMutableArray *views=[NSMutableArray array];collect(bar,bar,views,0);
            UIView *title=findTitle(bar,views);
            if (!title && main) title=fallbackMainTitle(vc,bar,views);
            if (chat) {fixBadge(bar,title,views);updatePinnedGlass(vc);} else restoreBadge(bar);
            updateGlass(bar,title,views);
            if (main && objc_getAssociatedObject(bar,&GlassKey)) clearMainRootGlass(vc);
        }];
    } @finally {[CATransaction commit];busy=NO;}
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
static void mainLayout(UIViewController *self, SEL cmd) {
    NSValue *value=nil;
    for (Class c=self.class;c&&!value;c=class_getSuperclass(c)) value=mainLayoutIMPs[NSStringFromClass(c)];
    if (!value) return;
    void (*original)(UIViewController *,SEL)=(void (*)(UIViewController *,SEL))[value pointerValue];
    if (original) original(self,cmd);
    if (!isMainPage(self)) return;
    UINavigationController *nav=self.navigationController;
    if (nav.topViewController==self) apply(nav.navigationBar,self);
    updateMainRootGlass(self);
}
static void setup(void) {
    install(UINavigationBar.class,@selector(layoutSubviews),(IMP)barLayout,(IMP *)&originalBarLayout);
    install(NSClassFromString(@"BaseMsgContentViewController"),@selector(viewDidLayoutSubviews),(IMP)chatLayout,(IMP *)&originalChatLayout);
    if (!mainLayoutIMPs) mainLayoutIMPs=[NSMutableDictionary new];
    NSString *home=NSClassFromString(@"NewMainFrameViewController")?@"NewMainFrameViewController":@"MainFrameViewController";
    for (NSString *name in @[home,@"ContactsViewController",@"FindFriendEntryViewController",@"MoreViewController"]) {
        if (mainLayoutIMPs[name]) continue;
        IMP original=NULL;
        if (install(NSClassFromString(name),@selector(viewDidLayoutSubviews),(IMP)mainLayout,&original)) mainLayoutIMPs[name]=[NSValue valueWithPointer:(const void *)original];
    }
}
__attribute__((constructor)) static void start(void) {
    @autoreleasepool {
        if (![NSBundle.mainBundle.bundleIdentifier isEqualToString:@"com.tencent.xin"]) return;
        dispatch_async(dispatch_get_main_queue(),^{ setup(); });
        [NSNotificationCenter.defaultCenter addObserverForName:UIApplicationDidFinishLaunchingNotification object:nil queue:NSOperationQueue.mainQueue usingBlock:^(__unused NSNotification *n){ setup(); }];
    }
}
