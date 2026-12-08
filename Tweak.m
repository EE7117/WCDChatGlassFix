#import <UIKit/UIKit.h>
#import <QuartzCore/QuartzCore.h>
#import <objc/runtime.h>
#import <objc/message.h>
#import <math.h>
#import <string.h>
#import <stdlib.h>

// WCDChatGlassFix 0.5.23: independent, visual-only companion to WCDuoStyle.
// No messages, accounts, network calls or storage are modified.
// Set to 1 for local class/frame logging (never logs title or unread text).
#ifndef WCG_DEBUG
#define WCG_DEBUG 0
#endif
static const NSInteger GlassTag = 0x57434746;
static const NSInteger PinnedGlassTag = 0x57434750;
static char GlassKey;
static char BadgeKey, TitleOwnerKey, MainRootGlassKey, SuppressKey, TitleSourcesKey, RootSourcesKey;
static const NSInteger BadgeTag = 0x57434742;
static void (*originalOpacity)(CALayer *,SEL,float);
static void (*originalAnimation)(CALayer *,SEL,CAAnimation *,NSString *);
static void (*originalWillAppear)(UIViewController *,SEL,BOOL);
static void (*originalWillDisappear)(UIViewController *,SEL,BOOL);
static void (*originalDidAppear)(UIViewController *,SEL,BOOL);
static void (*originalBackItemLayout)(UIView *,SEL);
static char BadgeDepartureKey, BadgeEntryKey;
static char SideGateOpacityKey, SideGateHiddenKey;
// 0.5.23: empty chat owns its visual pair on the page, never a private backing layer.
static char EmptyPageStateKey, EmptyChatLeavingKey, EmptyPageFailedKey;
static NSUInteger emptyPageMounts,emptyPageReleases,emptyPageMisses,emptyPageBypasses,emptyPageGeometryUpdates,emptyPagePublicHides,steadyMergedYields,steadyDeferredRuns,plusReturnReady,plusReturnDeferred,plusReturnTimeouts;
static void (*originalChatDidDisappear513)(UIViewController *,SEL,BOOL);
static char EmptyEntryStart515Key;
static char PlusReturnOwner519Key, PlusReturnYielded519Key;
static char PlusLiveItem520Key, ChatPushEntry522Key;
static char PlusCompactLease522Key;
static NSUInteger plusCompactOwn522,plusCompactRelease522,plusCommitWait522,shortEntryDirect522;
static NSUInteger shortBadgeMount523,shortBadgeRefresh523,plusCompactCommits523,plusCompactWait523;
static BOOL emptyBackgroundAPI513(UIBarButtonItem *item);
static BOOL emptyBackgroundGet513(UIBarButtonItem *item);
static void emptyBackgroundSet513(UIBarButtonItem *item,BOOL value);
static NSUInteger shortEarlyProofs520,shortEarlyMounts520,plusLivePrimes520,plusHostCommits520,plusNativeGraceKeeps520;
static NSUInteger shortPairMounts519,shortBackingChecks519,plusOwnerYields519,plusBackupHeld519,plusModelGrace519;
static NSUInteger emptyEarlyMounts515,emptyEntryPrimes515,plusUnsettled515,plusReuse515;
static CFTimeInterval emptyLastMountMs515;
static NSUInteger emptyHoldStarts516,emptyHoldTitleMoves516,emptyHoldCancels516,emptyHoldFinishes516,plusPromotions516,plusAlignedWaits516;
static char EmptyReturnFence517Key;
static NSUInteger emptyFinishWaits517,emptyFinishTimeouts517,emptyPushQueued517,emptyPushReplayed517,emptyPushDropped517,plusStableNative517,plusEarlyBlocked517;

// 0.4.28: home title follows its actual native title host; right entry guard is
// independent of the existing outgoing shared-platter gate.
static char HomeTitleLinkKey, HomeTitleOffsetKey, HomeScrollGlassKey, HomeScrollSourcesKey, HomeScrollSnapshotKey;
static char RightEntryKey, RightEntryPlateKey, RightEntryLayerKey;
static NSUInteger homeTitleHostMounts,homeScrollMounts,homeTitleOpacitySyncs;
static NSUInteger rightEntryStarts,rightEntryHits,rightEntryClamps,rightEntryAnimDrops,rightEntryEnds;
static CGFloat rightEntryPeakWidth,rightEntryPeakHeight;
static void rightEntryApply(UINavigationBar *bar);
static void (*originalMFTitleLayout)(UIView *,SEL);
static void (*originalMFTitleWindow)(UIView *,SEL);
static void (*originalRightPlateFrame)(UIView *,SEL,CGRect);
static Class rightPlateFrameClass;
@interface WCGRightEntry : NSObject
@property(nonatomic,weak) UINavigationBar *bar;
@property(nonatomic,weak) UINavigationItem *item;
@property(nonatomic,weak) UIView *plate;
@property(nonatomic) CGSize size;
@property(nonatomic) CFTimeInterval deadline;
@end
@implementation WCGRightEntry
@end
static BOOL rightEntryLive(WCGRightEntry *e){return e&&e.item&&e.bar&&CACurrentMediaTime()<=e.deadline&&objc_getAssociatedObject(e.bar,&RightEntryKey)==e;}
static BOOL rightEntryOwnsPlate(WCGRightEntry *e){
    if(!rightEntryLive(e)||!e.plate||e.bar.topItem!=e.item||!e.plate.window)return NO;
    UIView *right=e.item.rightBarButtonItem.customView;
    if(!right)for(UIBarButtonItem *b in e.item.rightBarButtonItems)if(b.customView){right=b.customView;break;}
    return right&&[right isDescendantOfView:e.plate];
}
static void rightEntryRecord(CGRect frame){
    if(!isfinite(frame.size.width)||!isfinite(frame.size.height))return;
    rightEntryPeakWidth=MAX(rightEntryPeakWidth,frame.size.width);rightEntryPeakHeight=MAX(rightEntryPeakHeight,frame.size.height);
}
static BOOL rightSizeAnimation(CAAnimation *a){
    if(![a isKindOfClass:CAPropertyAnimation.class])return NO;
    NSString *p=((CAPropertyAnimation *)a).keyPath;
    return [p isEqualToString:@"bounds"]||[p hasPrefix:@"bounds.size"]||[p isEqualToString:@"transform"]||[p hasPrefix:@"transform.scale"];
}
static UIView *homeLinkedGlass(CALayer *layer){
    UIView *glass=[(NSHashTable *)objc_getAssociatedObject(layer,&HomeTitleLinkKey) anyObject];
    id delegate=layer.delegate;
    // A parked/cached home capsule must not follow an old native label.
    if(!glass||!glass.superview||![delegate isKindOfClass:UIView.class]||![(UIView *)delegate isDescendantOfView:glass.superview])return nil;
    if(![NSStringFromClass(glass.superview.class) isEqualToString:@"MFTitleView"])return nil;
    return glass;
}
static void (*originalBackItemWindow)(UIView *,SEL);
static void (*originalPushChat)(UINavigationController *,SEL,UIViewController *,BOOL);
static NSUInteger badgeEntryArms,badgeEntrySuppressions,badgeEntryMounts,badgeEntryFallbacks,badgeEntryWindowHits,badgeEntryPushHits;
static __thread BOOL badgeEntryPriming;
static void badgeEntryPrime(UINavigationBar *bar);
static void badgeEntryAdopt(UINavigationBar *bar);
static char NativeNumberBadgeKey;
static void (*originalNumberWillMove)(UIView *,SEL,UIView *);
static void (*originalNumberDidMove)(UIView *,SEL);
static void (*originalNumberWindow)(UIView *,SEL);
static void (*originalNumberLayout)(UIView *,SEL);
static NSUInteger badgeNumberHookCount,badgeNumberMoveHits,badgeNumberLayoutHits,badgeNumberSuppressHits;
static __thread BOOL badgeNumberBusy;
static NSUInteger badgeNativeHostMounts,badgeNativeHostChanges,badgeNativeHostMisses,badgeNativeArrowMisses;

static NSUInteger badgeLayoutHits,badgeDepartures,badgeDeferredRestores,badgeTransitionEnds;
static __thread BOOL badgeBusy;
static UINavigationController *navForBar(UINavigationBar *bar);
static NSObject *badgeArmDeparture(UIViewController *vc);
static void badgeFinishDeparture(UINavigationBar *bar,NSObject *token,UIViewController *vc);
@class WCGGlassSurface;
@interface WCGUnreadState : NSObject
@property(nonatomic, weak) UILabel *label;
@property(nonatomic, weak) UIView *sourceView;
// BadgeTag owns content only; the native UIKit platter remains untouched.
@property(nonatomic, strong) UIView *glass;
@property(nonatomic, weak) UIView *nativeHost;
@property(nonatomic, weak) UIView *nativeArrow;
@property(nonatomic, strong) UIImageView *display;
@property(nonatomic, copy) NSString *displayCount;
@property(nonatomic) CGSize displaySize;
@property(nonatomic, strong) UIImageView *arrow;
@property(nonatomic, strong) NSMutableArray<UIView *> *sources;
@property(nonatomic) CFTimeInterval missingSince;
@property(nonatomic,weak) UINavigationItem *owner;
@property(nonatomic) CGRect anchor;
@property(nonatomic) CGFloat barWidth;
@end
@implementation WCGUnreadState
@end
@interface WCGBadgeEntry : NSObject
@property(nonatomic,weak) UINavigationItem *owner;
@property(nonatomic,strong) NSMutableArray<UIView *> *sources;
@property(nonatomic) CFTimeInterval deadline;
@property(nonatomic) BOOL mounted;
@end
@implementation WCGBadgeEntry
@end
// Only layers explicitly selected by this tweak are suppressed. The source
// views remain in their original hierarchy and keep their hit testing/actions.
static void layerOpacity(CALayer *layer, SEL cmd, float value) {
    if (objc_getAssociatedObject(layer,&SideGateOpacityKey)) {
        objc_setAssociatedObject(layer,&SideGateOpacityKey,@(value),OBJC_ASSOCIATION_RETAIN_NONATOMIC);
        originalOpacity(layer,cmd,0);
    } else if (objc_getAssociatedObject(layer,&SuppressKey)) {
        objc_setAssociatedObject(layer,&SuppressKey,@(value),OBJC_ASSOCIATION_RETAIN_NONATOMIC);
        UIView *glass=homeLinkedGlass(layer);
        if(glass&&fabs(glass.layer.opacity-value)>.001){originalOpacity(glass.layer,cmd,value);homeTitleOpacitySyncs++;}
        originalOpacity(layer,cmd,0);
    } else originalOpacity(layer,cmd,value);
}
static void layerAnimation(CALayer *layer, SEL cmd, CAAnimation *animation, NSString *key) {
    WCGRightEntry *entry=objc_getAssociatedObject(layer,&RightEntryLayerKey);
    if(entry&&rightEntryOwnsPlate(entry)&&rightSizeAnimation(animation)){rightEntryAnimDrops++;return;}
    if (objc_getAssociatedObject(layer,&SuppressKey)) {
        // Native number badge is an independent, visual-only view. Its whole
        // layer is hidden while owned, so even grouped/keyframe animations
        // must not resurrect it in UIKit's presentation tree.
        if(objc_getAssociatedObject(layer,&NativeNumberBadgeKey))return;
        if([animation isKindOfClass:CAPropertyAnimation.class] && [((CAPropertyAnimation *)animation).keyPath isEqualToString:@"opacity"]){
            UIView *glass=homeLinkedGlass(layer);
            if(glass)originalAnimation(glass.layer,cmd,animation,key);
            return;
        }
    }
    originalAnimation(layer,cmd,animation,key);
}
static void suppress(UIView *view, NSMutableArray<UIView *> *sources) {
    if (!view || !sources) return;
    if ([sources containsObject:view]) {if(view.layer.opacity!=0 && originalOpacity) originalOpacity(view.layer,@selector(setOpacity:),0);return;}
    CALayer *layer=view.layer;
    if (!objc_getAssociatedObject(layer,&SuppressKey)) objc_setAssociatedObject(layer,&SuppressKey,@(layer.opacity),OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    [sources addObject:view];
    [layer removeAnimationForKey:@"opacity"];
    if (originalOpacity) originalOpacity(layer,@selector(setOpacity:),0); else layer.opacity=0;
}
static void unsuppress(UIView *view) {
    CALayer *layer=view.layer; NSNumber *saved=objc_getAssociatedObject(layer,&SuppressKey);
    if (!saved) return;
    objc_setAssociatedObject(layer,&SuppressKey,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    objc_setAssociatedObject(layer,&HomeTitleLinkKey,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    objc_setAssociatedObject(layer,&NativeNumberBadgeKey,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    layer.opacity=saved.floatValue;
}
static void restoreSources(NSArray<UIView *> *sources) {for (UIView *v in sources) unsuppress(v);}
static void reconcileSources(NSMutableArray<UIView *> *old, NSArray<UIView *> *desired) {
    for (UIView *v in [old copy]) if (![desired containsObject:v]) {unsuppress(v);[old removeObject:v];}
    for (UIView *v in desired) suppress(v,old);
}
static NSUInteger foldVisits,foldTitleMounts,foldBackMounts,foldBackMisses,foldBadgeMoves;
static NSUInteger homeSearchHits,foldDeepHits,foldArrowFallbacks;
static NSUInteger homeTablesSeen,homeSearchBarsSeen,homeSearchPlatesSeen,homeSearchMountFails,foldNativeKeeps;
static NSUInteger homeSearchTranslucentHits,foldSteadyMounts,foldSteadyReleases,foldSteadyMisses;
static NSUInteger cardScans[6],cardMounted[6],cardNative[6],cardSystem[6],cardRestoreCount[6];
static void cardSchedule(UIViewController *vc);
static NSUInteger homeSearchReuses,homeSearchRepaints,homePlusMounts,homePlusNativeKeeps;
static void cardPendingTick(UIViewController *vc);
static void cardInstallHooks(void);
static void foldClear(UINavigationBar *bar);
static char PinnedKey;
static char PinnedSourcesKey;
static __thread BOOL busy;
// A separate visual lifetime, independent of whether unread badges exist.
static char ChatVisualHoldBarKey, ChatVisualHoldVCKey;
static char SideRetiredKey, SideWarmKey;
static NSUInteger sideMounts,sideFallbacks,sideRootGates,sideNodeGates,sideReasserts,sideReleases;
static NSUInteger foldReturnCaches,foldReturnPrepares,foldReturnHandoffs,foldReturnBackMounts,foldReturnFallbacks;
static NSUInteger sideActiveCount(UINavigationBar *bar);
static char TitleStableRectKey, MainTitleCacheKey;
static __thread BOOL visualFinishing;
// 0.5.23: layout is an observer, never a transition owner. Prevent
// reentrant patch work if our own view changes synchronously trigger layout.
static __thread BOOL visualBarLayout518;
static NSUInteger visualNestedLayouts518, visualRegisterRetries518;
static NSUInteger visualPageTitleMoves,visualHomeCacheHits,visualHomeHandoffs,visualTitleRetains;
static void visualHoldUpdate(UINavigationBar *bar);
static NSUInteger visualHoldStarts,visualHoldFinishes,visualHoldCancels,visualHoldSkips,visualHoldCoordinatorHits;
static NSUInteger visualHoldOffscreenRecoveries;
static BOOL visualHoldForChat(UIViewController *vc);
static BOOL visualHoldForBar(UINavigationBar *bar);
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
// 0=not a main tab, 1=WeChat, 2=Contacts, 3=Discover, 4=Me (excluded).
static NSInteger mainPageKind(UIViewController *vc) {
    if (!vc || isChat(vc)) return 0;
    UINavigationController *nav=vc.navigationController;
    if (nav && nav.viewControllers.firstObject!=vc) return 0;
    NSArray *names=@[@"MainFrameViewController",@"ContactsViewController",@"FindFriendEntryViewController",@"MoreViewController"];
    for (NSUInteger i=0;i<names.count;i++) {
        Class c=NSClassFromString(names[i]);
        if ((c&&[vc isKindOfClass:c])||named(vc,names[i])) return i+1;
    }
    UITabBarController *tab=vc.tabBarController;
    if (tab && tab.viewControllers.count==4 && nav && tab.selectedViewController==nav && nav.viewControllers.firstObject==vc) return (NSInteger)tab.selectedIndex+1;
    return 0;
}
static BOOL isMainPage(UIViewController *vc) {NSInteger k=mainPageKind(vc);return k>=1&&k<=3;}
static BOOL visible(UIView *v, UIView *root) {
    for (UIView *p = v; p; p = p.superview) {
        if (p.hidden || (p.alpha < 0.02 && !objc_getAssociatedObject(p.layer, &SuppressKey)) || p.tag == GlassTag || p.tag == PinnedGlassTag || p.tag == BadgeTag) return NO;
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
    if (!s.length || s.length > 8 || [s isEqualToString:@"0"] || [s isEqualToString:@"(0)"] || [s isEqualToString:@"（0）"]) return NO;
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
    restoreSources(objc_getAssociatedObject(bar,&TitleSourcesKey));
    objc_setAssociatedObject(bar,&TitleSourcesKey,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    objc_setAssociatedObject(bar,&GlassKey,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
}
// Render with WeChat's own factory (native iOS) or the original WCDuoStyle
// instance. The wrapper has no visual treatment; it only hosts the original
// glass and foreground views. No duplicate WCDFauxGlassView class is defined.
// API references: WCDuoStyle (5hux1n / Junhong), MIT, Tweak.m.
static BOOL wcgArg(Method method, unsigned index, const char *types) {
    char buf[128]={0}; method_getArgumentType(method,index,buf,sizeof(buf));
    return buf[0] && strchr(types,buf[0])!=NULL;
}
static BOOL wcgReturnsObject(Method method) {
    if(!method)return NO; char buf[32]={0}; method_getReturnType(method,buf,sizeof(buf)); return buf[0]=='@';
}
static BOOL wcgRadiusSetter(id object) {
    Method m=class_getInstanceMethod(object_getClass(object),NSSelectorFromString(@"setGlassCornerRadius:"));
    if(!m||method_getNumberOfArguments(m)!=3)return NO;
    char a[32]={0},r[32]={0};method_getArgumentType(m,2,a,sizeof(a));method_getReturnType(m,r,sizeof(r));
    return !strcmp(a,@encode(CGFloat))&&!strcmp(r,@encode(void));
}
static UIView *wcgOriginalSurface(CGRect frame,CGFloat radius) {
    Class cls=NSClassFromString(@"WCDFauxGlassView");
    if(!cls||![cls isSubclassOfClass:UIView.class])return nil;
    @try {
        UIView *v=[[cls alloc] initWithFrame:frame];
        if(!v||!wcgRadiusSetter(v))return nil;
        ((void(*)(id,SEL,CGFloat))objc_msgSend)(v,NSSelectorFromString(@"setGlassCornerRadius:"),radius);
        v.userInteractionEnabled=NO;[v setNeedsLayout];return v;
    } @catch(__unused NSException *e){return nil;}
}
static UIView *wcgNativeSurface(CGRect frame,CGFloat radius) {
    if(NSProcessInfo.processInfo.operatingSystemVersion.majorVersion<26)return nil;
    // Use the exact stock capsule attachment used by WCDMountSearchBackGlass
    // when the requested radius describes a full capsule.
    if(fabs(radius-MIN(frame.size.width,frame.size.height)*.5)<=.5){
        SEL attach=NSSelectorFromString(@"attachCapsuleGlassBackgroundToEntryView:");
        Method am=class_getClassMethod(UIView.class,attach);
        if(wcgReturnsObject(am)&&method_getNumberOfArguments(am)==3&&wcgArg(am,2,"@")){
            @try {
                UIView *holder=[[UIView alloc] initWithFrame:frame];holder.backgroundColor=UIColor.clearColor;holder.userInteractionEnabled=NO;
                UIView *entry=[[UIView alloc] initWithFrame:holder.bounds];entry.backgroundColor=UIColor.clearColor;entry.userInteractionEnabled=NO;
                entry.autoresizingMask=UIViewAutoresizingFlexibleWidth|UIViewAutoresizingFlexibleHeight;[holder addSubview:entry];
                id plate=((id(*)(id,SEL,UIView *))objc_msgSend)(UIView.class,attach,entry);
                if([plate isKindOfClass:UIView.class]&&[(UIView *)plate isDescendantOfView:holder]&&hasGlass(holder,0))return holder;
            }@catch(__unused NSException *e){}
        }
    }
    SEL sel=NSSelectorFromString(@"glassEffectViewWithContentView:style:cornerRadius:tintColor:interactive:");
    Method m=class_getClassMethod(UIView.class,sel);
    if(!wcgReturnsObject(m)||method_getNumberOfArguments(m)!=7||!wcgArg(m,2,"@")||!wcgArg(m,3,"qQ")||!wcgArg(m,4,"d")||!wcgArg(m,5,"@")||!wcgArg(m,6,"Bc"))return nil;
    @try {
        UIView *entry=[[UIView alloc] initWithFrame:frame];entry.backgroundColor=UIColor.clearColor;entry.userInteractionEnabled=NO;
        id result=((id(*)(id,SEL,UIView *,NSUInteger,CGFloat,UIColor *,BOOL))objc_msgSend)(UIView.class,sel,entry,0,radius,nil,NO);
        if(![result isKindOfClass:UIView.class])return nil;
        UIView *v=(UIView *)result;
        // A factory may just return the input on unsupported builds. Only keep
        // a result that actually contains a glass/effect surface.
        if(!hasGlass(v,0))return nil;
        v.frame=frame;v.userInteractionEnabled=NO;return v;
    } @catch(__unused NSException *e){return nil;}
}
@interface WCGGlassSurface : UIView
@property(nonatomic,strong) UIView *contentView;
@property(nonatomic,strong) UIView *backend;
@property(nonatomic) CGFloat appliedRadius;
@property(nonatomic) BOOL fromOriginalClass;
- (BOOL)configureRadius:(CGFloat)radius;
@end
@implementation WCGGlassSurface
- (instancetype)initWithFrame:(CGRect)frame {
    if((self=[super initWithFrame:frame])){
        self.backgroundColor=UIColor.clearColor;self.userInteractionEnabled=NO;self.accessibilityElementsHidden=YES;self.clipsToBounds=NO;
        _contentView=[[UIView alloc] initWithFrame:self.bounds];_contentView.backgroundColor=UIColor.clearColor;_contentView.userInteractionEnabled=NO;
        _contentView.autoresizingMask=UIViewAutoresizingFlexibleWidth|UIViewAutoresizingFlexibleHeight;[self addSubview:_contentView];
    }return self;
}
- (BOOL)configureRadius:(CGFloat)radius {
    if(self.backend&&fabs(self.appliedRadius-radius)<=.25)return YES;
    if(self.backend&&self.fromOriginalClass&&wcgRadiusSetter(self.backend)){
        @try {((void(*)(id,SEL,CGFloat))objc_msgSend)(self.backend,NSSelectorFromString(@"setGlassCornerRadius:"),radius);[self.backend setNeedsLayout];self.appliedRadius=radius;return YES;}@catch(__unused NSException *e){}
    }
    UIView *replacement=wcgNativeSurface(self.bounds,radius);BOOL original=NO;
    if(!replacement){replacement=wcgOriginalSurface(self.bounds,radius);original=YES;}
    if(!replacement)return NO;
    replacement.frame=self.bounds;replacement.autoresizingMask=UIViewAutoresizingFlexibleWidth|UIViewAutoresizingFlexibleHeight;
    [self insertSubview:replacement atIndex:0];[self.backend removeFromSuperview];self.backend=replacement;self.fromOriginalClass=original;self.appliedRadius=radius;
    [self setNeedsLayout];
#if WCG_DEBUG
    NSLog(@"[WCDChatGlassFix] glass backend %@",NSStringFromClass(replacement.class));
#endif
    return YES;
}
- (void)layoutSubviews {
    [super layoutSubviews];if(self.backend&&!CGRectEqualToRect(self.backend.frame,self.bounds))self.backend.frame=self.bounds;
    if(!CGRectEqualToRect(self.contentView.frame,self.bounds))self.contentView.frame=self.bounds;
}
@end
static WCGGlassSurface *newGlass(NSInteger tag,CGRect frame,CGFloat radius) {
    WCGGlassSurface *v=[[WCGGlassSurface alloc] initWithFrame:frame];v.tag=tag;
    return [v configureRadius:radius]?v:nil;
}
static WCGGlassSurface *newSharedGlass(NSInteger tag, CGRect frame, CGFloat radius) {
    WCGGlassSurface *v=[[WCGGlassSurface alloc] initWithFrame:frame]; v.tag=tag;
    UIView *backend=wcgOriginalSurface(v.bounds,radius);
    if(!backend) return newGlass(tag,frame,radius);
    backend.frame=v.bounds; backend.autoresizingMask=UIViewAutoresizingFlexibleWidth|UIViewAutoresizingFlexibleHeight;
    [v insertSubview:backend atIndex:0]; v.backend=backend; v.fromOriginalClass=YES; v.appliedRadius=radius;
    return v;
}
static void applyRadiusConfig(WCGGlassSurface *glass,CGFloat radius) {
    [glass configureRadius:radius];
}
// Main title matching is strict: no empty title or profile page placeholder.
static NSString *labelText(UILabel *l) {return l.attributedText.length?l.attributedText.string:(l.text?:@"");}
static NSString *normalized(NSString *raw) {return [[[raw precomposedStringWithCompatibilityMapping] stringByTrimmingCharactersInSet:NSCharacterSet.whitespaceAndNewlineCharacterSet] lowercaseString];}
static BOOL matchesMain(UILabel *l, NSInteger kind) {
    NSString *t=normalized(labelText(l));
    NSArray *sets=@[@[@"wechat",@"chats",@"微信"],@[@"contacts",@"通讯录",@"通訊錄"],@[@"discover",@"发现",@"發現"]];
    return kind>=1&&kind<=3&&[sets[kind-1] containsObject:t];
}
static NSArray<UILabel *> *titleLabels(UIView *title, UIView *root) {
    if (!title) return @[];
    NSMutableArray<UIView *> *views=[NSMutableArray array];collect(title,title,views,0);
    NSMutableArray<UILabel *> *labels=[NSMutableArray array];
    for (UIView *v in views) if ([v isKindOfClass:UILabel.class] && normalized(labelText((UILabel *)v)).length && goodRect(inRoot(v,root))) [labels addObject:(UILabel *)v];
    [labels sortUsingComparator:^NSComparisonResult(UILabel *a,UILabel *b){CGFloat ay=CGRectGetMidY(inRoot(a,root)),by=CGRectGetMidY(inRoot(b,root));if(fabs(ay-by)<3){ay=CGRectGetMidX(inRoot(a,root));by=CGRectGetMidX(inRoot(b,root));}return ay<by?NSOrderedAscending:ay>by?NSOrderedDescending:NSOrderedSame;}];
    return labels;
}
static UILabel *mainTitleLabel(UIViewController *vc,UIView *root,NSArray<UIView *> *views,CGFloat rowY) {
    UILabel *best=nil;CGFloat score=-CGFLOAT_MAX;NSInteger kind=mainPageKind(vc);
    for (UIView *v in views) {
        if (![v isKindOfClass:UILabel.class]) continue;
        UILabel *l=(UILabel *)v; if(!matchesMain(l,kind)||l.font.pointSize<15)continue;
        CGRect r=inRoot(l,root);if(!goodRect(r)||r.size.height>64||fabs(CGRectGetMidY(r)-rowY)>30||fabs(CGRectGetMidX(r)-CGRectGetMidX(root.bounds))>CGRectGetWidth(root.bounds)*.22)continue;
        CGFloat q=l.font.pointSize*2-fabs(CGRectGetMidY(r)-rowY)*2-fabs(CGRectGetMidX(r)-CGRectGetMidX(root.bounds));
        if(q>score){score=q;best=l;}
    }
    return best;
}
static BOOL originalGlass(UIView *v) {return named(v,@"WCDFauxGlassView")||named(v,@"WCGlassEffectView")||([v isKindOfClass:UIVisualEffectView.class]&&named(((UIVisualEffectView *)v).effect,@"Glass"));}
static void keepAboveOriginal(UIView *host,UIView *overlay) {
    NSUInteger pos=[host.subviews indexOfObjectIdenticalTo:overlay];if(pos==NSNotFound)return;
    for(NSUInteger i=pos+1;i<host.subviews.count;i++){UIView *v=host.subviews[i];if(v.tag!=GlassTag&&v.tag!=BadgeTag&&v.tag!=PinnedGlassTag){[host bringSubviewToFront:overlay];break;}}
}
// A right-hand original capsule is the reference for the whole navigation row.
// Discover has no right button, so reuse the offset measured on WeChat/Contacts.
static CGFloat referenceOffset=0;
static CGFloat rowCenter(UINavigationBar *bar,NSArray<UIView *> *views,BOOL main) {
    CGFloat y=CGRectGetMidY(bar.bounds),bestWidth=0; CGRect best=CGRectNull;
    for(UIView *v in views){if(!originalGlass(v))continue;CGRect r=inBar(v,bar);if(!goodRect(r)||r.size.height<25||r.size.height>56||r.size.width<25||r.size.width>150||CGRectGetMidX(r)<CGRectGetWidth(bar.bounds)*.72||fabs(CGRectGetMidY(r)-y)>15)continue;if(r.size.width>bestWidth){bestWidth=r.size.width;best=r;}}
    if(!CGRectIsNull(best)){CGFloat result=CGRectGetMidY(best);if(main)referenceOffset=result-y;return result;}
    return y+(main?referenceOffset:0);
}
static CGSize textSize(UILabel *l) {
    NSString *text=labelText(l); if(!text.length)return CGSizeZero;
    NSAttributedString *a=l.attributedText.length?l.attributedText:[[NSAttributedString alloc]initWithString:text attributes:@{NSFontAttributeName:l.font?:[UIFont systemFontOfSize:17]}];
    CGRect r=[a boundingRectWithSize:CGSizeMake(2000,200) options:NSStringDrawingUsesLineFragmentOrigin|NSStringDrawingUsesFontLeading context:nil];
    return CGSizeMake(ceil(r.size.width),ceil(MAX(r.size.height,l.font.lineHeight)));
}
static void copyTitle(UILabel *dest,UILabel *src) {
    dest.font=src.font;dest.textColor=src.textColor;dest.textAlignment=NSTextAlignmentCenter;
    dest.numberOfLines=1;dest.lineBreakMode=NSLineBreakByTruncatingTail;dest.adjustsFontSizeToFitWidth=NO;
    if(src.attributedText.length){NSMutableAttributedString *a=[src.attributedText mutableCopy];NSRange all=NSMakeRange(0,a.length);[src.attributedText enumerateAttribute:NSParagraphStyleAttributeName inRange:all options:0 usingBlock:^(id value,NSRange r,BOOL *stop){NSMutableParagraphStyle *ps=value?[value mutableCopy]:[NSMutableParagraphStyle new];ps.alignment=NSTextAlignmentCenter;ps.lineBreakMode=NSLineBreakByTruncatingTail;[a addAttribute:NSParagraphStyleAttributeName value:ps range:r];}];if(![dest.attributedText isEqualToAttributedString:a])dest.attributedText=a;}
    else if(![dest.text isEqualToString:src.text]||dest.attributedText.length)dest.text=src.text;
}
// Independent display labels are centered in the glass, not in the original
// navigation wrapper. The real title remains in place for taps/accessibility.
static BOOL renderTitle(UIView *root,id owner,const void *glassKey,const void *sourceKey,NSArray<UILabel *> *labels,CGFloat x,CGFloat y,CGFloat maxWidth,BOOL main) {
    if(!labels.count||maxWidth<30)return NO;
    // Two inline labels (name + count) share a row; separate rows stay separate.
    NSMutableArray<NSMutableArray<UILabel *> *> *rows=[NSMutableArray array];
    CGFloat lastY=-CGFLOAT_MAX;
    for(UILabel *l in labels){CGFloat ly=CGRectGetMidY(inRoot(l,root));if(!rows.count||fabs(ly-lastY)>8){[rows addObject:[NSMutableArray array]];lastY=ly;}[rows.lastObject addObject:l];}
    if(rows.count>2)return NO;
    CGFloat widest=0,totalH=0;NSMutableArray<NSNumber *> *widths=[NSMutableArray array],*heights=[NSMutableArray array];
    for(NSArray<UILabel *> *row in rows){CGFloat rw=0,rh=0;for(UILabel *l in row){CGSize z=textSize(l);rw+=z.width+(rw>0?4:0);rh=MAX(rh,z.height);}widest=MAX(widest,rw);totalH+=rh;[widths addObject:@(rw)];[heights addObject:@(rh)];}
    if(widest<1||totalH<1)return NO;
    CGFloat h=rows.count==1?38:MIN(52,MAX(44,totalH+8)),w=MIN(maxWidth,MAX(h,widest+28));
    if(w<30)return NO;
    CGRect rect=CGRectMake(x-w/2,y-h/2,w,h);
    if(!goodRect(rect))return NO;
    WCGGlassSurface *glass=objc_getAssociatedObject(owner,glassKey);
    if(!glass){glass=newGlass(GlassTag,rect,h/2);if(!glass)return NO;objc_setAssociatedObject(owner,glassKey,glass,OBJC_ASSOCIATION_RETAIN_NONATOMIC);}
    if(glass.superview!=root)[root addSubview:glass];
    keepAboveOriginal(root,glass);
    if(!CGRectEqualToRect(glass.frame,rect))glass.frame=rect;
    if(fabs(glass.appliedRadius-h/2)>.25)applyRadiusConfig(glass,h/2);
    NSMutableArray<UILabel *> *copies=[NSMutableArray array];for(UIView *v in glass.contentView.subviews)if([v isKindOfClass:UILabel.class])[copies addObject:(UILabel *)v];
    while(copies.count<labels.count){UILabel *l=[UILabel new];l.userInteractionEnabled=NO;l.isAccessibilityElement=NO;[glass.contentView addSubview:l];[copies addObject:l];}
    while(copies.count>labels.count){[copies.lastObject removeFromSuperview];[copies removeLastObject];}
    NSUInteger idx=0;CGFloat cy=(h-totalH)/2;
    for(NSUInteger r=0;r<rows.count;r++){
        NSArray<UILabel *> *row=rows[r];CGFloat rh=heights[r].doubleValue, rw=widths[r].doubleValue;CGFloat usable=row.count==1?w-12:MIN(w-12,rw+2*row.count),cx=(w-usable)/2;
        for(UILabel *src in row){UILabel *dest=copies[idx++];copyTitle(dest,src);CGFloat natural=textSize(src).width;CGFloat lw=row.count==1?usable:MAX(1,(usable-4*(row.count-1))*natural/MAX(1,rw-4*(row.count-1)));CGFloat optical=0;if(main&&src.font){optical=MAX(-3,MIN(1,(src.font.capHeight-src.font.ascender-src.font.descender)/2-1));}dest.frame=CGRectMake(cx,cy+optical,lw,rh);cx+=lw+4;}
        cy+=rh;
    }
    NSMutableArray *sources=objc_getAssociatedObject(owner,sourceKey);if(!sources){sources=[NSMutableArray array];objc_setAssociatedObject(owner,sourceKey,sources,OBJC_ASSOCIATION_RETAIN_NONATOMIC);}reconcileSources(sources,labels);
    return YES;
}
// Exact WeChat title host; normal and pull-down title instances have different
// parents. Each owns its own capsule, inheriting native position/clipping.
static UIView *homeTitleHost(UILabel *label){
    for(UIView *p=label.superview;p;p=p.superview){
        if([NSStringFromClass(p.class) isEqualToString:@"MFTitleView"])return p;
        if([p isKindOfClass:UINavigationBar.class])break;
    }
    return nil;
}
static void homeLinkTitle(UILabel *label,WCGGlassSurface *glass){
    if(!label||!glass||!objc_getAssociatedObject(label.layer,&SuppressKey)||homeTitleHost(label)!=glass.superview)return;
    if(homeLinkedGlass(label.layer)!=glass){
        NSHashTable *link=[NSHashTable weakObjectsHashTable];[link addObject:glass];
        objc_setAssociatedObject(label.layer,&HomeTitleLinkKey,link,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    }
    NSNumber *saved=objc_getAssociatedObject(label.layer,&SuppressKey);
    CGFloat opacity=label.hidden?0:saved.floatValue;
    if(glass.hidden!=label.hidden)glass.hidden=label.hidden;
    if(fabs(glass.layer.opacity-opacity)>.001){originalOpacity(glass.layer,@selector(setOpacity:),opacity);homeTitleOpacitySyncs++;}
}
static void homeResetParkedGlass(WCGGlassSurface *glass){
    if(!glass)return;
    for(NSString *key in glass.layer.animationKeys){CAAnimation *a=[glass.layer animationForKey:key];if([a isKindOfClass:CAPropertyAnimation.class]&&[((CAPropertyAnimation *)a).keyPath isEqualToString:@"opacity"])[glass.layer removeAnimationForKey:key];}
    glass.hidden=NO;glass.alpha=1;
}
static BOOL homeScrollHost(UIView *host){
    for(UIView *p=host.superview;p;p=p.superview){
        if([NSStringFromClass(p.class) isEqualToString:@"WAMainFrameTaskBarCloseArea"])return YES;
        if([p isKindOfClass:UINavigationBar.class])return NO;
    }
    return NO;
}
static void homeScrollClear(UIView *host){
    UIView *g=objc_getAssociatedObject(host,&HomeScrollGlassKey);if(!g)return;
    [g removeFromSuperview];restoreSources(objc_getAssociatedObject(host,&HomeScrollSourcesKey));
    objc_setAssociatedObject(host,&HomeScrollGlassKey,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    objc_setAssociatedObject(host,&HomeScrollSourcesKey,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    objc_setAssociatedObject(host,&HomeScrollSnapshotKey,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
}
static void homeScrollUpdate(UIView *host){
    static __thread BOOL updating;
    if(updating||!NSThread.isMainThread||!originalOpacity)return;
    if(!host.window||!homeScrollHost(host)){homeScrollClear(host);return;}
    UILabel *label=nil;
    for(UIView *v in host.subviews){
        if([v isKindOfClass:UILabel.class]&&!v.hidden&&matchesMain((UILabel *)v,1)&&goodRect(v.bounds)){label=(id)v;break;}
    }
    if(!label){homeScrollClear(host);return;}
    updating=YES;[CATransaction begin];[CATransaction setDisableActions:YES];
    @try{
        WCGGlassSurface *existingGlass=objc_getAssociatedObject(host,&HomeScrollGlassKey);
        BOOL existing=existingGlass!=nil;
        NSArray *snapshot=@[[NSValue valueWithCGRect:host.bounds],labelText(label),(id)label.font?:NSNull.null,(id)label.textColor?:NSNull.null,(id)label.attributedText?:NSNull.null];
        NSArray *sources=objc_getAssociatedObject(host,&HomeScrollSourcesKey);
        if(existingGlass.superview==host&&sources.firstObject==label&&[snapshot isEqual:objc_getAssociatedObject(host,&HomeScrollSnapshotKey)]){homeLinkTitle(label,existingGlass);return;}
        CGFloat limit=MIN(CGRectGetWidth(host.window.bounds)*.64,MAX(70,CGRectGetWidth(host.bounds)+40));
        if(renderTitle(host,host,&HomeScrollGlassKey,&HomeScrollSourcesKey,@[label],CGRectGetMidX(host.bounds),CGRectGetMidY(host.bounds)+5,limit,YES)){
            WCGGlassSurface *g=objc_getAssociatedObject(host,&HomeScrollGlassKey);homeLinkTitle(label,g);
            objc_setAssociatedObject(host,&HomeScrollSnapshotKey,snapshot,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
            if(!existing)homeScrollMounts++;
        }else homeScrollClear(host);
    }@finally{[CATransaction commit];updating=NO;}
}
static void mfTitleLayout(UIView *self,SEL cmd){
    originalMFTitleLayout(self,cmd);
    @try{
        homeScrollUpdate(self);
        if(!homeScrollHost(self)){
            for(UIView *v in self.subviews){
                if(![v isKindOfClass:UILabel.class])continue;
                UIView *g=homeLinkedGlass(v.layer);if(!g)continue;
                // When the native label is hidden without an alpha setter,
                // the entire bound capsule follows that visibility too.
                if(g.hidden!=v.hidden)g.hidden=v.hidden;
                if(!v.hidden)homeLinkTitle((UILabel *)v,(WCGGlassSurface *)g);
            }
        }
    }@catch(__unused NSException *e){}
}
static void mfTitleWindow(UIView *self,SEL cmd){
    originalMFTitleWindow(self,cmd);
    @try{homeScrollUpdate(self);}@catch(__unused NSException *e){}
}
static void updateGlass(UINavigationBar *bar,UIViewController *vc,UIView *title,NSArray<UIView *> *views) {
    BOOL main=isMainPage(vc);CGFloat y=rowCenter(bar,views,main),x=CGRectGetMidX(bar.bounds),width=CGRectGetWidth(bar.bounds);
    NSArray<UILabel *> *labels=main?@[]:titleLabels(title,bar);
    if(main){UILabel *l=mainTitleLabel(vc,bar,views,y);if(l)labels=@[l];}
    if(!labels.count){
        // During navigation UIKit briefly reports an empty title tree. Keep
        // the current owner’s last valid surface, never the preceding item.
        if(objc_getAssociatedObject(bar,&GlassKey)&&objc_getAssociatedObject(bar,&TitleOwnerKey)==vc.navigationItem){visualTitleRetains++;return;}
        removeGlass(bar);return;
    }
    CGFloat left=CGRectGetMinX(bar.bounds)+6,right=CGRectGetMaxX(bar.bounds)-6;
    for(UIView *v in views){if(isWithin(v,title)||isWithin(title,v))continue;if(!(originalGlass(v)||named(v,@"BarButton")||named(v,@"BarItem")||[v isKindOfClass:UIButton.class]))continue;CGRect r=inBar(v,bar);if(!goodRect(r)||r.size.width>150||r.size.height>65||fabs(CGRectGetMidY(r)-y)>22)continue;if(CGRectGetMidX(r)<width*.30&&CGRectGetMaxX(r)<x)left=MAX(left,CGRectGetMaxX(r)+5);if(CGRectGetMidX(r)>width*.70&&CGRectGetMinX(r)>x)right=MIN(right,CGRectGetMinX(r)-5);}
    CGFloat maxWidth=2*MIN(x-left,right-x);
    UIView *renderHost=bar;CGFloat renderX=x,renderY=y;
    // Only WeChat home uses this host. Leave Contacts/Discover/chat unchanged.
    UILabel *homeLabel=main&&mainPageKind(vc)==1?labels.firstObject:nil;
    UIView *nativeHost=homeTitleHost(homeLabel);
    if(nativeHost&&isWithin(nativeHost,bar)&&goodRect(nativeHost.bounds)&&originalOpacity){
        NSNumber *offset=objc_getAssociatedObject(nativeHost,&HomeTitleOffsetKey);
        if(!offset){CGFloat dy=y-CGRectGetMidY(inBar(nativeHost,bar));offset=@(MAX(-8,MIN(8,dy)));objc_setAssociatedObject(nativeHost,&HomeTitleOffsetKey,offset,OBJC_ASSOCIATION_RETAIN_NONATOMIC);}
        renderHost=nativeHost;renderX=CGRectGetMidX(nativeHost.bounds);renderY=CGRectGetMidY(nativeHost.bounds)+offset.doubleValue;
    }
    BOOL moved=[(UIView *)objc_getAssociatedObject(bar,&GlassKey) superview]!=renderHost;
    if(!renderTitle(renderHost,bar,&GlassKey,&TitleSourcesKey,labels,renderX,renderY,maxWidth,main)){
        if(objc_getAssociatedObject(bar,&GlassKey)&&objc_getAssociatedObject(bar,&TitleOwnerKey)==vc.navigationItem){visualTitleRetains++;return;}
        removeGlass(bar);
    }else if(renderHost!=bar){
        homeLinkTitle(homeLabel,objc_getAssociatedObject(bar,&GlassKey));
        if(moved)homeTitleHostMounts++;
    }
}
// Keep the native badge suppressed throughout pop/interactive-pop. Restoring
// it while UIKit is animating the old navigation item exposes the old corner.
static void badgeDispose(UINavigationBar *bar) {
    WCGUnreadState *state=objc_getAssociatedObject(bar,&BadgeKey);if(!state)return;
    [CATransaction begin];[CATransaction setDisableActions:YES];
    @try {
        [state.glass removeFromSuperview];
        WCGBadgeEntry *entry=objc_getAssociatedObject(bar,&BadgeEntryKey);
        for(UIView *v in state.sources){
            if(entry&&entry.owner!=state.owner&&[entry.sources containsObject:v]&&objc_getAssociatedObject(v.layer,&NativeNumberBadgeKey))continue;
            unsuppress(v);
        }
        objc_setAssociatedObject(bar,&BadgeKey,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    }@finally{[CATransaction commit];}
}
static void restoreBadge(UINavigationBar *bar) {
    WCGUnreadState *state=objc_getAssociatedObject(bar,&BadgeKey);if(!state)return;
    if(objc_getAssociatedObject(bar,&BadgeDepartureKey)){
        badgeDeferredRestores++; // Native host owns the outgoing transition; do not hide its content separately.
        // Reassert only if the source actually escaped suppression.
        for(UIView *v in state.sources)if(v.layer.opacity!=0)suppress(v,state.sources);
        return;
    }
    badgeDispose(bar);
}
// UIKit's iOS 27 navigation item is nested under a SwiftUI platter. Scan the
// actual left item as well as its hosting path, never the conversation tree.
static void badgeCollect(UIView *v, UIView *bar, NSMutableArray<UIView *> *out, NSUInteger depth) {
    if(!v||depth>26||out.count>=1200||!visible(v,bar))return;
    if(![out containsObject:v])[out addObject:v];
    for(UIView *child in v.subviews)badgeCollect(child,bar,out,depth+1);
}
static NSArray<UIView *> *badgeViews(UINavigationBar *bar,NSArray<UIView *> *seed) {
    NSMutableArray<UIView *> *a=[seed mutableCopy]?:[NSMutableArray array];
    badgeCollect(bar,bar,a,0);return a;
}
static UILabel *findBadgeLabel(UINavigationBar *bar, UIView *title, NSArray<UIView *> *views) {
    UIView *left=bar.topItem.leftBarButtonItem.customView;
    CGFloat limit=CGRectGetMinX(bar.bounds)+CGRectGetWidth(bar.bounds)*.29;
    UILabel *best=nil; NSInteger score=-1;
    for (UIView *v in views) {
        if (![v isKindOfClass:UILabel.class]||!isNumericBadge((UILabel *)v)||isWithin(v,title)) continue;
        CGRect r=inBar(v,bar);
        if (!goodRect(r)||r.size.width>65||r.size.height>40||CGRectGetMidX(r)>limit||CGRectGetMidX(r)<-15) continue;
        NSInteger sc=isWithin(v,left)?100:0;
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
// Parse the original badge value without changing WeChat message state.
static NSString *unreadString(NSString *text) {
    NSString *t=[text stringByTrimmingCharactersInSet:NSCharacterSet.whitespaceAndNewlineCharacterSet];
    if(!t.length||t.length>8)return nil;
    t=[[t stringByReplacingOccurrencesOfString:@"(" withString:@""] stringByReplacingOccurrencesOfString:@")" withString:@""];
    t=[[t stringByReplacingOccurrencesOfString:@"（" withString:@""] stringByReplacingOccurrencesOfString:@"）" withString:@""];
    NSCharacterSet *allowed=[NSCharacterSet characterSetWithCharactersInString:@"0123456789+"];
    if(!t.length||[t rangeOfCharacterFromSet:allowed.invertedSet].location!=NSNotFound||[t rangeOfCharacterFromSet:NSCharacterSet.decimalDigitCharacterSet].location==NSNotFound||t.integerValue<=0)return nil;
    return t;
}
static NSString *badgeViewText(UIView *v) {
    if([v isKindOfClass:UILabel.class])return unreadString(labelText((UILabel *)v));
    if(!named(v,@"Badge")&&!named(v,@"Unread")&&!named(v,@"RedDot"))return nil;
    NSString *t=unreadString(v.accessibilityValue)?:unreadString(v.accessibilityLabel);
    if(t)return t;
    for(CALayer *l in v.layer.sublayers)if([l isKindOfClass:CATextLayer.class]){id raw=((CATextLayer *)l).string;NSString *str=[raw isKindOfClass:NSAttributedString.class]?[(NSAttributedString *)raw string]:([raw isKindOfClass:NSString.class]?raw:nil);t=unreadString(str);if(t)return t;}
    return nil;
}
static BOOL leftFrame(CGRect r,UINavigationBar *bar) {
    return goodRect(r)&&r.size.width>=25&&r.size.width<=115&&r.size.height>=25&&r.size.height<=58&&CGRectGetMidX(r)<CGRectGetWidth(bar.bounds)*.25&&fabs(CGRectGetMidY(r)-CGRectGetMidY(bar.bounds))<24;
}
static UIView *leftPlate(UINavigationBar *bar,NSArray<UIView *> *views,UIView *title) {
    UIView *best=nil;CGFloat score=-CGFLOAT_MAX;
    for(UIView *v in views){if(isWithin(v,title)||isWithin(title,v))continue;
        BOOL exact=originalGlass(v)||named(v,@"UIPlatformGlassInteractionView");BOOL effect=[v isKindOfClass:UIVisualEffectView.class];if(!exact&&!effect)continue;
        CGRect r=inBar(v,bar);if(!leftFrame(r,bar))continue;
        CGFloat sc=(exact?100:0)+(isWithin(bar.topItem.leftBarButtonItem.customView,v)?75:0)-fabs(r.size.height-40)-fabs(CGRectGetMidX(r)-26)*.5;
        if(sc>score){score=sc;best=v;}}
    return best;
}
static UIView *leftButton(UINavigationBar *bar,UIView *plate,NSArray<UIView *> *views,UIView *title) {
    UIView *custom=bar.topItem.leftBarButtonItem.customView;
    if(custom&&leftFrame(inBar(custom,bar),bar))return custom;
    UIView *best=nil;CGFloat score=-CGFLOAT_MAX;
    for(UIView *v in views){if(isWithin(v,title)||isWithin(title,v)||originalGlass(v))continue;
        if(![v isKindOfClass:UIControl.class]&&!named(v,@"BarItem")&&!named(v,@"BarButton")&&!named(v,@"Back"))continue;
        CGRect r=inBar(v,bar);if(!leftFrame(r,bar))continue;
        if(plate&&!CGRectIntersectsRect(r,inBar(plate,bar)))continue;
        CGFloat sc=([v isKindOfClass:UIButton.class]?25:0)+(named(v,@"Back")?40:0)+(isWithin(plate,v)?30:0)-fabs(r.size.width-40)-fabs(CGRectGetMidX(r)-26)*.3;
        if(sc>score){score=sc;best=v;}}
    if(!best&&plate){for(UIView *a=plate.superview;a&&a!=bar;a=a.superview){if(!leftFrame(inBar(a,bar),bar))break;BOOL foreground=NO;for(UIView *child in a.subviews)if(child!=plate&&!originalGlass(child)&&!child.hidden){foreground=YES;break;}if(foreground){best=a;break;}}}
    return best;
}
// 0.4.19: prevent the incoming native corner badge from being visible before
// the replacement has a stable frame. Scope to the actual chat's left item;
// never hide the entire navigation bar, title, or outgoing list's controls.
static UIView *badgeEntryLeft(UINavigationItem *item) {
    UIView *v=item.leftBarButtonItem.customView;
    if(v)return v;
    for(UIBarButtonItem *b in item.leftBarButtonItems)if(b.customView)return b.customView;
    return nil;
}
static BOOL exactNumberBadge(UIView *v) {
    Class cls=NSClassFromString(@"MMNavigationNumberBadgeView");
    return cls&&[v isKindOfClass:cls];
}
static void hideExactNumber(UIView *v,NSMutableArray<UIView *> *sources) {
    if(!exactNumberBadge(v)||!sources)return;
    objc_setAssociatedObject(v.layer,&NativeNumberBadgeKey,@YES,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    if([sources containsObject:v]&&!objc_getAssociatedObject(v.layer,&SuppressKey))[sources removeObject:v];
    if(![sources containsObject:v])badgeNumberSuppressHits++;
    suppress(v,sources);
    // Remove any already queued group/opacity animation of this badge only.
    if(v.layer.animationKeys.count)[v.layer removeAllAnimations];
}
static void badgeEntryPrime(UINavigationBar *bar) {
    WCGBadgeEntry *entry=objc_getAssociatedObject(bar,&BadgeEntryKey);
    if(!entry||!entry.owner||CACurrentMediaTime()>entry.deadline||badgeEntryPriming||!NSThread.isMainThread)return;
    if(bar.topItem!=entry.owner)return;
    badgeEntryPriming=YES;
    [CATransaction begin];[CATransaction setDisableActions:YES];
    @try {
        WCGUnreadState *active=objc_getAssociatedObject(bar,&BadgeKey);
        NSMutableArray *target=(active&&active.owner==entry.owner&&isWithin(active.glass,bar))?active.sources:entry.sources;
        // Only the diagnosed independent number badge; never the glass host.
        for(UIView *v in bar.subviews)if(exactNumberBadge(v))hideExactNumber(v,target);
    }@catch(NSException *e){NSLog(@"[WCDChatGlassFix] badge entry exception %@",e.name);}
    @finally{[CATransaction commit];badgeEntryPriming=NO;}
}
static void badgeEntryAdopt(UINavigationBar *bar) {
    WCGBadgeEntry *entry=objc_getAssociatedObject(bar,&BadgeEntryKey);
    WCGUnreadState *state=objc_getAssociatedObject(bar,&BadgeKey);
    if(!entry||!state||entry.owner!=state.owner||!isWithin(state.glass,bar))return;
    if(!entry.mounted){entry.mounted=YES;badgeEntryMounts++;}
    UIView *left=badgeEntryLeft(entry.owner);
    for(UIView *v in entry.sources){if(isWithin(v,bar)||isWithin(v,left))suppress(v,state.sources);else unsuppress(v);}
    [entry.sources removeAllObjects];
}
static void badgeEntryFinish(UINavigationBar *bar,WCGBadgeEntry *entry) {
    if(!bar){restoreSources(entry.sources);[entry.sources removeAllObjects];return;}
    if(objc_getAssociatedObject(bar,&BadgeEntryKey)!=entry)return;
    badgeEntryAdopt(bar);
    if(entry.sources.count){badgeEntryFallbacks++;restoreSources(entry.sources);[entry.sources removeAllObjects];}
    objc_setAssociatedObject(bar,&BadgeEntryKey,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
}
static void badgeEntryBegin(UINavigationBar *bar,UIViewController *vc) {
    if(!bar||!isChat(vc)||!NSThread.isMainThread)return;
    UINavigationItem *item=vc.navigationItem;
    WCGBadgeEntry *entry=objc_getAssociatedObject(bar,&BadgeEntryKey);
    if(entry&&entry.owner==item&&CACurrentMediaTime()<entry.deadline){badgeEntryPrime(bar);return;}
    if(entry)badgeEntryFinish(bar,entry);
    entry=[WCGBadgeEntry new];entry.owner=item;entry.sources=[NSMutableArray array];entry.deadline=CACurrentMediaTime()+.90;
    objc_setAssociatedObject(bar,&BadgeEntryKey,entry,OBJC_ASSOCIATION_RETAIN_NONATOMIC);badgeEntryArms++;
    badgeEntryPrime(bar);
    __weak UINavigationBar *weakBar=bar;
    dispatch_after(dispatch_time(DISPATCH_TIME_NOW,(int64_t)(.95*NSEC_PER_SEC)),dispatch_get_main_queue(),^{badgeEntryFinish(weakBar,entry);});
}
// Locate the actual current left custom item, not a moving glass ancestor.
// Confirmed by the 0.4.18 device report: MMBarItemCustomView = 48 x 44 pt.
static UIView *nativeBackHost(UINavigationBar *bar) {
    UIView *left=badgeEntryLeft(bar.topItem);
    if(!left||!isWithin(left,bar))return nil;
    UIView *host=nil;
    if(named(left,@"MMBarItemCustomView"))host=left;
    else {
        NSMutableArray<UIView *> *nodes=[NSMutableArray array];badgeCollect(left,left,nodes,0);
        for(UIView *v in nodes)if(named(v,@"MMBarItemCustomView")&&leftFrame(inBar(v,bar),bar)){host=v;break;}
    }
    if(!host||host.hidden||!goodRect(host.bounds))return nil;
    if(host.bounds.size.width<32||host.bounds.size.width>100||host.bounds.size.height<28||host.bounds.size.height>60)return nil;
    // A true native glass ancestor must exist. Do not fall back to creating a
    // second glass surface, or modify the private SwiftUI platter's geometry.
    BOOL hasPlatter=NO;
    for(UIView *a=host.superview;a&&a!=bar;a=a.superview){
        if(named(a,@"UIPlatformGlassInteractionView")||originalGlass(a)){hasPlatter=YES;break;}
    }
    return hasPlatter?host:nil;
}
static UIImageView *nativeBackArrowIn(UIView *host) {
    if(!host)return nil;
    // Scope the scan to the real MMBarButton. Suppressed source layers still
    // count as visible for discovery; our BadgeTag overlay is excluded.
    NSMutableArray<UIView *> *nodes=[NSMutableArray array];badgeCollect(host,host,nodes,0);
    for(UIView *v in nodes){
        if(![v isKindOfClass:UIImageView.class]||v.hidden||!((UIImageView *)v).image)continue;
        BOOL isButtonImage=NO;
        for(UIView *a=v.superview;a&&a!=host;a=a.superview)if(named(a,@"MMBarButton")){isButtonImage=YES;break;}
        if(isButtonImage)return (UIImageView *)v;
    }
    return nil;
}
static NSString *nativeNumberText(UIView *v) {
    if(!exactNumberBadge(v)||v.hidden)return nil;
    NSString *t=badgeViewText(v);if(t.length)return t;
    // Some WeChat releases store the count in a child label.
    NSMutableArray<UIView *> *nodes=[NSMutableArray array];badgeCollect(v,v,nodes,0);
    for(UIView *child in nodes){if(child==v||![child isKindOfClass:UILabel.class])continue;t=badgeViewText(child);if(t.length)return t;}
    return nil;
}
// Render the original black/white badge as a single non-template image.
// Avoid semantic UIColors and UILabel foreground styling inside the native platter.
static UIImage *badgeOriginalArtwork(NSString *count,CGSize size,UIFont *font) {
    if(!count.length||size.width<=0||size.height<=0)return nil;
    UIGraphicsImageRendererFormat *format=[UIGraphicsImageRendererFormat defaultFormat];
    format.opaque=NO;
    UIGraphicsImageRenderer *renderer=[[UIGraphicsImageRenderer alloc]initWithSize:size format:format];
    UIImage *image=[renderer imageWithActions:^(UIGraphicsImageRendererContext *context){
        CGRect rect=(CGRect){CGPointZero,size};
        [[UIColor colorWithWhite:0 alpha:1] setFill];
        [[UIBezierPath bezierPathWithRoundedRect:rect cornerRadius:size.height/2] fill];
        CGFloat textWidth=MAX(1,size.width-4);
        UIFont *drawFont=font;
        CGFloat measured=[count sizeWithAttributes:@{NSFontAttributeName:drawFont}].width;
        if(measured>textWidth)drawFont=[font fontWithSize:MAX(font.pointSize*.45,font.pointSize*textWidth/measured)];
        NSMutableParagraphStyle *paragraph=[NSMutableParagraphStyle new];
        paragraph.alignment=NSTextAlignmentCenter;
        paragraph.lineBreakMode=NSLineBreakByClipping;
        CGRect textRect=CGRectMake(0,(size.height-drawFont.lineHeight)/2,size.width,drawFont.lineHeight);
        [count drawInRect:textRect withAttributes:@{NSFontAttributeName:drawFont,NSForegroundColorAttributeName:[UIColor colorWithWhite:1 alpha:1],NSParagraphStyleAttributeName:paragraph}];
    }];
    return [image imageWithRenderingMode:UIImageRenderingModeAlwaysOriginal];
}
static void fixBadge(UINavigationBar *bar,UIView *title,NSArray<UIView *> *views) {
    (void)title;(void)views;
    WCGUnreadState *state=objc_getAssociatedObject(bar,&BadgeKey);
    if(objc_getAssociatedObject(bar,&BadgeDepartureKey)){
        WCGBadgeEntry *entry=objc_getAssociatedObject(bar,&BadgeEntryKey);
        if(!entry||entry.owner!=bar.topItem||!state||state.owner==entry.owner)return;
        objc_setAssociatedObject(bar,&BadgeDepartureKey,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);badgeDispose(bar);state=nil;
    }
    if(state&&state.owner!=bar.topItem){badgeDispose(bar);state=nil;}
    badgeEntryPrime(bar);
    UIView *host=nativeBackHost(bar);
    if(!host){badgeNativeHostMisses++;return;}
    UIView *source=nil;NSString *count=nil;
    for(UIView *v in bar.subviews){
        if(!exactNumberBadge(v))continue;
        NSString *t=nativeNumberText(v);if(t.length){source=v;count=t;break;}
    }
    if(!count||!source){
        if(!state)return;
        UINavigationController *nav=navForBar(bar);
        if(nav.transitionCoordinator||nav.topViewController.transitionCoordinator)return;
        if(!state.missingSince){state.missingSince=CACurrentMediaTime();__weak UINavigationBar *weakBar=bar;dispatch_after(dispatch_time(DISPATCH_TIME_NOW,(int64_t)(.24*NSEC_PER_SEC)),dispatch_get_main_queue(),^{[weakBar setNeedsLayout];});}
        if(CACurrentMediaTime()-state.missingSince>=.22)restoreBadge(bar);
        return;
    }
    UIImageView *arrow=nativeBackArrowIn(host);
    if(!arrow){badgeNativeArrowMisses++;return;}
    CGFloat w=host.bounds.size.width,h=host.bounds.size.height;
    CGFloat ah=MIN(22,MAX(15,arrow.bounds.size.height)),aw=MIN(14,MAX(10,arrow.bounds.size.width));
    UIFont *font=[UIFont systemFontOfSize:12 weight:UIFontWeightSemibold];
    CGFloat bh=MIN(17,h-8),gap=3,pad=4;
    CGFloat available=w-aw-gap-2*pad;
    if(available<bh){aw=MAX(9,aw-(bh-available));available=w-aw-gap-2*pad;}
    if(available<bh)return;
    CGFloat bw=MIN(available,MAX(bh,ceil([count sizeWithAttributes:@{NSFontAttributeName:font}].width)+6));
    if(!state){
        state=[WCGUnreadState new];state.sources=[NSMutableArray array];
        // Plain, transparent foreground only. No new UIVisualEffectView,
        // no replacement glass factory, no new hit button or native resizing.
        state.glass=[[UIView alloc]initWithFrame:host.bounds];state.glass.tag=BadgeTag;
        state.glass.backgroundColor=UIColor.clearColor;state.glass.opaque=NO;
        state.glass.userInteractionEnabled=NO;state.glass.isAccessibilityElement=NO;
        state.glass.autoresizingMask=UIViewAutoresizingFlexibleWidth|UIViewAutoresizingFlexibleHeight;
        state.arrow=[UIImageView new];state.arrow.contentMode=UIViewContentModeScaleAspectFit;state.arrow.userInteractionEnabled=NO;state.arrow.isAccessibilityElement=NO;
        state.display=[UIImageView new];state.display.contentMode=UIViewContentModeScaleToFill;state.display.backgroundColor=UIColor.clearColor;state.display.opaque=NO;state.display.userInteractionEnabled=NO;state.display.isAccessibilityElement=NO;
        [state.glass addSubview:state.arrow];[state.glass addSubview:state.display];
        state.owner=bar.topItem;objc_setAssociatedObject(bar,&BadgeKey,state,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    }
    BOOL changed=state.nativeHost!=host;
    if(changed&&state.nativeHost)badgeNativeHostChanges++;
    state.nativeHost=host;state.nativeArrow=arrow;state.sourceView=source;state.missingSince=0;
    state.anchor=inBar(host,bar);state.barWidth=CGRectGetWidth(bar.bounds);
    if(!CGRectEqualToRect(state.glass.frame,host.bounds))state.glass.frame=host.bounds;
    if(![state.arrow.image isEqual:arrow.image])state.arrow.image=arrow.image;
    UIColor *tint=arrow.tintColor?:UIColor.labelColor;if(![state.arrow.tintColor isEqual:tint])state.arrow.tintColor=tint;
    CGSize artworkSize=CGSizeMake(bw,bh);
    if(!state.display.image||![state.displayCount isEqualToString:count]||!CGSizeEqualToSize(state.displaySize,artworkSize)){
        UIImage *artwork=badgeOriginalArtwork(count,artworkSize,font);
        if(artwork){state.display.image=artwork;state.displayCount=count;state.displaySize=artworkSize;}
    }
    CGFloat gx=(w-aw-gap-bw)/2;
    CGRect af=CGRectMake(gx,(h-ah)/2,aw,ah),bf=CGRectMake(gx+aw+gap,(h-bh)/2,bw,bh);
    if(!CGRectEqualToRect(state.arrow.frame,af))state.arrow.frame=af;
    if(!CGRectEqualToRect(state.display.frame,bf))state.display.frame=bf;
    // Mount only after all content is ready. Its parent is the native button,
    // so the original glass and foreground share the UIKit transition.
    if(state.glass.superview!=host){[host addSubview:state.glass];badgeNativeHostMounts++;}
    if(state.glass.hidden)state.glass.hidden=NO;
    if(host.subviews.lastObject!=state.glass)[host bringSubviewToFront:state.glass];
    // Never suppress the native platter or the MMBarItemCustomView itself.
    // Restore detached arrow images, but retain the independently suppressed
    // native number views until the owner finishes its navigation transition.
    for(UIView *v in [state.sources copy]){
        if(exactNumberBadge(v)){if(isWithin(v,bar))continue;}
        else if(v==arrow)continue;
        unsuppress(v);[state.sources removeObject:v];
    }
    suppress(arrow,state.sources);
    for(UIView *v in bar.subviews)if(exactNumberBadge(v))hideExactNumber(v,state.sources);
    badgeEntryAdopt(bar);
#if WCG_DEBUG
    NSLog(@"[WCDChatGlassFix] native back host=%@ bounds=%@",NSStringFromClass(host.class),NSStringFromCGRect(host.bounds));
#endif
}

// 0.4.5: pin rows only. Native clear glass, per-row detection and event refresh.
// Selector names below were observed in WCGlass 4.7.0; no code or binary from it is embedded.
static __weak UIViewController *wcgPinChat;
static NSTimer *wcgPinTimer;
static char PinGlassViewKey, PinButtonConfigKey, PinDiagnosticGestureKey, PinDecorKey, PinParentDecorKey, PinParentSourcesKey, PinShapeKey, PinParentShapeKey;
static char PinRowClipKey, PinRowButtonsKey, PinMountedRowsKey;
static char PinStackSourcesKey, PinTransparentHostsKey;
static CFTimeInterval pinLastScan, pinLastGoodMount;
static NSMutableSet<NSString *> *pinEventHooks;
static BOOL pinRefreshing;
// Collapse-only guard. A bounded display link is armed by the real collapse
// control, not a global tap hook. All mutations remain on the main thread.
static CADisplayLink *pinCollapseLink;
static CFTimeInterval pinCollapseUntil;
static BOOL pinObservedExpanded;
static NSUInteger pinCollapseArms, pinCollapseTicks;
static NSUInteger pinNativeCollapseHits;
static NSMutableSet<NSString *> *pinCollapseActionHooks, *pinCollapseActionNames;
static BOOL pinCollapseActionRunning;
static char PinCollapseControlKey;
static void pinRefreshActiveNow(BOOL force,UIView *common);
static void pinStopCollapse(void);
static void pinUpdateCollapseControls(UIViewController *vc,NSArray<UIView *> *navs);
static BOOL pinCollapseActive(void){return pinCollapseUntil>CACurrentMediaTime();}
// Only the already-identified decorative layers are eligible. Removing
// their animations cannot alter the native list/row transition geometry.
static void pinKeepDecorDark(NSArray<UIView *> *sources){
    if(!pinCollapseActive())return;
    for(UIView *v in sources){
        CALayer *l=v.layer;
        if(!objc_getAssociatedObject(l,&SuppressKey))continue;
        if(l.animationKeys.count)[l removeAllAnimations];
        if(l.opacity!=0&&originalOpacity)originalOpacity(l,@selector(setOpacity:),0);
    }
}
static BOOL pinnedName(UIView *v){return named(v,@"TopMessage")||named(v,@"TopMsg")||named(v,@"MsgTop")||named(v,@"PinnedMessage")||named(v,@"PinMessage")||named(v,@"StickMsg")||named(v,@"TipsBar")||named(v,@"TipsView");}
static NSString *pinText(UIView *v){
    if([v isKindOfClass:UILabel.class])return labelText((id)v);
    if([v isKindOfClass:UIButton.class]){
        UIButton *b=(id)v;return b.currentTitle?:b.currentAttributedTitle.string?:b.configuration.title?:b.configuration.attributedTitle.string?:v.accessibilityLabel?:@"";
    }
    if([v isKindOfClass:UIControl.class]||v.isAccessibilityElement)return v.accessibilityLabel?:@"";
    return @"";
}
static BOOL pinRemove(UIView *v){
    NSString *s=normalized(pinText(v));
    if([@[@"移除",@"移除置顶",@"移除置頂",@"取消置顶",@"取消置頂",@"remove",@"unpin",@"取消置頂訊息",@"取消置顶消息"] containsObject:s])return YES;
    if([v isKindOfClass:UIControl.class]){
        UIControl *c=(id)v;for(id target in c.allTargets)for(NSString *action in [c actionsForTarget:target forControlEvent:UIControlEventTouchUpInside]){
            NSString *a=action.lowercaseString;
            if(([a containsString:@"remove"]||[a containsString:@"unpin"]||[a containsString:@"cancel"])&&([a containsString:@"topmsg"]||[a containsString:@"topmessage"]||[a containsString:@"pinmessage"]||[a containsString:@"tipsbar"]))return YES;
        }
    }return NO;
}
static BOOL pinOwn(UIView *v){return v.tag==GlassTag||v.tag==PinnedGlassTag||v.tag==BadgeTag;}
static BOOL pinShown(UIView *v){return !v.hidden&&(v.alpha>.02||objc_getAssociatedObject(v.layer,&SuppressKey));}
// Scan only top portion of the active scene, including temporary expanded overlays.
static void pinCollect(UIView *v,UIView *root,CGRect area,NSMutableArray<UIView *> *out,NSUInteger depth){
    if(!v||depth>22||out.count>=2600||pinOwn(v)||!pinShown(v))return;
    CGRect r=inRoot(v,root);
    if(v!=root&&goodRect(r)&&!CGRectIntersectsRect(CGRectInset(area,-8,-8),r)&&v.clipsToBounds)return;
    if(v==root||!goodRect(r)||CGRectIntersectsRect(area,r))[out addObject:v];
    for(UIView *sub in v.subviews)pinCollect(sub,root,area,out,depth+1);
}
static BOOL pinHasText(UIView *v,NSUInteger depth){
    if(!v||depth>10||pinOwn(v))return NO;
    if(pinText(v).length||[v isKindOfClass:UIControl.class])return YES;
    for(UIView *s in v.subviews)if(pinHasText(s,depth+1))return YES;
    return NO;
}
static BOOL pinContainsOwned(UIView *v,NSUInteger depth){if(!v||depth>16)return NO;if(pinOwn(v))return YES;for(UIView *c in v.subviews)if(pinContainsOwned(c,depth+1))return YES;return NO;}
static BOOL pinDecor(UIView *v){return v&&!pinContainsOwned(v,0)&&(!v.userInteractionEnabled||!pinHasText(v,0))&&![v isKindOfClass:UIControl.class]&&![v isKindOfClass:UILabel.class]&&!pinHasText(v,0);}
static BOOL pinInMessageCell(UIView *v,UIView *root){
    for(UIView *p=v;p&&p!=root;p=p.superview)if(named(p,@"MessageCell")||named(p,@"MsgCell")||named(p,@"MessageNode"))return YES;
    return NO;
}
static BOOL pinInScroll(UIView *v,UIView *root){for(UIView *p=v.superview;p&&p!=root;p=p.superview)if([p isKindOfClass:UIScrollView.class])return YES;return NO;}
static BOOL pinKnown(UIView *v,UIView *root){for(UIView *p=v;p&&p!=root;p=p.superview)if(pinnedName(p))return YES;return NO;}
static BOOL pinIsRow(UIView *v,UIView *root,CGFloat top,NSInteger mode,CGFloat *score){
    BOOL expanded=mode==1||mode==2;
    if(v==root||pinOwn(v)||[v isKindOfClass:UILabel.class]||[v isKindOfClass:UIImageView.class]||[v isKindOfClass:UIScrollView.class]||[v isKindOfClass:UINavigationBar.class]||(mode!=1&&pinInMessageCell(v,root)))return NO;
    CGRect r=inRoot(v,root);CGFloat W=CGRectGetWidth(root.bounds),h=r.size.height,w=r.size.width;
    if(!goodRect(r)||w<W*.72||w>W+2||h<28||h>72||r.origin.y<top-12||r.origin.y>top+(expanded?350:44)||fabs(CGRectGetMidX(r)-CGRectGetMidX(root.bounds))>W*.12)return NO;
    if(mode!=1&&pinInScroll(v,root)&&!pinKnown(v,root))return NO;
    NSMutableArray *sub=[NSMutableArray array];pinCollect(v,v,v.bounds,sub,0);BOOL remove=NO,body=NO,icon=NO,plate=NO;NSUInteger bodies=0;CGFloat removeY=-CGFLOAT_MAX;
    for(UIView *c in sub){CGRect q=inRoot(c,v);if(!goodRect(q))continue;NSString *s=pinText(c);
        if(pinRemove(c)&&CGRectGetMidX(q)>w*.68){if(remove&&fabs(CGRectGetMidY(q)-removeY)>12)return NO;remove=YES;removeY=CGRectGetMidY(q);}
        else if(s.length&&CGRectGetMidX(q)>w*.12&&CGRectGetMinX(q)<w*.7&&q.size.width>=16){body=YES;bodies++;}
        if(c!=v&&CGRectGetMidX(q)<w*.20&&q.size.width>=9&&q.size.width<=48&&q.size.height>=9&&q.size.height<=48&&([c isKindOfClass:UIImageView.class]||named(c,@"Icon")||[c isKindOfClass:UIButton.class]))icon=YES;
        if(q.size.width>=w*.80&&q.size.height>=h*.64&&((c.backgroundColor&&CGColorGetAlpha(c.backgroundColor.CGColor)>.08)||([c isKindOfClass:UIImageView.class]&&((UIImageView *)c).image)||originalGlass(c)))plate=YES;
    }
    BOOL installed=objc_getAssociatedObject(v,&PinGlassViewKey)!=nil;
    if(!body||bodies>8)return NO;
    if(mode==1){if(!remove||(!icon&&!pinKnown(v,root)&&!plate&&!installed))return NO;}
    else if(!icon||(!plate&&!installed&&!pinKnown(v,root)))return NO;
    *score=(remove?80:0)+(icon?35:0)+(plate?12:0)+(pinKnown(v,root)?12:0)+(installed?20:0)-fabs(h-42)*.8;
    // Prefer the actual rounded panel over a full-width wrapper.
    if(v.layer.cornerRadius>8)*score+=12;
    if(w<W-4)*score+=8;
    return YES;
}
static CGFloat pinOverlap(CGRect a,CGRect b){CGRect i=CGRectIntersection(a,b);if(CGRectIsNull(i)||CGRectIsEmpty(i))return 0;return i.size.width*i.size.height/MAX(1,MIN(a.size.width*a.size.height,b.size.width*b.size.height));}
static NSArray<UIView *> *pinRowsInWindow(UIViewController *vc,UIWindow *win){
    UINavigationBar *bar=vc.navigationController.navigationBar;if(!bar.window||!win.windowScene||win.windowScene!=bar.window.windowScene||win.hidden||win.alpha<.02)return @[];
    CGRect nav=[bar convertRect:bar.bounds toView:bar.window];nav=[bar.window convertRect:nav toWindow:win];if(!goodRect(nav))return @[];
    CGFloat top=CGRectGetMaxY(nav)-8,W=CGRectGetWidth(win.bounds);if(W<200)return @[];
    CGRect scan=CGRectMake(0,MAX(0,top-12),W,MIN(420,CGRectGetHeight(win.bounds)*.55));
    NSMutableArray<UIView *> *all=[NSMutableArray array];pinCollect(win,win,scan,all,0);
    NSMutableArray<NSDictionary *> *expanded=[NSMutableArray array],*collapsed=[NSMutableArray array];
    // Seed from each real remove control, then inspect ancestors, including table/collection cells.
    for(UIView *anchor in all){if(!pinRemove(anchor))continue;CGRect a=inRoot(anchor,win);if(!goodRect(a)||CGRectGetMidX(a)<W*.67||CGRectGetMinY(a)<top-12||CGRectGetMinY(a)>top+350)continue;
        UIView *best=nil;CGFloat bestScore=-CGFLOAT_MAX;
        for(UIView *v=anchor.superview;v&&v!=win;v=v.superview){CGFloat score=0;if(pinIsRow(v,win,top,1,&score)&&score>bestScore){bestScore=score;best=v;}}
        if(best){BOOL found=NO;for(NSDictionary *d in expanded)if(d[@"v"]==best){found=YES;break;}if(!found)[expanded addObject:@{@"v":best,@"s":@(bestScore)}];}
    }
    if(!expanded.count){for(UIView *v in all){CGFloat score=0;if(pinIsRow(v,win,top,2,&score))[collapsed addObject:@{@"v":v,@"s":@(score)}];}}
    NSMutableArray *candidates=expanded.count?expanded:collapsed;
    [candidates sortUsingComparator:^NSComparisonResult(NSDictionary *a,NSDictionary *b){CGFloat x=[a[@"s"] doubleValue],y=[b[@"s"] doubleValue];return x>y?NSOrderedAscending:x<y?NSOrderedDescending:NSOrderedSame;}];
    NSMutableArray<UIView *> *rows=[NSMutableArray array];
    for(NSDictionary *d in candidates){UIView *v=d[@"v"];CGRect r=inRoot(v,win);BOOL duplicate=NO;for(UIView *p in rows)if(pinOverlap(r,inRoot(p,win))>.5||isWithin(v,p)||isWithin(p,v)){duplicate=YES;break;}if(!duplicate)[rows addObject:v];if(rows.count>=10)break;}
    [rows sortUsingComparator:^NSComparisonResult(UIView *a,UIView *b){CGFloat x=CGRectGetMinY(inRoot(a,win)),y=CGRectGetMinY(inRoot(b,win));return x<y?NSOrderedAscending:x>y?NSOrderedDescending:NSOrderedSame;}];
    // Expanded rows must form a contiguous stack starting immediately below navigation.
    if(rows.count){NSMutableArray *stack=[NSMutableArray array];CGFloat end=top;CGRect first=CGRectZero;
        for(UIView *v in rows){CGRect r=inRoot(v,win);CGFloat gap=CGRectGetMinY(r)-end;if(gap>((expanded.count&&!stack.count)?55:34)||gap< -20)break;
            if(stack.count&&!expanded.count&&(fabs(r.origin.x-first.origin.x)>12||fabs(r.size.width-first.size.width)>16||fabs(r.size.height-first.size.height)>14))break;
            if(!stack.count)first=r;[stack addObject:v];end=CGRectGetMaxY(r);
        }return stack;
    }return @[];
}
// 0.4.15: exact classes confirmed by the iOS 27.0.1 runtime report.
// Exact view identification shared by the timer and scoped layout callbacks.
static BOOL pinClass(UIView *v,NSString *name){
    if(!v)return NO;Class c=NSClassFromString(name);
    return (c&&[v isKindOfClass:c])||[NSStringFromClass(v.class) isEqualToString:name];
}
static void pinFindNamed(UIView *v,NSString *name,NSMutableArray<UIView *> *out,NSUInteger depth){
    if(!v||depth>18||out.count>=128||pinOwn(v)||!pinShown(v))return;
    if(pinClass(v,name)){[out addObject:v];return;}
    // Never traverse the scrolling chat messages, only the dedicated tips tree.
    if([v isKindOfClass:UIScrollView.class]&&!pinClass(v.superview,@"MMMsgTipsMixedListExpandView")){
        BOOL insideTips=NO;for(UIView *p=v.superview;p;p=p.superview)if(pinClass(p,@"MMMsgTipsMixedListExpandView")||pinClass(p,@"MMNewMsgContentNavBar")){insideTips=YES;break;}
        if(!insideTips)return;
    }
    for(UIView *child in v.subviews)pinFindNamed(child,name,out,depth+1);
}
static UIView *pinExactRow(UIView *common){
    if(!common.window||!goodRect(common.bounds))return nil;
    // Report: MMMsgCommonTipsView (440 x 47) contains UIView (424 x 47),
    // which directly contains the original background, icon, labels, and buttons.
    CGFloat w=common.bounds.size.width,h=common.bounds.size.height,best=-CGFLOAT_MAX;
    UIView *result=nil;
    for(UIView *v in common.subviews){
        if(pinOwn(v)||!pinShown(v)||[v isKindOfClass:UIControl.class]||[v isKindOfClass:UILabel.class]||[v isKindOfClass:UIImageView.class]||[v isKindOfClass:UIVisualEffectView.class])continue;
        CGRect r=inRoot(v,common);
        if(!goodRect(r)||r.size.width<w*.76||r.size.height<h*.70||r.size.height>h+2||r.size.width>w+2)continue;
        BOOL foreground=NO;
        for(UIView *c in v.subviews)if(!c.hidden&&goodRect(c.bounds)&&([c isKindOfClass:UILabel.class]||[c isKindOfClass:UIControl.class])){foreground=YES;break;}
        if(!foreground)continue;
        CGFloat score=(v.layer.cornerRadius>0?30:0)+(v.subviews.count>2?10:0)-fabs(CGRectGetMidX(r)-CGRectGetMidX(common.bounds));
        if(score>best){best=score;result=v;}
    }
    return result;
}
static NSArray<UIView *> *pinExactRows(UIViewController *vc,NSArray<UIView *> **navOut){
    NSMutableArray<UIView *> *navs=[NSMutableArray array];
    pinFindNamed(vc.view,@"MMNewMsgContentNavBar",navs,0);
    if(navOut)*navOut=[navs copy];
    NSMutableArray<UIView *> *rows=[NSMutableArray array];BOOL expanded=NO;
    for(UIView *nav in navs){
        NSMutableArray<UIView *> *lists=[NSMutableArray array];pinFindNamed(nav,@"MMMsgTipsMixedListExpandView",lists,0);
        for(UIView *list in lists){
            if(!goodRect(list.bounds)||!list.window)continue;expanded=YES;
            NSMutableArray<UIView *> *items=[NSMutableArray array];pinFindNamed(list,@"MMMsgCommonTipsView",items,0);
            CGRect visibleRect=inRoot(list,nav);
            for(UIView *item in items){UIView *row=pinExactRow(item);if(!row)continue;
                CGRect r=inRoot(row,nav);if(!goodRect(r)||!CGRectIntersectsRect(r,visibleRect)||[rows containsObject:row])continue;
                [rows addObject:row];
            }
        }
    }
    if(!expanded){
        for(UIView *nav in navs){NSMutableArray<UIView *> *items=[NSMutableArray array];pinFindNamed(nav,@"MMMsgCommonTipsView",items,0);
            for(UIView *item in items){UIView *row=pinExactRow(item);if(row&&![rows containsObject:row])[rows addObject:row];}
        }
        // The supplied report is expanded only. Keep the previously working
        // collapsed detection as a fallback, but never style outside the known nav.
        if(!rows.count&&navs.count){for(UIView *row in pinRowsInWindow(vc,vc.view.window)){
            for(UIView *nav in navs)if(isWithin(row,nav)){[rows addObject:row];break;}
        }}
    }
    [rows sortUsingComparator:^NSComparisonResult(UIView *a,UIView *b){CGFloat ay=CGRectGetMinY(inRoot(a,vc.view)),by=CGRectGetMinY(inRoot(b,vc.view));return ay<by?NSOrderedAscending:ay>by?NSOrderedDescending:NSOrderedSame;}];
    return rows;
}
static UIView *pinMakeClear(CGRect frame){
    Class cls=NSClassFromString(@"UIGlassEffect");SEL sel=NSSelectorFromString(@"effectWithStyle:");
    Method factory=cls?class_getClassMethod(cls,sel):NULL;
    if(NSProcessInfo.processInfo.operatingSystemVersion.majorVersion>=26&&wcgReturnsObject(factory)&&method_getNumberOfArguments(factory)==3&&wcgArg(factory,2,"qQ")){
        @try{
            // Apple UIGlassEffectStyleClear. Use the named SDK constant when available.
#if defined(__IPHONE_26_0) && __IPHONE_OS_VERSION_MAX_ALLOWED >= 260000
            NSInteger clearStyle=UIGlassEffectStyleClear;
#else
            NSInteger clearStyle=1;
#endif
            id effect=((id(*)(id,SEL,NSInteger))objc_msgSend)(cls,sel,clearStyle);
            if([effect isKindOfClass:UIVisualEffect.class]){
                UIVisualEffectView *v=[[UIVisualEffectView alloc]initWithEffect:effect];v.frame=frame;v.userInteractionEnabled=NO;v.backgroundColor=UIColor.clearColor;v.opaque=NO;
                Class config=NSClassFromString(@"UICornerConfiguration");SEL capsule=NSSelectorFromString(@"capsuleConfiguration"),set=NSSelectorFromString(@"setCornerConfiguration:");
                if([config respondsToSelector:capsule]&&[v respondsToSelector:set]){id c=((id(*)(id,SEL))objc_msgSend)(config,capsule);if(c)((void(*)(id,SEL,id))objc_msgSend)(v,set,c);}
                else {v.layer.cornerRadius=MIN(frame.size.width,frame.size.height)/2;v.layer.cornerCurve=kCACornerCurveContinuous;}
                return v;
            }
        }@catch(__unused NSException *e){}
    }
    return newSharedGlass(PinnedGlassTag,frame,MIN(frame.size.width,frame.size.height)/2);
}
// Only store and restore styling of selected rows / narrowly scoped decoration.
static void pinSaveClear(UIView *v,NSMapTable *saved){
    if(!v||pinOwn(v))return;
    if(![saved objectForKey:v]){NSDictionary *state=@{@"color":(id)v.backgroundColor?:NSNull.null,@"borderWidth":@(v.layer.borderWidth),@"borderColor":v.layer.borderColor?(id)[UIColor colorWithCGColor:v.layer.borderColor]:NSNull.null,@"shadow":@(v.layer.shadowOpacity),@"opaque":@(v.opaque)};[saved setObject:state forKey:v];}
    if(v.backgroundColor&&CGColorGetAlpha(v.backgroundColor.CGColor)>.001)v.backgroundColor=UIColor.clearColor;
    if(v.layer.borderWidth>0)v.layer.borderWidth=0;if(v.layer.shadowOpacity>0)v.layer.shadowOpacity=0;if(v.opaque)v.opaque=NO;
}
static void pinRestoreMap(NSMapTable *saved){for(UIView *v in saved){NSDictionary *s=[saved objectForKey:v];if(!s)continue;id c=s[@"color"],bc=s[@"borderColor"];v.backgroundColor=c==NSNull.null?nil:c;v.layer.borderWidth=[s[@"borderWidth"] doubleValue];v.layer.borderColor=bc==NSNull.null?NULL:((UIColor *)bc).CGColor;v.layer.shadowOpacity=[s[@"shadow"] floatValue];v.opaque=[s[@"opaque"] boolValue];}}
static void pinClearShapeLayers(UIView *v,NSMapTable *saved){
    for(CALayer *layer in v.layer.sublayers){if(![layer isKindOfClass:CAShapeLayer.class]||[layer.delegate isKindOfClass:UIView.class])continue;
        CAShapeLayer *shape=(CAShapeLayer *)layer;CGRect r=shape.frame;if(r.size.width<v.bounds.size.width*.8||r.size.height<v.bounds.size.height*.64)continue;
        if(![saved objectForKey:shape]){[saved setObject:@{@"fill":shape.fillColor?(id)[UIColor colorWithCGColor:shape.fillColor]:NSNull.null,@"stroke":shape.strokeColor?(id)[UIColor colorWithCGColor:shape.strokeColor]:NSNull.null} forKey:shape];}
        if(shape.fillColor)shape.fillColor=NULL;if(shape.strokeColor)shape.strokeColor=NULL;
    }
}
static void pinRestoreShapes(NSMapTable *saved){for(CAShapeLayer *shape in saved){NSDictionary *d=[saved objectForKey:shape];id f=d[@"fill"],s=d[@"stroke"];shape.fillColor=f==NSNull.null?NULL:((UIColor *)f).CGColor;shape.strokeColor=s==NSNull.null?NULL:((UIColor *)s).CGColor;}}
// A row may itself be a configured UIButton. Preserve the whole configuration for rollback.
static void pinClearRowButton(UIView *row){
    if(![row isKindOfClass:UIButton.class])return;
    UIButton *button=(UIButton *)row;UIButtonConfiguration *cfg=button.configuration;
    if(!cfg)return;
    UIBackgroundConfiguration *bg=cfg.background;
    if(!bg)return;
    if((!bg.backgroundColor||CGColorGetAlpha(bg.backgroundColor.CGColor)<.001)&&!bg.visualEffect&&!bg.image&&bg.strokeWidth<=0&&!bg.backgroundColorTransformer)return;
    if(!objc_getAssociatedObject(row,&PinButtonConfigKey))objc_setAssociatedObject(row,&PinButtonConfigKey,[cfg copy],OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    UIButtonConfiguration *next=[cfg copy];UIBackgroundConfiguration *clear=[bg copy];
    clear.backgroundColor=UIColor.clearColor;clear.backgroundColorTransformer=nil;clear.visualEffect=nil;clear.image=nil;clear.strokeWidth=0;clear.strokeColor=UIColor.clearColor;
    next.background=clear;button.configuration=next;
}
static void pinRestoreRowButton(UIView *view){
    UIButtonConfiguration *old=objc_getAssociatedObject(view,&PinButtonConfigKey);
    if(old&&[view isKindOfClass:UIButton.class]){
        UIButton *button=(UIButton *)view;UIButtonConfiguration *now=button.configuration;
        if(now){UIButtonConfiguration *next=[now copy];next.background=old.background;button.configuration=next;}
    }
    objc_setAssociatedObject(view,&PinButtonConfigKey,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
}
static void clearPinnedGlass(UIView *row){
    pinRestoreRowButton(row);
    for(UIView *button in (NSArray *)objc_getAssociatedObject(row,&PinRowButtonsKey))pinRestoreRowButton(button);
    objc_setAssociatedObject(row,&PinRowButtonsKey,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    NSNumber *clip=objc_getAssociatedObject(row,&PinRowClipKey);if(clip)row.clipsToBounds=clip.boolValue;
    objc_setAssociatedObject(row,&PinRowClipKey,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    UIView *glass=objc_getAssociatedObject(row,&PinGlassViewKey);[glass removeFromSuperview];objc_setAssociatedObject(row,&PinGlassViewKey,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    restoreSources(objc_getAssociatedObject(row,&PinnedSourcesKey));objc_setAssociatedObject(row,&PinnedSourcesKey,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    pinRestoreMap(objc_getAssociatedObject(row,&PinDecorKey));objc_setAssociatedObject(row,&PinDecorKey,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    pinRestoreShapes(objc_getAssociatedObject(row,&PinShapeKey));objc_setAssociatedObject(row,&PinShapeKey,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
}
static BOOL pinNativePlate(UIView *child,UIView *row){
    if(!child||child.superview!=row||pinOwn(child)||child.class!=UIView.class||child.subviews.count)return NO;
    CGRect b=row.bounds,q=inRoot(child,row);
    if(!goodRect(q)||q.size.width<b.size.width*.94||q.size.height<b.size.height*.85)return NO;
    if(fabs(CGRectGetMidX(q)-CGRectGetMidX(b))>4||fabs(CGRectGetMidY(q)-CGRectGetMidY(b))>4)return NO;
    return child.layer.cornerRadius>1||objc_getAssociatedObject(child.layer,&SuppressKey)!=nil||
        (child.backgroundColor&&CGColorGetAlpha(child.backgroundColor.CGColor)>.15);
}
static void pinApplyRow(UIView *row){
    CGRect b=row.bounds;if(!goodRect(b)||!row.superview)return;
    UIView *glass=objc_getAssociatedObject(row,&PinGlassViewKey);CGRect frame=b;
    if(!glass){glass=pinMakeClear(frame);if(!glass)return;glass.tag=PinnedGlassTag;glass.userInteractionEnabled=NO;glass.accessibilityElementsHidden=YES;glass.autoresizingMask=UIViewAutoresizingFlexibleWidth|UIViewAutoresizingFlexibleHeight;[row insertSubview:glass atIndex:0];objc_setAssociatedObject(row,&PinGlassViewKey,glass,OBJC_ASSOCIATION_RETAIN_NONATOMIC);}
    if(glass.superview!=row){[glass removeFromSuperview];[row insertSubview:glass atIndex:0];}
    if(!CGRectEqualToRect(glass.frame,frame))glass.frame=frame;
    if(glass.superview!=row||glass.hidden||glass.alpha<.02||!goodRect(glass.bounds)){clearPinnedGlass(row);return;}
    if([glass isKindOfClass:UIVisualEffectView.class]&&!((UIVisualEffectView *)glass).effect){clearPinnedGlass(row);return;}
    if([glass isKindOfClass:WCGGlassSurface.class]&&!((WCGGlassSurface *)glass).backend){clearPinnedGlass(row);return;}
    if(!objc_getAssociatedObject(row,&PinRowClipKey))objc_setAssociatedObject(row,&PinRowClipKey,@(row.clipsToBounds),OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    if(row.clipsToBounds)row.clipsToBounds=NO;
    pinClearRowButton(row);
    // The report shows a full-row UIButton above the effect. Clear only its
    // configuration background; retain its original actions and foreground.
    NSMutableArray<UIView *> *hitButtons=objc_getAssociatedObject(row,&PinRowButtonsKey);
    if(!hitButtons){hitButtons=[NSMutableArray array];objc_setAssociatedObject(row,&PinRowButtonsKey,hitButtons,OBJC_ASSOCIATION_RETAIN_NONATOMIC);}
    for(UIView *button in [hitButtons copy])if(button.superview!=row){pinRestoreRowButton(button);[hitButtons removeObject:button];}
    for(UIView *child in row.subviews){if(![child isKindOfClass:UIButton.class]||child.hidden)continue;CGRect r=inRoot(child,row);
        if(goodRect(r)&&r.size.width>=b.size.width*.85&&r.size.height>=b.size.height*.8){pinClearRowButton(child);if(objc_getAssociatedObject(child,&PinButtonConfigKey)&&![hitButtons containsObject:child])[hitButtons addObject:child];}
    }
    NSMapTable *saved=objc_getAssociatedObject(row,&PinDecorKey);if(!saved){saved=[NSMapTable weakToStrongObjectsMapTable];objc_setAssociatedObject(row,&PinDecorKey,saved,OBJC_ASSOCIATION_RETAIN_NONATOMIC);}
    NSMapTable *shapes=objc_getAssociatedObject(row,&PinShapeKey);if(!shapes){shapes=[NSMapTable weakToStrongObjectsMapTable];objc_setAssociatedObject(row,&PinShapeKey,shapes,OBJC_ASSOCIATION_RETAIN_NONATOMIC);}
    NSMutableArray *sources=objc_getAssociatedObject(row,&PinnedSourcesKey);if(!sources){sources=[NSMutableArray array];objc_setAssociatedObject(row,&PinnedSourcesKey,sources,OBJC_ASSOCIATION_RETAIN_NONATOMIC);}
    NSMutableArray *views=[NSMutableArray array];pinCollect(row,row,b,views,0);NSMutableArray *desired=[NSMutableArray array];
    // Include the known empty native backing UIView even when hidden. Its
    // hidden flag is controlled by WeChat; keep the backing layer suppressed
    // when the same view is made visible again during a transition.
    for(UIView *child in [row.subviews copy])if(pinNativePlate(child,row)){
        pinSaveClear(child,saved);pinClearShapeLayers(child,shapes);[desired addObject:child];
    }
    for(UIView *v in views){if(pinOwn(v)||[v isKindOfClass:UILabel.class])continue;CGRect q=inRoot(v,row);if(!goodRect(q)||q.size.width<b.size.width*.78||q.size.height<b.size.height*.62)continue;
        if(v!=row&&!pinDecor(v)&&!pinnedName(v))continue;
        pinSaveClear(v,saved);pinClearShapeLayers(v,shapes);
        if(v!=row&&pinDecor(v)&&([v isKindOfClass:UIImageView.class]||[v isKindOfClass:UIVisualEffectView.class]||originalGlass(v))&&![desired containsObject:v])[desired addObject:v];
    }
    // The collapsed plate can temporarily report a zero or changing frame
    // during the handoff. Never restore a known empty backing in that gap.
    if(pinCollapseActive())for(UIView *old in sources){
        if(old.superview==row&&old.class==UIView.class&&!old.subviews.count&&
           objc_getAssociatedObject(old.layer,&SuppressKey)&&![desired containsObject:old]){
            pinSaveClear(old,saved);[desired addObject:old];
        }
    }
    reconcileSources(sources,desired);
    if(pinCollapseActive()){
        NSMutableArray *plates=[NSMutableArray array];
        for(UIView *v in sources)if(v.class==UIView.class&&!v.subviews.count)[plates addObject:v];
        pinKeepDecorDark(plates);
    }
    if(row.subviews.firstObject!=glass)[row sendSubviewToBack:glass];
}
static void pinClearParents(UIViewController *vc){restoreSources(objc_getAssociatedObject(vc,&PinParentSourcesKey));objc_setAssociatedObject(vc,&PinParentSourcesKey,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);pinRestoreShapes(objc_getAssociatedObject(vc,&PinParentShapeKey));objc_setAssociatedObject(vc,&PinParentShapeKey,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);pinRestoreMap(objc_getAssociatedObject(vc,&PinParentDecorKey));objc_setAssociatedObject(vc,&PinParentDecorKey,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);}
// Keep mounted rows alive across expand/collapse. A hidden but attached row
// is not stale: UIKit can animate or reuse it on the next toggle.
static UIView *pinOwningNav(UIView *v,UIViewController *vc){
    if(!vc.isViewLoaded||!v.window||v.window!=vc.view.window||!isWithin(v,vc.view))return nil;
    for(UIView *p=v;p&&p!=vc.view;p=p.superview)if(pinClass(p,@"MMNewMsgContentNavBar"))return p;
    return nil;
}
static BOOL pinMounted(UIView *row){
    UIView *glass=objc_getAssociatedObject(row,&PinGlassViewKey);
    if(!glass||glass.superview!=row||glass.hidden||glass.alpha<=.02||!goodRect(glass.bounds))return NO;
    if([glass isKindOfClass:UIVisualEffectView.class])return ((UIVisualEffectView *)glass).effect!=nil;
    if([glass isKindOfClass:WCGGlassSurface.class])return ((WCGGlassSurface *)glass).backend!=nil;
    return YES;
}
static NSMutableArray<UIView *> *pinMountedRows(UIViewController *vc){
    NSMutableArray<UIView *> *cache=objc_getAssociatedObject(vc,&PinMountedRowsKey);
    if(!cache){cache=[NSMutableArray array];objc_setAssociatedObject(vc,&PinMountedRowsKey,cache,OBJC_ASSOCIATION_RETAIN_NONATOMIC);}
    return cache;
}
static void pinRemember(UIViewController *vc,UIView *row){
    if(pinMounted(row)){NSMutableArray *cache=pinMountedRows(vc);if(![cache containsObject:row])[cache addObject:row];}
}
// 0.4.15: collapsed report identifies two empty sibling decorations behind
// MMMsgCommonTipsView: a full-size shadow plate and a shallow white stack plate.
// Only the known direct-child branch is eligible; never hide a control or text.
static void pinCollectCollapsedDecor(UIView *common,UIView *row,NSMutableArray<UIView *> *desired){
    UIView *host=common.superview;
    if(!host||!pinClass(host.superview,@"MMNewMsgContentNavBar")||!pinMounted(row))return;
    CGRect r=inRoot(row,host);if(!goodRect(r))return;
    for(UIView *v in host.subviews){
        if(v==common)break; // only decorations behind native content
        if(v.class!=UIView.class||pinOwn(v)||v.subviews.count||v.gestureRecognizers.count)continue;
        CGRect q=inRoot(v,host);if(!goodRect(q)||fabs(CGRectGetMidX(q)-CGRectGetMidX(r))>5)continue;
        BOOL marked=objc_getAssociatedObject(v.layer,&SuppressKey)!=nil;
        BOOL full=fabs(q.size.width-r.size.width)<5&&fabs(q.size.height-r.size.height)<5&&fabs(CGRectGetMidY(q)-CGRectGetMidY(r))<5&&(v.layer.shadowOpacity>.001||marked);
        BOOL stack=q.size.width>=r.size.width*.88&&q.size.width<=r.size.width+2&&q.size.height>=4&&q.size.height<=20&&fabs(CGRectGetMinY(q)-CGRectGetMaxY(r))<=12&&CGRectGetMaxY(q)<=CGRectGetMaxY(r)+18&&(v.layer.cornerRadius>1||marked);
        if((full||stack)&&![desired containsObject:v])[desired addObject:v];
    }
}
// Prepare the collapsed row even when its wrapper is hidden by the expanded
// list. Do not unhide it or modify the native transition's alpha or frame.
static void pinPrepareCollapsed(UIViewController *vc,NSArray<UIView *> *navs,NSMutableArray<UIView *> *decor){
    for(UIView *nav in navs)for(UIView *branch in [nav.subviews copy]){
        if(branch.class!=UIView.class||pinOwn(branch))continue;
        for(UIView *common in [branch.subviews copy]){
            if(!pinClass(common,@"MMMsgCommonTipsView")||!pinOwningNav(common,vc))continue;
            UIView *row=pinExactRow(common);if(!row)continue;
            pinApplyRow(row);if(!pinMounted(row))continue;
            pinRemember(vc,row);pinCollectCollapsedDecor(common,row,decor);
        }
    }
}
// Transparent wrappers must not advertise an opaque compositing surface. The
// reports show bg=0 but opaque=1 on the tips host, list and table cell wrappers.
// Only touch the verified ancestor path, never the actual chat message table.
static void pinTransparentHosts(UIViewController *vc,NSArray<UIView *> *rows){
    NSMapTable *saved=objc_getAssociatedObject(vc,&PinTransparentHostsKey);
    if(!saved){saved=[NSMapTable weakToStrongObjectsMapTable];objc_setAssociatedObject(vc,&PinTransparentHostsKey,saved,OBJC_ASSOCIATION_RETAIN_NONATOMIC);}
    NSMutableArray<UIView *> *wanted=[NSMutableArray array];
    for(UIView *row in rows){
        UIView *nav=pinOwningNav(row,vc);if(!nav||!pinMounted(row))continue;
        for(UIView *v=row.superview;v;v=v.superview){
            if(v.backgroundColor&&CGColorGetAlpha(v.backgroundColor.CGColor)>.001)break;
            if(![wanted containsObject:v])[wanted addObject:v];
            if(v==nav)break;
        }
    }
    for(UIView *v in [[saved keyEnumerator] allObjects])if(![wanted containsObject:v]){v.opaque=[[saved objectForKey:v] boolValue];[saved removeObjectForKey:v];}
    for(UIView *v in wanted){if(![saved objectForKey:v])[saved setObject:@(v.opaque) forKey:v];if(v.opaque)v.opaque=NO;}
}
static void pinClearTransitionDecor(UIViewController *vc){
    restoreSources(objc_getAssociatedObject(vc,&PinStackSourcesKey));objc_setAssociatedObject(vc,&PinStackSourcesKey,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    NSMapTable *saved=objc_getAssociatedObject(vc,&PinTransparentHostsKey);
    for(UIView *v in saved)v.opaque=[[saved objectForKey:v] boolValue];
    objc_setAssociatedObject(vc,&PinTransparentHostsKey,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
}
static void pinClearAll(UIViewController *vc){
    if(!vc)return;
    if(vc==wcgPinChat)pinStopCollapse();
    NSMutableArray *all=[NSMutableArray arrayWithArray:objc_getAssociatedObject(vc,&PinMountedRowsKey)?:@[]];
    for(UIView *row in (NSArray *)objc_getAssociatedObject(vc,&PinnedKey))if(![all containsObject:row])[all addObject:row];
    for(UIView *row in all)clearPinnedGlass(row);
    objc_setAssociatedObject(vc,&PinMountedRowsKey,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    objc_setAssociatedObject(vc,&PinnedKey,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    pinClearTransitionDecor(vc);pinClearParents(vc);pinLastGoodMount=0;
}
static void updatePinnedGlass(UIViewController *vc,BOOL force){
    if(!vc.isViewLoaded||!vc.view.window||pinRefreshing)return;
    CFTimeInterval now=CACurrentMediaTime();if(!force&&now-pinLastScan<.10)return;pinLastScan=now;
    pinRefreshing=YES;
    @try{
        NSArray<UIView *> *navs=nil;
        NSArray<UIView *> *rows=pinExactRows(vc,&navs);
        pinUpdateCollapseControls(vc,navs);
        NSMutableArray<UIView *> *stack=objc_getAssociatedObject(vc,&PinStackSourcesKey);
        if(!stack){stack=[NSMutableArray array];objc_setAssociatedObject(vc,&PinStackSourcesKey,stack,OBJC_ASSOCIATION_RETAIN_NONATOMIC);}
        NSMutableArray<UIView *> *stackDesired=[NSMutableArray array];
        pinPrepareCollapsed(vc,navs,stackDesired);
        // If a native transition temporarily detaches the common row, retain
        // already suppressed decoration only while still in the verified nav.
        if(pinCollapseActive()||(!stackDesired.count&&pinLastGoodMount>0&&now-pinLastGoodMount<.55)){
            for(UIView *v in stack)if(pinOwningNav(v,vc)&&![stackDesired containsObject:v])[stackDesired addObject:v];
        }
        reconcileSources(stack,stackDesired);pinKeepDecorDark(stack);
        NSMutableArray<UIView *> *cache=pinMountedRows(vc);
        // Only detach/restore rows that actually leave the dedicated tips tree.
        // Do not clear the collapsed row just because an expanded row appears.
        for(UIView *old in [cache copy])if(!pinOwningNav(old,vc)){
            // Preserve a temporarily detached row for the bounded transition.
            // If it is attached somewhere else, restore immediately.
            if(pinCollapseActive()&&!old.window)continue;
            clearPinnedGlass(old);[cache removeObject:old];
        }
        objc_setAssociatedObject(vc,&PinnedKey,[rows copy],OBJC_ASSOCIATION_RETAIN_NONATOMIC);
        NSMutableArray *sources=objc_getAssociatedObject(vc,&PinParentSourcesKey);
        if(!sources){sources=[NSMutableArray array];objc_setAssociatedObject(vc,&PinParentSourcesKey,sources,OBJC_ASSOCIATION_RETAIN_NONATOMIC);}
        NSMutableArray<UIView *> *desired=[NSMutableArray array];
        NSUInteger installed=0;
        for(UIView *row in rows){
            pinApplyRow(row);
            if(pinMounted(row)){installed++;pinRemember(vc,row);}
        }
        pinTransparentHosts(vc,cache);
        if(rows.count&&installed==rows.count){
            pinLastGoodMount=now;
            for(UIView *nav in navs){BOOL hasRow=NO;for(UIView *row in rows)if(isWithin(row,nav)){hasRow=YES;break;}
                if(!hasRow)continue;
                NSMutableArray<UIView *> *backdrops=[NSMutableArray array];pinFindNamed(nav,@"MMMsgTipsTopBackdropView",backdrops,0);
                for(UIView *backdrop in backdrops)if(backdrop.superview==nav&&![desired containsObject:backdrop])[desired addObject:backdrop];
                // The native backdrop can be hidden at the instant of a toggle.
                // Include its verified direct-child class even then.
                for(UIView *child in nav.subviews)if(pinClass(child,@"MMMsgTipsTopBackdropView")&&![desired containsObject:child])[desired addObject:child];
            }
        }else if(pinLastGoodMount>0&&now-pinLastGoodMount<.55){
            // Brief gap while native layout creates/removes the expanded cells.
            // Retain only an already-suppressed dedicated backdrop; never a
            // different window, general nav background or chat table.
            for(UIView *old in sources)if(pinOwningNav(old,vc)&&pinClass(old,@"MMMsgTipsTopBackdropView"))[desired addObject:old];
        }
        if(pinCollapseActive())for(UIView *old in sources){
            if(pinOwningNav(old,vc)&&pinClass(old,@"MMMsgTipsTopBackdropView")&&![desired containsObject:old])[desired addObject:old];
        }
        reconcileSources(sources,desired);pinKeepDecorDark(sources);
        static NSUInteger lastRows=NSUIntegerMax,lastBackdrops=NSUIntegerMax;
        if(lastRows!=rows.count||lastBackdrops!=desired.count){lastRows=rows.count;lastBackdrops=desired.count;NSLog(@"[WCDChatGlassFix 0.4.15] rows=%lu mounted=%lu suppressedBackdrops=%lu",(unsigned long)rows.count,(unsigned long)installed,(unsigned long)desired.count);}
    }@finally{pinRefreshing=NO;}
}

// 0.4.28: bounded transition recorder; no title or unread text or images logged.
static NSMutableArray<NSString *> *wcgTrace;
static NSString *wcgPreviousTrace;
static BOOL wcgTraceLoaded;
static NSTimer *wcgTraceTimer;
static __weak UIViewController *wcgTraceChat;
static __weak UINavigationBar *wcgTraceBar;
static __weak UIView *wcgTraceLeftHost,*wcgTraceRightHost,*wcgTraceLeftPlate,*wcgTraceRightPlate;
static CFTimeInterval wcgTraceStart,wcgTraceLast;
static NSUInteger wcgTraceID,wcgTraceSamples,wcgTraceSlow,wcgTraceMaxGap;
static BOOL wcgTraceEnded;
static NSString *tracePath(void){return [NSTemporaryDirectory() stringByAppendingPathComponent:@"WCG-transition-last.txt"];}
static void traceLoadPrevious(void){
    if(wcgTraceLoaded)return;wcgTraceLoaded=YES;
    NSString *path=tracePath();NSDictionary *attr=[NSFileManager.defaultManager attributesOfItemAtPath:path error:NULL];
    if([attr[NSFileSize] unsignedLongLongValue]<=256000)wcgPreviousTrace=[NSString stringWithContentsOfFile:path encoding:NSUTF8StringEncoding error:NULL];
}
static void traceEvent(NSString *event){
    if(!NSThread.isMainThread)return;
    if(!wcgTrace)wcgTrace=[NSMutableArray array];
    if(wcgTrace.count>=220)[wcgTrace removeObjectAtIndex:0];
    [wcgTrace addObject:[NSString stringWithFormat:@"%8.1fms #%lu %@",wcgTraceStart?(CACurrentMediaTime()-wcgTraceStart)*1000:0,(unsigned long)wcgTraceID,event?:@"-"]];
}
static void traceCheckpoint(void){
    if(!wcgTrace.count)return;
    NSString *data=[wcgTrace componentsJoinedByString:@"\n"],*path=tracePath();
    static dispatch_queue_t queue;static dispatch_once_t once;
    dispatch_once(&once,^{queue=dispatch_queue_create("wcg.trace.io",DISPATCH_QUEUE_SERIAL);});
    dispatch_async(queue,^{[data writeToFile:path atomically:YES encoding:NSUTF8StringEncoding error:NULL];});
}
static UIView *traceSideItem(UINavigationItem *item,BOOL right){
    if(!right)return badgeEntryLeft(item);
    UIView *v=item.rightBarButtonItem.customView;if(v)return v;
    for(UIBarButtonItem *b in item.rightBarButtonItems)if(b.customView)return b.customView;
    return nil;
}
static UIView *tracePlate(UIView *host,UINavigationBar *bar){
    if(!host||!bar||!isWithin(host,bar))return nil;
    for(UIView *v=host.superview;v&&v!=bar;v=v.superview)
        if(named(v,@"UIPlatformGlassInteractionView")||originalGlass(v))return v;
    return nil;
}
static NSString *traceView(UIView *v,UIWindow *win){
    if(!v)return @"nil";
    CALayer *l=v.layer,*p=(CALayer *)l.presentationLayer;
    CGRect r=v.window==win&&win?inRoot(v,win):CGRectZero;
    CGRect pr=p?p.frame:CGRectNull;
    CALayer *rootPresentation=(CALayer *)win.layer.presentationLayer;
    CGRect screenPresentation=CGRectNull;
    if(p&&rootPresentation&&v.window==win){@try{screenPresentation=[p convertRect:p.bounds toLayer:rootPresentation];}@catch(__unused NSException *e){}}
    return [NSString stringWithFormat:@"%@ parent=%@ window=%d screen=%@ model=%@ presentation=%@ presentationScreen=%@ opacity=%.2f/%.2f hidden=%d layerHidden=%d gated=%d suppressed=%d animations=%lu",NSStringFromClass(v.class),NSStringFromClass(v.superview.class)?:@"-",v.window!=nil,NSStringFromCGRect(r),NSStringFromCGRect(l.frame),NSStringFromCGRect(pr),NSStringFromCGRect(screenPresentation),l.opacity,p?p.opacity:l.opacity,v.hidden,l.hidden,objc_getAssociatedObject(l,&SideGateOpacityKey)!=nil,objc_getAssociatedObject(l,&SuppressKey)!=nil,(unsigned long)l.animationKeys.count];
}
static void traceSideState(UINavigationBar *bar,UIWindow *win);
static void traceSample(NSString *stage){
    UINavigationBar *bar=wcgTraceBar;UIViewController *vc=wcgTraceChat;
    if(!bar)return;
    UINavigationController *nav=navForBar(bar);UIWindow *win=bar.window;
    id<UIViewControllerTransitionCoordinator> co=vc.transitionCoordinator?:nav.transitionCoordinator;
    WCGUnreadState *bs=objc_getAssociatedObject(bar,&BadgeKey);
    UIView *currentLeft=traceSideItem(bar.topItem,NO),*currentRight=traceSideItem(bar.topItem,YES);
    traceEvent([NSString stringWithFormat:@"%@ top=%@ itemIsChat=%d hold=%d gesture=%ld interactive=%d progress=%.3f badgeDeparture=%d badgeOwnerIsChat=%d page={%@}",stage,NSStringFromClass(nav.topViewController.class)?:@"-",vc&&bar.topItem==vc.navigationItem,objc_getAssociatedObject(bar,&ChatVisualHoldBarKey)!=nil,(long)nav.interactivePopGestureRecognizer.state,co.isInteractive,co?co.percentComplete:-1.,objc_getAssociatedObject(bar,&BadgeDepartureKey)!=nil,vc&&bs.owner==vc.navigationItem,traceView(vc.isViewLoaded?vc.view:nil,win)]);
    traceEvent([NSString stringWithFormat:@"L plate={%@} host={%@} currentSame=%d R plate={%@} host={%@} currentSame=%d",traceView(wcgTraceLeftPlate,win),traceView(wcgTraceLeftHost,win),currentLeft&&currentLeft==wcgTraceLeftHost,traceView(wcgTraceRightPlate,win),traceView(wcgTraceRightHost,win),currentRight&&currentRight==wcgTraceRightHost]);
    traceEvent([NSString stringWithFormat:@"current L={%@} R={%@} badge={%@} title={%@}",traceView(tracePlate(currentLeft,bar),win),traceView(tracePlate(currentRight,bar),win),traceView(bs.glass,win),traceView(objc_getAssociatedObject(bar,&GlassKey),win)]);
    traceSideState(bar,win);
}
static void traceStop(void){[wcgTraceTimer invalidate];wcgTraceTimer=nil;}
static void traceBegin(UIViewController *vc,UINavigationBar *bar){
    if(!vc||!bar)return;
    traceLoadPrevious();traceStop();wcgTraceID++;wcgTraceStart=wcgTraceLast=CACurrentMediaTime();wcgTraceSamples=0;wcgTraceEnded=NO;
    wcgTraceChat=vc;wcgTraceBar=bar;
    // Only inspect the exact outgoing navigation item; never claim an incoming platter.
    wcgTraceLeftHost=traceSideItem(vc.navigationItem,NO);wcgTraceRightHost=traceSideItem(vc.navigationItem,YES);
    wcgTraceLeftPlate=tracePlate(wcgTraceLeftHost,bar);wcgTraceRightPlate=tracePlate(wcgTraceRightHost,bar);
    traceSample(@"begin");traceCheckpoint();
    wcgTraceTimer=[NSTimer timerWithTimeInterval:.125 repeats:YES block:^(NSTimer *timer){
        if(timer!=wcgTraceTimer)return;
        CFTimeInterval now=CACurrentMediaTime();NSUInteger gap=(NSUInteger)((now-wcgTraceLast)*1000);wcgTraceLast=now;
        wcgTraceMaxGap=MAX(wcgTraceMaxGap,gap);if(gap>250){wcgTraceSlow++;traceEvent([NSString stringWithFormat:@"sample gap=%lums (main-loop delay, not proof of freeze)",(unsigned long)gap]);}
        wcgTraceSamples++;traceSample(@"sample");
        if(wcgTraceSamples%10==0)traceCheckpoint();
        if(wcgTraceSamples>=48||!wcgTraceBar||UIApplication.sharedApplication.applicationState!=UIApplicationStateActive){traceEvent(@"sampling stopped (bounded)");traceCheckpoint();traceStop();}
    }];[[NSRunLoop mainRunLoop] addTimer:wcgTraceTimer forMode:NSRunLoopCommonModes];
}
static void traceFinish(BOOL stayed){
    if(!wcgTraceID||wcgTraceEnded)return;wcgTraceEnded=YES;
    traceSample(stayed?@"finish cancelled":@"finish popped");traceCheckpoint();traceStop();
    NSUInteger token=wcgTraceID;
    dispatch_after(dispatch_time(DISPATCH_TIME_NOW,(int64_t)(.25*NSEC_PER_SEC)),dispatch_get_main_queue(),^{if(token==wcgTraceID){traceSample(@"post finish 250ms");traceCheckpoint();}});
}
static void traceSlow(NSString *stage,CFTimeInterval start){
    if(!start)return;CFTimeInterval ms=(CACurrentMediaTime()-start)*1000;
    if(ms>=24)traceEvent([NSString stringWithFormat:@"slow %@ %.1fms",stage,ms]);
}

// Diagnostic-only change: an explicit button, independent of the pin renderer.
// Never read or export message text, images, account IDs or accessibility labels.
static __weak UIViewController *wcgDiagnosticChat;
static __weak UINavigationController *wcgDiagnosticNav;
static UIButton *wcgDiagnosticButton;
static NSTimer *wcgDiagnosticTimer;
static __weak UIWindow *wcgDiagnosticWindow;
static NSUInteger diagMounts,diagReattaches,diagExports,diagResolveFallbacks;
static UIViewController *diagVisible(UIViewController *vc,UIWindow *win,NSUInteger depth){
    if(!vc||depth>12)return nil;
    UIViewController *presented=vc.presentedViewController;
    if(presented&&!presented.isBeingDismissed&&presented.isViewLoaded&&presented.view.window==win)return diagVisible(presented,win,depth+1)?:presented;
    UIViewController *next=nil;
    if([vc isKindOfClass:UINavigationController.class])next=((UINavigationController *)vc).visibleViewController;
    else if([vc isKindOfClass:UITabBarController.class])next=((UITabBarController *)vc).selectedViewController;
    if(next&&next!=vc){UIViewController *found=diagVisible(next,win,depth+1);if(found)return found;}
    // WeChat may use a private wrapper controller instead of a UITabBarController.
    // Walk only loaded, visible children, never load any inactive tab.
    for(UIViewController *child in [vc.childViewControllers reverseObjectEnumerator]){
        if(child==next||!child.isViewLoaded||child.view.window!=win||child.view.hidden||child.view.alpha<.02)continue;
        CGRect r=[child.view convertRect:child.view.bounds toView:win];
        if(!goodRect(r)||!CGRectIntersectsRect(r,win.bounds))continue;
        UIViewController *found=diagVisible(child,win,depth+1);if(found)return found;
    }
    return vc.isViewLoaded&&vc.view.window==win?vc:nil;
}
static UIViewController *diagCurrent(UIWindow *win){
    if(!win)return nil;
    UIViewController *vc=diagVisible(win.rootViewController,win,0);
    if(vc)return vc;
    vc=wcgDiagnosticNav.topViewController?:wcgDiagnosticChat;
    if(vc.isViewLoaded&&vc.view.window==win){diagResolveFallbacks++;return vc;}
    return nil;
}
static void diagWalk(UIView *v, UIWindow *win, CGRect area, NSMutableString *out, NSUInteger depth, NSUInteger *count, NSUInteger parentID) {
    if(!v||depth>26||*count>=550||v==wcgDiagnosticButton)return;
    CGRect r=inRoot(v,win);
    if(v!=win&&goodRect(r)&&!CGRectIntersectsRect(CGRectInset(area,-8,-8),r)&&v.clipsToBounds)return;
    NSUInteger ident=++(*count);
    CGFloat bg=v.backgroundColor?CGColorGetAlpha(v.backgroundColor.CGColor):0;
    CGFloat border=v.layer.borderColor?CGColorGetAlpha(v.layer.borderColor):0;
    [out appendFormat:@"%lu parent=%lu depth=%lu %@ rect=%@ bounds=%@ hidden=%d alpha=%.2f layerOpacity=%.2f bg=%.2f opaque=%d clips=%d corner=%.1f border=%.1f/%.2f shadow=%.2f mask=%@ tagOwned=%d\n",(unsigned long)ident,(unsigned long)parentID,(unsigned long)depth,NSStringFromClass(v.class),NSStringFromCGRect(r),NSStringFromCGRect(v.bounds),v.hidden,v.alpha,v.layer.opacity,bg,v.opaque,v.clipsToBounds,v.layer.cornerRadius,v.layer.borderWidth,border,v.layer.shadowOpacity,NSStringFromClass(v.layer.mask.class)?:@"-",(pinOwn(v)||v.tag==0x57434748)];
    if([v isKindOfClass:UIVisualEffectView.class]) {
        UIVisualEffect *effect=((UIVisualEffectView *)v).effect;
        [out appendFormat:@"  effect=%@\n",NSStringFromClass(effect.class)?:@"-" ];
        SEL style=NSSelectorFromString(@"style");Method m=effect?class_getInstanceMethod(effect.class,style):NULL;
        if(m&&method_getNumberOfArguments(m)==2){char t[16]={0};method_getReturnType(m,t,sizeof(t));if(!strcmp(t,@encode(NSInteger))||!strcmp(t,@encode(NSUInteger)))[out appendFormat:@"  effectStyle=%lld\n",(long long)((NSInteger(*)(id,SEL))objc_msgSend)(effect,style)];}
    }
    if([v isKindOfClass:UIScrollView.class]){UIScrollView *s=(id)v;[out appendFormat:@"  scroll inset=%@ adjusted=%@ offset=%@ size=%@\n",NSStringFromUIEdgeInsets(s.contentInset),NSStringFromUIEdgeInsets(s.adjustedContentInset),NSStringFromCGPoint(s.contentOffset),NSStringFromCGSize(s.contentSize)];}
    NSUInteger layers=0;for(CALayer *l in v.layer.sublayers){if(++layers>18)break;if([l.delegate isKindOfClass:UIView.class])continue;[out appendFormat:@"  layer %@ frame=%@ hidden=%d opacity=%.2f bg=%.2f mask=%@\n",NSStringFromClass(l.class),NSStringFromCGRect(l.frame),l.hidden,l.opacity,l.backgroundColor?CGColorGetAlpha(l.backgroundColor):0,NSStringFromClass(l.mask.class)?:@"-"];}
    // Record the chat cell itself, not its content subtree. Pin rows may be cells too.
    if(pinInMessageCell(v,win)&&!pinKnown(v,win))return;
    if(v.hidden||v.alpha<.02)return;
    for(UIView *sub in [v.subviews copy])diagWalk(sub,win,area,out,depth+1,count,ident);
}
// 0.5.12: home search and plus only. Native UIGlassEffect; no session card rendering.
static const NSInteger CardTag=0x57434748;
static char CardStateKey,CardScrollOwnerKey;
static __weak UIViewController *cardActivePage;
static __weak UIViewController *cardPendingPage;
static BOOL cardBusy,cardQueued;
static NSUInteger homeSearchFastSkips,homeSearchHeaderChanges,homePlusNativeHandoffs,sideWideHostCopies;
static NSUInteger homePlusCoverageMisses,homePlusFollowups,homePlusPlateChanges;
static NSUInteger homePlusScrollMounts,homePlusNavMounts,homeAppearPrimes,homeSearchEarlyMounts;
static NSUInteger homePlusReturnCaches,homePlusReturnMounts,homePlusReturnHandoffs,homePlusReturnCancels,homePlusReturnMisses;
static char HomeReturnPlusKey;
static NSUInteger contactsPlusMounts,contactsPlusMisses,contactsPlusHostMisses,chatSteadyMounts,chatSteadyNativeKeeps,chatSteadyEmptyBackings,steadyHandoffs,steadyReleases;
static char SteadyGlassKey,SteadyHostsKey,SteadyPrimeKey,SteadyQueuedKey,PlusReturnPendingKey;
static BOOL homeAllowed(void);
@interface WCGCardRecord : NSObject
@property(nonatomic,weak) UIView *host;
@property(nonatomic,strong) UIView *glass;
@property(nonatomic,strong) CALayer *searchDecor;
@property(nonatomic) float searchDecorOpacity;
@property(nonatomic) CGFloat radius;
@property(nonatomic) BOOL searchSibling;
@property(nonatomic,weak) UIView *searchOwner;
@property(nonatomic) NSInteger homeRole; // 1 search, 2 plus
@property(nonatomic) BOOL plusScroll;
@property(nonatomic) CFTimeInterval plusNativeGrace519;
@property(nonatomic,weak) UIBarButtonItem *plusCompactItem522;
@property(nonatomic,strong) NSObject *plusCompactToken522;
@property(nonatomic) BOOL plusCompactSaved522;
@property(nonatomic) BOOL plusCompactPending522;
@end
@implementation WCGCardRecord
@end
@interface WCGCardState : NSObject
@property(nonatomic,strong) NSMutableArray<WCGCardRecord *> *records;
@property(nonatomic,weak) UITableView *homeTable;
@property(nonatomic,weak) UIView *homeSearch;
@property(nonatomic,weak) UIView *searchPlate;
@property(nonatomic,weak) UIView *plusHost;
@property(nonatomic,weak) UIView *scrollPlusHost;
@property(nonatomic) NSUInteger appearToken;
@property(nonatomic,weak) UIView *plusPlate;
@property(nonatomic) BOOL plusCheckPending;
@property(nonatomic) NSUInteger plusCheckToken;
@property(nonatomic) CFTimeInterval lastLocate;
@property(nonatomic) CFTimeInterval lastSearchProbe;
@property(nonatomic) CFTimeInterval lastUpdate;
@end
@implementation WCGCardState
- (instancetype)init{if((self=[super init])){_records=[NSMutableArray array];}return self;}
@end
static BOOL cardRealGlass(UIView *v,NSUInteger depth,NSUInteger *budget){
    if(!v||depth>9||!*budget)return NO;--*budget;
    if([v isKindOfClass:UIVisualEffectView.class]){
        Class cls=NSClassFromString(@"UIGlassEffect");if(cls&&[((UIVisualEffectView *)v).effect isKindOfClass:cls])return YES;
    }
    for(UIView *c in v.subviews)if(cardRealGlass(c,depth+1,budget))return YES;
    return NO;
}
static BOOL cardExistingGlass(UIView *v,NSUInteger depth,NSUInteger *budget){
    if(!v||depth>8||!*budget)return NO;--*budget;
    if(v.tag==CardTag)return NO;
    if([v isKindOfClass:UIVisualEffectView.class]||named(v,@"GlassEffect")||named(v,@"GlassInteraction")||named(v,@"FauxGlass")||named(v,@"GlassContainer"))return YES;
    for(UIView *c in v.subviews)if(cardExistingGlass(c,depth+1,budget))return YES;
    return NO;
}
static UIView *cardNewSurface(CGRect b,CGFloat radius,BOOL *fromWeChat){
    *fromWeChat=NO;
    UIView *native=wcgNativeSurface(b,radius);NSUInteger budget=128;
    // The original factory can be intercepted by another tweak. Verify the
    // actual effect, not merely a wrapper/class name; no blur-only fallback.
    if(native&&cardRealGlass(native,0,&budget)){*fromWeChat=YES;return native;}
    Class cls=NSClassFromString(@"UIGlassEffect");SEL sel=NSSelectorFromString(@"effectWithStyle:");
    Method m=cls?class_getClassMethod(cls,sel):NULL;
    if(!wcgReturnsObject(m)||method_getNumberOfArguments(m)!=3||!wcgArg(m,2,"qQ"))return nil;
    @try{
#if defined(__IPHONE_26_0) && __IPHONE_OS_VERSION_MAX_ALLOWED >= 260000
        NSInteger style=UIGlassEffectStyleRegular;
#else
        NSInteger style=0;
#endif
        id effect=((id(*)(id,SEL,NSInteger))objc_msgSend)(cls,sel,style);
        if(![effect isKindOfClass:cls]||![effect isKindOfClass:UIVisualEffect.class])return nil;
        UIVisualEffectView *glass=[[UIVisualEffectView alloc]initWithEffect:effect];glass.frame=b;
        Class rc=NSClassFromString(@"UICornerRadius"),cc=NSClassFromString(@"UICornerConfiguration");
        SEL fixed=NSSelectorFromString(@"fixedRadius:"),config=NSSelectorFromString(@"configurationWithRadius:"),set=NSSelectorFromString(@"setCornerConfiguration:");
        Method fm=rc?class_getClassMethod(rc,fixed):NULL,cm=cc?class_getClassMethod(cc,config):NULL,sm=class_getInstanceMethod(glass.class,set);
        if(wcgReturnsObject(fm)&&method_getNumberOfArguments(fm)==3&&wcgArg(fm,2,"d")&&wcgReturnsObject(cm)&&method_getNumberOfArguments(cm)==3&&wcgArg(cm,2,"@")&&sm&&method_getNumberOfArguments(sm)==3&&wcgArg(sm,2,"@")){
            char ret[16]={0};method_getReturnType(sm,ret,sizeof(ret));
            if(!strcmp(ret,"v")){id r=((id(*)(id,SEL,CGFloat))objc_msgSend)(rc,fixed,radius);id c=r?((id(*)(id,SEL,id))objc_msgSend)(cc,config,r):nil;if(c){((void(*)(id,SEL,id))objc_msgSend)(glass,set,c);return glass;}}
        }
        // Fail closed rather than use an incorrectly shaped glass surface.
    }@catch(__unused NSException *e){}
    return nil;
}

// Stage 1: only the WeChat conversation home, never other tabs or Moments.
static NSInteger cardKind(UIViewController *vc){return mainPageKind(vc)==1?1:0;}
static BOOL cardVisiblePage(UIViewController *vc){
    if(!vc||!vc.isViewLoaded||!vc.view.window||vc.view.hidden||vc.presentedViewController)return NO;
    UINavigationController *nav=vc.navigationController;if(nav&&nav.topViewController!=vc)return NO;
    UITabBarController *tab=vc.tabBarController;if(tab&&tab.selectedViewController!=vc&&tab.selectedViewController!=nav)return NO;
    return YES;
}
// Restore only the item/property that this record actually changed. A token
// prevents a deferred old-record cleanup from modifying a newly owned item.
static void plusCompactRestore522(WCGCardRecord *r){
    UIBarButtonItem *item=r.plusCompactItem522;NSObject *token=r.plusCompactToken522;BOOL saved=r.plusCompactSaved522;
    r.plusCompactItem522=nil;r.plusCompactToken522=nil;
    if(!item||!token)return;
    dispatch_async(dispatch_get_main_queue(),^{
        if(objc_getAssociatedObject(item,&PlusCompactLease522Key)!=token)return;
        @try{if(emptyBackgroundAPI513(item)&&emptyBackgroundGet513(item))emptyBackgroundSet513(item,saved);}@catch(__unused NSException *e){}
        objc_setAssociatedObject(item,&PlusCompactLease522Key,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);plusCompactRelease522++;
    });
}
static void cardRestoreRecord(WCGCardRecord *r){
    plusCompactRestore522(r);
    [r.glass removeFromSuperview];UIView *h=r.host;
    if(r.searchSibling&&h)unsuppress(h);
    if(r.searchDecor&&r.searchDecor.opacity==0)r.searchDecor.opacity=r.searchDecorOpacity;r.searchDecor=nil;
}
static void cardClear(UIViewController *vc){
    WCGCardState *s=objc_getAssociatedObject(vc,&CardStateKey);NSInteger k=cardKind(vc);
    if(!s.records.count)return;s.plusCheckToken++;s.plusCheckPending=NO;s.plusHost=nil;s.scrollPlusHost=nil;s.plusPlate=nil;s.appearToken++;BOOL prior=cardBusy;cardBusy=YES;[CATransaction begin];[CATransaction setDisableActions:YES];
    @try{for(WCGCardRecord *r in [s.records copy]){cardRestoreRecord(r);if(k)cardRestoreCount[k]++;}[s.records removeAllObjects];}
    @finally{[CATransaction commit];cardBusy=prior;}
}
static BOOL cardOwned(UIView *v){return v.tag==CardTag||v.tag==GlassTag||v.tag==PinnedGlassTag||v.tag==BadgeTag;}
static BOOL cardMask(CALayer *l){return l.mask&&([l.mask isKindOfClass:CAShapeLayer.class]||named(l.mask,@"WXMCPathMask"));}
static BOOL cardIsCell(UIView *v){return [v isKindOfClass:UITableViewCell.class]||[v isKindOfClass:UICollectionViewCell.class];}
static WCGCardRecord *cardFind(WCGCardState *s,UIView *h){for(WCGCardRecord *r in s.records)if(r.host==h)return r;return nil;}
static BOOL cardLayerValid(UIView *canvas,CALayer *l){return l.superlayer==canvas.layer&&![l.delegate isKindOfClass:UIView.class]&&[NSStringFromClass(l.class) isEqualToString:@"CALayer"]&&cardMask(l);}
// Targeted lookup: do not spend the tree budget walking every conversation row.
static void homeLocate(UIView *v,UIView *root,NSMutableArray<UIView *> *tables,NSMutableArray<UIView *> *searches,NSUInteger *budget,NSUInteger depth){
    if(!v||!*budget||depth>24||v.hidden||v.alpha<.03||cardOwned(v))return;--*budget;
    if(named(v,@"MainFrameTableView")&&[v isKindOfClass:UITableView.class]){
        if(![tables containsObject:v])[tables addObject:v];
        UIView *header=((UITableView *)v).tableHeaderView;
        if(header&&isWithin(header,v))homeLocate(header,root,tables,searches,budget,depth+1);
    }
    if(named(v,@"WCSearchBar")){if(![searches containsObject:v])[searches addObject:v];return;}
    if(named(v,@"WXMCCardCanvas"))return;
    if(cardIsCell(v)||[v isKindOfClass:UIImageView.class]||[v isKindOfClass:UILabel.class]||[v isKindOfClass:UITextField.class]||[v isKindOfClass:UIVisualEffectView.class]||[v isKindOfClass:UINavigationBar.class]||[v isKindOfClass:UITabBar.class])return;
    for(UIView *child in v.subviews){if(!*budget)break;homeLocate(child,root,tables,searches,budget,depth+1);}
}
static UIView *homeFindSearchPlate(UIView *v,UIView *root,NSUInteger depth,NSUInteger *budget){
    if(!v||!*budget||depth>10||v.hidden||(v.alpha<.03&&!objc_getAssociatedObject(v.layer,&SuppressKey))||cardOwned(v))return nil;--*budget;
    CGSize z=v.bounds.size;
    if(v.class==UIView.class&&z.height>=28&&z.height<=65&&root.bounds.size.width>=200&&z.width>=root.bounds.size.width*.70){
        if(v.layer.cornerRadius>=12)return v;
        // Cold layout: the known decorative first child of the search stack may
        // receive its radius after sizing. No content/controls are suppressed.
        if([v.superview isKindOfClass:UIStackView.class]&&v.superview.subviews.firstObject==v&&v.subviews.count==0&&v.layer.backgroundColor&&CGColorGetAlpha(v.layer.backgroundColor)>.005&&CGColorGetAlpha(v.layer.backgroundColor)<.35)return v;
    }
    if([v isKindOfClass:UILabel.class]||[v isKindOfClass:UIImageView.class]||([v isKindOfClass:UIControl.class]&&depth>0))return nil;
    for(UIView *c in v.subviews){UIView *found=homeFindSearchPlate(c,root,depth+1,budget);if(found)return found;}
    return nil;
}
static CALayer *homeSearchDecor(UIView *plate){
    UIView *p=plate.superview;if(!p||![p isKindOfClass:UIStackView.class])return nil;
    for(CALayer *l in p.layer.sublayers)if(cardLayerValid(p,l)&&fabs(l.frame.size.width-plate.bounds.size.width)<3&&fabs(l.frame.size.height-plate.bounds.size.height)<3)return l;
    return nil;
}
static BOOL homeAllowed(void){
    NSProcessInfo *p=NSProcessInfo.processInfo;
    return p.operatingSystemVersion.majorVersion>=26&&!UIAccessibilityIsReduceTransparencyEnabled()&&p.thermalState<NSProcessInfoThermalStateSerious;
}
static WCGCardState *homeState(UIViewController *vc){
    if(!vc||!cardKind(vc))return nil;
    WCGCardState *s=objc_getAssociatedObject(vc,&CardStateKey);
    if(!s){s=[WCGCardState new];objc_setAssociatedObject(vc,&CardStateKey,s,OBJC_ASSOCIATION_RETAIN_NONATOMIC);}
    return s;
}
static UIViewController *homeOwner(UIView *v){
    for(UIResponder *r=v;r;r=r.nextResponder){
        if([r isKindOfClass:UIViewController.class]&&cardKind((UIViewController *)r))return (UIViewController *)r;
        if([r isKindOfClass:UIView.class]){UIViewController *vc=[(NSHashTable *)objc_getAssociatedObject(r,&CardScrollOwnerKey) anyObject];if(vc&&cardKind(vc))return vc;}
    }
    return nil;
}
static void homeBind(UIView *v,UIViewController *vc){
    if(!v||!vc)return;NSHashTable *w=objc_getAssociatedObject(v,&CardScrollOwnerKey);
    if(!w){w=[NSHashTable weakObjectsHashTable];objc_setAssociatedObject(v,&CardScrollOwnerKey,w,OBJC_ASSOCIATION_RETAIN_NONATOMIC);}
    if([w anyObject]!=vc){[w removeAllObjects];[w addObject:vc];}
}
static void homeDrop(WCGCardState *s,WCGCardRecord *r){
    if(!r)return;cardRestoreRecord(r);[s.records removeObject:r];cardRestoreCount[1]++;
}
static BOOL homeSearchDecorativeOnly(UIView *v,NSUInteger depth,NSUInteger *budget){
    if(!v||depth>8||!*budget)return NO;--*budget;
    if(cardOwned(v))return YES;
    if([v isKindOfClass:UIControl.class]||[v isKindOfClass:UILabel.class]||[v isKindOfClass:UIImageView.class]||[v isKindOfClass:UITextView.class]||v.isAccessibilityElement)return NO;
    for(UIView *c in v.subviews)if(!homeSearchDecorativeOnly(c,depth+1,budget))return NO;
    return YES;
}
static void homeSearchUpdate(UIView *search,UIViewController *vc,WCGCardState *s){
    if(!search||!vc||!s||!homeAllowed()||!vc.isViewLoaded||!isWithin(search,vc.view))return;
    UITableView *table=s.homeTable;UIView *header=table.tableHeaderView;
    if(table&&!isWithin(search,table))return;
    if(header&&!isWithin(search,header))return;
    if(s.homeSearch!=search){s.homeSearch=search;s.searchPlate=nil;s.lastSearchProbe=0;homeSearchHeaderChanges++;}
    homeBind(search,vc);
    UIView *plate=s.searchPlate;CFTimeInterval now=CACurrentMediaTime();
    BOOL cached=plate&&isWithin(plate,search)&&!plate.hidden&&plate.bounds.size.width>=search.bounds.size.width*.70&&plate.bounds.size.height>=28&&plate.bounds.size.height<=65;
    BOOL probe=!cached||now-s.lastSearchProbe>=.20;
    if(probe){
        NSUInteger b=160;UIView *found=homeFindSearchPlate(search,search,0,&b);s.lastSearchProbe=now;
        if(found)plate=found;else if(!cached)return;
        s.searchPlate=plate;
    }
    if(!plate||!plate.superview)return;
    WCGCardRecord *r=cardFind(s,plate);
    CGRect frame=inRoot(plate,search);
    if(!goodRect(frame)||frame.size.width<search.bounds.size.width*.70)return;
    if(!probe&&r&&r.glass.superview==search&&CGRectEqualToRect(r.glass.frame,frame)&&!r.glass.hidden&&plate.layer.opacity==0&&objc_getAssociatedObject(plate.layer,&SuppressKey)&&(!r.searchDecor||r.searchDecor.opacity==0)){
        homeSearchFastSkips++;homeSearchReuses++;return;
    }
    // The actual background is a decorative UIView in the stack. Keep all
    // stack layout/constraints untouched: one noninteractive sibling at the
    // search-bar level, never an arrangedSubview and no Auto Layout writes.
    if(!r){
        NSUInteger safetyBudget=80,check=128;
        if(!originalOpacity||![plate.superview isKindOfClass:UIStackView.class]||!homeSearchDecorativeOnly(plate,0,&safetyBudget)||cardExistingGlass(plate,0,&check))return;
        BOOL native=NO;UIView *g=cardNewSurface((CGRect){CGPointZero,frame.size},frame.size.height/2,&native);
        if(!g){homeSearchMountFails++;return;}
        r=[WCGCardRecord new];r.host=plate;r.searchOwner=search;r.glass=g;r.searchSibling=YES;r.homeRole=1;r.radius=frame.size.height/2;
        g.tag=CardTag;g.userInteractionEnabled=NO;g.accessibilityElementsHidden=YES;g.frame=frame;g.backgroundColor=UIColor.clearColor;
        [search insertSubview:g atIndex:0];if(g.superview!=search)return;
        [s.records addObject:r];cardMounted[1]++;if(native)cardNative[1]++;else cardSystem[1]++;homeSearchTranslucentHits++;if(UIApplication.sharedApplication.applicationState!=UIApplicationStateActive||!search.window)homeSearchEarlyMounts++;
    }else if(r.glass.superview!=search){[search insertSubview:r.glass atIndex:0];}
    else homeSearchReuses++;
    if(!CGRectEqualToRect(r.glass.frame,frame))r.glass.frame=frame;
    if(!objc_getAssociatedObject(plate.layer,&SuppressKey)){
        NSMutableArray *source=[NSMutableArray array];suppress(plate,source);homeSearchRepaints++;
    }else if(plate.layer.opacity!=0){originalOpacity(plate.layer,@selector(setOpacity:),0);homeSearchRepaints++;}
    // The stack may recreate its decorative layer. Inspect only when needed;
    // the stable source view is protected by the existing scoped opacity hook.
    CALayer *decor=homeSearchDecor(plate);
    if(r.searchDecor!=decor){if(r.searchDecor&&r.searchDecor.opacity==0)r.searchDecor.opacity=r.searchDecorOpacity;r.searchDecor=decor;r.searchDecorOpacity=decor.opacity;}
    if(decor&&decor.opacity!=0){r.searchDecorOpacity=decor.opacity;decor.opacity=0;}
    if(r.glass.hidden)r.glass.hidden=NO;
    for(WCGCardRecord *other in [s.records copy])if(other!=r&&other.homeRole==1)homeDrop(s,other);
    homeSearchPlatesSeen++;homeSearchHits++;
}

static UIView *homeNativePlusPlate(UIView *host){
    for(UIView *v=host.superview;v;v=v.superview){
        if(named(v,@"UIPlatformGlassInteractionView")||originalGlass(v))return v;
        if([v isKindOfClass:UINavigationBar.class]||named(v,@"MainFrameTableView"))break;
    }return nil;
}
// UIKit's interaction view is not itself proof of rendered glass. The
// backing layer can have a stale model frame during scroll/merge. Check
// the precise right-button coverage in both model and presentation trees.
static BOOL homePlusLayerVisible(CALayer *l,CALayer *root){
    for(CALayer *p=l;p;p=p.superlayer){if(p.hidden||p.opacity<.80)return NO;if(p==root)return YES;}
    return NO;
}
static BOOL homePlusLayerCovers(CALayer *l,CALayer *button,CALayer *root){
    if(!l||!button||!root||!homePlusLayerVisible(l,root))return NO;
    @try{
        CGRect a=[l convertRect:l.bounds toLayer:root],b=[button convertRect:button.bounds toLayer:root];
        if(!goodRect(a)||!goodRect(b)||a.size.width>140||a.size.height>70)return NO;
        CGRect overlap=CGRectIntersection(a,b);
        return !CGRectIsNull(overlap)&&overlap.size.width>=b.size.width*.90&&overlap.size.height>=b.size.height*.90;
    }@catch(__unused NSException *e){return NO;}
}
static BOOL homePlusBackingCovers(CALayer *l,UIView *host){
    CALayer *root=host.window.layer,*button=host.layer;
    if(!homePlusLayerCovers(l,button,root))return NO;
    CALayer *p=(CALayer *)l.presentationLayer,*b=(CALayer *)button.presentationLayer,*w=(CALayer *)root.presentationLayer;
    // Never yield on model geometry alone while presentation is unsettled.
    return p&&b&&w&&homePlusLayerCovers(p,b,w);
}
static BOOL homePlusNativeModel519(UIView *plate,UIView *host){
    if(!plate||!host.window||plate.window!=host.window||!isWithin(host,plate)||plate.hidden||plate.layer.hidden||plate.alpha<.80)return NO;
    CALayer *root=host.window.layer;
    if(originalGlass(plate))return homePlusLayerCovers(plate.layer,host.layer,root);
    for(UIView *p=plate.superview;p&&![p isKindOfClass:UINavigationBar.class];p=p.superview){
        if(named(p,@"SwiftUI._UIInheritedView"))for(CALayer *l in p.layer.sublayers){
            if(l.class!=CALayer.class||[l.delegate isKindOfClass:UIView.class])continue;
            if(homePlusLayerCovers(l,host.layer,root))return YES;
        }
        if(named(p,@"NavigationBarPlatterContainer"))break;
    }return NO;
}
static BOOL homePlusNativeDraws(UIView *plate,UIView *host){
    if(!plate||!plate.window||plate.window!=host.window||!isWithin(host,plate)||plate.hidden||plate.layer.hidden||plate.alpha<.80)return NO;
    if(objc_getAssociatedObject(plate.layer,&SideGateOpacityKey)||objc_getAssociatedObject(plate.layer,&SuppressKey))return NO;
    if(originalGlass(plate))return homePlusBackingCovers(plate.layer,host);
    for(UIView *p=plate.superview;p&&![p isKindOfClass:UINavigationBar.class];p=p.superview){
        if(named(p,@"SwiftUI._UIInheritedView"))for(CALayer *l in p.layer.sublayers){
            if(l.class!=CALayer.class||[l.delegate isKindOfClass:UIView.class])continue;
            if(homePlusBackingCovers(l,host))return YES;
        }
        if(named(p,@"NavigationBarPlatterContainer"))break;
    }
    return NO;
}
// Two real WeChat plus buttons: the nav item and the page-owned pull-down header.
// Never attach to a chat bar item or to arbitrary buttons inside conversation cells.
static BOOL homePlusIsScroll(UIView *host,UIViewController *vc){
    if(!host||!vc.isViewLoaded||!isWithin(host,vc.view))return NO;
    for(UIView *p=host.superview;p&&p!=vc.view;p=p.superview){
        if(named(p,@"WAMainFrameTaskBarCloseArea"))return YES;
        if(cardIsCell(p))return NO;
    }return NO;
}
static BOOL homePlusIsItem(UIView *host,UIViewController *vc){
    if(!host||!vc)return NO;
    if(isWithin(host,vc.navigationItem.rightBarButtonItem.customView))return YES;
    for(UIBarButtonItem *item in vc.navigationItem.rightBarButtonItems)if(isWithin(host,item.customView))return YES;
    return NO;
}
static BOOL homePlusIsCurrent(UIView *host,UIViewController *vc){
    if(!host||!vc||!cardKind(vc)||!named(host,@"NewMainFrameRightTopMenuBtn"))return NO;
    if(homePlusIsScroll(host,vc))return YES; // ancestor controls its own visibility/scroll animation
    UINavigationController *nav=vc.navigationController;UINavigationBar *bar=nav.navigationBar;
    if(!homePlusIsItem(host,vc))return NO;
    // A detached, still-owned custom view is safe to prewarm before return.
    if(!host.window&&!isWithin(host,bar))return YES;
    if(!bar||nav.topViewController!=vc||bar.topItem!=vc.navigationItem||!isWithin(host,bar))return NO;
    if(!objc_getAssociatedObject(bar,&ChatVisualHoldBarKey))return YES;
    // Short/empty chat has its own page pair, no shared-platter gate.
    // Only the positively identified incoming home item may render here.
    if(objc_getAssociatedObject(bar,&PlusLiveItem520Key)!=vc.navigationItem)return NO;
    for(UIView *v=host;v&&v!=bar;v=v.superview)if(objc_getAssociatedObject(v.layer,&SideGateOpacityKey))return NO;
    return YES;
}
static void homePlusSync(UIView *host,UIViewController *vc,WCGCardState *s);
static void homePlusScheduleChecks(UIView *host,UIViewController *vc,WCGCardState *s){
    if(s.plusCheckPending)return;
    s.plusCheckPending=YES;NSUInteger token=++s.plusCheckToken;
    __weak UIView *weakHost=host;__weak UIViewController *weakVC=vc;__weak WCGCardState *weakState=s;
    // A finite follow-up only when ownership/visibility changes, not a timer.
    // UIKit can commit the backing presentation after the layout callback.
    const NSTimeInterval delays[]={.016,.05,.12};
    for(NSUInteger i=0;i<3;i++){
        BOOL last=i==2;
        dispatch_after(dispatch_time(DISPATCH_TIME_NOW,(int64_t)(delays[i]*NSEC_PER_SEC)),dispatch_get_main_queue(),^{
            WCGCardState *state=weakState;UIView *h=weakHost;UIViewController *page=weakVC;
            if(!state||state.plusCheckToken!=token)return;
            if(h&&page&&state.plusHost==h&&homePlusIsCurrent(h,page)){homePlusFollowups++;homePlusSync(h,page,state);}
            if(last)state.plusCheckPending=NO;
        });
    }
}
// Standalone only: never override a real group or a wide merged platter.
// Use the same public per-item background API as the stable short-chat path.
static UIBarButtonItem *plusCompactItem522(UIView *host,UIViewController *vc,UIView *plate){
    if(!host||!vc||(plate&&plate.bounds.size.width>65)||!homePlusIsItem(host,vc))return nil;
    UINavigationItem *n=vc.navigationItem;NSArray<UIBarButtonItem *> *items=n.rightBarButtonItems;
    if(items.count>1)return nil;
    UIBarButtonItem *item=n.rightBarButtonItem?:items.firstObject;
    if(!item||!isWithin(host,item.customView)||!emptyBackgroundAPI513(item))return nil;
    SEL groupSel=NSSelectorFromString(@"buttonGroup"),itemsSel=NSSelectorFromString(@"barButtonItems");
    @try{if([item respondsToSelector:groupSel]){
        id group=((id(*)(id,SEL))objc_msgSend)(item,groupSel);
        if(group){if(![group respondsToSelector:itemsSel])return nil;
            id members=((id(*)(id,SEL))objc_msgSend)(group,itemsSel);
            if(![members isKindOfClass:NSArray.class]||[(NSArray *)members count]>1)return nil;}
    }}@catch(__unused NSException *e){return nil;}
    return item;
}
// Acquire the one public compact-background lease outside UIKit layout.
// Return handoff uses this same lease before removing its page proxy.
static BOOL plusCompactAcquire523(UIView *host,UIViewController *page,WCGCardRecord *record,UIBarButtonItem *item){
    if(!host||!page||!record||!item||!host.window||record.glass.superview!=host||!homePlusIsCurrent(host,page))return NO;
    // A previously acquired, still-valid lease needs no UIKit mutation and
    // can be used at the finish transaction itself. New leases wait until
    // all animation/lifecycle stacks have unwound.
    if(record.plusCompactToken522&&record.plusCompactItem522==item&&objc_getAssociatedObject(item,&PlusCompactLease522Key)==record.plusCompactToken522&&emptyBackgroundGet513(item))return YES;
    if(visualFinishing||visualBarLayout518||page.transitionCoordinator||page.navigationController.transitionCoordinator)return NO;
    if(record.plusCompactToken522){
        if(record.plusCompactItem522!=item||objc_getAssociatedObject(item,&PlusCompactLease522Key)!=record.plusCompactToken522)return NO;
        BOOL prior=cardBusy;cardBusy=YES;[CATransaction begin];[CATransaction setDisableActions:YES];
        @try{emptyBackgroundSet513(item,YES);return emptyBackgroundGet513(item);}
        @catch(__unused NSException *e){return NO;}
        @finally{[CATransaction commit];cardBusy=prior;}
    }
    if(objc_getAssociatedObject(item,&PlusCompactLease522Key))return NO;
    BOOL prior=cardBusy;cardBusy=YES;[CATransaction begin];[CATransaction setDisableActions:YES];
    @try{
        BOOL saved=emptyBackgroundGet513(item);NSObject *token=[NSObject new];
        record.plusCompactItem522=item;record.plusCompactSaved522=saved;record.plusCompactToken522=token;
        objc_setAssociatedObject(item,&PlusCompactLease522Key,token,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
        emptyBackgroundSet513(item,YES);
        if(!emptyBackgroundGet513(item)){plusCompactRestore522(record);return NO;}
        plusCompactOwn522++;return YES;
    }@catch(__unused NSException *e){plusCompactRestore522(record);return NO;}
    @finally{[CATransaction commit];cardBusy=prior;}
}
static void plusCompactRequest522(UIView *host,UIViewController *vc,WCGCardState *s,WCGCardRecord *r){
    if(r.plusCompactPending522||r.plusCompactToken522||!host.window||vc.transitionCoordinator||vc.navigationController.transitionCoordinator)return;
    r.plusCompactPending522=YES;
    __weak UIView *wh=host;__weak UIViewController *wv=vc;__weak WCGCardState *ws=s;__weak WCGCardRecord *wr=r;
    dispatch_async(dispatch_get_main_queue(),^{
        UIView *h=wh;UIViewController *page=wv;WCGCardState *state=ws;WCGCardRecord *record=wr;
        if(!record)return;record.plusCompactPending522=NO;
        if(!h||!page||!state||cardFind(state,h)!=record||!homeAllowed()||!homePlusIsCurrent(h,page)||!h.window||record.glass.superview!=h||objc_getAssociatedObject(page,&PlusReturnOwner519Key))return;
        UINavigationBar *bar=page.navigationController.navigationBar;
        if(objc_getAssociatedObject(bar,&ChatVisualHoldBarKey)||page.navigationController.transitionCoordinator||page.transitionCoordinator)return;
        UIBarButtonItem *item=plusCompactItem522(h,page,homeNativePlusPlate(h));
        if(!item||objc_getAssociatedObject(item,&PlusCompactLease522Key))return;
        [CATransaction begin];[CATransaction setDisableActions:YES];
        @try{if(plusCompactAcquire523(h,page,record,item))record.glass.hidden=NO;}@finally{[CATransaction commit];}
    });
}
static void homePlusUpdate(UIView *host,UIViewController *vc,WCGCardState *s){
    if(!host||!vc||!s||!homeAllowed()||!named(host,@"NewMainFrameRightTopMenuBtn")||!homePlusIsCurrent(host,vc))return;
    homeBind(host,vc);BOOL scroll=homePlusIsScroll(host,vc);
    BOOL ownerChanged=(scroll?s.scrollPlusHost:s.plusHost)!=host;
    if(scroll)s.scrollPlusHost=host;
    else if(ownerChanged){s.plusCheckToken++;s.plusCheckPending=NO;s.plusHost=host;s.plusPlate=nil;}
    CGSize z=host.bounds.size;
    if(z.width<36||z.width>64||z.height<32||z.height>60)return;
    WCGCardRecord *r=cardFind(s,host);UIView *plate=scroll?nil:homeNativePlusPlate(host);
    BOOL plateChanged=!scroll&&s.plusPlate!=plate;if(!scroll)s.plusPlate=plate;if(plateChanged)homePlusPlateChanges++;
    // The scrolling header has no UIKit platter. Its own verified glass is
    // continuously visible whenever its native host is visible.
    BOOL nativeDraws=!scroll&&homePlusNativeDraws(plate,host);
    // Prewarm even if UIKit is drawing now; never allocate a replacement at
    // the instant its shared platter disappears. Keep only one backup.
    BOOL mounted=NO;
    if(!r){NSUInteger budget=90;if(cardExistingGlass(host,0,&budget))return;
        BOOL native=NO;UIView *g=cardNewSurface((CGRect){CGPointZero,z},MIN(z.width,z.height)/2,&native);if(!g)return;
        r=[WCGCardRecord new];r.host=host;r.glass=g;r.homeRole=2;r.plusScroll=scroll;r.radius=MIN(z.width,z.height)/2;
        g.tag=CardTag;g.userInteractionEnabled=NO;g.accessibilityElementsHidden=YES;g.backgroundColor=UIColor.clearColor;g.frame=host.bounds;
        g.hidden=nativeDraws;g.autoresizingMask=UIViewAutoresizingFlexibleWidth|UIViewAutoresizingFlexibleHeight;
        [host insertSubview:g atIndex:0];if(g.superview!=host)return;
        [s.records addObject:r];cardMounted[1]++;if(native)cardNative[1]++;else cardSystem[1]++;homePlusMounts++;if(scroll)homePlusScrollMounts++;else homePlusNavMounts++;mounted=YES;
    }else if(r.glass.superview!=host)[host insertSubview:r.glass atIndex:0];
    if(!CGRectEqualToRect(r.glass.frame,host.bounds))r.glass.frame=host.bounds;
    // During return the page proxy is the single supplemental visual owner.
    // Never let the host backup independently flash underneath it.
    UIView *returnOwner=scroll?nil:objc_getAssociatedObject(vc,&PlusReturnOwner519Key);
    BOOL proxyOwns=returnOwner.superview==vc.view&&!returnOwner.hidden;
    UIBarButtonItem *compact=scroll?nil:plusCompactItem522(host,vc,plate);
    // A lease survives momentary backing/model loss on the exact same item.
    // Release immediately on a positively identified group/wide plate, or
    // item replacement. Restoration itself is deferred outside layout.
    BOOL groupOrWide=!scroll&&(vc.navigationItem.rightBarButtonItems.count>1||(plate&&plate.bounds.size.width>65));
    if(r.plusCompactToken522&&(groupOrWide||!homePlusIsItem(host,vc)||!isWithin(host,r.plusCompactItem522.customView)))plusCompactRestore522(r);
    BOOL ownsCompact=!scroll&&r.plusCompactToken522!=nil&&!groupOrWide;
    // A declared group can still be compact while the search control is not
    // visible. Do not hide the bridge on the item count alone.
    BOOL widePlate=plate&&plate.bounds.size.width>65;
    BOOL wideNative=widePlate&&(nativeDraws||homePlusNativeModel519(plate,host));
    BOOL desiredHidden=proxyOwns||(!ownsCompact&&(nativeDraws||wideNative));
    if(compact&&!ownsCompact&&!proxyOwns)plusCompactRequest522(host,vc,s,r);
    if(proxyOwns&&!nativeDraws)plusBackupHeld519++;
    // Ignore a transient missing presentation sample immediately after a
    // verified native handoff, but never mask an actually empty model backing.
    CFTimeInterval now=CACurrentMediaTime();
    // Remember a *verified* native frame, not simply a wide interaction view.
    // A missing presentation sample must not create a second round glass.
    // An actually empty model falls back immediately; no indefinite lease.
    if(!scroll&&nativeDraws)r.plusNativeGrace519=now+.20;
    if(plateChanged&&!nativeDraws)r.plusNativeGrace519=0;
    BOOL grace=!scroll&&!ownsCompact&&!nativeDraws&&!proxyOwns&&now<r.plusNativeGrace519&&homePlusNativeModel519(plate,host);
    if(grace){desiredHidden=YES;plusModelGrace519++;plusNativeGraceKeeps520++;}
    BOOL changed=r.glass.hidden!=desiredHidden;
    if(changed){r.glass.hidden=desiredHidden;homePlusNativeHandoffs++;}
    if(nativeDraws)homePlusNativeKeeps++;else if(plate)homePlusCoverageMisses++;
    for(WCGCardRecord *other in [s.records copy])if(other!=r&&other.homeRole==2&&other.plusScroll==scroll)homeDrop(s,other);
    if(!scroll&&(changed||mounted||ownerChanged||plateChanged||grace))homePlusScheduleChecks(host,vc,s);
}
static void homePlusSync(UIView *host,UIViewController *vc,WCGCardState *s){
    if(cardBusy||!NSThread.isMainThread||!homePlusIsCurrent(host,vc))return;
    cardBusy=YES;[CATransaction begin];[CATransaction setDisableActions:YES];
    @try{homePlusUpdate(host,vc,s);}@catch(__unused NSException *e){}@finally{[CATransaction commit];cardBusy=NO;}
}

static void homePrimePlus(UIView *v,UIViewController *vc,WCGCardState *s,NSUInteger depth,NSUInteger *budget){
    if(!v||!*budget||depth>24||cardOwned(v))return;--*budget;
    if(named(v,@"NewMainFrameRightTopMenuBtn")){homePlusUpdate(v,vc,s);return;}
    if(cardIsCell(v)||[v isKindOfClass:UIImageView.class]||[v isKindOfClass:UILabel.class]||[v isKindOfClass:UIVisualEffectView.class])return;
    for(UIView *c in v.subviews)homePrimePlus(c,vc,s,depth+1,budget);
}
static void cardPrepare(UIViewController *vc,BOOL early){
    if(!cardKind(vc)||cardBusy||!vc.isViewLoaded||UIApplication.sharedApplication.applicationState==UIApplicationStateBackground)return;
    if(!early&&!cardVisiblePage(vc))return;
    if(!homeAllowed()){cardClear(vc);return;}
    if(cardVisiblePage(vc)){if(cardActivePage&&cardActivePage!=vc)cardClear(cardActivePage);cardActivePage=vc;}
    WCGCardState *s=homeState(vc);if(!s)return;
    CFTimeInterval now=CACurrentMediaTime();if(!early&&s.lastUpdate>0&&now-s.lastUpdate<.075)return;s.lastUpdate=now;
    cardBusy=YES;[CATransaction begin];[CATransaction setDisableActions:YES];
    @try{
        UIView *root=vc.view;UITableView *table=s.homeTable;UIView *search=s.homeSearch;
        // Cache the actual table and header. No offscreen teardown and no full
        // scan on scrolling. Re-discover only if the view identity changes.
        BOOL missingTable=!table||!isWithin(table,root);
        BOOL missingSearch=!search||!isWithin(search,root)||(table.tableHeaderView&&!isWithin(search,table.tableHeaderView));
        if((missingTable||missingSearch)&&(early||now-s.lastLocate>=.20)){s.lastLocate=now;
            NSMutableArray<UIView *> *tables=[NSMutableArray array],*searches=[NSMutableArray array];NSUInteger budget=650;
            homeLocate(root,root,tables,searches,&budget,0);cardScans[1]++;homeTablesSeen+=tables.count;homeSearchBarsSeen+=searches.count;
            UITableView *foundTable=(UITableView *)tables.firstObject;if(foundTable||missingTable)table=foundTable;
            UIView *header=table.tableHeaderView;search=nil;
            for(UIView *candidate in searches)if((!table||isWithin(candidate,table))&&(!header||isWithin(candidate,header))){search=candidate;break;}
            s.homeTable=table;
            if(table)homeBind(table,vc);
        }
        if(search)homeSearchUpdate(search,vc,s);
        if(s.scrollPlusHost&&homePlusIsScroll(s.scrollPlusHost,vc))homePlusUpdate(s.scrollPlusHost,vc,s);
        else if(table){
            // The taskbar is a direct table child in the current WeChat build.
            for(UIView *child in table.subviews)if(named(child,@"WAMainFrameTopHeaderView")){NSUInteger b=260;homePrimePlus(child,vc,s,0,&b);break;}
        }
        UINavigationBar *bar=vc.navigationController.navigationBar;
        if(s.plusHost&&homePlusIsCurrent(s.plusHost,vc))homePlusUpdate(s.plusHost,vc,s);
        else if(bar){
            // Prefer the navigation item's exact custom view to scanning UIKit.
            for(UIBarButtonItem *item in vc.navigationItem.rightBarButtonItems){NSUInteger b=40;homePrimePlus(item.customView,vc,s,0,&b);}
            if(!s.plusHost||!homePlusIsCurrent(s.plusHost,vc)){NSUInteger plusBudget=240;homePrimePlus(bar,vc,s,0,&plusBudget);}
        }
        for(WCGCardRecord *r in [s.records copy])if(!r.host||(!isWithin(r.host,root)&&!(r.homeRole==2&&(isWithin(r.host,bar)||homePlusIsItem(r.host,vc)))))homeDrop(s,r);
    }@catch(__unused NSException *e){cardClear(vc);}
    @finally{[CATransaction commit];cardBusy=NO;}
}
static void cardUpdate(UIViewController *vc){cardPrepare(vc,NO);}
// Finite lifecycle priming; no polling. Retry only on the first appearance
// or return, while WeChat builds the header and UIKit swaps nav items.
static void homeAppearPrime(UIViewController *vc){
    if(!vc||!vc.isViewLoaded||!cardKind(vc))return;
    WCGCardState *s=homeState(vc);if(!s)return;
    homeAppearPrimes++;NSUInteger token=++s.appearToken;
    cardPrepare(vc,YES);
    if(s.homeSearch&&!s.searchPlate&&!cardBusy){[s.homeSearch layoutIfNeeded];cardPrepare(vc,YES);}
    __weak UIViewController *weak=vc;__weak WCGCardState *weakState=s;
    const NSTimeInterval delays[]={0,.035,.12,.28};
    for(NSUInteger i=0;i<4;i++)dispatch_after(dispatch_time(DISPATCH_TIME_NOW,(int64_t)(delays[i]*NSEC_PER_SEC)),dispatch_get_main_queue(),^{
        UIViewController *page=weak;WCGCardState *state=weakState;
        if(!page||!state||state.appearToken!=token||!cardVisiblePage(page))return;
        cardPrepare(page,YES);
    });
}
static void cardSchedule(UIViewController *vc){
    if(!cardKind(vc)||cardBusy||!cardVisiblePage(vc))return;
    WCGCardState *state=objc_getAssociatedObject(vc,&CardStateKey);
    if(state.lastUpdate>0&&CACurrentMediaTime()-state.lastUpdate<.075)return;
    cardPendingPage=vc;if(cardQueued)return;cardQueued=YES;
    dispatch_async(dispatch_get_main_queue(),^{cardQueued=NO;UIViewController *page=cardPendingPage;cardPendingPage=nil;cardUpdate(page);});
}
static void cardPendingTick(UIViewController *vc){
    // Keep cached header and plus on the home controller while a
    // chat covers it. Off-window layers are not rendered. Do not restore the
    // old background on push or while the user scrolls.
    if(cardActivePage&&!homeAllowed()){cardClear(cardActivePage);return;}
    if(cardPendingPage&&cardVisiblePage(cardPendingPage))cardSchedule(cardPendingPage);else cardPendingPage=nil;
}
static NSMutableDictionary<NSString *,NSValue *> *cardLayoutIMPs;
static void homeComponentLayout(UIView *v,NSString *name){
    if(cardBusy||!NSThread.isMainThread)return;
    UIViewController *vc=homeOwner(v);
    if(!vc&&[name isEqualToString:@"NewMainFrameRightTopMenuBtn"]){
        for(UIView *p=v.superview;p;p=p.superview)if([p isKindOfClass:UINavigationBar.class]){vc=navForBar((UINavigationBar *)p).topViewController;break;}
    }
    if(!vc||!vc.isViewLoaded||!cardKind(vc))return;
    if(!homeAllowed()){if(cardActivePage==vc)cardClear(vc);return;}
    if([name isEqualToString:@"MainFrameTableView"]){
        if(isWithin(v,vc.view)){WCGCardState *s=homeState(vc);s.homeTable=(UITableView *)v;homeBind(v,vc);
            if(s.plusHost)homePlusSync(s.plusHost,vc,s);
            if(s.scrollPlusHost)homePlusSync(s.scrollPlusHost,vc,s);
            if((!s.homeSearch||!s.searchPlate)&&(!s.lastUpdate||CACurrentMediaTime()-s.lastUpdate>=.05))cardPrepare(vc,YES);else cardUpdate(vc);
        }return;
    }
    WCGCardState *s=homeState(vc);if(!s)return;
    if(!isWithin(v,vc.view)&&!isWithin(v,vc.navigationController.navigationBar))return;
    if(cardVisiblePage(vc))cardActivePage=vc;
    cardBusy=YES;[CATransaction begin];[CATransaction setDisableActions:YES];
    @try{
        if([name isEqualToString:@"WCSearchBar"])homeSearchUpdate(v,vc,s);
        else if([name isEqualToString:@"NewMainFrameRightTopMenuBtn"])homePlusUpdate(v,vc,s);
    }@catch(__unused NSException *e){}@finally{[CATransaction commit];cardBusy=NO;}
}
static void cardInstallHooks(void){
    if(!cardLayoutIMPs)cardLayoutIMPs=[NSMutableDictionary new];
    for(NSString *name in @[@"MainFrameTableView",@"WCSearchBar",@"NewMainFrameRightTopMenuBtn"]){
        Class cls=NSClassFromString(name);if(!cls)continue;
        NSArray *selectors=([name isEqualToString:@"WCSearchBar"]||[name isEqualToString:@"NewMainFrameRightTopMenuBtn"])?@[@"layoutSubviews",@"didMoveToWindow",@"didMoveToSuperview"]:@[@"layoutSubviews",@"didMoveToWindow"];
        for(NSString *selName in selectors){NSString *key=[NSString stringWithFormat:@"%@/%@",name,selName];if(cardLayoutIMPs[key])continue;
            SEL sel=NSSelectorFromString(selName);Method m=class_getInstanceMethod(cls,sel);if(!m||method_getNumberOfArguments(m)!=2)continue;char ret[8]={0};method_getReturnType(m,ret,sizeof(ret));if(strcmp(ret,"v"))continue;
            IMP prior=method_getImplementation(m);IMP rep=imp_implementationWithBlock(^(UIView *v){((void(*)(id,SEL))prior)(v,sel);homeComponentLayout(v,name);});
            if(!class_addMethod(cls,sel,rep,method_getTypeEncoding(m)))method_setImplementation(m,rep);cardLayoutIMPs[key]=[NSValue valueWithPointer:(const void *)rep];
        }
    }
}

static NSString *diagReport(UIViewController *vc,UIWindow *base){
    UINavigationBar *bar=vc.navigationController.navigationBar;
    if(!bar&&[vc isKindOfClass:UINavigationController.class])bar=((UINavigationController *)vc).navigationBar;
    if(!bar&&wcgDiagnosticNav.navigationBar.window==base)bar=wcgDiagnosticNav.navigationBar;
    NSMutableString *out=[NSMutableString stringWithFormat:@"WCDChatGlassFix 0.5.23 diagnostic\nOS=%@ chatClass=%@ baseWindow=%@\n",NSProcessInfo.processInfo.operatingSystemVersionString,NSStringFromClass(vc.class),NSStringFromClass(base.class)];
    [out appendFormat:@"diagWindowMode=1 mounts=%lu reattaches=%lu exports=%lu fallback=%lu\n",(unsigned long)diagMounts,(unsigned long)diagReattaches,(unsigned long)diagExports,(unsigned long)diagResolveFallbacks];
    [out appendFormat:@"diagnosticPage=%@ sideCopies=SHARED_GATE traceID=%lu samples=%lu slowGaps=%lu maxGapMs=%lu\n",isChat(vc)?@"chat":(mainPageKind(vc)>0?@"main":@"window"),(unsigned long)wcgTraceID,(unsigned long)wcgTraceSamples,(unsigned long)wcgTraceSlow,(unsigned long)wcgTraceMaxGap];
    [out appendFormat:@"homeTitleHostMounts=%lu homeScrollMounts=%lu homeTitleOpacitySyncs=%lu rightEntryStarts=%lu rightEntryHits=%lu rightEntryClamps=%lu rightEntryAnimDrops=%lu rightEntryEnds=%lu rightEntryPeak=%.2fx%.2f\n",(unsigned long)homeTitleHostMounts,(unsigned long)homeScrollMounts,(unsigned long)homeTitleOpacitySyncs,(unsigned long)rightEntryStarts,(unsigned long)rightEntryHits,(unsigned long)rightEntryClamps,(unsigned long)rightEntryAnimDrops,(unsigned long)rightEntryEnds,rightEntryPeakWidth,rightEntryPeakHeight];
    [out appendFormat:@"sideMounts=%lu sideFallbacks=%lu sideRootGates=%lu sideNodeGates=%lu sideReasserts=%lu sideReleases=%lu sideActive=%lu sideRetired=%lu\n",(unsigned long)sideMounts,(unsigned long)sideFallbacks,(unsigned long)sideRootGates,(unsigned long)sideNodeGates,(unsigned long)sideReasserts,(unsigned long)sideReleases,(unsigned long)sideActiveCount(bar),(unsigned long)[(NSHashTable *)objc_getAssociatedObject(bar,&SideRetiredKey) count]];
    [out appendFormat:@"foldVisits=%lu foldTitleMounts=%lu foldBackMounts=%lu foldBackMisses=%lu foldBadgeMoves=%lu\n",(unsigned long)foldVisits,(unsigned long)foldTitleMounts,(unsigned long)foldBackMounts,(unsigned long)foldBackMisses,(unsigned long)foldBadgeMoves];
    [out appendFormat:@"foldReturnCaches=%lu foldReturnPrepares=%lu foldReturnHandoffs=%lu foldReturnBackMounts=%lu foldReturnFallbacks=%lu\n",(unsigned long)foldReturnCaches,(unsigned long)foldReturnPrepares,(unsigned long)foldReturnHandoffs,(unsigned long)foldReturnBackMounts,(unsigned long)foldReturnFallbacks];
    [out appendFormat:@"homeSearchHits=%lu foldDeepHits=%lu foldArrowFallbacks=%lu\n",(unsigned long)homeSearchHits,(unsigned long)foldDeepHits,(unsigned long)foldArrowFallbacks];
    [out appendFormat:@"cardPage=1 sessionCards=REMOVED scans=%lu mounts=%lu native=%lu system=%lu restores=%lu\n",(unsigned long)cardScans[1],(unsigned long)cardMounted[1],(unsigned long)cardNative[1],(unsigned long)cardSystem[1],(unsigned long)cardRestoreCount[1]];
    WCGCardState *cards=objc_getAssociatedObject(vc,&CardStateKey);
    [out appendFormat:@"homeTablesSeen=%lu homeSearchBarsSeen=%lu homeSearchPlatesSeen=%lu homeSearchMountFails=%lu foldNativeKeeps=%lu\n",(unsigned long)homeTablesSeen,(unsigned long)homeSearchBarsSeen,(unsigned long)homeSearchPlatesSeen,(unsigned long)homeSearchMountFails,(unsigned long)foldNativeKeeps];
    [out appendFormat:@"homeSearchTranslucentHits=%lu foldSteadyMounts=%lu foldSteadyReleases=%lu foldSteadyMisses=%lu\n",(unsigned long)homeSearchTranslucentHits,(unsigned long)foldSteadyMounts,(unsigned long)foldSteadyReleases,(unsigned long)foldSteadyMisses];
    [out appendFormat:@"homeSearchReuses=%lu homeSearchRepaints=%lu homePlusMounts=%lu homePlusNativeKeeps=%lu\n",(unsigned long)homeSearchReuses,(unsigned long)homeSearchRepaints,(unsigned long)homePlusMounts,(unsigned long)homePlusNativeKeeps];
    [out appendFormat:@"homePlusScrollMounts=%lu homePlusNavMounts=%lu homeAppearPrimes=%lu homeSearchEarlyMounts=%lu\n",(unsigned long)homePlusScrollMounts,(unsigned long)homePlusNavMounts,(unsigned long)homeAppearPrimes,(unsigned long)homeSearchEarlyMounts];
    [out appendFormat:@"homeSearchFastSkips=%lu homeSearchHeaderChanges=%lu homePlusNativeHandoffs=%lu homePlusCoverageMisses=%lu homePlusFollowups=%lu homePlusPlateChanges=%lu sideWideHostCopies=%lu\n",(unsigned long)homeSearchFastSkips,(unsigned long)homeSearchHeaderChanges,(unsigned long)homePlusNativeHandoffs,(unsigned long)homePlusCoverageMisses,(unsigned long)homePlusFollowups,(unsigned long)homePlusPlateChanges,(unsigned long)sideWideHostCopies];
    [out appendFormat:@"contactsPlusMounts=%lu contactsPlusMisses=%lu contactsPlusHostMisses=%lu chatSteadyMounts=%lu chatSteadyNativeKeeps=%lu chatSteadyEmptyBackings=%lu steadyHandoffs=%lu steadyReleases=%lu\n",(unsigned long)contactsPlusMounts,(unsigned long)contactsPlusMisses,(unsigned long)contactsPlusHostMisses,(unsigned long)chatSteadyMounts,(unsigned long)chatSteadyNativeKeeps,(unsigned long)chatSteadyEmptyBackings,(unsigned long)steadyHandoffs,(unsigned long)steadyReleases];
    [out appendFormat:@"homePlusReturnCaches=%lu homePlusReturnMounts=%lu homePlusReturnHandoffs=%lu homePlusReturnCancels=%lu homePlusReturnMisses=%lu\n",(unsigned long)homePlusReturnCaches,(unsigned long)homePlusReturnMounts,(unsigned long)homePlusReturnHandoffs,(unsigned long)homePlusReturnCancels,(unsigned long)homePlusReturnMisses];
    [out appendFormat:@"emptyPageMounts=%lu emptyPageReleases=%lu emptyPageMisses=%lu emptyPageBypasses=%lu emptyPageGeometryUpdates=%lu emptyPagePublicHides=%lu emptyPageActive=%d steadyMergedYields=%lu steadyDeferredRuns=%lu plusReturnReady=%lu plusReturnDeferred=%lu plusReturnTimeouts=%lu\n",(unsigned long)emptyPageMounts,(unsigned long)emptyPageReleases,(unsigned long)emptyPageMisses,(unsigned long)emptyPageBypasses,(unsigned long)emptyPageGeometryUpdates,(unsigned long)emptyPagePublicHides,objc_getAssociatedObject(vc,&EmptyPageStateKey)!=nil,(unsigned long)steadyMergedYields,(unsigned long)steadyDeferredRuns,(unsigned long)plusReturnReady,(unsigned long)plusReturnDeferred,(unsigned long)plusReturnTimeouts];
    [out appendFormat:@"emptyEarlyMounts=%lu emptyEntryPrimes=%lu emptyLastMountMs=%.1f plusUnsettled=%lu plusReused=%lu\n",(unsigned long)emptyEarlyMounts515,(unsigned long)emptyEntryPrimes515,emptyLastMountMs515,(unsigned long)plusUnsettled515,(unsigned long)plusReuse515];
    [out appendFormat:@"emptyHoldStarts=%lu emptyHoldTitleMoves=%lu emptyHoldCancels=%lu emptyHoldFinishes=%lu plusPromotions=%lu plusAlignedWaits=%lu\n",(unsigned long)emptyHoldStarts516,(unsigned long)emptyHoldTitleMoves516,(unsigned long)emptyHoldCancels516,(unsigned long)emptyHoldFinishes516,(unsigned long)plusPromotions516,(unsigned long)plusAlignedWaits516];
    [out appendFormat:@"shortPairMounts=%lu shortBackingChecks=%lu plusOwnerYields=%lu plusBackupHeld=%lu plusModelGrace=%lu\n",(unsigned long)shortPairMounts519,(unsigned long)shortBackingChecks519,(unsigned long)plusOwnerYields519,(unsigned long)plusBackupHeld519,(unsigned long)plusModelGrace519];
    [out appendFormat:@"shortEarlyProofs=%lu shortEarlyMounts=%lu plusLivePrimes=%lu plusHostCommits=%lu plusNativeGraceKeeps=%lu\n",(unsigned long)shortEarlyProofs520,(unsigned long)shortEarlyMounts520,(unsigned long)plusLivePrimes520,(unsigned long)plusHostCommits520,(unsigned long)plusNativeGraceKeeps520];
    [out appendFormat:@"shortEntryDirect522=%lu plusCompactOwn522=%lu plusCompactRelease522=%lu plusCommitWait522=%lu\n",(unsigned long)shortEntryDirect522,(unsigned long)plusCompactOwn522,(unsigned long)plusCompactRelease522,(unsigned long)plusCommitWait522];
    [out appendFormat:@"shortBadgeMount523=%lu shortBadgeRefresh523=%lu plusCompactCommits523=%lu plusCompactWait523=%lu\n",(unsigned long)shortBadgeMount523,(unsigned long)shortBadgeRefresh523,(unsigned long)plusCompactCommits523,(unsigned long)plusCompactWait523];
    [out appendFormat:@"emptyFinishWaits=%lu emptyFinishTimeouts=%lu emptyPushQueued=%lu emptyPushReplayed=%lu emptyPushDropped=%lu plusStableNative=%lu plusEarlyBlocked=%lu emptyFenceActive=%d\n",(unsigned long)emptyFinishWaits517,(unsigned long)emptyFinishTimeouts517,(unsigned long)emptyPushQueued517,(unsigned long)emptyPushReplayed517,(unsigned long)emptyPushDropped517,(unsigned long)plusStableNative517,(unsigned long)plusEarlyBlocked517,objc_getAssociatedObject(bar,&EmptyReturnFence517Key)!=nil];
    [out appendFormat:@"cardActive=%lu cardKind=%ld\n",(unsigned long)cards.records.count,(long)cardKind(vc)];
    if(!cards&&cardActivePage){cards=objc_getAssociatedObject(cardActivePage,&CardStateKey);[out appendFormat:@"cardOwner=%@ activeRecords=%lu\n",NSStringFromClass(cardActivePage.class),(unsigned long)cards.records.count];}
    for(WCGCardRecord *record in cards.records)[out appendFormat:@"cardHost=%@ role=%ld frame=%@ backend=%@ parent=%@ window=%d hidden=%d sourceOpacity=%.2f\n",NSStringFromClass(record.host.class)?:@"-",(long)record.homeRole,NSStringFromCGRect(record.glass.frame),NSStringFromClass(record.glass.class)?:@"-",NSStringFromClass(record.glass.superview.class)?:@"-",record.glass.window!=nil,record.glass.hidden,record.host.layer.opacity];
    traceLoadPrevious();
    [out appendFormat:@"\nTRANSITION TRACE (current process)\n%@\nEND TRACE\n",[wcgTrace componentsJoinedByString:@"\n"]?:@"-"];
    if(wcgPreviousTrace.length)[out appendFormat:@"\nPREVIOUS PROCESS CHECKPOINT\n%@\nEND PREVIOUS\n",wcgPreviousTrace];
    NSArray *rows=objc_getAssociatedObject(vc,&PinnedKey)?:@[];
    [out appendFormat:@"selectedRows=%lu\n",(unsigned long)rows.count];
    [out appendFormat:@"visualHoldStarts=%lu visualHoldFinishes=%lu visualHoldCancels=%lu visualHoldSkips=%lu visualHoldCoordinatorHits=%lu visualHoldActive=%d\n",(unsigned long)visualHoldStarts,(unsigned long)visualHoldFinishes,(unsigned long)visualHoldCancels,(unsigned long)visualHoldSkips,(unsigned long)visualHoldCoordinatorHits,objc_getAssociatedObject(bar,&ChatVisualHoldBarKey)!=nil];
    [out appendFormat:@"visualHoldOffscreenRecoveries=%lu\n",(unsigned long)visualHoldOffscreenRecoveries];
    [out appendFormat:@"visualLayoutReadOnly=1 visualNestedLayouts=%lu visualRegisterRetries=%lu\n",(unsigned long)visualNestedLayouts518,(unsigned long)visualRegisterRetries518];
    [out appendFormat:@"visualPageTitleMoves=%lu visualHomeCacheHits=%lu visualHomeHandoffs=%lu visualTitleRetains=%lu\n",(unsigned long)visualPageTitleMoves,(unsigned long)visualHomeCacheHits,(unsigned long)visualHomeHandoffs,(unsigned long)visualTitleRetains];
    WCGUnreadState *bs=objc_getAssociatedObject(bar,&BadgeKey);
    [out appendFormat:@"badgeLayoutHits=%lu badgeDepartures=%lu badgeDeferredRestores=%lu badgeTransitionEnds=%lu badgeActive=%d badgeSources=%lu badgeDeparting=%d\n",(unsigned long)badgeLayoutHits,(unsigned long)badgeDepartures,(unsigned long)badgeDeferredRestores,(unsigned long)badgeTransitionEnds,bs!=nil,(unsigned long)bs.sources.count,objc_getAssociatedObject(bar,&BadgeDepartureKey)!=nil];
    [out appendFormat:@"badgeEntryArms=%lu badgeEntrySuppressions=%lu badgeEntryMounts=%lu badgeEntryFallbacks=%lu badgeEntryWindowHits=%lu badgeEntryPushHits=%lu\n",(unsigned long)badgeEntryArms,(unsigned long)badgeEntrySuppressions,(unsigned long)badgeEntryMounts,(unsigned long)badgeEntryFallbacks,(unsigned long)badgeEntryWindowHits,(unsigned long)badgeEntryPushHits];
    [out appendFormat:@"badgeNumberHookCount=%lu badgeNumberMoveHits=%lu badgeNumberLayoutHits=%lu badgeNumberSuppressHits=%lu\n",(unsigned long)badgeNumberHookCount,(unsigned long)badgeNumberMoveHits,(unsigned long)badgeNumberLayoutHits,(unsigned long)badgeNumberSuppressHits];
    [out appendFormat:@"badgeNativeHostMounts=%lu badgeNativeHostChanges=%lu badgeNativeHostMisses=%lu badgeNativeArrowMisses=%lu badgeNativeHost=%@ badgeNativeBounds=%@ badgeContentFrame=%@\n",(unsigned long)badgeNativeHostMounts,(unsigned long)badgeNativeHostChanges,(unsigned long)badgeNativeHostMisses,(unsigned long)badgeNativeArrowMisses,NSStringFromClass(bs.nativeHost.class)?:@"-",NSStringFromCGRect(bs.nativeHost?bs.nativeHost.bounds:CGRectZero),NSStringFromCGRect(bs.glass?bs.glass.frame:CGRectZero)];
    [out appendFormat:@"pinEventHooks=%lu cachedRows=%lu\n",(unsigned long)pinEventHooks.count,(unsigned long)[(NSArray *)objc_getAssociatedObject(vc,&PinMountedRowsKey) count]];
    [out appendFormat:@"collapseArms=%lu collapseTicks=%lu collapseActive=%d\n",(unsigned long)pinCollapseArms,(unsigned long)pinCollapseTicks,pinCollapseActive()];
    [out appendFormat:@"collapseActionHits=%lu collapseActionHooks=%lu\n",(unsigned long)pinNativeCollapseHits,(unsigned long)pinCollapseActionHooks.count];
    [out appendFormat:@"collapseActions=%@\n",[[[pinCollapseActionNames allObjects] sortedArrayUsingSelector:@selector(compare:)] componentsJoinedByString:@", "]?:@"-"];
    [out appendFormat:@"suppressedStackPlates=%lu transparentHosts=%lu\n",(unsigned long)[(NSArray *)objc_getAssociatedObject(vc,&PinStackSourcesKey) count],(unsigned long)[(NSMapTable *)objc_getAssociatedObject(vc,&PinTransparentHostsKey) count]];
    [out appendFormat:@"suppressedTipsBackdrops=%lu\n",(unsigned long)[(NSArray *)objc_getAssociatedObject(vc,&PinParentSourcesKey) count]];
    for(UIView *r in rows){UIView *g=objc_getAssociatedObject(r,&PinGlassViewKey);[out appendFormat:@"row=%@ rowFrame=%@ glass=%@ glassFrame=%@ host=%@\n",NSStringFromClass(r.class),NSStringFromCGRect(r.frame),NSStringFromClass(g.class)?:@"-",NSStringFromCGRect(g.frame),NSStringFromClass(g.superview.class)?:@"-"];}
    NSMutableArray<UIWindow *> *windows=[NSMutableArray arrayWithObject:base];for(UIWindow *w in base.windowScene.windows)if(w!=base&&!w.hidden&&w.alpha>.02)[windows addObject:w];
    NSUInteger wi=0;for(UIWindow *w in windows){if(++wi>8)break;CGRect b=w.bounds;CGRect nav=bar&&bar.window==base?[base convertRect:inRoot(bar,base) toWindow:w]:CGRectZero;
        [out appendFormat:@"\nWINDOW %lu %@ bounds=%@ frame=%@ nav=%@ level=%.1f key=%d\n",(unsigned long)wi,NSStringFromClass(w.class),NSStringFromCGRect(b),NSStringFromCGRect(w.frame),NSStringFromCGRect(nav),w.windowLevel,w.isKeyWindow];
        CGFloat y=goodRect(nav)?MAX(0,CGRectGetMinY(nav)-8):0;
        CGRect top=CGRectMake(0,y,b.size.width,MIN(b.size.height-y,MAX(350,b.size.height*.55)));
        CGRect bottom=CGRectMake(0,MAX(0,b.size.height-240),b.size.width,MIN(240,b.size.height));
        NSUInteger n=0;[out appendString:@"TOP TREE\n"];diagWalk(w,w,top,out,0,&n,0);
        [out appendFormat:@"topCount=%lu\nBOTTOM TREE\n",(unsigned long)n];n=0;diagWalk(w,w,bottom,out,0,&n,0);[out appendFormat:@"bottomCount=%lu\n",(unsigned long)n];
    }return out;
}
@interface WCGPinDiagnostic : NSObject
- (void)exportReport:(UIButton *)sender;
@end
@implementation WCGPinDiagnostic
- (void)exportReport:(UIButton *)sender {
    UIWindow *win=sender.window?:wcgDiagnosticWindow;
    if(!win)return;
    UIViewController *vc=diagCurrent(win)?:win.rootViewController;
    @try{
        diagExports++;
        traceEvent([NSString stringWithFormat:@"diagnostic export controller=%@",NSStringFromClass(vc.class)?:@"-"]);
        traceCheckpoint();
        NSString *report=diagReport(vc,win);
        NSString *name=[NSString stringWithFormat:@"WCDChatGlassFix-%@.txt",NSUUID.UUID.UUIDString];
        NSString *path=[NSTemporaryDirectory() stringByAppendingPathComponent:name];
        BOOL ok=[report writeToFile:path atomically:YES encoding:NSUTF8StringEncoding error:NULL];
        UIViewController *presenter=win.rootViewController?:vc;
        while(presenter.presentedViewController&&!presenter.presentedViewController.isBeingDismissed)presenter=presenter.presentedViewController;
        if(!presenter.isViewLoaded||presenter.view.window!=win){[sender setTitle:@"重试" forState:UIControlStateNormal];return;}
        UIActivityViewController *share=[[UIActivityViewController alloc]initWithActivityItems:@[ok?(id)[NSURL fileURLWithPath:path]:(id)report] applicationActivities:nil];
        if(share.popoverPresentationController){share.popoverPresentationController.sourceView=presenter.view;share.popoverPresentationController.sourceRect=CGRectMake(CGRectGetMidX(presenter.view.bounds),CGRectGetMidY(presenter.view.bounds),1,1);}
        [presenter presentViewController:share animated:YES completion:nil];
    }@catch(NSException *e){NSLog(@"[WCDChatGlassFix] diagnostic exception %@",e.name);[sender setTitle:@"诊断失败" forState:UIControlStateNormal];}
}
@end
// Retain a single debug button on the actual WeChat application window.
// A transient unknown controller during pop must never destroy the entry.
static void diagPosition(UIWindow *win){
    if(!win||!wcgDiagnosticButton||win.hidden)return;
    CGRect b=win.bounds;CGRect frame=CGRectMake(CGRectGetMaxX(b)-70,CGRectGetMidY(b)-18,62,36);
    if(!CGRectEqualToRect(wcgDiagnosticButton.frame,frame))wcgDiagnosticButton.frame=frame;
    if(wcgDiagnosticButton.superview!=win){[win addSubview:wcgDiagnosticButton];diagReattaches++;}
    if(win.subviews.lastObject!=wcgDiagnosticButton)[win bringSubviewToFront:wcgDiagnosticButton];
    if(wcgDiagnosticButton.hidden)wcgDiagnosticButton.hidden=NO;
}
static void diagTick(void){
    if(UIApplication.sharedApplication.applicationState!=UIApplicationStateActive)return;
    UIWindow *win=wcgDiagnosticWindow;
    if(!win||win.hidden||!win.rootViewController){
        // Recover only a normal application window, not a keyboard/alert window.
        for(UIScene *scene in UIApplication.sharedApplication.connectedScenes){
            if(![scene isKindOfClass:UIWindowScene.class]||scene.activationState!=UISceneActivationStateForegroundActive)continue;
            for(UIWindow *w in ((UIWindowScene *)scene).windows){
                if(w.isKeyWindow&&!w.hidden&&w.rootViewController&&w.windowLevel==UIWindowLevelNormal){win=w;break;}
            }
            if(win&&!win.hidden)break;
        }
        if(!win||win.hidden||!win.rootViewController)return;
        wcgDiagnosticWindow=win;
    }
    // Do not traverse controllers or reorder subviews in the interactive animation.
    if(wcgTraceTimer)return;
    diagPosition(win);
    if(cardPendingPage||cardActivePage)cardPendingTick(diagCurrent(win));
}
static void pinInstallDiagnostic(UIViewController *vc){
    if(!vc.isViewLoaded||!vc.view.window)return;
    UIWindow *win=vc.view.window;
    // The diagnostic build may attach to any normal WeChat application page.
    if(win.windowLevel!=UIWindowLevelNormal)return;
    if(isChat(vc)||mainPageKind(vc)>0){wcgDiagnosticChat=vc;if(vc.navigationController)wcgDiagnosticNav=vc.navigationController;}
    wcgDiagnosticWindow=win;
    if(!wcgDiagnosticButton){
        WCGPinDiagnostic *target=[WCGPinDiagnostic new];UIButton *b=[UIButton buttonWithType:UIButtonTypeSystem];
        [b setTitle:@"诊断" forState:UIControlStateNormal];[b setTitleColor:UIColor.whiteColor forState:UIControlStateNormal];b.titleLabel.font=[UIFont boldSystemFontOfSize:14];b.backgroundColor=[UIColor colorWithRed:.13 green:.35 blue:.75 alpha:1];b.layer.cornerRadius=18;b.accessibilityLabel=@"导出液态玻璃诊断";b.tag=BadgeTag;
        [b addTarget:target action:@selector(exportReport:) forControlEvents:UIControlEventTouchUpInside];objc_setAssociatedObject(b,&PinDiagnosticGestureKey,target,OBJC_ASSOCIATION_RETAIN_NONATOMIC);wcgDiagnosticButton=b;diagMounts++;
    }
    if(!wcgTraceTimer)diagPosition(win);
    if(!wcgDiagnosticTimer){
        wcgDiagnosticTimer=[NSTimer timerWithTimeInterval:1.0 repeats:YES block:^(__unused NSTimer *timer){diagTick();}];
        // Default mode: do not add work to scroll/gesture tracking.
        wcgDiagnosticTimer.tolerance=.25;
        [[NSRunLoop mainRunLoop] addTimer:wcgDiagnosticTimer forMode:NSDefaultRunLoopMode];
    }
}
static void diagBootstrap(void){
    if(wcgDiagnosticButton){diagTick();return;}
    for(UIScene *scene in UIApplication.sharedApplication.connectedScenes){
        if(![scene isKindOfClass:UIWindowScene.class]||scene.activationState!=UISceneActivationStateForegroundActive)continue;
        for(UIWindow *win in ((UIWindowScene *)scene).windows){
            if(!win.isKeyWindow||win.hidden||win.windowLevel!=UIWindowLevelNormal)continue;
            UIViewController *vc=diagCurrent(win);
            if(vc)pinInstallDiagnostic(vc);
        }
    }
}

static BOOL pinDisabled=NO;
static void pinRefreshActiveNow(BOOL force,UIView *common){
    UIViewController *vc=wcgPinChat;
    if(visualHoldForChat(vc))return; // Keep mounted pin glass and suppressed backplates during navigation.
    if(pinDisabled||!vc||!vc.isViewLoaded||!vc.view.window||vc.navigationController.topViewController!=vc||UIApplication.sharedApplication.applicationState!=UIApplicationStateActive||busy||pinRefreshing||!NSThread.isMainThread)return;
    busy=YES;[CATransaction begin];[CATransaction setDisableActions:YES];
    @try{[UIView performWithoutAnimation:^{
        // Run locally in the exact native row's layout/window callback, before
        // its first rendered frame. The normal scan handles the full stack.
        if(common&&pinOwningNav(common,vc)){
            UIView *row=pinExactRow(common);
            if(row){pinApplyRow(row);pinRemember(vc,row);}
        }
        // Several cells can lay out in one frame. Each is prepared locally,
        // but avoid repeating the whole tree scan for every one of them.
        if(!common||CACurrentMediaTime()-pinLastScan>=.016)updatePinnedGlass(vc,force);
    }];}
    @catch(NSException *e){pinDisabled=YES;NSLog(@"[WCDChatGlassFix 0.4.15] pin disabled: %@",e.name);@try{pinClearAll(vc);}@catch(__unused NSException *ignored){} }
    @finally{[CATransaction commit];busy=NO;}
}
static void pinRefreshActive(void){pinRefreshActiveNow(NO,nil);}

// Runtime report: the expanded list and the collapse-button wrapper are
// siblings under a direct MMNewMsgContentNavBar child. The arrow is a small
// centered MMUIButton below the list (38 x 16 in the supplied report).
// The expanded nav also has a direct full-size UIButton to dismiss it.
@interface WCGCollapseGuard : NSObject
- (void)touchDown:(UIControl *)sender;
- (void)tick:(CADisplayLink *)link;
@end
static WCGCollapseGuard *pinCollapseTarget;
static void pinStopCollapse(void){
    [pinCollapseLink invalidate];pinCollapseLink=nil;pinCollapseUntil=0;pinObservedExpanded=NO;
}
static void pinArmCollapse(void){
    if(!NSThread.isMainThread||!wcgPinChat||pinDisabled)return;
    if(pinCollapseActive())return; // never extend on every layout callback
    pinCollapseUntil=CACurrentMediaTime()+.65;pinCollapseArms++;
    if(!pinCollapseTarget)pinCollapseTarget=[WCGCollapseGuard new];
    if(!pinCollapseLink){
        pinCollapseLink=[CADisplayLink displayLinkWithTarget:pinCollapseTarget selector:@selector(tick:)];
        pinCollapseLink.preferredFramesPerSecond=60;
        [pinCollapseLink addToRunLoop:NSRunLoop.mainRunLoop forMode:NSRunLoopCommonModes];
    }
}
@implementation WCGCollapseGuard
- (void)touchDown:(UIControl *)sender{
    UIViewController *vc=wcgPinChat;
    if(!vc||!pinOwningNav(sender,vc)||!pinObservedExpanded||pinDisabled||sender.hidden)return;
    pinArmCollapse();
    // Prepare the hidden collapsed row before WeChat begins its action.
    pinRefreshActiveNow(YES,nil);
}
- (void)tick:(CADisplayLink *)link{
    if(link!=pinCollapseLink)return;
    UIViewController *vc=wcgPinChat;
    if(pinDisabled||!vc||!vc.isViewLoaded||!vc.view.window||vc.navigationController.topViewController!=vc||UIApplication.sharedApplication.applicationState!=UIApplicationStateActive){pinStopCollapse();return;}
    if(!pinCollapseActive()){
        [pinCollapseLink invalidate];pinCollapseLink=nil;pinCollapseUntil=0;
        pinRefreshActiveNow(YES,nil); // normal stale-view cleanup at the end
        return;
    }
    if(CACurrentMediaTime()-pinLastScan<.012)return;
    pinCollapseTicks++;pinRefreshActiveNow(YES,nil);
}
@end
// 0.4.15: isolate the native collapse action instead of repeatedly
// repainting during its animation. No global animation switch or UIView hook.
static BOOL pinMayRunCollapse(UIControl *sender){
    if(!NSThread.isMainThread||pinDisabled||pinCollapseActionRunning||busy||pinRefreshing||!pinObservedExpanded||!sender||!objc_getAssociatedObject(sender,&PinCollapseControlKey))return NO;
    UIViewController *vc=wcgPinChat;
    if(!vc||!vc.isViewLoaded||vc.navigationController.topViewController!=vc||UIApplication.sharedApplication.applicationState!=UIApplicationStateActive)return NO;
    UIView *nav=pinOwningNav(sender,vc);if(!nav)return NO;
    for(UIView *p=sender;p;p=p.superview){if(p.hidden||p.alpha<.02)return NO;if(p==nav)break;}
    return YES;
}
static void pinPerformNativeCollapse(UIControl *sender,dispatch_block_t original){
    if(!pinMayRunCollapse(sender)){original();return;}
    UIViewController *vc=wcgPinChat;UIView *nav=pinOwningNav(sender,vc);
    pinCollapseActionRunning=YES;pinNativeCollapseHits++;
    @try{
        pinArmCollapse();
        pinRefreshActiveNow(YES,nil);
        [UIView performWithoutAnimation:^{
            [CATransaction begin];[CATransaction setDisableActions:YES];
            @try{
                original(); // preserve the original target, action, arguments and exactly one invocation
                if(wcgPinChat==vc&&pinOwningNav(nav,vc)){
                    [nav layoutIfNeeded];
                    pinRefreshActiveNow(YES,nil);
                }
            }@finally{[CATransaction commit];}
        }];
    }@finally{pinCollapseActionRunning=NO;}
}
static BOOL pinIsCollapseAction(UIControl *sender,id target,SEL action){
    if(!target||target==pinCollapseTarget)return NO;
    NSString *name=NSStringFromSelector(action);
    return [[sender actionsForTarget:target forControlEvent:UIControlEventTouchUpInside] containsObject:name]||[[sender actionsForTarget:target forControlEvent:UIControlEventPrimaryActionTriggered] containsObject:name];
}
static BOOL pinInstallCollapseIMP(Class cls,SEL sel,Method m,IMP prior,IMP replacement){
    if(!replacement)return NO;
    if(!class_addMethod(cls,sel,replacement,method_getTypeEncoding(m))){
        Method local=class_getInstanceMethod(cls,sel);
        if(!local||method_getImplementation(local)!=prior){imp_removeBlock(replacement);return NO;}
        method_setImplementation(local,replacement);
    }
    return YES;
}
// Only MMUIButton (the actual arrow's class) gets a sendAction override.
// It is inert for every other button because only the identified collapse
// controls have PinCollapseControlKey. Ordinary UIKit UIButton is not hooked.
static void pinInstallCollapseDispatch(void){
    Class cls=NSClassFromString(@"MMUIButton");SEL sel=@selector(sendAction:to:forEvent:);
    if(!cls||![cls isSubclassOfClass:UIControl.class])return;
    if(!pinCollapseActionHooks)pinCollapseActionHooks=[NSMutableSet set];
    NSString *key=@"MMUIButton/sendAction:to:forEvent:";if([pinCollapseActionHooks containsObject:key])return;
    Method m=class_getInstanceMethod(cls,sel);if(!m||method_getNumberOfArguments(m)!=5||!wcgArg(m,2,":")||!wcgArg(m,3,"@")||!wcgArg(m,4,"@"))return;
    char ret[16]={0};method_getReturnType(m,ret,sizeof(ret));if(strcmp(ret,@encode(void)))return;
    IMP prior=method_getImplementation(m);if(!prior)return;
    IMP replacement=imp_implementationWithBlock(^(UIControl *sender,SEL action,id target,UIEvent *event){
        dispatch_block_t call=^{((void(*)(id,SEL,SEL,id,UIEvent *))prior)(sender,sel,action,target,event);};
        if(pinMayRunCollapse(sender)&&pinIsCollapseAction(sender,target,action))pinPerformNativeCollapse(sender,call);else call();
    });
    if(pinInstallCollapseIMP(cls,sel,m,prior,replacement))[pinCollapseActionHooks addObject:key];
}
// For the full-screen UIButton dismissal (or direct target dispatch), hook
// only real, registered action selectors on the verified tips classes. Do
// not assume a private selector name or hook a shared UIKit superclass.
static void pinInstallCollapseTarget(id target,SEL sel){
    if(!target||target==pinCollapseTarget)return;
    UIViewController *vc=wcgPinChat;
    if(!vc)return;
    if([target isKindOfClass:UIView.class]){
        if(!pinOwningNav((UIView *)target,vc))return;
        if(!pinClass((UIView *)target,@"MMNewMsgContentNavBar")&&!pinClass((UIView *)target,@"MMMsgTipsMixedListExpandView")&&!pinClass((UIView *)target,@"MMMsgCommonTipsView"))return;
    }else if(target!=vc)return;
    Class cls=object_getClass(target);NSString *key=[NSString stringWithFormat:@"%@/%@",NSStringFromClass(cls),NSStringFromSelector(sel)];
    if(!pinCollapseActionHooks)pinCollapseActionHooks=[NSMutableSet set];
    if([pinCollapseActionHooks containsObject:key])return;
    Method m=class_getInstanceMethod(cls,sel);if(!m)return;
    unsigned n=method_getNumberOfArguments(m);if((n!=3&&n!=4)||!wcgArg(m,2,"@")||(n==4&&!wcgArg(m,3,"@")))return;
    char ret[16]={0};method_getReturnType(m,ret,sizeof(ret));if(strcmp(ret,@encode(void)))return;
    IMP prior=method_getImplementation(m);if(!prior)return;
    IMP replacement=NULL;
    if(n==3)replacement=imp_implementationWithBlock(^(id obj,id sender){
        dispatch_block_t call=^{((void(*)(id,SEL,id))prior)(obj,sel,sender);};
        if([sender isKindOfClass:UIControl.class]&&pinMayRunCollapse(sender)&&pinIsCollapseAction(sender,obj,sel))pinPerformNativeCollapse(sender,call);else call();
    });
    else replacement=imp_implementationWithBlock(^(id obj,id sender,id event){
        dispatch_block_t call=^{((void(*)(id,SEL,id,id))prior)(obj,sel,sender,event);};
        if([sender isKindOfClass:UIControl.class]&&pinMayRunCollapse(sender)&&pinIsCollapseAction(sender,obj,sel))pinPerformNativeCollapse(sender,call);else call();
    });
    if(pinInstallCollapseIMP(cls,sel,m,prior,replacement))[pinCollapseActionHooks addObject:key];
}
static void pinBindCollapseControl(UIControl *control){
    if(!control)return;
    if(!pinCollapseTarget)pinCollapseTarget=[WCGCollapseGuard new];
    if(!objc_getAssociatedObject(control,&PinCollapseControlKey)){
        [control addTarget:pinCollapseTarget action:@selector(touchDown:) forControlEvents:UIControlEventTouchDown];
        objc_setAssociatedObject(control,&PinCollapseControlKey,@YES,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    }
    if(pinClass(control,@"MMUIButton"))pinInstallCollapseDispatch();
    if(!pinCollapseActionNames)pinCollapseActionNames=[NSMutableSet set];
    for(id target in control.allTargets){
        if(target==pinCollapseTarget||target==NSNull.null)continue;
        NSMutableSet<NSString *> *actions=[NSMutableSet setWithArray:[control actionsForTarget:target forControlEvent:UIControlEventTouchUpInside]?:@[]];
        [actions addObjectsFromArray:[control actionsForTarget:target forControlEvent:UIControlEventPrimaryActionTriggered]?:@[]];
        for(NSString *name in actions){
            [pinCollapseActionNames addObject:[NSString stringWithFormat:@"%@/%@",NSStringFromClass([target class]),name]];
            pinInstallCollapseTarget(target,NSSelectorFromString(name));
        }
    }
}
static void pinUpdateCollapseControls(UIViewController *vc,NSArray<UIView *> *navs){
    BOOL expanded=NO;
    for(UIView *nav in navs){
        NSMutableArray<UIView *> *lists=[NSMutableArray array];pinFindNamed(nav,@"MMMsgTipsMixedListExpandView",lists,0);
        for(UIView *list in lists){
            if(!goodRect(list.bounds)||!list.window)continue;
            expanded=YES;UIView *branch=list.superview;
            CGRect lr=inRoot(list,branch);
            for(UIView *wrap in branch.subviews){
                if(wrap==list||wrap.hidden||wrap.class!=UIView.class)continue;
                for(UIView *v in wrap.subviews){
                    if(!pinClass(v,@"MMUIButton")||![v isKindOfClass:UIControl.class]||v.hidden)continue;
                    CGRect r=inRoot(v,branch);
                    if(goodRect(r)&&r.size.width>=20&&r.size.width<=80&&r.size.height>=10&&r.size.height<=45&&fabs(CGRectGetMidX(r)-CGRectGetMidX(lr))<12&&CGRectGetMinY(r)>=CGRectGetMaxY(lr)-3&&CGRectGetMinY(r)<=CGRectGetMaxY(lr)+55)pinBindCollapseControl((UIControl *)v);
                }
            }
            for(UIView *v in nav.subviews){
                if(v.class!=UIButton.class||!pinShown(v))continue;
                CGRect r=inRoot(v,nav);
                if(goodRect(r)&&r.size.width>=nav.bounds.size.width*.95&&r.size.height>=vc.view.bounds.size.height*.8)pinBindCollapseControl((UIControl *)v);
            }
        }
    }
    // Fallback for programmatic collapse or a gesture which does not send
    // touchDown. Detect a true expanded-to-collapsed tree transition.
    if(pinObservedExpanded&&!expanded&&navs.count)pinArmCollapse();
    pinObservedExpanded=expanded;
}
static void pinInstallEvents(void);
static void pinActivate(UIViewController *vc){
    if(!vc.isViewLoaded||!vc.view.window||vc.navigationController.topViewController!=vc)return;
    pinInstallDiagnostic(vc);
    if(pinDisabled)return;
    pinInstallEvents();
    if(wcgPinChat!=vc&&visualHoldForChat(wcgPinChat))return;
    if(wcgPinChat!=vc){@try{pinClearAll(wcgPinChat);}@catch(__unused NSException *e){}pinStopCollapse();wcgPinChat=vc;pinLastScan=0;pinLastGoodMount=0;}
    if(!wcgPinTimer){wcgPinTimer=[NSTimer timerWithTimeInterval:.35 repeats:YES block:^(NSTimer *timer){
        UIViewController *c=wcgPinChat;
        if(visualHoldForChat(c)){visualHoldSkips++;return;}
        if(pinDisabled||!c||!c.isViewLoaded||!c.view.window||c.navigationController.topViewController!=c){@try{pinClearAll(c);}@catch(__unused NSException *e){}wcgPinChat=nil;[timer invalidate];wcgPinTimer=nil;return;}
        pinRefreshActive();
    }];[[NSRunLoop mainRunLoop] addTimer:wcgPinTimer forMode:NSRunLoopCommonModes];}
}
// Narrow hooks on the three classes confirmed by the user's runtime report.
// Never hook UIView/UITableView globally. Each selector captures its own IMP,
// and inherited methods are installed as subclass overrides, not replaced on
// the superclass. No private action signatures are guessed.
static void pinInstallEvent(NSString *name,SEL sel,BOOL isCommon){
    Class cls=NSClassFromString(name);if(!cls||![cls isSubclassOfClass:UIView.class])return;
    if(!pinEventHooks)pinEventHooks=[NSMutableSet set];
    NSString *key=[NSString stringWithFormat:@"%@/%@",name,NSStringFromSelector(sel)];if([pinEventHooks containsObject:key])return;
    Method m=class_getInstanceMethod(cls,sel);if(!m||method_getNumberOfArguments(m)!=2)return;
    char ret[16]={0};method_getReturnType(m,ret,sizeof(ret));if(strcmp(ret,@encode(void)))return;
    IMP prior=method_getImplementation(m);if(!prior)return;
    IMP replacement=imp_implementationWithBlock(^(UIView *obj){
        // During collapse, suppress the known backing before native nav layout
        // can capture it into a transition frame. Keep the original animation.
        if(!isCommon&&[name isEqualToString:@"MMNewMsgContentNavBar"]&&pinCollapseActive()&&NSThread.isMainThread&&!busy&&!pinRefreshing){
            UIViewController *vc=wcgPinChat;if(vc&&pinOwningNav(obj,vc))pinRefreshActiveNow(YES,nil);
        }
        ((void(*)(id,SEL))prior)(obj,sel);
        if(pinDisabled||busy||pinRefreshing||!NSThread.isMainThread)return;
        UIViewController *vc=wcgPinChat;if(!vc||!pinOwningNav(obj,vc))return;
        // Native animation is untouched. Only our visual maintenance is
        // performed without animations, in this same layout transaction.
        pinRefreshActiveNow(YES,isCommon?obj:nil);
    });
    if(!replacement)return;
    if(!class_addMethod(cls,sel,replacement,method_getTypeEncoding(m))){
        Method local=class_getInstanceMethod(cls,sel);
        if(!local||method_getImplementation(local)!=prior){imp_removeBlock(replacement);return;}
        method_setImplementation(local,replacement);
    }
    [pinEventHooks addObject:key];
}
static void pinInstallVisibilityEvent(void){
    NSString *name=@"MMMsgCommonTipsView";SEL sel=@selector(setHidden:);
    Class cls=NSClassFromString(name);if(!cls||![cls isSubclassOfClass:UIView.class])return;
    if(!pinEventHooks)pinEventHooks=[NSMutableSet set];
    NSString *key=[NSString stringWithFormat:@"%@/%@",name,NSStringFromSelector(sel)];if([pinEventHooks containsObject:key])return;
    Method m=class_getInstanceMethod(cls,sel);if(!m||method_getNumberOfArguments(m)!=3||!wcgArg(m,2,"Bc"))return;
    char ret[16]={0};method_getReturnType(m,ret,sizeof(ret));if(strcmp(ret,@encode(void)))return;
    IMP prior=method_getImplementation(m);if(!prior)return;
    IMP replacement=imp_implementationWithBlock(^(UIView *obj,BOOL hidden){
        ((void(*)(id,SEL,BOOL))prior)(obj,sel,hidden);
        if(hidden||pinDisabled||busy||pinRefreshing||!NSThread.isMainThread)return;
        UIViewController *vc=wcgPinChat;if(vc&&pinOwningNav(obj,vc))pinRefreshActiveNow(YES,obj);
    });
    if(!replacement)return;
    if(!class_addMethod(cls,sel,replacement,method_getTypeEncoding(m))){
        Method local=class_getInstanceMethod(cls,sel);
        if(!local||method_getImplementation(local)!=prior){imp_removeBlock(replacement);return;}
        method_setImplementation(local,replacement);
    }
    [pinEventHooks addObject:key];
}
static void pinInstallEvents(void){
    pinInstallEvent(@"MMMsgCommonTipsView",@selector(layoutSubviews),YES);
    pinInstallEvent(@"MMMsgCommonTipsView",@selector(didMoveToWindow),YES);
    pinInstallEvent(@"MMMsgCommonTipsView",@selector(didMoveToSuperview),YES);
    pinInstallVisibilityEvent();
    pinInstallEvent(@"MMMsgTipsMixedListExpandView",@selector(layoutSubviews),NO);
    pinInstallEvent(@"MMNewMsgContentNavBar",@selector(layoutSubviews),NO);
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
// Cache one already-rendered main title per controller, not a screenshot.
// The cached view is reused during pop; no second glass backend is allocated.
@interface WCGMainTitleCache : NSObject
@property(nonatomic,strong) WCGGlassSurface *glass;
@property(nonatomic) CGRect barFrame;
@property(nonatomic) CGRect pageFrame;
@property(nonatomic,strong) NSHashTable<UIView *> *sources;
@end
@implementation WCGMainTitleCache
@end
static void rememberTitleGeometry(UINavigationBar *bar,UIViewController *vc,BOOL main){
    WCGGlassSurface *g=objc_getAssociatedObject(bar,&GlassKey);
    if(!g||!isWithin(g,bar)||objc_getAssociatedObject(bar,&TitleOwnerKey)!=vc.navigationItem||!vc.isViewLoaded||!vc.view.window||vc.view.window!=bar.window)return;
    if(vc.navigationController.transitionCoordinator||vc.transitionCoordinator||(main&&(g.hidden||g.layer.opacity<.05)))return;
    CGRect barFrame=inBar(g,bar);
    CGRect r=[bar convertRect:barFrame toView:vc.view];
    if(!goodRect(r))return;
    objc_setAssociatedObject(vc.navigationItem,&TitleStableRectKey,[NSValue valueWithCGRect:r],OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    if(!main)return;
    WCGMainTitleCache *c=objc_getAssociatedObject(vc,&MainTitleCacheKey);
    if(!c){c=[WCGMainTitleCache new];objc_setAssociatedObject(vc,&MainTitleCacheKey,c,OBJC_ASSOCIATION_RETAIN_NONATOMIC);}
    c.glass=g;c.barFrame=barFrame;c.pageFrame=r;
    if(!c.sources)c.sources=[NSHashTable weakObjectsHashTable];
    NSArray *current=objc_getAssociatedObject(bar,&TitleSourcesKey);
    if(c.sources.count!=current.count||![[NSSet setWithArray:c.sources.allObjects] isEqualToSet:[NSSet setWithArray:current?:@[]]]){
        [c.sources removeAllObjects];for(UIView *v in current)[c.sources addObject:v];
    }
}
static void clearMainRootGlass(UIViewController *vc) {
    UIView *glass=objc_getAssociatedObject(vc,&MainRootGlassKey);[glass removeFromSuperview];restoreSources(objc_getAssociatedObject(vc,&RootSourcesKey));objc_setAssociatedObject(vc,&RootSourcesKey,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);objc_setAssociatedObject(vc,&MainRootGlassKey,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
}
static void updateMainRootGlass(UIViewController *vc) {
    if(!isMainPage(vc)){clearMainRootGlass(vc);return;}
    if(!vc.isViewLoaded||!vc.view.window||busy)return;
    UINavigationBar *bar=vc.navigationController.navigationBar;
    if(visualHoldForBar(bar)||vc.navigationController.topViewController!=vc)return;
    if(bar&&objc_getAssociatedObject(bar,&GlassKey)){clearMainRootGlass(vc);return;}
    UIView *root=vc.view;NSMutableArray *views=[NSMutableArray array];collect(root,root,views,0);
    CGFloat x=CGRectGetMidX(root.bounds),y=root.safeAreaInsets.top+22+referenceOffset;
    if(bar.window&&bar.window==root.window){NSMutableArray *bv=[NSMutableArray array];collect(bar,bar,bv,0);CGPoint center=[bar convertPoint:CGPointMake(CGRectGetMidX(bar.bounds),rowCenter(bar,bv,YES)) toView:root];if(center.y>=15&&center.y<=root.safeAreaInsets.top+60)y=center.y;}
    UILabel *l=mainTitleLabel(vc,root,views,y);if(!l){clearMainRootGlass(vc);return;}
    CGFloat limit=CGRectGetWidth(root.bounds)*.64;
    busy=YES;[CATransaction begin];[CATransaction setDisableActions:YES];
    @try{[UIView performWithoutAnimation:^{if(!renderTitle(root,vc,&MainRootGlassKey,&RootSourcesKey,@[l],x,y,limit,YES))clearMainRootGlass(vc);}];}@finally{[CATransaction commit];busy=NO;}
}
// 0.5.5: Folded conversations are a list, not BaseMsgContentViewController.
// Exact observed controller or navigation title qualifies. No additional back platter.
static char FoldStateKey,FoldRecognizedKey,FoldReturnBackKey;
static BOOL foldController(UIViewController *vc){return vc&&named(vc,@"ChatBoxSessionListViewController");}
static BOOL visualDestination(UIViewController *vc){return isMainPage(vc)||foldController(vc);}
static BOOL foldTitleText(NSString *raw){
    NSString *t=normalized(raw?:@"");
    return [@[@"折叠的聊天",@"摺疊的聊天",@"折疊的聊天",@"折叠聊天",@"摺疊聊天",@"折疊聊天",@"folded chats",@"folded conversations"] containsObject:t];
}
static BOOL foldPage(UIViewController *vc,UINavigationBar *bar,NSArray<UIView *> *views){
    if(!vc||!bar||isChat(vc)||mainPageKind(vc)||bar.topItem!=vc.navigationItem)return NO;
    UINavigationItem *item=vc.navigationItem;
    if(objc_getAssociatedObject(item,&FoldRecognizedKey))return YES;
    if(named(vc,@"ChatBoxSessionListViewController")){objc_setAssociatedObject(item,&FoldRecognizedKey,@YES,OBJC_ASSOCIATION_RETAIN_NONATOMIC);return YES;}
    if(foldTitleText(item.title)||foldTitleText(vc.title)){objc_setAssociatedObject(item,&FoldRecognizedKey,@YES,OBJC_ASSOCIATION_RETAIN_NONATOMIC);return YES;}
    NSArray *nodes=views;
    if(!nodes){NSMutableArray *a=[NSMutableArray array];badgeCollect(bar,bar,a,0);nodes=a;foldDeepHits++;}
    for(UIView *v in nodes){if(![v isKindOfClass:UILabel.class]||!foldTitleText(labelText((UILabel *)v)))continue;
        CGRect r=inBar(v,bar);if(goodRect(r)&&fabs(CGRectGetMidX(r)-CGRectGetMidX(bar.bounds))<bar.bounds.size.width*.22&&r.size.height<65){objc_setAssociatedObject(item,&FoldRecognizedKey,@YES,OBJC_ASSOCIATION_RETAIN_NONATOMIC);return YES;}}
    return NO;
}
static UIView *sideRootFor(UIView *v,UINavigationBar *bar);
static BOOL sideCanGate(UIView *v);
static void sideGate(UIView *v,BOOL root);
static void sideUngate(UIView *v);
static WCGGlassSurface *sideMakeSurface(CGSize size);
static BOOL sideCopyImage(WCGGlassSurface *surface,UIImageView *source,UIView *plate);
static char FoldLeavingKey;
@interface WCGFoldTap : UIControl
@property(nonatomic,weak) UIViewController *owner;
@property(nonatomic,weak) UIControl *nativeButton;
@end
@implementation WCGFoldTap
- (void)activate {
    UIViewController *vc=self.owner;UINavigationController *nav=vc.navigationController;
    if(!vc||nav.topViewController!=vc||nav.transitionCoordinator.isInteractive)return;
    UIControl *button=self.nativeButton;
    if(button&&button.enabled&&button.allTargets.count&&(button.allControlEvents&UIControlEventTouchUpInside)){[button sendActionsForControlEvents:UIControlEventTouchUpInside];return;}
    UIBarButtonItem *item=vc.navigationItem.leftBarButtonItem;
    if(item.target&&item.action&&[UIApplication.sharedApplication sendAction:item.action to:item.target from:item forEvent:nil])return;
    // Only this exact list screen, never a generic back action on other pages.
    if(foldController(vc)&&nav.viewControllers.count>1)[nav popViewControllerAnimated:YES];
}
@end
@interface WCGFoldState : NSObject
@property(nonatomic,weak) UINavigationItem *owner;
@property(nonatomic,weak) UIView *host;
@property(nonatomic,strong) UIView *surface;
@property(nonatomic,strong) UIImageView *arrow;
@property(nonatomic,strong) UIImageView *badge;
@property(nonatomic,strong) NSMutableArray<UIView *> *sources;
@property(nonatomic,copy) NSString *count;
@property(nonatomic) CGSize badgeSize;
@property(nonatomic,weak) UIView *sharedRoot;
@property(nonatomic,strong) WCGGlassSurface *steadyGlass;
@property(nonatomic,strong) WCGFoldTap *tap;
@end
@implementation WCGFoldState
@end
static void foldClear(UINavigationBar *bar){
    WCGFoldState *f=objc_getAssociatedObject(bar,&FoldStateKey);if(!f)return;
    [f.surface removeFromSuperview];restoreSources(f.sources);
    [f.steadyGlass removeFromSuperview];[f.tap removeFromSuperview];
    if(f.sharedRoot){sideUngate(f.sharedRoot);foldSteadyReleases++;}
    objc_setAssociatedObject(bar,&FoldStateKey,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
}
static void foldBackWithNodes(UINavigationBar *bar,UIViewController *vc,NSArray<UIView *> *seed){
    if(!bar||!foldController(vc)||bar.topItem!=vc.navigationItem||vc.navigationController.topViewController!=vc||objc_getAssociatedObject(vc,&FoldLeavingKey)||objc_getAssociatedObject(bar,&ChatVisualHoldBarKey))return;
    if(vc.transitionCoordinator.isInteractive||vc.navigationController.transitionCoordinator.isInteractive)return;
    WCGFoldState *f=objc_getAssociatedObject(bar,&FoldStateKey);
    if(f&&f.owner!=bar.topItem){foldClear(bar);f=nil;}
    UIView *host=nativeBackHost(bar);if(!host)host=traceSideItem(vc.navigationItem,NO);
    UIView *plate=tracePlate(host,bar),*root=sideRootFor(plate,bar);
    UIImageView *arrow=nativeBackArrowIn(host);
    // The full shared platter is safe to gate only if it holds the folded
    // screen's single left button. Leave unrelated/right items untouched.
    if(!host||!plate||!root||!arrow||!isWithin(host,plate)||!sideCanGate(root)||vc.navigationItem.rightBarButtonItem||vc.navigationItem.rightBarButtonItems.count){if(f)foldClear(bar);foldSteadyMisses++;return;}
    CGRect fr=inBar(plate,bar);CGSize size=plate.bounds.size;
    if(!goodRect(fr)||size.width<32||size.width>80||size.height<28||size.height>60){if(f)foldClear(bar);foldSteadyMisses++;return;}
    fr=CGRectMake(CGRectGetMidX(fr)-size.width/2,CGRectGetMidY(fr)-size.height/2,size.width,size.height);
    if(f&&(f.sharedRoot!=root||f.host!=host||!CGSizeEqualToSize(f.steadyGlass.bounds.size,size))){foldClear(bar);f=nil;}
    NSArray<UIView *> *nodes=seed;if(!nodes){NSMutableArray *a=[NSMutableArray array];badgeCollect(bar,bar,a,0);nodes=a;}
    UIView *number=nil;NSString *count=nil;
    for(UIView *v in nodes)if(exactNumberBadge(v)){NSString *t=nativeNumberText(v);CGRect r=inBar(v,bar);if(t.length&&goodRect(r)&&CGRectGetMidX(r)<bar.bounds.size.width*.25){number=v;count=t;break;}}
    if(!number){UILabel *label=findBadgeLabel(bar,findTitle(bar,nodes),nodes);if(label){count=unreadString(labelText(label));if(count.length)number=badgeSource(label,bar);}}
    if(!f){
        WCGGlassSurface *g=sideMakeSurface(size);NSUInteger budget=128;
        if(!g||!cardRealGlass(g,0,&budget)){foldSteadyMisses++;return;}
        f=[WCGFoldState new];f.owner=bar.topItem;f.host=host;f.sharedRoot=root;f.sources=[NSMutableArray array];f.steadyGlass=g;
        f.arrow=[UIImageView new];f.arrow.contentMode=UIViewContentModeScaleAspectFit;f.badge=[UIImageView new];[g.contentView addSubview:f.arrow];[g.contentView addSubview:f.badge];
        WCGFoldTap *tap=[WCGFoldTap new];tap.tag=BadgeTag;tap.owner=vc;tap.backgroundColor=UIColor.clearColor;tap.isAccessibilityElement=YES;tap.accessibilityLabel=@"返回";tap.accessibilityTraits=UIAccessibilityTraitButton;
        for(UIView *v=arrow.superview;v&&v!=host;v=v.superview)if([v isKindOfClass:UIControl.class]){tap.nativeButton=(UIControl *)v;break;}
        [tap addTarget:tap action:@selector(activate) forControlEvents:UIControlEventTouchUpInside];f.tap=tap;
        g.frame=fr;tap.frame=fr;[bar addSubview:g];[bar addSubview:tap];
        if(g.superview!=bar||tap.superview!=bar){[g removeFromSuperview];[tap removeFromSuperview];foldSteadyMisses++;return;}
        objc_setAssociatedObject(bar,&FoldStateKey,f,OBJC_ASSOCIATION_RETAIN_NONATOMIC);foldSteadyMounts++;foldBackMounts++;
    }
    if(!CGRectEqualToRect(f.steadyGlass.frame,fr))f.steadyGlass.frame=fr;if(!CGRectEqualToRect(f.tap.frame,fr))f.tap.frame=fr;
    if(![f.arrow.image isEqual:arrow.image])f.arrow.image=arrow.image;UIColor *tint=arrow.tintColor?:UIColor.labelColor;if(![f.arrow.tintColor isEqual:tint])f.arrow.tintColor=tint;
    CGFloat w=size.width,h=size.height;
    CGFloat aw=MIN(14,MAX(10,arrow.bounds.size.width)),ah=MIN(27,MAX(15,arrow.bounds.size.height)),bh=MIN(17,h-8),gap=3;
    UIFont *font=[UIFont systemFontOfSize:12 weight:UIFontWeightSemibold];CGFloat avail=w-aw-gap-8;
    if(avail<bh){aw=MAX(9,aw-(bh-avail));avail=w-aw-gap-8;}
    BOOL show=number&&count.length&&bh>=12&&avail>=bh;
    if(show){CGFloat bw=MIN(avail,MAX(bh,ceil([count sizeWithAttributes:@{NSFontAttributeName:font}].width)+6));CGFloat x=(w-aw-gap-bw)/2;
        f.arrow.frame=CGRectMake(x,(h-ah)/2,aw,ah);f.badge.frame=CGRectMake(x+aw+gap,(h-bh)/2,bw,bh);
        if(![f.count isEqualToString:count]||!CGSizeEqualToSize(f.badgeSize,CGSizeMake(bw,bh))||!f.badge.image){f.badge.image=badgeOriginalArtwork(count,CGSizeMake(bw,bh),font);f.count=count;f.badgeSize=CGSizeMake(bw,bh);foldBadgeMoves++;}
        f.badge.hidden=NO;reconcileSources(f.sources,@[number]);if(exactNumberBadge(number))hideExactNumber(number,f.sources);
    }else{f.arrow.frame=CGRectMake((w-aw)/2,(h-ah)/2,aw,ah);f.badge.hidden=YES;f.count=nil;restoreSources(f.sources);[f.sources removeAllObjects];}
    // Unlike 0.5.2, hide the actual shared renderer, not just the child plate.
    // The bar proxy and its tap target are the only visible left item.
    sideGate(root,YES);f.steadyGlass.hidden=NO;f.tap.hidden=NO;
    if(bar.subviews.lastObject!=f.tap){[bar bringSubviewToFront:f.steadyGlass];[bar bringSubviewToFront:f.tap];}
}
static void foldBack(UINavigationBar *bar,UIViewController *vc){foldBackWithNodes(bar,vc,nil);}
static void foldApply(UINavigationBar *bar,UIViewController *vc,NSArray<UIView *> *views){
    foldVisits++;
    UILabel *label=nil;for(UIView *v in views)if([v isKindOfClass:UILabel.class]&&foldTitleText(labelText((UILabel *)v))){CGRect r=inBar(v,bar);if(goodRect(r)&&fabs(CGRectGetMidX(r)-CGRectGetMidX(bar.bounds))<bar.bounds.size.width*.22){label=(id)v;break;}}
    if(label){
        BOOL had=objc_getAssociatedObject(bar,&GlassKey)!=nil;CGFloat y=rowCenter(bar,views,NO),width=MIN(bar.bounds.size.width*.55,MAX(38,textSize(label).width+28));
        if(!had&&width>=38){BOOL native=NO;UIView *backend=cardNewSurface(CGRectMake(0,0,width,38),19,&native);
            if(backend){WCGGlassSurface *g=[[WCGGlassSurface alloc]initWithFrame:CGRectMake(CGRectGetMidX(bar.bounds)-width/2,y-19,width,38)];g.tag=GlassTag;g.backend=backend;g.appliedRadius=19;backend.frame=g.bounds;backend.autoresizingMask=UIViewAutoresizingFlexibleWidth|UIViewAutoresizingFlexibleHeight;[g insertSubview:backend atIndex:0];objc_setAssociatedObject(bar,&GlassKey,g,OBJC_ASSOCIATION_RETAIN_NONATOMIC);}}
        if(objc_getAssociatedObject(bar,&GlassKey)&&renderTitle(bar,bar,&GlassKey,&TitleSourcesKey,@[label],CGRectGetMidX(bar.bounds),y,bar.bounds.size.width*.55,NO)&&!had)foldTitleMounts++;
    }
    foldBackWithNodes(bar,vc,views);
}

static void apply(UINavigationBar *bar,UIViewController *vc) {
    if(!bar||busy||!NSThread.isMainThread)return;
    // UIKit can change topItem/topViewController while the outgoing page is
    // still visible. Do not remove its glass or restore the native title yet.
    if(visualHoldForBar(bar)){
        visualHoldUpdate(bar);
        visualHoldSkips++;return;
    }
    BOOL chat=isChat(vc),main=isMainPage(vc);
    BOOL folded=!chat&&!main&&foldPage(vc,bar,nil);
    if(!folded)foldClear(bar);
    if(folded&&bar.window&&!bar.hidden&&bar.topItem==vc.navigationItem){
        busy=YES;[CATransaction begin];[CATransaction setDisableActions:YES];
        @try{[UIView performWithoutAnimation:^{
            if(objc_getAssociatedObject(bar,&TitleOwnerKey)!=vc.navigationItem){removeGlass(bar);restoreBadge(bar);objc_setAssociatedObject(bar,&TitleOwnerKey,vc.navigationItem,OBJC_ASSOCIATION_RETAIN_NONATOMIC);}
            // A coordinator may finish before UIKit commits the destination item.
            WCGMainTitleCache *cache=objc_getAssociatedObject(vc,&MainTitleCacheKey);
            if(cache.glass&&objc_getAssociatedObject(vc,&MainRootGlassKey)==cache.glass){
                NSMutableArray *sources=objc_getAssociatedObject(vc,&RootSourcesKey);
                objc_setAssociatedObject(vc,&MainRootGlassKey,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
                objc_setAssociatedObject(vc,&RootSourcesKey,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
                cache.glass.frame=cache.barFrame;[bar addSubview:cache.glass];
                objc_setAssociatedObject(bar,&GlassKey,cache.glass,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
                objc_setAssociatedObject(bar,&TitleSourcesKey,sources?:[NSMutableArray array],OBJC_ASSOCIATION_RETAIN_NONATOMIC);foldReturnHandoffs++;
            }
            NSMutableArray *v=[NSMutableArray array];badgeCollect(bar,bar,v,0);foldApply(bar,vc,v);
            rememberTitleGeometry(bar,vc,YES);
        }];}@finally{[CATransaction commit];busy=NO;}return;
    }
    if(!chat&&!main){removeGlass(bar);restoreBadge(bar);if(vc)clearMainRootGlass(vc);objc_setAssociatedObject(bar,&TitleOwnerKey,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);return;}
    if(bar.topItem!=vc.navigationItem)return;
    if(bar.hidden||!bar.window||CGRectGetWidth(bar.bounds)<200)return;
    busy=YES;[CATransaction begin];[CATransaction setDisableActions:YES];
    @try{[UIView performWithoutAnimation:^{
        if(objc_getAssociatedObject(bar,&TitleOwnerKey)!=vc.navigationItem){
            removeGlass(bar);
            WCGUnreadState *incoming=objc_getAssociatedObject(bar,&BadgeKey);
            // The pre-layout hook may already have mounted this very item.
            // A title ownership change must not dispose its current badge.
            if(!chat||incoming.owner!=vc.navigationItem)restoreBadge(bar);
            objc_setAssociatedObject(bar,&TitleOwnerKey,vc.navigationItem,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
            if(main){
                WCGMainTitleCache *cache=objc_getAssociatedObject(vc,&MainTitleCacheKey);
                UIView *rootGlass=objc_getAssociatedObject(vc,&MainRootGlassKey);
                // A completion callback can precede UIKit's topItem update.
                // Promote the parked home surface when the item is ready.
                if(cache.glass&&rootGlass==cache.glass&&goodRect(cache.barFrame)){
                    NSMutableArray *sources=objc_getAssociatedObject(vc,&RootSourcesKey);
                    objc_setAssociatedObject(vc,&MainRootGlassKey,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
                    objc_setAssociatedObject(vc,&RootSourcesKey,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
                    cache.glass.frame=cache.barFrame;[bar addSubview:cache.glass];
                    objc_setAssociatedObject(bar,&GlassKey,cache.glass,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
                    objc_setAssociatedObject(bar,&TitleSourcesKey,sources?:[NSMutableArray array],OBJC_ASSOCIATION_RETAIN_NONATOMIC);
                    visualHomeHandoffs++;
                }
            }
        }
        NSMutableArray *views=[NSMutableArray array];collect(bar,bar,views,0);UIView *title=findTitle(bar,views);
        if(!chat)restoreBadge(bar);
        updateGlass(bar,vc,title,views);
        rememberTitleGeometry(bar,vc,main);
        if(chat){fixBadge(bar,title,views);if(vc.isViewLoaded&&vc.view.window&&UIApplication.sharedApplication.applicationState==UIApplicationStateActive)pinActivate(vc);}if(main&&objc_getAssociatedObject(bar,&GlassKey))clearMainRootGlass(vc);
    }];}@finally{[CATransaction commit];busy=NO;}
}
@class WCGEmptyPagePair;
@interface WCGChatVisualHold : NSObject
@property(nonatomic,weak) UIViewController *chat;
@property(nonatomic,weak) UINavigationController *nav;
@property(nonatomic,weak) UINavigationBar *bar;
@property(nonatomic,weak) UIViewController *home;
@property(nonatomic) BOOL registered;
@property(nonatomic) CFTimeInterval offscreenSince;
@property(nonatomic,weak) id<UIViewControllerTransitionCoordinator> coordinator;
@property(nonatomic,strong) WCGGlassSurface *title;
@property(nonatomic) CGRect titleBarFrame;
@property(nonatomic) CGRect titlePageFrame;
@property(nonatomic) BOOL movedTitle;
@property(nonatomic,strong) WCGMainTitleCache *homeCache;
@property(nonatomic,strong) NSMutableArray<UIView *> *homeSources;
@property(nonatomic,strong) NSArray<WCGGlassSurface *> *sideSurfaces;
@property(nonatomic,strong) NSArray<UIView *> *sideNodes;
@property(nonatomic,strong) NSMutableArray<UIView *> *sideRoots;
@property(nonatomic) BOOL sideAttempted;
@property(nonatomic,strong) WCGGlassSurface *foldBackProxy;
@property(nonatomic,strong) UIView *foldIncomingHost;
@property(nonatomic,strong) WCGGlassSurface *homePlusProxy;
@property(nonatomic) BOOL homePlusConsidered;
// Empty chat already has its own two surfaces; never acquire a shared gate.
@property(nonatomic) BOOL emptyPairMode516;
@property(nonatomic,strong) WCGEmptyPagePair *emptyPair516;
@property(nonatomic) CFTimeInterval emptyReturnedSince516;
@property(nonatomic) BOOL emptyFinishPending517;
@end
@implementation WCGChatVisualHold
@end
// A short-lived fence belongs to the particular empty-chat pop, not to a
// contact name or the shared navigation bar's next item. Only chat pushes
// racing this pop are deferred. No gesture or delegate is replaced.
@interface WCGEmptyReturnFence517 : NSObject
@property(nonatomic,weak) UIViewController *outgoing;
@property(nonatomic,weak) UIViewController *destination;
@property(nonatomic,weak) UINavigationItem *outgoingItem;
@property(nonatomic) BOOL finished;
@property(nonatomic) BOOL queued;
@property(nonatomic) CFTimeInterval stableSince;
@property(nonatomic) CFTimeInterval finishedAt;
@end
@implementation WCGEmptyReturnFence517
@end
static BOOL visualGestureActive(UINavigationController *nav){
    UIGestureRecognizerState state=nav.interactivePopGestureRecognizer.state;
    return state==UIGestureRecognizerStateBegan||state==UIGestureRecognizerStateChanged;
}
// Whole shared platter handoff, not individual glass-interaction child suppression.
// Do not move SwiftUI-owned UIKit views, remove constraints, or cancel native animations.
static BOOL sideSharedRoot(UIView *v){
    return v&&[NSStringFromClass(v.class) isEqualToString:@"UIKit.NavigationBarPlatterContainer_v2"];
}
static UIView *sideRootFor(UIView *v,UINavigationBar *bar){
    for(UIView *p=v;p&&p!=bar;p=p.superview)if(sideSharedRoot(p))return p;
    return nil;
}
static void sideFindRoots(UIView *v,NSMutableArray<UIView *> *roots,NSUInteger depth,NSUInteger *budget){
    if(!v||depth>7||!*budget||roots.count>=4)return;
    (*budget)--;
    if(sideSharedRoot(v)){[roots addObject:v];return;}
    for(UIView *child in v.subviews)sideFindRoots(child,roots,depth+1,budget);
}
static BOOL sideCanGate(UIView *v){
    return v&&originalOpacity&&!objc_getAssociatedObject(v.layer,&SuppressKey);
}
static void sideGate(UIView *v,BOOL root){
    if(!sideCanGate(v))return;
    CALayer *l=v.layer;
    if(!objc_getAssociatedObject(l,&SideGateOpacityKey)){
        objc_setAssociatedObject(l,&SideGateOpacityKey,@(l.opacity),OBJC_ASSOCIATION_RETAIN_NONATOMIC);
        objc_setAssociatedObject(l,&SideGateHiddenKey,@(l.hidden),OBJC_ASSOCIATION_RETAIN_NONATOMIC);
        if(root)sideRootGates++;else sideNodeGates++;
    }else if(!l.hidden||l.opacity!=0)sideReasserts++;
    // Layer-only visibility: keep UIKit's view hierarchy, layout and animations alive.
    // hidden also gates a presentation-opacity animation already in flight.
    if(!l.hidden)l.hidden=YES;
    if(l.opacity!=0)originalOpacity(l,@selector(setOpacity:),0);
}
static void sideUngate(UIView *v){
    CALayer *l=v.layer;NSNumber *opacity=objc_getAssociatedObject(l,&SideGateOpacityKey);
    if(!opacity)return;
    NSNumber *hidden=objc_getAssociatedObject(l,&SideGateHiddenKey);
    objc_setAssociatedObject(l,&SideGateOpacityKey,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    objc_setAssociatedObject(l,&SideGateHiddenKey,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    if(l.hidden!=hidden.boolValue)l.hidden=hidden.boolValue;
    // If another module acquired suppression meanwhile, honor it.
    if(objc_getAssociatedObject(l,&SuppressKey))l.opacity=opacity.floatValue;
    else originalOpacity(l,@selector(setOpacity:),opacity.floatValue);
    sideReleases++;
}
static BOOL sideIncomingUses(UIView *v,UINavigationItem *item){
    if(!v||!item)return NO;
    for(NSUInteger i=0;i<2;i++){
        UIView *host=traceSideItem(item,i==1);
        if(host&&(host==v||isWithin(host,v)||isWithin(v,host)))return YES;
    }
    return NO;
}
static void sidePruneRetired(UINavigationBar *bar,UINavigationItem *incoming){
    static __thread BOOL pruning;
    if(!bar||pruning)return;
    NSHashTable<UIView *> *retired=objc_getAssociatedObject(bar,&SideRetiredKey);
    if(!retired.count)return;
    UINavigationItem *current=incoming;
    if(!current&&navForBar(bar).topViewController.navigationItem==bar.topItem)current=bar.topItem;
    pruning=YES;[CATransaction begin];[CATransaction setDisableActions:YES];
    @try{for(UIView *v in retired.allObjects){
        if(!v.window||v.window!=bar.window||sideIncomingUses(v,current)){sideUngate(v);[retired removeObject:v];}
        else sideGate(v,NO);
    }}@finally{[CATransaction commit];pruning=NO;}
    if(!retired.count)objc_setAssociatedObject(bar,&SideRetiredKey,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
}
static WCGGlassSurface *sideMakeSurface(CGSize size){
    CGRect bounds=(CGRect){CGPointZero,size};CGFloat radius=MIN(size.width,size.height)/2;
    WCGGlassSurface *s=[[WCGGlassSurface alloc]initWithFrame:bounds];
    UIView *backend=wcgNativeSurface(bounds,radius);if(!backend)return nil;
    backend.frame=bounds;backend.autoresizingMask=UIViewAutoresizingFlexibleWidth|UIViewAutoresizingFlexibleHeight;
    [s insertSubview:backend atIndex:0];s.backend=backend;s.appliedRadius=radius;s.tag=GlassTag;
    return s;
}
static BOOL sideSizeOK(CGSize size){return size.width>=32&&size.width<=80&&size.height>=28&&size.height<=60;}
// 0.5.12: native interaction views can be present while their SwiftUI
// backing is empty. Supply only a verified native background inside the
// actual item, never a new button or a fixed-screen overlay.
static BOOL contactsPage511(UIViewController *vc){return vc&&mainPageKind(vc)==2&&named(vc,@"ContactsViewController");}
static UIView *contactsPlusHost511(UIViewController *vc,UINavigationBar *bar){
    if(!contactsPage511(vc)||!bar||bar.topItem!=vc.navigationItem)return nil;
    NSArray<UIBarButtonItem *> *items=vc.navigationItem.rightBarButtonItems;
    if(!items.count&&vc.navigationItem.rightBarButtonItem)items=@[vc.navigationItem.rightBarButtonItem];
    UIView *best=nil;CGFloat bestX=-CGFLOAT_MAX;
    for(UIBarButtonItem *item in items){
        UIView *h=item.customView;if(!h||!isWithin(h,bar)||h.hidden||!sideSizeOK(h.bounds.size)||h.bounds.size.width>64)continue;
        CGRect r=inBar(h,bar);if(!goodRect(r)||CGRectGetMidX(r)<CGRectGetWidth(bar.bounds)*.65)continue;
        // Only accept an actual WeChat button/icon, not an arbitrary container.
        if(!nativeBackArrowIn(h))continue;
        if(CGRectGetMidX(r)>bestX){bestX=CGRectGetMidX(r);best=h;}
    }return best;
}
// 0 = proven empty/absent backing; 1 = backing covers this item;
// -1 = ambiguous. A zero-sized SwiftUI ancestor is legal: test the actual
// unattached CALayer backing, not the ancestor's own bounds.
static NSInteger steadyBacking511(UIView *host,UINavigationBar *bar){
    UIView *plate=tracePlate(host,bar);if(!plate)return 0;
    if(originalGlass(plate))return 1;
    UIView *root=sideRootFor(plate,bar);if(!root)return -1;
    if(objc_getAssociatedObject(root.layer,&SideGateOpacityKey))return -1;
    CALayer *window=host.window.layer;if(!window)return -1;
    BOOL found=NO,nonempty=NO;
    for(UIView *v=plate.superview;v&&v!=bar;v=v.superview){
        if(named(v,@"SwiftUI._UIInheritedView"))for(CALayer *layer in v.layer.sublayers){
            if(layer.class!=CALayer.class||[layer.delegate isKindOfClass:UIView.class])continue;
            found=YES;
            if(!goodRect(layer.bounds)){
                @try{
                    CALayer *p=(CALayer *)layer.presentationLayer,*h=(CALayer *)host.layer.presentationLayer,*w=(CALayer *)window.presentationLayer;
                    if(p&&h&&w&&goodRect(p.bounds)&&homePlusLayerVisible(p,w)){
                        CGRect pa=[p convertRect:p.bounds toLayer:w],pb=[h convertRect:h.bounds toLayer:w],q=CGRectIntersection(pa,pb);
                        if(goodRect(pa)&&goodRect(pb)&&!CGRectIsNull(q)&&q.size.width>=pb.size.width*.88&&q.size.height>=pb.size.height*.88)return 1;
                    }
                }@catch(__unused NSException *e){return -1;}
                continue;
            }
            nonempty=YES;
            @try{
                CGRect a=[layer convertRect:layer.bounds toLayer:window],b=[host.layer convertRect:host.layer.bounds toLayer:window];
                CGRect overlap=CGRectIntersection(a,b);
                if(!goodRect(a)||!goodRect(b)||CGRectIsNull(overlap)||overlap.size.width<b.size.width*.88||overlap.size.height<b.size.height*.88||!homePlusLayerVisible(layer,window))continue;
                // The shared chat backing may span BOTH buttons (400x44).
                // A finite, empty presentation is treated as not drawing.
                CALayer *p=(CALayer *)layer.presentationLayer,*h=(CALayer *)host.layer.presentationLayer,*w=(CALayer *)window.presentationLayer;
                if(p&&h&&w){CGRect pa=[p convertRect:p.bounds toLayer:w],pb=[h convertRect:h.bounds toLayer:w];CGRect q=CGRectIntersection(pa,pb);
                    if(!goodRect(pa)||!goodRect(pb)||CGRectIsNull(q)||q.size.width<pb.size.width*.88||q.size.height<pb.size.height*.88||!homePlusLayerVisible(p,w))continue;}
                return 1;
            }@catch(__unused NSException *e){return -1;}
        }
        if(v==root)break;
    }
    // A positively identified empty backing is the defect seen in the logs.
    // Nonempty but noncovering backing is also safe to supplement when the
    // actual item belongs to the current page. Unknown topology fails closed.
    if(found&&!nonempty)return 0;
    return found?0:-1;
}
static void steadyRemove511(UIView *host){
    UIView *g=objc_getAssociatedObject(host,&SteadyGlassKey);if(!g)return;
    objc_setAssociatedObject(host,&SteadyGlassKey,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);[g removeFromSuperview];steadyReleases++;
}
// Contacts' native platter expands to 104pt while the search action appears.
// Its wide model OR presentation means the compact supplement must yield.
static BOOL steadyMerged512(UIView *host,UINavigationBar *bar){
    UIView *p=tracePlate(host,bar);if(!p)return NO;
    CALayer *presentation=(CALayer *)p.layer.presentationLayer;
    return p.bounds.size.width>66||p.frame.size.width>66||(presentation&&presentation.bounds.size.width>66);
}
// Keep the pair on the chat root, outside UIKit's SwiftUI navigation platter.
// Public UIBarButtonItem.hidesSharedBackground avoids double backgrounds.
// No new tap targets, no opacity/animation lease on a private CALayer.
@interface WCGEmptyPagePair : NSObject
@property(nonatomic,copy) NSArray<UIBarButtonItem *> *items;
@property(nonatomic,copy) NSArray<UIView *> *hosts;
@property(nonatomic,copy) NSArray<NSNumber *> *savedBackgrounds;
@property(nonatomic,copy) NSArray<WCGGlassSurface *> *surfaces;
@property(nonatomic,strong) NSMutableArray<UIView *> *icons;
@property(nonatomic) BOOL released516;
@end
@implementation WCGEmptyPagePair
@end
static BOOL emptyChat512(UIViewController *vc){
    if(!isChat(vc)||!vc.isViewLoaded)return NO;
    for(UIView *v in vc.view.subviews)if([v isKindOfClass:UITableView.class]&&named(v,@"MMTableView")){
        UITableView *t=(UITableView *)v;
        return t.contentSize.height<=.5;
    }return NO;
}
// A newly created conversation can contain a real message (59pt in the
// supplied trace) and still have no scroll-edge backing. The table must fit
// in the usable viewport; never use a message count or a contact identifier.
static BOOL shortChat519(UIViewController *vc){
    if(!isChat(vc)||!vc.isViewLoaded)return NO;
    for(UIView *v in vc.view.subviews)if([v isKindOfClass:UITableView.class]&&named(v,@"MMTableView")){
        UITableView *t=(UITableView *)v;UIEdgeInsets inset=t.adjustedContentInset;
        CGFloat height=t.contentSize.height,usable=t.bounds.size.height-inset.top-inset.bottom;
        return isfinite(height)&&isfinite(usable)&&height>.5&&usable>0&&height<=usable+.5;
    }return NO;
}
static BOOL emptyPageMode513(UIViewController *vc){
    return isChat(vc)&&(objc_getAssociatedObject(vc,&EmptyPageStateKey)!=nil||emptyChat512(vc));
}
static NSArray<UIBarButtonItem *> *emptyItems513(UIViewController *vc){
    UINavigationItem *n=vc.navigationItem;
    UIBarButtonItem *l=n.leftBarButtonItem,*r=n.rightBarButtonItem;
    if(!l||!r||l==r||!l.customView||!r.customView||n.leftBarButtonItems.count>1||n.rightBarButtonItems.count>1)return nil;
    SEL groupSel=NSSelectorFromString(@"buttonGroup"),itemsSel=NSSelectorFromString(@"barButtonItems");
    for(UIBarButtonItem *item in @[l,r])if([item respondsToSelector:groupSel]){
        id group=((id(*)(id,SEL))objc_msgSend)(item,groupSel);
        if(group){
            if(![group respondsToSelector:itemsSel])return nil;
            id groupItems=((id(*)(id,SEL))objc_msgSend)(group,itemsSel);
            if(![groupItems isKindOfClass:NSArray.class])return nil;
            NSArray<UIBarButtonItem *> *typedItems=(NSArray<UIBarButtonItem *> *)groupItems;
            if(typedItems.count>1)return nil;
        }
    }
    return @[l,r];
}
// Read only: prove that BOTH real items share the specific zero-size backing
// from the diagnostic tree. Unknown topology and active private gates fail closed.
static BOOL shortMissingBacking519(UINavigationBar *bar,NSArray<UIBarButtonItem *> *items){
    if(items.count!=2)return NO;
    UIView *l=items[0].customView,*r=items[1].customView;
    if(!l||!r||!l.window||l.window!=bar.window||r.window!=bar.window||!isWithin(l,bar)||!isWithin(r,bar))return NO;
    UIView *lp=tracePlate(l,bar),*rp=tracePlate(r,bar);
    UIView *root=sideRootFor(lp,bar);
    if(!lp||!rp||!root||sideRootFor(rp,bar)!=root||objc_getAssociatedObject(root.layer,&SideGateOpacityKey))return NO;
    shortBackingChecks519++;
    if(steadyBacking511(l,bar)!=0||steadyBacking511(r,bar)!=0)return NO;
    for(UIView *v=lp.superview;v&&v!=bar;v=v.superview){
        if(named(v,@"SwiftUI._UIInheritedView")&&isWithin(rp,v))for(CALayer *layer in v.layer.sublayers){
            if(layer.class!=CALayer.class||[layer.delegate isKindOfClass:UIView.class])continue;
            CALayer *p=(CALayer *)layer.presentationLayer;
            if(layer.bounds.size.width<=.5&&layer.bounds.size.height<=.5&&(!p||(p.bounds.size.width<=.5&&p.bounds.size.height<=.5)))return YES;
        }
        if(v==root)break;
    }return NO;
}
static BOOL emptyBackgroundAPI513(UIBarButtonItem *item){
    Method g=class_getInstanceMethod(item.class,NSSelectorFromString(@"hidesSharedBackground"));
    Method s=class_getInstanceMethod(item.class,NSSelectorFromString(@"setHidesSharedBackground:"));
    if(!g||!s||method_getNumberOfArguments(g)!=2||method_getNumberOfArguments(s)!=3||!wcgArg(s,2,"Bc"))return NO;
    char getter[16]={0},setter[16]={0};method_getReturnType(g,getter,sizeof(getter));method_getReturnType(s,setter,sizeof(setter));
    return (!strcmp(getter,"B")||!strcmp(getter,"c"))&&!strcmp(setter,"v");
}
static BOOL emptyBackgroundGet513(UIBarButtonItem *item){return ((BOOL(*)(id,SEL))objc_msgSend)(item,NSSelectorFromString(@"hidesSharedBackground"));}
static void emptyBackgroundSet513(UIBarButtonItem *item,BOOL value){
    if(emptyBackgroundAPI513(item)&&emptyBackgroundGet513(item)!=value)((void(*)(id,SEL,BOOL))objc_msgSend)(item,NSSelectorFromString(@"setHidesSharedBackground:"),value);
}
static void emptyPairRelease516(WCGEmptyPagePair *p){
    if(!p||p.released516)return;
    p.released516=YES;
    [CATransaction begin];[CATransaction setDisableActions:YES];
    @try{
        for(UIView *g in p.surfaces)[g removeFromSuperview];
        restoreSources(p.icons);
        for(NSUInteger i=0;i<p.items.count&&i<p.savedBackgrounds.count;i++){
            @try{if(emptyBackgroundAPI513(p.items[i])&&emptyBackgroundGet513(p.items[i]))emptyBackgroundSet513(p.items[i],p.savedBackgrounds[i].boolValue);}@catch(__unused NSException *e){}
        }
        emptyPageReleases++;traceEvent(@"empty page visual pair released");traceCheckpoint();
    }@finally{[CATransaction commit];}
}
static void emptyPageRelease513(UIViewController *vc){
    if(!vc)return;
    WCGEmptyPagePair *p=objc_getAssociatedObject(vc,&EmptyPageStateKey);if(!p)return;
    // Remove association before public setters request another layout.
    objc_setAssociatedObject(vc,&EmptyPageStateKey,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    emptyPairRelease516(p);
}
static BOOL sideCopyImage(WCGGlassSurface *surface,UIImageView *source,UIView *plate);
// The badge overlay is foreground only. Copy its real artwork into the page
// pair, and suppress the overlay rather than fighting its arrow ownership.
static BOOL emptyBadgeReady523(WCGUnreadState *badge,UIViewController *vc,UIView *host){
    return badge&&badge.owner==vc.navigationItem&&badge.glass.superview==host&&
        !badge.glass.hidden&&badge.arrow.image&&badge.display.image;
}
static void emptyPairRefreshBadge523(WCGEmptyPagePair *p,UINavigationBar *bar,UIViewController *vc){
    if(p.released516||p.surfaces.count!=2||p.hosts.count!=2||p.icons.count!=2)return;
    UIView *host=p.hosts[0],*old=p.icons[0];
    WCGUnreadState *badge=objc_getAssociatedObject(bar,&BadgeKey);
    BOOL hasBadge=emptyBadgeReady523(badge,vc,host);
    UIImageView *arrow=hasBadge?badge.arrow:nativeBackArrowIn(host);
    UIView *source=hasBadge?badge.glass:arrow;
    if(!arrow.image||!source)return;
    // Wait for an in-progress badge update; do not steal its suppressed arrow.
    if(!hasBadge&&badge.owner==vc.navigationItem&&badge.glass.superview==host)return;
    if(source!=old&&objc_getAssociatedObject(source.layer,&SuppressKey))return;
    NSArray<UIImageView *> *art=hasBadge?@[arrow,badge.display]:@[arrow];
    WCGGlassSurface *surface=p.surfaces[0];
    NSArray<UIView *> *existing=surface.contentView.subviews;
    NSMutableArray<NSValue *> *frames=[NSMutableArray arrayWithCapacity:art.count];
    BOOL changed=source!=old||existing.count!=art.count;
    for(NSUInteger i=0;i<art.count;i++){
        UIImageView *image=art[i];CGRect f=[image convertRect:image.bounds toView:host];
        if(!image.image||!goodRect(f)||CGRectGetMinX(f)<-2||CGRectGetMinY(f)<-2||CGRectGetMaxX(f)>host.bounds.size.width+2||CGRectGetMaxY(f)>host.bounds.size.height+2)return;
        [frames addObject:[NSValue valueWithCGRect:f]];
        if(!changed){UIView *v=existing[i];if(![v isKindOfClass:UIImageView.class]||![((UIImageView *)v).image isEqual:image.image])changed=YES;}
        if(!changed){UIImageView *v=(UIImageView *)existing[i];if(!CGRectEqualToRect(v.frame,f)||(v.tintColor!=image.tintColor&&![v.tintColor isEqual:image.tintColor]))changed=YES;}
    }
    if(!changed)return;
    // Commit new foreground and suppression in the same transaction. If the
    // badge has taken ownership of the raw arrow, leave its suppression alone.
    if(source!=old){
        if(!(hasBadge&&[badge.sources containsObject:old]))unsuppress(old);
        [p.icons removeObjectAtIndex:0];
        suppress(source,p.icons);
        [p.icons removeObjectIdenticalTo:source];[p.icons insertObject:source atIndex:0];
    }
    for(UIView *v in existing)[v removeFromSuperview];
    for(NSUInteger i=0;i<art.count;i++){
        UIImageView *original=art[i],*copy=[[UIImageView alloc]initWithFrame:frames[i].CGRectValue];
        copy.image=original.image;copy.contentMode=original.contentMode;copy.tintColor=original.tintColor;copy.userInteractionEnabled=NO;copy.isAccessibilityElement=NO;
        [surface.contentView addSubview:copy];
    }
    shortBadgeRefresh523++;
}
static void emptyPageSync513(UINavigationBar *bar,UIViewController *vc){
    BOOL shortCandidate=!emptyPageMode513(vc)&&shortChat519(vc);
    if((!emptyPageMode513(vc)&&!shortCandidate)||!bar.window||!vc.view.window||bar.window!=vc.view.window||objc_getAssociatedObject(vc,&EmptyChatLeavingKey)||objc_getAssociatedObject(vc,&EmptyPageFailedKey))return;
    // Permit only a proven, non-interactive incoming transition. Never modify
    // item backgrounds during a pop, cancellation, or an unknown coordinator.
    UINavigationController *nav=vc.navigationController;
    if(nav.topViewController!=vc||bar.topItem!=vc.navigationItem||visualGestureActive(nav))return;
    id<UIViewControllerTransitionCoordinator> coordinator=vc.transitionCoordinator?:nav.transitionCoordinator;
    BOOL incoming=coordinator&&[coordinator viewControllerForKey:UITransitionContextToViewControllerKey]==vc&&
        [coordinator viewControllerForKey:UITransitionContextFromViewControllerKey]!=vc&&
        [coordinator viewControllerForKey:UITransitionContextFromViewControllerKey]!=nil&&
        !coordinator.initiallyInteractive&&!coordinator.isInteractive;
    if(coordinator&&!incoming)return;
    // A custom push may not publish its coordinator. The exact controller's
    // recent push token is a second, bounded entry proof; never accept it
    // for a pop, an interactive gesture or a noncurrent navigation item.
    NSNumber *pushed=objc_getAssociatedObject(vc,&ChatPushEntry522Key);
    if(!coordinator&&pushed&&CACurrentMediaTime()-pushed.doubleValue<.95&&
       !objc_getAssociatedObject(bar,&ChatVisualHoldBarKey))incoming=YES;
    WCGEmptyPagePair *p=objc_getAssociatedObject(vc,&EmptyPageStateKey);
    // A prepared pair already follows its incoming page. Do not recompute its
    // local position against a stationary shared bar until the push settles.
    if(p&&incoming){
        if(p.hosts.count==2&&vc.navigationItem.leftBarButtonItem==p.items.firstObject&&vc.navigationItem.rightBarButtonItem==p.items.lastObject&&p.items.firstObject.customView==p.hosts.firstObject&&p.items.lastObject.customView==p.hosts.lastObject)emptyPairRefreshBadge523(p,bar,vc);
        return;
    }
    if(!homeAllowed()){if(p)emptyPageRelease513(vc);objc_setAssociatedObject(vc,&EmptyPageFailedKey,@YES,OBJC_ASSOCIATION_RETAIN_NONATOMIC);return;}
    NSArray<UIBarButtonItem *> *items=emptyItems513(vc);
    if(!items.count)return;
    // During a positively identified noninteractive incoming push, a short
    // table and two real, ungrouped navigation items are enough to opt into
    // the page-owned pair. Transient SwiftUI backing geometry is not proof
    // of future glass readiness. Public per-item background hiding below
    // prevents a duplicate even if the backing appears later.
    if(shortCandidate){
        if(incoming){shortEarlyProofs520++;shortEntryDirect522++;}
        else if(!shortMissingBacking519(bar,items))return;
    }
    // A replaced navigation item is not our old item. Fail closed once rather
    // than creating a new pair on every SwiftUI backing or host change.
    if(p&&(![p.items isEqualToArray:items]||p.hosts[0]!=items[0].customView||p.hosts[1]!=items[1].customView)){objc_setAssociatedObject(vc,&EmptyPageFailedKey,@YES,OBJC_ASSOCIATION_RETAIN_NONATOMIC);emptyPageRelease513(vc);emptyPageMisses++;return;}
    NSMutableArray<NSValue *> *frames=[NSMutableArray arrayWithCapacity:2];
    for(UIBarButtonItem *item in items){
        UIView *h=item.customView;
        if(!h||h.window!=bar.window||!isWithin(h,bar)||!sideSizeOK(h.bounds.size)||h.bounds.size.width>64)return;
        CGRect f=[h convertRect:h.bounds toView:vc.view];
        if(incoming&&!p){
            // UIKit can put the new page at +/- screen width while the bar
            // stays stationary. Use the item's bar-local horizontal center,
            // and only the vertical window offset (no guessed X translation).
            CGRect row=[h convertRect:h.bounds toView:bar];
            CGRect barWindow=[bar convertRect:bar.bounds toView:bar.window];
            CGRect pageWindow=[vc.view convertRect:vc.view.bounds toView:bar.window];
            CGFloat pageWidth=CGRectGetWidth(vc.view.bounds),barWidth=CGRectGetWidth(bar.bounds);
            if(!goodRect(row)||!goodRect(barWindow)||!goodRect(pageWindow)||fabs(pageWidth-barWidth)>4)return;
            CGFloat x=CGRectGetMidX(row)+(pageWidth-barWidth)/2;
            CGFloat y=CGRectGetMidY(row)+CGRectGetMinY(barWindow)-CGRectGetMinY(pageWindow);
            f=CGRectMake(x-h.bounds.size.width/2,y-h.bounds.size.height/2,h.bounds.size.width,h.bounds.size.height);
        }
        if(!goodRect(f)||!sideSizeOK(f.size)||f.size.width>64||CGRectGetMinX(f)<-2||CGRectGetMaxX(f)>CGRectGetWidth(vc.view.bounds)+2||CGRectGetMinY(f)<0||CGRectGetMaxY(f)>160)return;
        if((frames.count==0&&CGRectGetMidX(f)>CGRectGetWidth(vc.view.bounds)*.35)||(frames.count==1&&CGRectGetMidX(f)<CGRectGetWidth(vc.view.bounds)*.65))return;
        [frames addObject:[NSValue valueWithCGRect:f]];
    }
    if(p){
        emptyPairRefreshBadge523(p,bar,vc);
        // Geometry only. Never inspect, gate or swap the private backing on scroll.
        for(NSUInteger i=0;i<2;i++){
            UIView *g=p.surfaces[i];CGRect f=frames[i].CGRectValue;
            // Match position, but keep the prepared capsule/icon size stable.
            CGPoint center=CGPointMake(CGRectGetMidX(f),CGRectGetMidY(f));
            if(fabs(g.center.x-center.x)>.5||fabs(g.center.y-center.y)>.5){g.center=center;emptyPageGeometryUpdates++;}
            if(g.superview==vc.view)keepAboveOriginal(vc.view,g);
        }
        return;
    }
    WCGUnreadState *badge=objc_getAssociatedObject(bar,&BadgeKey);
    NSMutableArray<WCGGlassSurface *> *surfaces=[NSMutableArray arrayWithCapacity:2];
    NSMutableArray<UIView *> *icons=[NSMutableArray arrayWithCapacity:2];
    NSMutableArray<NSNumber *> *saved=[NSMutableArray arrayWithCapacity:2];
    for(NSUInteger i=0;i<2;i++){
        UIBarButtonItem *item=items[i];UIView *h=item.customView;
        BOOL useBadge=i==0&&emptyBadgeReady523(badge,vc,h);
        if(i==0&&!useBadge&&badge.owner==vc.navigationItem&&badge.glass.superview==h)return;
        UIImageView *icon=useBadge?badge.arrow:nativeBackArrowIn(h);
        UIView *source=useBadge?badge.glass:icon;
        if(!emptyBackgroundAPI513(item)){objc_setAssociatedObject(vc,&EmptyPageFailedKey,@YES,OBJC_ASSOCIATION_RETAIN_NONATOMIC);emptyPageMisses++;traceEvent(@"empty page public background API unavailable");return;}
        if(!icon||objc_getAssociatedObject(source.layer,&SuppressKey))return;
        WCGGlassSurface *g=sideMakeSurface(h.bounds.size);NSUInteger budget=128;
        if(!g||!cardRealGlass(g,0,&budget)||!sideCopyImage(g,icon,h)||(useBadge&&!sideCopyImage(g,badge.display,h))){objc_setAssociatedObject(vc,&EmptyPageFailedKey,@YES,OBJC_ASSOCIATION_RETAIN_NONATOMIC);emptyPageMisses++;traceEvent(@"empty page native glass or icon preparation failed");return;}
        g.frame=frames[i].CGRectValue;g.userInteractionEnabled=NO;g.accessibilityElementsHidden=YES;
        [surfaces addObject:g];[icons addObject:source];[saved addObject:@(emptyBackgroundGet513(item))];
    }
    p=[WCGEmptyPagePair new];p.items=items;p.hosts=@[items[0].customView,items[1].customView];p.surfaces=surfaces;p.savedBackgrounds=saved;p.icons=[NSMutableArray array];
    // Publish ownership before public setters or attaching views (layout may reenter).
    objc_setAssociatedObject(vc,&EmptyPageStateKey,p,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    @try{
        for(WCGGlassSurface *g in surfaces){[vc.view addSubview:g];if(g.superview!=vc.view)@throw [NSException exceptionWithName:@"WCGEmptyMount" reason:nil userInfo:nil];}
        for(UIBarButtonItem *item in items){emptyBackgroundSet513(item,YES);if(!emptyBackgroundGet513(item))@throw [NSException exceptionWithName:@"WCGEmptyBackground" reason:nil userInfo:nil];emptyPagePublicHides++;}
        // Suppress only the two visual UIImageViews; MMBarButton retains original action and accessibility.
        for(UIView *icon in icons)suppress(icon,p.icons);
        emptyPageMounts++;if(incoming)emptyEarlyMounts515++;
        if(icons.firstObject==badge.glass){shortBadgeMount523++;traceEvent(@"short pair mounted with existing unread artwork");}
        if(shortCandidate){shortPairMounts519++;if(incoming)shortEarlyMounts520++;traceEvent(incoming?@"short incoming: public background pair latched without transient backing proof":@"short nonempty chat: confirmed empty shared backing; page pair latched");}

        NSNumber *started=objc_getAssociatedObject(vc,&EmptyEntryStart515Key);
        if(started)emptyLastMountMs515=(CACurrentMediaTime()-started.doubleValue)*1000;
        traceEvent([NSString stringWithFormat:@"empty page visual pair mounted (public item background) early=%d sinceWillAppear=%.1fms",incoming,emptyLastMountMs515]);traceCheckpoint();
    }@catch(__unused NSException *e){objc_setAssociatedObject(vc,&EmptyPageFailedKey,@YES,OBJC_ASSOCIATION_RETAIN_NONATOMIC);emptyPageRelease513(vc);emptyPageMisses++;}
}
static UIView *steadyEnsure512(UIView *host,NSHashTable<UIView *> *old,BOOL chat){
    UIView *g=objc_getAssociatedObject(host,&SteadyGlassKey);
    if(!g){NSUInteger budget=90;if(cardExistingGlass(host,0,&budget))return nil;
        BOOL native=NO;g=cardNewSurface(host.bounds,MIN(host.bounds.size.width,host.bounds.size.height)/2,&native);if(!g)return nil;
        g.tag=CardTag;g.userInteractionEnabled=NO;g.accessibilityElementsHidden=YES;g.backgroundColor=UIColor.clearColor;g.hidden=YES;
        g.autoresizingMask=UIViewAutoresizingFlexibleWidth|UIViewAutoresizingFlexibleHeight;
        // Publish before insertion to prevent a nested layout creating another glass.
        objc_setAssociatedObject(host,&SteadyGlassKey,g,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
        [host insertSubview:g atIndex:0];if(g.superview!=host){objc_setAssociatedObject(host,&SteadyGlassKey,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);return nil;}
        [old addObject:host];if(chat)chatSteadyMounts++;else contactsPlusMounts++;
    }else if(g.superview!=host)[host insertSubview:g atIndex:0];
    if(!CGRectEqualToRect(g.frame,host.bounds))g.frame=host.bounds;
    return g;
}
static void steadySync511(UINavigationBar *bar,UIViewController *vc){
    static __thread BOOL syncing;
    if(syncing||busy||badgeBusy||cardBusy||!NSThread.isMainThread||!bar)return;
    if(objc_getAssociatedObject(bar,&ChatVisualHoldBarKey))return;
    UIViewController *actual=navForBar(bar).topViewController;
    if(actual&&actual!=vc)return; // stale lifecycle callback must not release a newer page
    BOOL current=bar.window&&vc&&vc.navigationController.topViewController==vc&&bar.topItem==vc.navigationItem;
    BOOL chat=current&&isChat(vc),contacts=current&&contactsPage511(vc);
    NSHashTable<UIView *> *old=objc_getAssociatedObject(bar,&SteadyHostsKey);
    if(!chat&&!contacts&&!old.count)return;
    syncing=YES;[CATransaction begin];[CATransaction setDisableActions:YES];
    @try{
        BOOL allowed=homeAllowed();
        if(!current)return;
        if(!old){old=[NSHashTable weakObjectsHashTable];objc_setAssociatedObject(bar,&SteadyHostsKey,old,OBJC_ASSOCIATION_RETAIN_NONATOMIC);}
        NSMutableArray<UIView *> *targets=[NSMutableArray arrayWithCapacity:1];
        if(contacts){UIView *h=contactsPlusHost511(vc,bar);if(h)[targets addObject:h];else contactsPlusHostMisses++;}
        for(UIView *h in old.allObjects)if(!allowed||![targets containsObject:h]){steadyRemove511(h);[old removeObject:h];}
        if(chat){emptyPageSync513(bar,vc);return;}
        if(!allowed)return;
        // Other chat pages use the original native buttons, avoiding 0.5.11's
        // high-frequency per-button model/presentation handoffs.
        if(contacts)for(UIView *host in targets){
            UIView *g=objc_getAssociatedObject(host,&SteadyGlassKey);
            BOOL merged=steadyMerged512(host,bar);
            NSInteger backing=merged?1:steadyBacking511(host,bar);
            if(merged||backing==1){if(g&&!g.hidden){g.hidden=YES;steadyHandoffs++;if(merged)steadyMergedYields++;}continue;}
            if(backing<0||host.hidden||host.layer.hidden||objc_getAssociatedObject(host.layer,&SideGateOpacityKey))continue;
            g=steadyEnsure512(host,old,NO);if(!g){contactsPlusMisses++;continue;}
            if(g.hidden){g.hidden=NO;steadyHandoffs++;}
        }
    }@catch(__unused NSException *e){if(chat){objc_setAssociatedObject(vc,&EmptyPageFailedKey,@YES,OBJC_ASSOCIATION_RETAIN_NONATOMIC);emptyPageRelease513(vc);emptyPageMisses++;}}@finally{[CATransaction commit];syncing=NO;}
}
// Item layout callbacks are nested in UIKit/SwiftUI layout; never insert or
// remove a glass synchronously from those callbacks. Coalesce one next turn.
static void steadySchedule512(UINavigationBar *bar){
    if(!bar||!NSThread.isMainThread||objc_getAssociatedObject(bar,&SteadyQueuedKey))return;
    UIViewController *page=navForBar(bar).topViewController;
    if(!isChat(page)&&!contactsPage511(page)&&![(NSHashTable *)objc_getAssociatedObject(bar,&SteadyHostsKey) count])return;
    objc_setAssociatedObject(bar,&SteadyQueuedKey,@YES,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    // Hide only our compact supplement immediately on native expansion. Actual
    // allocation/removal is deferred, outside the nested item layout callback.
    if(contactsPage511(page)&&bar.topItem==page.navigationItem){
        UIView *h=contactsPlusHost511(page,bar),*g=objc_getAssociatedObject(h,&SteadyGlassKey);
        if(g&&!g.hidden&&steadyMerged512(h,bar)){[CATransaction begin];[CATransaction setDisableActions:YES];g.hidden=YES;[CATransaction commit];steadyMergedYields++;steadyHandoffs++;}
    }
    __weak UINavigationBar *weak=bar;
    dispatch_async(dispatch_get_main_queue(),^{UINavigationBar *b=weak;if(!b)return;
        // Keep the queue flag set during sync, so our own layout cannot enqueue itself.
        @try{steadyDeferredRuns++;steadySync511(b,navForBar(b).topViewController);}@finally{objc_setAssociatedObject(b,&SteadyQueuedKey,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);}
    });
}
static void steadyPrime511(UIViewController *vc){
    if(!isChat(vc)&&!contactsPage511(vc))return;
    UINavigationBar *bar=vc.navigationController.navigationBar;if(!bar)return;
    BOOL empty=emptyPageMode513(vc);
    if(empty&&objc_getAssociatedObject(vc,&EmptyPageStateKey))return;
    // All chat work is deferred; a table can acquire its first content size
    // after willAppear. Contacts keep the previously established path.
    if(!isChat(vc))steadySync511(bar,vc);
    NSObject *token=[NSObject new];objc_setAssociatedObject(vc,&SteadyPrimeKey,token,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    __weak UIViewController *weakVC=vc;__weak UINavigationBar *weakBar=bar;
    const double normalDelays[]={0,.05,.20};
    const double emptyDelays[]={0,.016,.035,.07,.12,.22,.40,.65,.90,1.20};
    BOOL extended=isChat(vc)&&(empty||shortChat519(vc)||!vc.isViewLoaded||objc_getAssociatedObject(vc,&ChatPushEntry522Key));
    const double *delays=extended?emptyDelays:normalDelays;
    for(NSUInteger i=0;i<(extended?sizeof(emptyDelays)/sizeof(emptyDelays[0]):sizeof(normalDelays)/sizeof(normalDelays[0]));i++)dispatch_after(dispatch_time(DISPATCH_TIME_NOW,(int64_t)(delays[i]*NSEC_PER_SEC)),dispatch_get_main_queue(),^{
        UIViewController *page=weakVC;UINavigationBar *b=weakBar;
        if(!page||!b||navForBar(b).topViewController!=page||objc_getAssociatedObject(page,&SteadyPrimeKey)!=token)return;
        if(isChat(page)&&(objc_getAssociatedObject(page,&EmptyPageStateKey)||objc_getAssociatedObject(page,&EmptyPageFailedKey)||objc_getAssociatedObject(page,&EmptyChatLeavingKey)))return;
        steadySync511(b,page);
    });
}
static BOOL returnPlusPage511(UIViewController *vc){return cardKind(vc)||contactsPage511(vc);}
static void sideWarm(UIViewController *vc){
    UINavigationBar *bar=vc.navigationController.navigationBar;
    if(!isChat(vc)||emptyPageMode513(vc)||!bar.window||bar.topItem!=vc.navigationItem||vc.navigationController.topViewController!=vc||objc_getAssociatedObject(bar,&ChatVisualHoldBarKey)||objc_getAssociatedObject(vc.navigationItem,&SideWarmKey))return;
    NSMutableArray<WCGGlassSurface *> *surfaces=[NSMutableArray arrayWithCapacity:2];
    for(NSUInteger i=0;i<2;i++){
        UIView *host=traceSideItem(vc.navigationItem,i==1),*plate=tracePlate(host,bar);
        if(!sideRootFor(plate,bar)||!sideSizeOK(plate.bounds.size))return;
        WCGGlassSurface *s=sideMakeSurface(plate.bounds.size);if(!s)return;[surfaces addObject:s];
    }
    objc_setAssociatedObject(vc.navigationItem,&SideWarmKey,surfaces,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
}
static BOOL sideCopyImage(WCGGlassSurface *surface,UIImageView *source,UIView *plate){
    if(!source.image||!plate)return NO;
    CGRect f=[source convertRect:source.bounds toView:plate];
    if(!goodRect(f)||CGRectGetMinX(f)<-2||CGRectGetMinY(f)<-2||CGRectGetMaxX(f)>CGRectGetWidth(plate.bounds)+2||CGRectGetMaxY(f)>CGRectGetHeight(plate.bounds)+2)return NO;
    UIImageView *image=[[UIImageView alloc]initWithFrame:f];image.image=source.image;image.contentMode=source.contentMode;
    image.tintColor=source.tintColor;image.userInteractionEnabled=NO;image.isAccessibilityElement=NO;
    [surface.contentView addSubview:image];return YES;
}
static void foldCacheBeforePush(UIViewController *vc,UINavigationBar *bar){
    if(!foldController(vc)||bar.topItem!=vc.navigationItem||!vc.isViewLoaded||!vc.view.window)return;
    rememberTitleGeometry(bar,vc,YES);
    WCGMainTitleCache *cache=objc_getAssociatedObject(vc,&MainTitleCacheKey);
    objc_setAssociatedObject(vc,&FoldReturnBackKey,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    if(!cache.glass||!goodRect(cache.pageFrame))return;
    UIView *host=traceSideItem(vc.navigationItem,NO),*plate=tracePlate(host,bar);
    if(!host||!sideRootFor(plate,bar)||!sideSizeOK(plate.bounds.size))return;
    WCGFoldState *f=objc_getAssociatedObject(bar,&FoldStateKey);
    BOOL steady=f.owner==vc.navigationItem&&f.steadyGlass.superview==bar&&f.arrow.image;
    BOOL hasBadge=steady&&!f.badge.hidden&&f.badge.image;
    UIImageView *arrow=steady?f.arrow:nativeBackArrowIn(host);
    UIView *source=steady?f.steadyGlass:plate;
    WCGGlassSurface *proxy=sideMakeSurface(plate.bounds.size);
    if(!proxy||!sideCopyImage(proxy,arrow,source)||(hasBadge&&!sideCopyImage(proxy,f.badge,source)))return;
    CGRect fr=[plate convertRect:plate.bounds toView:vc.view];
    if(!goodRect(fr)||fr.size.width<32||fr.size.width>80||fr.size.height<28||fr.size.height>60)return;
    proxy.frame=CGRectMake(CGRectGetMidX(fr)-plate.bounds.size.width/2,CGRectGetMidY(fr)-plate.bounds.size.height/2,plate.bounds.size.width,plate.bounds.size.height);
    objc_setAssociatedObject(vc,&FoldReturnBackKey,proxy,OBJC_ASSOCIATION_RETAIN_NONATOMIC);foldReturnCaches++;
}
// 0.5.12: the shared platter is gated throughout a chat pop. Cache the
// actual home plus icon and geometry before push, then mount its verified
// glass on the destination page (not on the shared navigation bar).
static UIView *homeReturnPlusFind(UIView *v,NSUInteger depth,NSUInteger *budget){
    if(!v||depth>12||!*budget||cardOwned(v))return nil;--*budget;
    if(named(v,@"NewMainFrameRightTopMenuBtn"))return v;
    for(UIView *c in v.subviews){UIView *found=homeReturnPlusFind(c,depth+1,budget);if(found)return found;}
    return nil;
}
static UIView *homeReturnPlusHost(UIViewController *home){
    if(contactsPage511(home))return contactsPlusHost511(home,home.navigationController.navigationBar);
    if(!cardKind(home))return nil;
    WCGCardState *state=objc_getAssociatedObject(home,&CardStateKey);
    UIView *h=state.plusHost;
    if(h&&named(h,@"NewMainFrameRightTopMenuBtn")&&homePlusIsItem(h,home))return h;
    for(UIBarButtonItem *item in home.navigationItem.rightBarButtonItems){NSUInteger budget=80;h=homeReturnPlusFind(item.customView,0,&budget);if(h)return h;}
    NSUInteger budget=80;return homeReturnPlusFind(home.navigationItem.rightBarButtonItem.customView,0,&budget);
}
static BOOL homeReturnPlusVisible(UIView *v,UIView *root){
    if(!v||!root||!v.window||v.window!=root.window||!isWithin(v,root))return NO;
    CGRect f=[v convertRect:v.bounds toView:root];if(!goodRect(f))return NO;
    CGRect clipped=CGRectIntersection(f,root.bounds);
    if(CGRectIsNull(clipped)||clipped.size.width<f.size.width*.8||clipped.size.height<f.size.height*.8)return NO;
    for(UIView *p=v;p;p=p.superview){
        if(p.hidden||p.layer.hidden||p.alpha<.5||p.layer.opacity<.5)return NO;
        if(p.clipsToBounds){CGRect local=[p convertRect:p.bounds toView:root];CGRect intersection=CGRectIntersection(f,local);
            if(CGRectIsNull(intersection)||intersection.size.width<f.size.width*.8||intersection.size.height<f.size.height*.8)return NO;}
        if(p==root)return YES;
    }return NO;
}
static BOOL homeReturnScrollPlusVisible(UIViewController *home){
    WCGCardState *state=objc_getAssociatedObject(home,&CardStateKey);UIView *h=state.scrollPlusHost;
    return home.isViewLoaded&&homePlusIsScroll(h,home)&&homeReturnPlusVisible(h,home.view);
}
static void homeReturnPlusCache(UIViewController *home,UINavigationBar *bar){
    if(!returnPlusPage511(home)||!home.isViewLoaded||!home.view.window||bar.topItem!=home.navigationItem)return;
    WCGGlassSurface *pending=objc_getAssociatedObject(home,&PlusReturnPendingKey);
    [pending removeFromSuperview];objc_setAssociatedObject(home,&PlusReturnPendingKey,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    UIView *owner=objc_getAssociatedObject(home,&PlusReturnOwner519Key);[owner removeFromSuperview];objc_setAssociatedObject(home,&PlusReturnOwner519Key,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    objc_setAssociatedObject(home,&HomeReturnPlusKey,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    if(!homeAllowed())return;
    UIView *host=homeReturnPlusHost(home);
    if(!host||!isWithin(host,bar)||!sideRootFor(host,bar)||!homeReturnPlusVisible(host,bar))return;
    // A true standalone item can keep its already warmed local glass across
    // the push/pop. Do not wait until the destination becomes visible again.
    if(cardKind(home)){
        WCGCardState *state=homeState(home);homePlusSync(host,home,state);
        WCGCardRecord *record=cardFind(state,host);
        UIBarButtonItem *item=plusCompactItem522(host,home,homeNativePlusPlate(host));
        if(item&&record.glass.superview==host){
            [CATransaction begin];[CATransaction setDisableActions:YES];
            @try{if(plusCompactAcquire523(host,home,record,item))record.glass.hidden=NO;}@finally{[CATransaction commit];}
        }
    }
    CGSize size=host.bounds.size;if(!sideSizeOK(size)||size.width>56||size.height>50)return;
    CGRect fr=[host convertRect:host.bounds toView:home.view];
    if(!goodRect(fr)||CGRectGetMidX(fr)<CGRectGetWidth(home.view.bounds)*.65||CGRectGetMinY(fr)<0||CGRectGetMaxY(fr)>180)return;
    CGRect frame=CGRectMake(CGRectGetMidX(fr)-size.width/2,CGRectGetMidY(fr)-size.height/2,size.width,size.height);
    WCGGlassSurface *proxy=[[WCGGlassSurface alloc]initWithFrame:(CGRect){CGPointZero,size}];
    BOOL native=NO;UIView *backend=cardNewSurface(proxy.bounds,MIN(size.width,size.height)/2,&native);
    if(!backend)return;
    backend.frame=proxy.bounds;backend.autoresizingMask=UIViewAutoresizingFlexibleWidth|UIViewAutoresizingFlexibleHeight;
    [proxy insertSubview:backend atIndex:0];proxy.backend=backend;proxy.appliedRadius=MIN(size.width,size.height)/2;proxy.tag=GlassTag;
    // Copy only the actual MMBarButton image, never a snapshot of its glass.
    if(!sideCopyImage(proxy,nativeBackArrowIn(host),host))return;
    proxy.frame=frame;
    objc_setAssociatedObject(home,&HomeReturnPlusKey,proxy,OBJC_ASSOCIATION_RETAIN_NONATOMIC);homePlusReturnCaches++;
}
// Actual presentation geometry is used only for the during-pop early yield.
static BOOL plusRectNear515(CGRect a,CGRect b){
    return goodRect(a)&&goodRect(b)&&fabs(a.origin.x-b.origin.x)<=1.5&&fabs(a.origin.y-b.origin.y)<=1.5&&fabs(a.size.width-b.size.width)<=1.5&&fabs(a.size.height-b.size.height)<=1.5;
}
static BOOL plusPresentation515(UIView *v,CGRect *actual,CGRect *model){
    if(!v.window)return NO;
    CALayer *root=v.window.layer,*p=(CALayer *)v.layer.presentationLayer,*w=(CALayer *)root.presentationLayer;
    if(!p||!w||!homePlusLayerVisible(p,w))return NO;
    @try{*actual=[p convertRect:p.bounds toLayer:w];*model=[v.layer convertRect:v.layer.bounds toLayer:root];return goodRect(*actual)&&goodRect(*model);}
    @catch(__unused NSException *e){return NO;}
}
static BOOL plusIconReady515(UIView *host){
    UIImageView *icon=nativeBackArrowIn(host);CGRect a,m;
    if(!icon.image||!plusPresentation515(icon,&a,&m)||a.size.width<m.size.width*.90||a.size.height<m.size.height*.90)return NO;
    CGRect clipped=CGRectIntersection(a,icon.window.bounds);
    return !CGRectIsNull(clipped)&&clipped.size.width>=a.size.width*.90&&clipped.size.height>=a.size.height*.90;
}
// The cached plus moves with the destination page; a real nav item can
// appear at a different screen position during parallax. Do not split icon
// and glass across these two coordinate systems before the handoff.
static BOOL plusAligned516(UIView *host,WCGGlassSurface *proxy){
    CGRect a=CGRectZero,m=CGRectZero,b=CGRectZero;
    if(!host.window||host.window!=proxy.window||!plusPresentation515(host,&a,&m))return NO;
    // Alignment is geometry only for the proxy: it may already be hidden
    // after a valid yield, and hidden must not force it to flash back on.
    CALayer *p=(CALayer *)proxy.layer.presentationLayer,*w=(CALayer *)host.window.layer.presentationLayer;
    if(!p||!w)return NO;
    @try{b=[p convertRect:p.bounds toLayer:w];}@catch(__unused NSException *e){return NO;}
    return goodRect(b)&&fabs(CGRectGetMidX(a)-CGRectGetMidX(b))<=3&&fabs(CGRectGetMidY(a)-CGRectGetMidY(b))<=3&&
        fabs(a.size.width-b.size.width)<=3&&fabs(a.size.height-b.size.height)<=3;
}
static void plusYield519(UIViewController *home,WCGGlassSurface *proxy){
    if(!proxy)return;
    objc_setAssociatedObject(proxy,&PlusReturnYielded519Key,@YES,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    if(home&&objc_getAssociatedObject(home,&PlusReturnOwner519Key)==proxy)objc_setAssociatedObject(home,&PlusReturnOwner519Key,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    [proxy removeFromSuperview];
}
static void homeReturnPlusUpdate(WCGChatVisualHold *hold){
    UIViewController *home=hold.home;UINavigationBar *bar=hold.bar;
    if(!returnPlusPage511(home)||!home.isViewLoaded||hold.sideSurfaces.count!=2)return;
    if(!hold.homePlusConsidered){
        hold.homePlusConsidered=YES;hold.homePlusProxy=objc_getAssociatedObject(home,&HomeReturnPlusKey);
        if(!hold.homePlusProxy){homePlusReturnMisses++;traceEvent(@"home plus destination cache missing");}
        else objc_setAssociatedObject(hold.homePlusProxy,&PlusReturnYielded519Key,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC); // a cancelled pop may reuse its cache
    }
    WCGGlassSurface *proxy=hold.homePlusProxy;if(!proxy||objc_getAssociatedObject(proxy,&PlusReturnYielded519Key))return;
    if(cardKind(home))objc_setAssociatedObject(home,&PlusReturnOwner519Key,proxy,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    // If the pull-down header owns the currently visible plus, it already
    // moves with the home page and must not be duplicated.
    BOOL hide=!homeAllowed()||homeReturnScrollPlusVisible(home);
    UIView *incoming=homeReturnPlusHost(home);
    if(incoming&&bar.topItem==home.navigationItem&&isWithin(incoming,bar)){
        UIView *root=sideRootFor(incoming,bar);
        // Never independently gate an unrecognized incoming host. Yield to
        // the real button if it is outside the gated platter.
        if((!root||!objc_getAssociatedObject(root.layer,&SideGateOpacityKey))&&homeReturnPlusVisible(incoming,bar)){
            if(!cardKind(home))hide=YES;
            // A verified merged native capsule may take over as a whole.
            // Compact items instead wait for their own public lease.
            else{
                UIView *plate=homeNativePlusPlate(incoming);
                CGRect actual=CGRectZero,model=CGRectZero;
                if(plate.bounds.size.width>65&&plusIconReady515(incoming)&&plusAligned516(incoming,proxy)&&plusPresentation515(incoming,&actual,&model)&&plusRectNear515(actual,model)&&homePlusNativeDraws(plate,incoming)){
                    plusYield519(home,proxy);plusOwnerYields519++;return;
                }
            }
        }
    }
    // The page proxy is one visual unit until it yields in full.
    if(cardKind(home))for(UIView *v in proxy.contentView.subviews)if(v.hidden)v.hidden=NO;
    if(proxy.hidden!=hide)proxy.hidden=hide;
    if(!hide&&proxy.superview!=home.view){[home.view addSubview:proxy];homePlusReturnMounts++;traceEvent([NSString stringWithFormat:@"home plus destination mounted frame=%@",NSStringFromCGRect(proxy.frame)]);}
    if(!hide&&proxy.superview==home.view)keepAboveOriginal(home.view,proxy);
}
static BOOL homeReturnPlusCommit512(UIViewController *home,UINavigationBar *bar,WCGGlassSurface *proxy){
    if(!home||!bar||!proxy||navForBar(bar).topViewController!=home||bar.topItem!=home.navigationItem)return NO;
    if(!homeAllowed()||homeReturnScrollPlusVisible(home)){plusYield519(home,proxy);return YES;}
    UIView *host=homeReturnPlusHost(home);
    if(!host||!homeReturnPlusVisible(host,bar)){
        if(cardKind(home)&&homeAllowed()&&proxy.superview==home.view){proxy.hidden=NO;for(UIView *v in proxy.contentView.subviews)v.hidden=NO;}
        return NO;
    }
    if(cardKind(home)){
        WCGCardState *state=homeState(home);homePlusSync(host,home,state);
        WCGCardRecord *record=cardFind(state,host);
        UIView *plate=homeNativePlusPlate(host);
        BOOL native=homePlusNativeDraws(plate,host);
        CGRect actual=CGRectZero,model=CGRectZero;
        BOOL iconReady=plusIconReady515(host)&&plusPresentation515(host,&actual,&model)&&plusRectNear515(actual,model);
        BOOL grouped=plate&&plate.bounds.size.width>65;
        if(!iconReady||(grouped&&!native)){
            plusCommitWait522++;
            if(proxy.superview==home.view){proxy.hidden=NO;for(UIView *v in proxy.contentView.subviews)v.hidden=NO;}
            return NO;
        }
        UIBarButtonItem *compact=grouped?nil:plusCompactItem522(host,home,plate);
        if(compact){
            if(record.glass.superview!=host){plusCompactWait523++;return NO;}
            // Do not hand the proxy to a transient native backing and then
            // acquire a different compact lease on a later layout pass.
            // Acquire before yield, then keep the warmed material on the host.
            if(!plusCompactAcquire523(host,home,record,compact)){
                plusCompactWait523++;return NO;
            }
            [UIView performWithoutAnimation:^{record.glass.hidden=NO;plusYield519(home,proxy);}];
            plusCompactCommits523++;plusReturnReady++;plusOwnerYields519++;plusHostCommits520++;
            traceEvent(@"plus compact commit: public lease before proxy yield");return YES;
        }
        // This function runs after the hold is detached. The true destination
        // item is already committed; its real icon is the only icon from now
        // on. A warmed host glass bridges missing native backing in the same
        // transaction, instead of carrying a second page-owned icon for 0.7s.
        if(record.glass.superview==host||native){
            if(native)record.plusNativeGrace519=CACurrentMediaTime()+.20;
            [UIView performWithoutAnimation:^{
                if(record.glass.superview==host)record.glass.hidden=grouped||(native&&!record.plusCompactToken522);
                plusYield519(home,proxy);
            }];
            plusReturnReady++;plusOwnerYields519++;plusHostCommits520++;
            homePlusScheduleChecks(host,home,state);
            traceEvent([NSString stringWithFormat:@"plus noncompact commit: native=%d merged=%d items=%lu plateWidth=%.1f",native,grouped,(unsigned long)home.navigationItem.rightBarButtonItems.count,plate.bounds.size.width]);return YES;
        }
        // No verified material on the real host: retain the old bounded
        // fallback only until the real host can be safely prepared.
        if(proxy.superview==home.view){proxy.hidden=NO;for(UIView *v in proxy.contentView.subviews)v.hidden=NO;}
        plusUnsettled515++;return NO;
    }else if(contactsPage511(home)){
        steadySync511(bar,home);
        UIView *g=objc_getAssociatedObject(host,&SteadyGlassKey);
        if(steadyMerged512(host,bar)||steadyBacking511(host,bar)==1||(g.superview==host&&!g.hidden)){[proxy removeFromSuperview];plusReturnReady++;return YES;}
    }
    // Once the true icon is on screen never leave a second icon over it.
    [proxy removeFromSuperview];plusReturnTimeouts++;return YES;
}
static void homeReturnPlusFinish(WCGChatVisualHold *hold,BOOL stayed){
    WCGGlassSurface *proxy=hold.homePlusProxy;UIViewController *home=hold.home;UINavigationBar *bar=hold.bar;
    hold.homePlusProxy=nil;
    if(!stayed&&returnPlusPage511(home))objc_setAssociatedObject(home,&HomeReturnPlusKey,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    if(!proxy.superview){if(home&&objc_getAssociatedObject(home,&PlusReturnOwner519Key)==proxy)objc_setAssociatedObject(home,&PlusReturnOwner519Key,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);return;}
    if(stayed||!home||!bar){plusYield519(home,proxy);homePlusReturnCancels++;traceEvent(@"home plus destination cancelled");return;}
    if(homeReturnPlusCommit512(home,bar,proxy)){homePlusReturnHandoffs++;traceEvent(@"home plus destination handed off ready");return;}
    // A completion callback can precede the actual incoming item. Keep the
    // page-owned proxy only during a bounded, identity-checked handoff window.
    plusReturnDeferred++;objc_setAssociatedObject(home,&PlusReturnPendingKey,proxy,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    __weak UIViewController *weakHome=home;__weak UINavigationBar *weakBar=bar;__weak WCGGlassSurface *weakProxy=proxy;
    const double homeDelays[]={0,.016,.035,.065,.10,.17,.26,.40,.55,.72,.90};
    const double contactsDelays[]={0,.016,.05,.12,.25};
    BOOL main=cardKind(home)!=0;const double *delays=main?homeDelays:contactsDelays;NSUInteger count=main?sizeof(homeDelays)/sizeof(homeDelays[0]):sizeof(contactsDelays)/sizeof(contactsDelays[0]);
    for(NSUInteger i=0;i<count;i++){BOOL last=i+1==count;dispatch_after(dispatch_time(DISPATCH_TIME_NOW,(int64_t)(delays[i]*NSEC_PER_SEC)),dispatch_get_main_queue(),^{
        UIViewController *page=weakHome;UINavigationBar *b=weakBar;WCGGlassSurface *p=weakProxy;
        if(!page||!p||objc_getAssociatedObject(page,&PlusReturnPendingKey)!=p)return;
        [CATransaction begin];[CATransaction setDisableActions:YES];
        @try{
            BOOL abandon=!b||navForBar(b).topViewController!=page||objc_getAssociatedObject(b,&ChatVisualHoldBarKey)||!p.window;
            BOOL done=!abandon&&homeReturnPlusCommit512(page,b,p);
            if(done||abandon||last){if(!done){plusYield519(page,p);if(!abandon&&cardKind(page)){UIView *h=homeReturnPlusHost(page);if(h)homePlusSync(h,page,homeState(page));}plusReturnTimeouts++;traceEvent(abandon?@"plus handoff abandoned":@"plus handoff bounded timeout");}else homePlusReturnHandoffs++;
                objc_setAssociatedObject(page,&PlusReturnPendingKey,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);}
        }@catch(__unused NSException *e){plusYield519(page,p);objc_setAssociatedObject(page,&PlusReturnPendingKey,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);plusReturnTimeouts++;}
        @finally{[CATransaction commit];}
    });}
}
static void sideUpdate(WCGChatVisualHold *hold){
    static __thread BOOL updating;
    if(updating||hold.sideSurfaces.count!=2)return;
    UINavigationBar *bar=hold.bar;UIViewController *vc=hold.chat;
    if(!bar||!vc.isViewLoaded)return;
    NSMutableArray<UIView *> *roots=[NSMutableArray array];NSUInteger budget=100;
    sideFindRoots(bar,roots,0,&budget);
    updating=YES;[CATransaction begin];[CATransaction setDisableActions:YES];
    @try{
        for(UIView *root in hold.sideRoots)if(root.window==bar.window&&isWithin(root,bar))sideGate(root,YES);
        for(UIView *root in roots){
            if(!sideCanGate(root))continue;
            if(![hold.sideRoots containsObject:root]){if(hold.sideRoots.count>=8)continue;[hold.sideRoots addObject:root];traceEvent(@"side shared root acquired");}
            sideGate(root,YES);
        }
        for(UIView *node in hold.sideNodes){
            // A host reused for an incoming nav item must not retain a separate gate.
            if(!node.window||(bar.topItem!=vc.navigationItem&&sideIncomingUses(node,bar.topItem)))sideUngate(node);
            else sideGate(node,NO);
        }
        for(WCGGlassSurface *s in hold.sideSurfaces)if(s.superview==vc.view)keepAboveOriginal(vc.view,s);
        @try{homeReturnPlusUpdate(hold);}@catch(__unused NSException *e){plusYield519(hold.home,hold.homePlusProxy);hold.homePlusProxy=nil;homePlusReturnMisses++;traceEvent(@"home plus destination exception");}
        if(hold.foldBackProxy&&foldController(hold.home)){
            UIView *incoming=traceSideItem(hold.home.navigationItem,NO);
            // A destination host outside the shared platter also needs a gate.
            // Never gate a host that belongs to the outgoing navigation item.
            if(incoming&&(!isWithin(incoming,bar)||bar.topItem!=hold.home.navigationItem))incoming=nil;
            if(hold.foldIncomingHost!=incoming){sideUngate(hold.foldIncomingHost);hold.foldIncomingHost=nil;}
            if(incoming&&sideCanGate(incoming)){sideGate(incoming,NO);hold.foldIncomingHost=incoming;}
            if(hold.foldBackProxy.superview==hold.home.view)keepAboveOriginal(hold.home.view,hold.foldBackProxy);
        }
    }@finally{[CATransaction commit];updating=NO;}
}
static void sideMount(WCGChatVisualHold *hold){
    if(hold.emptyPairMode516)return; // absolutely no shared platter gate for zero chat
    if(!hold||hold.sideAttempted||!hold.movedTitle||!visualDestination(hold.home))return;
    hold.sideAttempted=YES;CFTimeInterval start=CACurrentMediaTime();
    UINavigationBar *bar=hold.bar;UIViewController *vc=hold.chat;
    NSMutableArray<WCGGlassSurface *> *surfaces=[NSMutableArray array];NSMutableArray<UIView *> *nodes=[NSMutableArray array];
    NSMutableArray<UIView *> *roots=[NSMutableArray array];
    NSArray<WCGGlassSurface *> *warm=objc_getAssociatedObject(vc.navigationItem,&SideWarmKey);
    BOOL committed=NO,usedWideHost=NO;
    BOOL folded=foldController(hold.home);
    WCGGlassSurface *destinationBack=folded?objc_getAssociatedObject(hold.home,&FoldReturnBackKey):nil;
    // All-or-nothing for folded destination: without a ready incoming back
    // and title, leave the native shared container untouched.
    if(folded&&(!destinationBack||!hold.homeCache.glass||!hold.home.isViewLoaded)){sideFallbacks++;foldReturnFallbacks++;return;}
    @try{
        for(NSUInteger i=0;i<2;i++){
            UIView *host=traceSideItem(vc.navigationItem,i==1),*plate=tracePlate(host,bar),*root=sideRootFor(plate,bar);
            if(!root||!sideCanGate(root)||!sideCanGate(host)||!sideCanGate(plate))return;
            UIView *reference=plate;
            // A home search+plus platter can briefly remain merged when the
            // outgoing chat item is already 48x44. Copy only that actual item,
            // not the wide shared glass; gate the same original root atomically.
            BOOL wide=i==1&&vc.navigationItem.rightBarButtonItems.count<=1&&plate.bounds.size.width>80&&plate.bounds.size.width<=120&&sideSizeOK(host.bounds.size)&&host.bounds.size.width<=56&&isWithin(host,plate);
            if(wide)reference=host;
            if(!sideSizeOK(reference.bounds.size))return;
            if(![roots containsObject:root])[roots addObject:root];
            CGRect r=inBar(reference,bar);if(!goodRect(r))return;
            CGSize size=reference.bounds.size;
            // Stable page offset comes from the title, not the already animated page model.
            CGFloat dx=hold.titlePageFrame.origin.x-hold.titleBarFrame.origin.x,dy=hold.titlePageFrame.origin.y-hold.titleBarFrame.origin.y;
            CGRect frame=CGRectMake(CGRectGetMidX(r)-size.width/2+dx,CGRectGetMidY(r)-size.height/2+dy,size.width,size.height);
            if(!goodRect(frame)||CGRectGetMinX(frame)<-2||CGRectGetMaxX(frame)>CGRectGetWidth(vc.view.bounds)+2||CGRectGetMinY(frame)<0||CGRectGetMaxY(frame)>160)return;
            WCGGlassSurface *s=i<warm.count?warm[i]:nil;
            if(!s||!CGSizeEqualToSize(s.bounds.size,size))s=sideMakeSurface(size);
            if(!s)return;
            for(UIView *child in [s.contentView.subviews copy])[child removeFromSuperview];
            WCGUnreadState *badge=objc_getAssociatedObject(bar,&BadgeKey);
            BOOL useBadge=i==0&&badge.owner==vc.navigationItem&&badge.glass.superview&&isWithin(badge.glass,host)&&!badge.glass.hidden&&badge.arrow.image&&badge.display.image;
            UIImageView *icon=useBadge?badge.arrow:nativeBackArrowIn(host);
            if(!sideCopyImage(s,icon,reference)||(useBadge&&!sideCopyImage(s,badge.display,reference)))return;
            if(wide)usedWideHost=YES;
            s.frame=frame;[surfaces addObject:s];[nodes addObject:host];[nodes addObject:plate];
        }
        // Atomic, all-or-nothing: never add a copy unless both originals and their shared root are known.
        [CATransaction begin];[CATransaction setDisableActions:YES];
        @try{
            hold.sideSurfaces=surfaces;hold.sideNodes=nodes;hold.sideRoots=roots;
            for(UIView *root in roots)sideGate(root,YES);
            for(UIView *node in nodes)sideGate(node,NO);
            for(WCGGlassSurface *s in surfaces)[vc.view addSubview:s];
            if(destinationBack){hold.foldBackProxy=destinationBack;[hold.home.view addSubview:destinationBack];foldReturnBackMounts++;}
            sideUpdate(hold);committed=YES;sideMounts++;if(usedWideHost)sideWideHostCopies++;
        }@finally{[CATransaction commit];}
        traceEvent([NSString stringWithFormat:@"side atomic mount roots=%lu L=%@ R=%@ elapsed=%.1fms",(unsigned long)roots.count,NSStringFromCGRect(surfaces[0].frame),NSStringFromCGRect(surfaces[1].frame),(CACurrentMediaTime()-start)*1000]);
    }@catch(__unused NSException *e){traceEvent(@"side mount exception");}
    @finally{
        if(!committed){
            [CATransaction begin];[CATransaction setDisableActions:YES];
            for(WCGGlassSurface *s in surfaces)[s removeFromSuperview];
            [hold.foldBackProxy removeFromSuperview];hold.foldBackProxy=nil;sideUngate(hold.foldIncomingHost);hold.foldIncomingHost=nil;
            plusYield519(hold.home,hold.homePlusProxy);hold.homePlusProxy=nil;
            if(folded)foldReturnFallbacks++;
            for(UIView *v in nodes)sideUngate(v);for(UIView *v in roots)sideUngate(v);
            [CATransaction commit];hold.sideSurfaces=nil;hold.sideNodes=nil;hold.sideRoots=nil;
            sideFallbacks++;traceEvent(@"side fallback: native buttons retained");
        }
    }
}
static NSUInteger sideActiveCount(UINavigationBar *bar){
    WCGChatVisualHold *hold=objc_getAssociatedObject(bar,&ChatVisualHoldBarKey);return hold.sideSurfaces.count;
}
static void traceSideState(UINavigationBar *bar,UIWindow *win){
    WCGChatVisualHold *hold=objc_getAssociatedObject(bar,&ChatVisualHoldBarKey);
    if(hold.emptyPairMode516){
        WCGEmptyPagePair *pair=hold.emptyPair516;
        if(pair.surfaces.count==2)traceEvent([NSString stringWithFormat:@"empty hold L={%@} R={%@} title={%@}",traceView(pair.surfaces[0],win),traceView(pair.surfaces[1],win),traceView(hold.title,win)]);
        return;
    }
    if(hold.sideSurfaces.count!=2)return;
    UIView *root=hold.sideRoots.firstObject;
    traceEvent([NSString stringWithFormat:@"side shared={%@} copyL={%@} copyR={%@}",traceView(root,win),traceView(hold.sideSurfaces[0],win),traceView(hold.sideSurfaces[1],win)]);
    if(hold.homePlusProxy)traceEvent([NSString stringWithFormat:@"home plus destination={%@}",traceView(hold.homePlusProxy,win)]);
}
static void sideFinish(WCGChatVisualHold *hold,BOOL stayed){
    if(!hold.sideSurfaces.count)return;
    UINavigationBar *bar=hold.bar;UINavigationItem *incoming=bar.topItem;
    if(!stayed&&incoming==hold.chat.navigationItem)incoming=hold.home.navigationItem;
    [hold.foldBackProxy removeFromSuperview];hold.foldBackProxy=nil;
    sideUngate(hold.foldIncomingHost);hold.foldIncomingHost=nil;
    NSHashTable<UIView *> *retired=objc_getAssociatedObject(bar,&SideRetiredKey);
    if(!retired)retired=[NSHashTable weakObjectsHashTable];
    for(UIView *v in hold.sideNodes){
        if(stayed||!v.window||sideIncomingUses(v,incoming))sideUngate(v);
        else if(objc_getAssociatedObject(v.layer,&SideGateOpacityKey))[retired addObject:v];
    }
    for(UIView *root in hold.sideRoots)sideUngate(root);
    for(WCGGlassSurface *s in hold.sideSurfaces)[s removeFromSuperview];
    hold.sideSurfaces=nil;hold.sideNodes=nil;hold.sideRoots=nil;
    if(!stayed)objc_setAssociatedObject(hold.chat.navigationItem,&SideWarmKey,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    if(retired.count)objc_setAssociatedObject(bar,&SideRetiredKey,retired,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    traceEvent([NSString stringWithFormat:@"side finish stayed=%d retired=%lu",stayed,(unsigned long)retired.count]);
    // One bounded cleanup after UIKit's delayed item animation, plus normal layout/entry cleanup.
    __weak UINavigationBar *weakBar=bar;
    dispatch_after(dispatch_time(DISPATCH_TIME_NOW,(int64_t)(.35*NSEC_PER_SEC)),dispatch_get_main_queue(),^{sidePruneRetired(weakBar,nil);});
}
static void visualHoldPrepareHome(WCGChatVisualHold *hold,UIViewController *home){
    if(!hold||!visualDestination(home)||!home.isViewLoaded||home==hold.chat)return;
    if(hold.home&&hold.home!=home)return;
    hold.home=home;
    if(hold.emptyPairMode516&&cardKind(home)&&objc_getAssociatedObject(hold.bar,&PlusLiveItem520Key)!=home.navigationItem){
        objc_setAssociatedObject(hold.bar,&PlusLiveItem520Key,home.navigationItem,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
        __weak UIViewController *weakHome=home;__weak UINavigationBar *weakBar=hold.bar;
        const double delays[]={0,.016,.05,.12,.25};
        for(NSUInteger i=0;i<sizeof(delays)/sizeof(delays[0]);i++)dispatch_after(dispatch_time(DISPATCH_TIME_NOW,(int64_t)(delays[i]*NSEC_PER_SEC)),dispatch_get_main_queue(),^{
            UIViewController *page=weakHome;UINavigationBar *b=weakBar;
            if(!page||!b||objc_getAssociatedObject(b,&PlusLiveItem520Key)!=page.navigationItem||navForBar(b).topViewController!=page||b.topItem!=page.navigationItem)return;
            UIView *host=homeReturnPlusHost(page);if(host&&homePlusIsCurrent(host,page)){plusLivePrimes520++;homePlusSync(host,page,homeState(page));}
        });
    }
    WCGMainTitleCache *cache=objc_getAssociatedObject(home,&MainTitleCacheKey);
    if(!cache.glass||!goodRect(cache.pageFrame)||cache.glass==hold.title)return;
    if(!hold.homeCache){
        UIView *rootGlass=objc_getAssociatedObject(home,&MainRootGlassKey);
        if(rootGlass&&rootGlass!=cache.glass)clearMainRootGlass(home);
        hold.homeCache=cache;hold.homeSources=[NSMutableArray array];
        [CATransaction begin];[CATransaction setDisableActions:YES];
        [UIView performWithoutAnimation:^{
            homeResetParkedGlass(cache.glass);
            cache.glass.transform=CGAffineTransformIdentity;
            cache.glass.frame=cache.pageFrame;
            [home.view addSubview:cache.glass];
        }];[CATransaction commit];visualHomeCacheHits++;if(foldController(home)){foldReturnPrepares++;traceEvent(@"fold destination title prepared");}
    }
    if(cache.glass.superview==home.view)keepAboveOriginal(home.view,cache.glass);
    // Reused native labels can appear before topItem changes. Only the
    // destination’s previously recorded labels (or its own title tree) qualify.
    NSMutableArray<UIView *> *desired=[NSMutableArray array];
    NSArray *oldChatSources=objc_getAssociatedObject(hold.bar,&TitleSourcesKey);
    BOOL folded=foldController(home);
    for(UIView *v in cache.sources)if([v isKindOfClass:UILabel.class]&&(folded?foldTitleText(labelText((UILabel *)v)):matchesMain((UILabel *)v,mainPageKind(home)))&&![oldChatSources containsObject:v])[desired addObject:v];
    UIView *native=home.navigationItem.titleView;
    if(native&&isWithin(native,hold.bar))for(UILabel *l in titleLabels(native,hold.bar))if((folded?foldTitleText(labelText(l)):matchesMain(l,mainPageKind(home)))&&![oldChatSources containsObject:l]&&![desired containsObject:l])[desired addObject:l];
    if(hold.bar.topItem==home.navigationItem){
        NSMutableArray *views=[NSMutableArray array];collect(hold.bar,hold.bar,views,0);
        if(folded){
            NSMutableArray *deep=[NSMutableArray array];badgeCollect(hold.bar,hold.bar,deep,0);
            for(UIView *v in deep)if([v isKindOfClass:UILabel.class]&&foldTitleText(labelText((UILabel *)v))&&![oldChatSources containsObject:v]&&![desired containsObject:v]){
                CGRect r=inBar(v,hold.bar);if(goodRect(r)&&fabs(CGRectGetMidX(r)-CGRectGetMidX(hold.bar.bounds))<hold.bar.bounds.size.width*.22&&r.size.height<65)[desired addObject:v];
            }
        }else{
            UILabel *l=mainTitleLabel(home,hold.bar,views,rowCenter(hold.bar,views,YES));
            if(l&&![oldChatSources containsObject:l]&&![desired containsObject:l])[desired addObject:l];
        }
    }
    [CATransaction begin];[CATransaction setDisableActions:YES];
    reconcileSources(hold.homeSources,desired);
    [CATransaction commit];
}
static void visualHoldUpdate(UINavigationBar *bar){
    static __thread BOOL updating;
    WCGChatVisualHold *hold=objc_getAssociatedObject(bar,&ChatVisualHoldBarKey);
    if(!hold||updating)return;
    updating=YES;CFTimeInterval start=CACurrentMediaTime();
    @try{if(hold.movedTitle&&hold.title.superview==hold.chat.view)keepAboveOriginal(hold.chat.view,hold.title);
        if(hold.home)visualHoldPrepareHome(hold,hold.home);
        if(hold.emptyPairMode516){
            WCGEmptyPagePair *pair=hold.emptyPair516;
            // Already mounted before the gesture. Never call public item
            // setters, move UIKit views, or change private layer visibility here.
            for(WCGGlassSurface *g in pair.surfaces)if(g.superview==hold.chat.view)keepAboveOriginal(hold.chat.view,g);
        }else sideUpdate(hold);
    }@finally{updating=NO;traceSlow(@"holdUpdate",start);}
}
static BOOL emptyFenceReady517(UINavigationController *nav,WCGEmptyReturnFence517 *f);
static void emptyFenceIdle517(UINavigationController *nav,WCGEmptyReturnFence517 *f,NSUInteger attempt){
    UINavigationBar *bar=nav.navigationBar;
    if(!bar||objc_getAssociatedObject(bar,&EmptyReturnFence517Key)!=f||f.queued)return;
    if((f.finished&&f.destination&&nav.topViewController!=f.destination)||emptyFenceReady517(nav,f)){
        objc_setAssociatedObject(bar,&EmptyReturnFence517Key,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);return;
    }
    if(attempt>=16)return;
    __weak UINavigationController *weakNav=nav;
    dispatch_after(dispatch_time(DISPATCH_TIME_NOW,(int64_t)(.08*NSEC_PER_SEC)),dispatch_get_main_queue(),^{emptyFenceIdle517(weakNav,f,attempt+1);});
}
static void visualHoldFinishNow517(WCGChatVisualHold *hold,BOOL cancelled){
    UINavigationBar *bar=hold.bar;UIViewController *vc=hold.chat;UINavigationController *nav=hold.nav;
    if(!bar||objc_getAssociatedObject(bar,&ChatVisualHoldBarKey)!=hold)return;
    // Set the guard before detaching the hold: releases can synchronously
    // cause a layout callback. Do not retain an unsafe completed coordinator.
    BOOL previousFinishing=visualFinishing;visualFinishing=YES;
    if(vc&&objc_getAssociatedObject(vc,&ChatVisualHoldVCKey)==hold)objc_setAssociatedObject(vc,&ChatVisualHoldVCKey,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    objc_setAssociatedObject(bar,&ChatVisualHoldBarKey,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    if(hold.home&&objc_getAssociatedObject(bar,&PlusLiveItem520Key)==hold.home.navigationItem)objc_setAssociatedObject(bar,&PlusLiveItem520Key,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    visualHoldFinishes++;
    BOOL stayed=cancelled||(vc&&nav.topViewController==vc);
    if(hold.emptyPairMode516&&!vc)stayed=NO;
    CFTimeInterval finishStart=CACurrentMediaTime();
    [CATransaction begin];[CATransaction setDisableActions:YES];
    @try{[UIView performWithoutAnimation:^{
        sideFinish(hold,stayed);
        if(hold.emptyPairMode516){
            if(stayed){emptyHoldCancels516++;traceEvent(@"empty hold cancelled; pair retained");}
            else{emptyHoldFinishes516++;emptyPageRelease513(vc);emptyPairRelease516(hold.emptyPair516);traceEvent(@"empty hold completed; pair released");}
        }
        NSObject *badgeToken=objc_getAssociatedObject(bar,&BadgeDepartureKey);
        if(badgeToken){
            if(stayed){objc_setAssociatedObject(bar,&BadgeDepartureKey,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);badgeTransitionEnds++;WCGUnreadState *state=objc_getAssociatedObject(bar,&BadgeKey);if(vc&&state.owner==vc.navigationItem)state.glass.hidden=NO;}
            else badgeFinishDeparture(bar,badgeToken,vc);
        }
        if(stayed){
            visualHoldCancels++;
            [hold.homeCache.glass removeFromSuperview];restoreSources(hold.homeSources);
            if(hold.movedTitle&&hold.title&&objc_getAssociatedObject(bar,&TitleOwnerKey)==vc.navigationItem){
                hold.title.transform=CGAffineTransformIdentity;hold.title.frame=hold.titleBarFrame;[bar addSubview:hold.title];
            }
        }else{
            if(vc&&objc_getAssociatedObject(bar,&TitleOwnerKey)==vc.navigationItem){removeGlass(bar);objc_setAssociatedObject(bar,&TitleOwnerKey,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);}
            if(vc&&wcgPinChat==vc){@try{pinClearAll(vc);}@catch(__unused NSException *e){}wcgPinChat=nil;[wcgPinTimer invalidate];wcgPinTimer=nil;}
            UIViewController *top=nav.topViewController;
            if(hold.homeCache.glass&&top==hold.home&&bar.topItem==top.navigationItem){
                // Atomic handoff: reuse the actual visible home glass and its
                // sources. No empty frame, no new material or size animation.
                WCGGlassSurface *g=hold.homeCache.glass;
                g.transform=CGAffineTransformIdentity;g.frame=hold.homeCache.barFrame;[bar addSubview:g];
                objc_setAssociatedObject(bar,&GlassKey,g,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
                objc_setAssociatedObject(bar,&TitleOwnerKey,top.navigationItem,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
                objc_setAssociatedObject(bar,&TitleSourcesKey,hold.homeSources?:[NSMutableArray array],OBJC_ASSOCIATION_RETAIN_NONATOMIC);
                visualHomeHandoffs++;if(foldController(top))foldReturnHandoffs++;
            }else if(hold.homeCache.glass&&top==hold.home&&hold.home.isViewLoaded){
                // The destination is visible but UIKit has not committed its
                // nav item yet. Keep the home glass on its page until apply.
                clearMainRootGlass(top);
                [top.view addSubview:hold.homeCache.glass];
                objc_setAssociatedObject(top,&MainRootGlassKey,hold.homeCache.glass,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
                objc_setAssociatedObject(top,&RootSourcesKey,hold.homeSources?:[NSMutableArray array],OBJC_ASSOCIATION_RETAIN_NONATOMIC);
            }else{[hold.homeCache.glass removeFromSuperview];restoreSources(hold.homeSources);}
        }
        // Apply in the very same non-animated transaction, not the next frame.
        UIViewController *top=stayed?vc:nav.topViewController;
        if(top&&nav.topViewController==top&&bar.topItem==top.navigationItem){apply(bar,top);if(isChat(top)){pinActivate(top);pinRefreshActive();}}
        if(!stayed&&foldController(top)){
            objc_setAssociatedObject(top,&FoldReturnBackKey,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
            __weak UIViewController *weakFold=top;__weak UINavigationBar *weakBar=bar;
            dispatch_after(dispatch_time(DISPATCH_TIME_NOW,(int64_t)(.25*NSEC_PER_SEC)),dispatch_get_main_queue(),^{
                UIViewController *dest=weakFold;UINavigationBar *b=weakBar;
                if(dest&&b&&navForBar(b).topViewController==dest&&b.topItem==dest.navigationItem&&!objc_getAssociatedObject(b,&ChatVisualHoldBarKey))apply(b,dest);
            });
        }
        if(!stayed&&cardKind(top))homeAppearPrime(top);
        if(stayed&&vc)objc_setAssociatedObject(vc,&EmptyChatLeavingKey,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
        steadySync511(bar,top);
        [bar setNeedsLayout];
    }];}@finally{@try{homeReturnPlusFinish(hold,stayed);}@catch(__unused NSException *e){homePlusReturnMisses++;}[CATransaction commit];visualFinishing=previousFinishing;
        if(hold.emptyPairMode516){
            WCGEmptyReturnFence517 *f=objc_getAssociatedObject(bar,&EmptyReturnFence517Key);
            if(f&&(!f.outgoing||f.outgoing==vc)){
                f.finished=YES;f.finishedAt=CACurrentMediaTime();f.stableSince=0;
                if(stayed){objc_setAssociatedObject(bar,&EmptyReturnFence517Key,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);}
                else{
                    if(!f.destination)f.destination=nav.topViewController;
                    __weak UINavigationController *weakNav=nav;
                    dispatch_after(dispatch_time(DISPATCH_TIME_NOW,(int64_t)(.08*NSEC_PER_SEC)),dispatch_get_main_queue(),^{emptyFenceIdle517(weakNav,f,0);});
                }
            }
        }
        traceSlow(@"holdFinish",finishStart);traceFinish(stayed);dispatch_async(dispatch_get_main_queue(),^{diagTick();});}
}
// Never restore the outgoing item's public glass/background state from inside
// UIKit's completion stack. Normally one queue turn suffices; if the bar
// still owns the outgoing item, wait for the destination item to commit.
static void emptyFinishAttempt517(WCGChatVisualHold *hold,BOOL cancelled,NSUInteger attempt){
    UINavigationBar *bar=hold.bar;UINavigationController *nav=hold.nav;UIViewController *vc=hold.chat;
    if(!bar||objc_getAssociatedObject(bar,&ChatVisualHoldBarKey)!=hold)return;
    UIViewController *top=nav.topViewController;
    BOOL stayed=cancelled;
    BOOL ready=!bar.window||!nav||(!visualGestureActive(nav)&&!nav.transitionCoordinator.isInteractive&&
        !vc.transitionCoordinator.isInteractive&&top&&bar.topItem==top.navigationItem&&
        (stayed?top==vc:(!vc||![nav.viewControllers containsObject:vc])));
    if(!ready&&attempt<24){
        emptyFinishWaits517++;
        dispatch_after(dispatch_time(DISPATCH_TIME_NOW,(int64_t)(.04*NSEC_PER_SEC)),dispatch_get_main_queue(),^{emptyFinishAttempt517(hold,cancelled,attempt+1);});
        return;
    }
    hold.emptyFinishPending517=NO;
    if(!ready){
        // Do not force a live gesture or a new push to complete. Leave the
        // existing watchdog in charge of recovery instead of touching it.
        emptyFinishTimeouts517++;traceEvent(@"empty finish waiting for native nav item; watchdog retained");traceCheckpoint();return;
    }
    traceEvent(@"empty finish after native navigation item commit");
    visualHoldFinishNow517(hold,cancelled);
}
static void visualHoldFinish(WCGChatVisualHold *hold,BOOL cancelled){
    if(!hold.emptyPairMode516){visualHoldFinishNow517(hold,cancelled);return;}
    if(hold.emptyFinishPending517||objc_getAssociatedObject(hold.bar,&ChatVisualHoldBarKey)!=hold)return;
    hold.emptyFinishPending517=YES;
    dispatch_async(dispatch_get_main_queue(),^{emptyFinishAttempt517(hold,cancelled,0);});
}
// Release only our visual hold when the outgoing page is demonstrably gone.
// Never drive, cancel or finish UIKit's own transition/gesture.
static BOOL visualHoldOffscreen(WCGChatVisualHold *hold){
    UINavigationController *nav=hold.nav;UIViewController *vc=hold.chat;
    UINavigationBar *bar=hold.bar;UIViewController *top=nav.topViewController;
    if(!nav||!vc||!bar.window||!top||top==vc||bar.topItem!=top.navigationItem)return NO;
    if(hold.home?top!=hold.home:hold.sideSurfaces.count!=0)return NO;
    if([nav.viewControllers containsObject:vc]||visualGestureActive(nav))return NO;
    id<UIViewControllerTransitionCoordinator> nc=nav.transitionCoordinator,cc=vc.transitionCoordinator;
    if(nc.isInteractive||cc.isInteractive)return NO;
    if(!vc.isViewLoaded||!vc.view.window)return YES;
    UIView *page=vc.view;UIWindow *win=bar.window;
    if(page.window!=win)return NO;
    CALayer *p=(CALayer *)page.layer.presentationLayer,*wp=(CALayer *)win.layer.presentationLayer;
    if(!p||!wp)return NO; // Model frame alone may already be at the destination during animation.
    CGRect r=CGRectNull;
    @try{r=[p convertRect:p.bounds toLayer:wp];}@catch(__unused NSException *e){return NO;}
    if(!goodRect(r))return NO;
    CGRect b=win.bounds;
    // Require the entire page beyond the visible horizontal edge, allowing only 1pt rounding.
    return CGRectGetMinX(r)>=CGRectGetMaxX(b)-1||CGRectGetMaxX(r)<=CGRectGetMinX(b)+1;
}
static BOOL emptyHoldReturned516(WCGChatVisualHold *hold){
    UIViewController *vc=hold.chat;UINavigationController *nav=hold.nav;UINavigationBar *bar=hold.bar;
    if(!hold.emptyPairMode516||!vc||!nav||!bar.window||nav.topViewController!=vc||bar.topItem!=vc.navigationItem||visualGestureActive(nav)||vc.transitionCoordinator.isInteractive||nav.transitionCoordinator.isInteractive||!vc.viewIfLoaded.window)return NO;
    UIView *page=vc.view;CGRect a=CGRectZero,m=CGRectZero;
    if(!plusPresentation515(page,&a,&m)||!plusRectNear515(a,m))return NO;
    CGRect w=page.window.bounds;
    return fabs(CGRectGetMinX(a)-CGRectGetMinX(w))<=2&&fabs(a.size.width-w.size.width)<=2;
}
static void visualHoldRegister(WCGChatVisualHold *hold,id<UIViewControllerTransitionCoordinator> coordinator);
// Retry only an existing lifecycle-owned hold, outside layout. All live
// objects are loaded into strong locals before calling UIKit.
static void visualRegisterRetry518(WCGChatVisualHold *hold){
    if(!hold||hold.registered||visualFinishing||!NSThread.isMainThread)return;
    UINavigationBar *bar=hold.bar;UINavigationController *nav=hold.nav;UIViewController *chat=hold.chat;
    if(!bar||!nav||!chat||!bar.window||nav.navigationBar!=bar||objc_getAssociatedObject(bar,&ChatVisualHoldBarKey)!=hold)return;
    id<UIViewControllerTransitionCoordinator> coordinator=chat.transitionCoordinator?:nav.transitionCoordinator;
    if(coordinator){visualRegisterRetries518++;visualHoldRegister(hold,coordinator);}
}
static void visualHoldWatch(WCGChatVisualHold *hold){
    dispatch_after(dispatch_time(DISPATCH_TIME_NOW,(int64_t)(.25*NSEC_PER_SEC)),dispatch_get_main_queue(),^{
        UINavigationBar *bar=hold.bar;UINavigationController *nav=hold.nav;UIViewController *vc=hold.chat;
        if(!bar||objc_getAssociatedObject(bar,&ChatVisualHoldBarKey)!=hold)return;
        if(hold.emptyFinishPending517){visualHoldWatch(hold);return;}
        if(hold.emptyPairMode516&&!vc){visualHoldFinish(hold,NO);return;}
        if(!hold.registered)visualRegisterRetry518(hold);
        if(objc_getAssociatedObject(bar,&ChatVisualHoldBarKey)!=hold||hold.emptyFinishPending517)return;
        if(visualGestureActive(nav)||nav.transitionCoordinator||vc.transitionCoordinator){
            if(visualHoldOffscreen(hold)){
                hold.emptyReturnedSince516=0;
                CFTimeInterval now=CACurrentMediaTime();
                if(!hold.offscreenSince){hold.offscreenSince=now;traceEvent(@"watch: outgoing page offscreen; checking stable end");}
                else if(now-hold.offscreenSince>=.65){
                    visualHoldOffscreenRecoveries++;
                    traceEvent(@"watch: stale coordinator, release plugin hold only");
                    visualHoldFinish(hold,NO);return;
                }
            }else if(emptyHoldReturned516(hold)){
                CFTimeInterval now=CACurrentMediaTime();
                hold.offscreenSince=0;
                if(!hold.emptyReturnedSince516)hold.emptyReturnedSince516=now;
                else if(now-hold.emptyReturnedSince516>=.65){traceEvent(@"empty hold watch: returned page stable; release plugin hold only");visualHoldFinish(hold,YES);return;}
            }else{hold.offscreenSince=0;hold.emptyReturnedSince516=0;}
            visualHoldWatch(hold);return;
        }
        visualHoldFinish(hold,nav.topViewController==vc);
    });
}
static void visualHoldRegister(WCGChatVisualHold *hold,id<UIViewControllerTransitionCoordinator> coordinator){
    if(!hold||hold.registered||!coordinator||visualFinishing||!NSThread.isMainThread)return;
    UINavigationBar *bar=hold.bar;UINavigationController *nav=hold.nav;UIViewController *chat=hold.chat;
    if(!bar||!nav||!chat||nav.navigationBar!=bar||objc_getAssociatedObject(bar,&ChatVisualHoldBarKey)!=hold)return;
    if([coordinator viewControllerForKey:UITransitionContextFromViewControllerKey]!=chat)return;
    UIViewController *to=[coordinator viewControllerForKey:UITransitionContextToViewControllerKey];
    hold.registered=YES;hold.coordinator=coordinator;
    if(hold.emptyPairMode516){WCGEmptyReturnFence517 *f=objc_getAssociatedObject(hold.bar,&EmptyReturnFence517Key);if(f&&to&&to!=hold.chat)f.destination=to;}
    traceEvent([NSString stringWithFormat:@"coordinator register interactive=%d duration=%.3f",coordinator.initiallyInteractive,coordinator.transitionDuration]);
    if(visualDestination(to)){visualHoldPrepareHome(hold,to);sideMount(hold);}
    // UIKit moves the outgoing page and the incoming page. Never apply an
    // extra +/- screen-width transform to a navigation-bar overlay.
    BOOL accepted=[coordinator animateAlongsideTransition:nil completion:^(id<UIViewControllerTransitionCoordinatorContext> context){visualHoldFinish(hold,context.isCancelled);}];
    if(accepted)visualHoldCoordinatorHits++;else hold.registered=NO;
    traceEvent(accepted?@"coordinator accepted":@"coordinator refused");
}
static WCGChatVisualHold *visualHoldBegin(UIViewController *vc,UINavigationController *nav){
    UINavigationBar *bar=nav.navigationBar;
    if(visualFinishing||!isChat(vc)||!bar||!bar.window||!vc.isViewLoaded||!vc.view.window)return nil;
    BOOL empty=emptyPageMode513(vc);
    WCGEmptyPagePair *pair=objc_getAssociatedObject(vc,&EmptyPageStateKey);
    if(empty&&pair.surfaces.count!=2)return nil; // fail closed if not prepared
    WCGChatVisualHold *hold=objc_getAssociatedObject(bar,&ChatVisualHoldBarKey);
    if(hold)return hold.chat==vc?hold:nil;
    hold=[WCGChatVisualHold new];hold.chat=vc;hold.nav=nav;hold.bar=bar;hold.emptyPairMode516=empty;hold.emptyPair516=empty?pair:nil;
    if(empty){
        emptyHoldStarts516++;objc_setAssociatedObject(vc,&EmptyChatLeavingKey,@YES,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
        WCGEmptyReturnFence517 *f=[WCGEmptyReturnFence517 new];f.outgoing=vc;f.outgoingItem=vc.navigationItem;
        UIViewController *dest=[(vc.transitionCoordinator?:nav.transitionCoordinator) viewControllerForKey:UITransitionContextToViewControllerKey];
        if(dest&&dest!=vc)f.destination=dest;
        objc_setAssociatedObject(bar,&EmptyReturnFence517Key,f,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    }
    objc_setAssociatedObject(bar,&ChatVisualHoldBarKey,hold,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    objc_setAssociatedObject(vc,&ChatVisualHoldVCKey,hold,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    visualHoldStarts++;
    traceBegin(vc,bar);
    if(empty)traceEvent(@"empty hold begin (page-owned pair, no shared gate)");
    if(objc_getAssociatedObject(bar,&TitleOwnerKey)==vc.navigationItem){
        WCGGlassSurface *g=objc_getAssociatedObject(bar,&GlassKey);
        if(g&&g.superview==bar){
            hold.title=g;hold.titleBarFrame=g.frame;
            NSValue *saved=objc_getAssociatedObject(vc.navigationItem,&TitleStableRectKey);
            CGRect page=saved?saved.CGRectValue:[bar convertRect:g.frame toView:vc.view];
            if(goodRect(page)){
                hold.titlePageFrame=page;
                [CATransaction begin];[CATransaction setDisableActions:YES];
                [UIView performWithoutAnimation:^{if(empty)homeResetParkedGlass(g);g.transform=CGAffineTransformIdentity;g.frame=page;[vc.view addSubview:g];}];
                [CATransaction commit];hold.movedTitle=YES;visualPageTitleMoves++;
                if(empty){emptyHoldTitleMoves516++;traceEvent(@"empty hold title and copied text moved to page");}
            }
        }
    }
    // For a pop whose coordinator is not available yet, the preceding main
    // controller is the only valid early destination. No guessing for pushes.
    NSArray *stack=nav.viewControllers;NSUInteger idx=[stack indexOfObjectIdenticalTo:vc];
    if(visualDestination(nav.topViewController))visualHoldPrepareHome(hold,nav.topViewController);
    else if((vc.isMovingFromParentViewController||visualGestureActive(nav))&&idx!=NSNotFound&&idx>0&&visualDestination(stack[idx-1]))visualHoldPrepareHome(hold,stack[idx-1]);
    if(empty){
        for(WCGGlassSurface *g in pair.surfaces)if(g.superview==vc.view)keepAboveOriginal(vc.view,g);
        if(!hold.movedTitle)traceEvent(@"empty hold title unavailable; keep pair only");
    }else sideMount(hold);
    dispatch_after(dispatch_time(DISPATCH_TIME_NOW,(int64_t)(.70*NSEC_PER_SEC)),dispatch_get_main_queue(),^{visualHoldWatch(hold);});
    return hold;
}
// Read-only: no coordinator lookup, stale pointer read, registration or
// view mutation in this function. Only chatWillDisappear owns hold creation.
static BOOL visualHoldForBar(UINavigationBar *bar){
    if(!bar||!NSThread.isMainThread||visualFinishing)return NO;
    return objc_getAssociatedObject(bar,&ChatVisualHoldBarKey)!=nil;
}
static BOOL visualHoldForChat(UIViewController *vc){
    if(!vc||!NSThread.isMainThread||visualFinishing)return NO;
    WCGChatVisualHold *hold=objc_getAssociatedObject(vc,&ChatVisualHoldVCKey);
    UINavigationBar *bar=hold.bar;
    return hold&&bar&&hold.chat==vc&&objc_getAssociatedObject(bar,&ChatVisualHoldBarKey)==hold;
}
static void barLayout(UINavigationBar *self, SEL cmd) {
    // UIKit remains responsible for its layout even on a nested callback.
    // Never start or register a transition from within this callback.
    if(!NSThread.isMainThread){originalBarLayout(self,cmd);return;}
    if(visualBarLayout518||visualFinishing){visualNestedLayouts518++;originalBarLayout(self,cmd);return;}
    visualBarLayout518=YES;
    @try{
    sidePruneRetired(self,nil);
    sideUpdate(objc_getAssociatedObject(self,&ChatVisualHoldBarKey));
    badgeEntryPrime(self);
    rightEntryApply(self);
    CFTimeInterval traceLayoutStart=wcgTraceTimer&&self==wcgTraceBar?CACurrentMediaTime():0;
    originalBarLayout(self,cmd);
    rightEntryApply(self);
    sidePruneRetired(self,nil);
    traceSlow(@"native barLayout",traceLayoutStart);
    badgeEntryPrime(self);
    UINavigationController *nav=navForBar(self);
    CFTimeInterval traceApplyStart=wcgTraceTimer&&self==wcgTraceBar?CACurrentMediaTime():0;
    if (nav) {@try{if(!wcgDiagnosticButton)pinInstallDiagnostic(nav.topViewController);apply(self,nav.topViewController);}@catch(NSException *e){NSLog(@"[WCDChatGlassFix] nav exception %@",e.name);}}
    traceSlow(@"patch bar apply",traceApplyStart);
    if(nav)steadySchedule512(self);
    if(nav&&cardKind(nav.topViewController)){
        UIViewController *page=nav.topViewController;WCGCardState *state=homeState(page);
        if(state.plusHost)homePlusSync(state.plusHost,page,state);
        if(state.scrollPlusHost)homePlusSync(state.scrollPlusHost,page,state);
        cardSchedule(page);
    }
    }@finally{visualBarLayout518=NO;}
}
static void chatLayout(UIViewController *self, SEL cmd) {
    originalChatLayout(self,cmd);
    UINavigationController *nav=self.navigationController;
    if (nav.topViewController==self) {if(self.isViewLoaded&&self.view.window&&UIApplication.sharedApplication.applicationState==UIApplicationStateActive)pinActivate(self);@try{apply(nav.navigationBar,self);}@catch(NSException *e){NSLog(@"[WCDChatGlassFix] chat layout exception %@",e.name);}steadySchedule512(nav.navigationBar);pinRefreshActive();}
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
static void mainLayoutAfter(UIViewController *self) {
    if(mainPageKind(self)>0)pinInstallDiagnostic(self);
    if(cardKind(self)){WCGCardState *state=homeState(self);if((!state.homeSearch||!state.searchPlate)&&(!state.lastUpdate||CACurrentMediaTime()-state.lastUpdate>=.05))cardPrepare(self,YES);else cardUpdate(self);}
    if(named(self,@"ChatBoxSessionListViewController")){if(self.navigationController.topViewController==self)apply(self.navigationController.navigationBar,self);return;}
    if(cardKind(self)==5)return;
    if (!isMainPage(self)) {clearMainRootGlass(self);if(mainPageKind(self)==4&&self.navigationController.topViewController==self)apply(self.navigationController.navigationBar,self);return;}
    UINavigationController *nav=self.navigationController;
    if (nav.topViewController==self) {apply(nav.navigationBar,self);if(contactsPage511(self))steadySchedule512(nav.navigationBar);}
    updateMainRootGlass(self);
}
static void installMainLayout(Class cls,NSString *name) {
    if(!cls||mainLayoutIMPs[name])return;
    SEL sel=@selector(viewDidLayoutSubviews);Method m=class_getInstanceMethod(cls,sel);
    if(!m||method_getNumberOfArguments(m)!=2)return;
    char ret[16]={0};method_getReturnType(m,ret,sizeof(ret));if(strcmp(ret,"v"))return;
    IMP prior=method_getImplementation(m);if(!prior)return;
    IMP replacement=imp_implementationWithBlock(^(UIViewController *obj){
        ((void(*)(id,SEL))prior)(obj,sel);
        @try{mainLayoutAfter(obj);}@catch(NSException *e){NSLog(@"[WCDChatGlassFix] main layout exception %@",e.name);}
    });
    if(!replacement)return;
    if(!class_addMethod(cls,sel,replacement,method_getTypeEncoding(m)))method_setImplementation(m,replacement);
    mainLayoutIMPs[name]=[NSValue valueWithPointer:(const void *)replacement];
}
static void badgeRefresh(UINavigationBar *bar,UIViewController *vc) {
    if(!bar||!isChat(vc)||bar.topItem!=vc.navigationItem||!bar.window||bar.hidden||busy||badgeBusy||objc_getAssociatedObject(bar,&ChatVisualHoldBarKey))return;
    if(objc_getAssociatedObject(bar,&BadgeDepartureKey)){
        WCGUnreadState *state=objc_getAssociatedObject(bar,&BadgeKey);WCGBadgeEntry *entry=objc_getAssociatedObject(bar,&BadgeEntryKey);
        if(!entry||entry.owner!=vc.navigationItem||!state||state.owner==entry.owner)return;
    }
    badgeBusy=YES;
    @try{[CATransaction begin];[CATransaction setDisableActions:YES];
        @try{[UIView performWithoutAnimation:^{NSMutableArray *views=[NSMutableArray array];collect(bar,bar,views,0);fixBadge(bar,findTitle(bar,views),views);}];}
        @finally{[CATransaction commit];}
    }@catch(NSException *e){NSLog(@"[WCDChatGlassFix] badge layout exception %@",e.name);}
    @finally{badgeBusy=NO;}
}
static UINavigationBar *badgeItemBar(UIView *view) {
    for(UIView *p=view.superview;p;p=p.superview)if([p isKindOfClass:UINavigationBar.class])return (id)p;
    return nil;
}
static void badgeItemRefresh(UIView *view,UINavigationBar *bar) {
    if(!bar||busy||badgeBusy||!view.window)return;
    WCGBadgeEntry *entry=objc_getAssociatedObject(bar,&BadgeEntryKey);
    if(entry&&isWithin(view,badgeEntryLeft(entry.owner)))badgeEntryPrime(bar);
    UINavigationController *nav=navForBar(bar);UIViewController *vc=nav.topViewController;
    if(!isChat(vc)||!isWithin(view,badgeEntryLeft(vc.navigationItem)))return;
    badgeLayoutHits++;badgeRefresh(bar,vc);
}
static void backItemLayout(UIView *self,SEL cmd) {
    UINavigationBar *bar=badgeItemBar(self);
    WCGBadgeEntry *entry=objc_getAssociatedObject(bar,&BadgeEntryKey);
    if(entry&&isWithin(self,badgeEntryLeft(entry.owner)))badgeEntryPrime(bar);
    originalBackItemLayout(self,cmd);
    UINavigationBar *currentBar=badgeItemBar(self);rightEntryApply(currentBar);
    badgeItemRefresh(self,currentBar);
    if(currentBar)steadySchedule512(currentBar);
    if(currentBar&&objc_getAssociatedObject(currentBar,&FoldStateKey)&&!busy){UIViewController *vc=navForBar(currentBar).topViewController;if(vc.navigationItem==currentBar.topItem&&((WCGFoldState *)objc_getAssociatedObject(currentBar,&FoldStateKey)).owner==vc.navigationItem){busy=YES;[CATransaction begin];[CATransaction setDisableActions:YES];@try{foldBack(currentBar,vc);}@finally{[CATransaction commit];busy=NO;}}}
}
static void backItemWindow(UIView *self,SEL cmd) {
    originalBackItemWindow(self,cmd);
    if(!self.window&&objc_getAssociatedObject(self.layer,&SideGateOpacityKey)){
        [CATransaction begin];[CATransaction setDisableActions:YES];sideUngate(self);[CATransaction commit];
    }
    UINavigationBar *bar=badgeItemBar(self);
    rightEntryApply(bar);
    WCGBadgeEntry *entry=objc_getAssociatedObject(bar,&BadgeEntryKey);
    if(entry&&isWithin(self,badgeEntryLeft(entry.owner))){badgeEntryWindowHits++;badgeEntryPrime(bar);}
    badgeItemRefresh(self,bar);
    if(bar)steadySchedule512(bar);
}
// 0.4.19: native badge is a direct child of WCCustomNavigationBar.
// Suppress before attachment/layout; do not depend on final geometry or text.
static UINavigationBar *numberBar(UIView *parent) {
    for(UIView *p=parent;p;p=p.superview)if([p isKindOfClass:UINavigationBar.class])return (id)p;
    return nil;
}
static void numberProtect(UIView *v,UINavigationBar *bar,BOOL refresh) {
    if(!bar||!NSThread.isMainThread||badgeNumberBusy||!exactNumberBadge(v))return;
    badgeNumberBusy=YES;
    [CATransaction begin];[CATransaction setDisableActions:YES];
    @try{
        WCGBadgeEntry *entry=objc_getAssociatedObject(bar,&BadgeEntryKey);
        WCGUnreadState *state=objc_getAssociatedObject(bar,&BadgeKey);
        BOOL entering=entry&&entry.owner&&CACurrentMediaTime()<=entry.deadline;
        BOOL departing=objc_getAssociatedObject(bar,&BadgeDepartureKey)!=nil;
        UIViewController *vc=navForBar(bar).topViewController;
        BOOL current=isChat(vc)&&bar.topItem==vc.navigationItem;
        NSMutableArray *target=nil;
        if(entering&&(!state||state.owner!=entry.owner))target=entry.sources;
        else if(state&&(departing||(current&&state.owner==bar.topItem)||(entering&&state.owner==entry.owner)))target=state.sources;
        else if(entering)target=entry.sources;
        if(target)hideExactNumber(v,target);
        // When count becomes available, mount/update synchronously. If the
        // replacement cannot be created, the entry watchdog restores native.
        if(refresh&&current&&!departing&&!busy&&!badgeBusy){badgeRefresh(bar,vc);steadySchedule512(bar);}
        else if(refresh&&!busy&&!departing&&foldPage(vc,bar,nil))apply(bar,vc);
    }@catch(NSException *e){NSLog(@"[WCDChatGlassFix] native badge exception %@",e.name);}
    @finally{[CATransaction commit];badgeNumberBusy=NO;}
}
static void numberWillMove(UIView *self,SEL cmd,UIView *parent) {
    UINavigationBar *bar=numberBar(parent);
    if(bar){badgeNumberMoveHits++;numberProtect(self,bar,NO);}
    originalNumberWillMove(self,cmd,parent);
}
static void numberDidMove(UIView *self,SEL cmd) {
    originalNumberDidMove(self,cmd);
    UINavigationBar *bar=numberBar(self.superview);
    if(bar){badgeNumberMoveHits++;numberProtect(self,bar,YES);}
}
static void numberWindow(UIView *self,SEL cmd) {
    UINavigationBar *bar=numberBar(self.superview);
    if(bar)numberProtect(self,bar,NO);
    originalNumberWindow(self,cmd);
    if(self.window&&bar){badgeNumberMoveHits++;numberProtect(self,bar,YES);}
}
static void numberLayout(UIView *self,SEL cmd) {
    UINavigationBar *bar=numberBar(self.superview);
    if(bar){badgeNumberLayoutHits++;numberProtect(self,bar,NO);}
    originalNumberLayout(self,cmd);
    if(bar)numberProtect(self,bar,YES);
}
static void installNumberHooks(void) {
    Class cls=NSClassFromString(@"MMNavigationNumberBadgeView");
    if(!cls||![cls isSubclassOfClass:UIView.class])return;
    if(!originalNumberWillMove){
        SEL sel=@selector(willMoveToSuperview:);Method m=class_getInstanceMethod(cls,sel);
        if(m&&method_getNumberOfArguments(m)==3){
            char ret[16]={0},arg[16]={0};method_getReturnType(m,ret,sizeof(ret));method_getArgumentType(m,2,arg,sizeof(arg));
            if(!strcmp(ret,"v")&&arg[0]=='@'){
                originalNumberWillMove=(void(*)(UIView *,SEL,UIView *))method_getImplementation(m);
                if(!class_addMethod(cls,sel,(IMP)numberWillMove,method_getTypeEncoding(m)))method_setImplementation(m,(IMP)numberWillMove);
                badgeNumberHookCount++;
            }
        }
    }
    if(install(cls,@selector(didMoveToSuperview),(IMP)numberDidMove,(IMP *)&originalNumberDidMove))badgeNumberHookCount++;
    if(install(cls,@selector(didMoveToWindow),(IMP)numberWindow,(IMP *)&originalNumberWindow))badgeNumberHookCount++;
    if(install(cls,@selector(layoutSubviews),(IMP)numberLayout,(IMP *)&originalNumberLayout))badgeNumberHookCount++;
}
static void rightEntryEnd(UINavigationBar *bar,WCGRightEntry *entry){
    if(!bar||!entry||objc_getAssociatedObject(bar,&RightEntryKey)!=entry)return;
    UIView *plate=entry.plate;
    if(objc_getAssociatedObject(plate,&RightEntryPlateKey)==entry)objc_setAssociatedObject(plate,&RightEntryPlateKey,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    if(objc_getAssociatedObject(plate.layer,&RightEntryLayerKey)==entry)objc_setAssociatedObject(plate.layer,&RightEntryLayerKey,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    objc_setAssociatedObject(bar,&RightEntryKey,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);rightEntryEnds++;
}
static CGRect rightEntryClamp(CGRect f,CGSize target){
    if(!goodRect(f)||!sideSizeOK(target))return f;
    // Clamp only overshoot: preserve position/opacity and all non-size animation.
    if(f.size.width>target.width+.75){f.origin.x+=f.size.width-target.width;f.size.width=target.width;}
    if(f.size.height>target.height+.75){f.origin.y+=(f.size.height-target.height)/2;f.size.height=target.height;}
    return f;
}
static void rightPlateSetFrame(UIView *self,SEL cmd,CGRect frame){
    WCGRightEntry *e=objc_getAssociatedObject(self,&RightEntryPlateKey);
    if(rightEntryOwnsPlate(e)&&e.plate==self&&CGAffineTransformIsIdentity(self.transform)){
        rightEntryRecord(frame);
        CGRect fixed=rightEntryClamp(frame,e.size);if(!CGRectEqualToRect(frame,fixed)){frame=fixed;rightEntryClamps++;}
    }
    originalRightPlateFrame(self,cmd,frame);
}
static void rightEntryInstallFrame(UIView *plate){
    Class cls=plate.class;if(originalRightPlateFrame||!named(plate,@"UIPlatformGlassInteractionView"))return;
    SEL sel=@selector(setFrame:);Method m=class_getInstanceMethod(cls,sel);if(!m||method_getNumberOfArguments(m)!=3)return;
    char a[128]={0},r[16]={0};method_getArgumentType(m,2,a,sizeof(a));method_getReturnType(m,r,sizeof(r));
    if(strcmp(a,@encode(CGRect))||strcmp(r,"v"))return;
    originalRightPlateFrame=(void(*)(UIView *,SEL,CGRect))method_getImplementation(m);rightPlateFrameClass=cls;
    if(!class_addMethod(cls,sel,(IMP)rightPlateSetFrame,method_getTypeEncoding(m)))method_setImplementation(m,(IMP)rightPlateSetFrame);
}
static void rightEntryApply(UINavigationBar *bar){
    static __thread BOOL applying;
    if(!bar||applying||!NSThread.isMainThread)return;
    WCGRightEntry *e=objc_getAssociatedObject(bar,&RightEntryKey);
    if(!rightEntryLive(e)||applying||bar.topItem!=e.item||navForBar(bar).topViewController.navigationItem!=e.item||objc_getAssociatedObject(bar,&ChatVisualHoldBarKey))return;
    UIView *host=traceSideItem(e.item,YES),*plate=tracePlate(host,bar);
    if(!host||!plate||!named(plate,@"UIPlatformGlassInteractionView")||!sideRootFor(plate,bar)||!isWithin(host,plate))return;
    // Never touch a platter that contains the incoming left control as well.
    UIView *left=traceSideItem(e.item,NO);if(left&&isWithin(left,plate))return;
    if(e.plate!=plate){
        UIView *previous=e.plate;
        if(objc_getAssociatedObject(previous,&RightEntryPlateKey)==e)objc_setAssociatedObject(previous,&RightEntryPlateKey,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
        if(objc_getAssociatedObject(previous.layer,&RightEntryLayerKey)==e)objc_setAssociatedObject(previous.layer,&RightEntryLayerKey,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
        e.plate=plate;rightEntryHits++;
    }
    rightEntryInstallFrame(plate);
    if(plate.class==rightPlateFrameClass)objc_setAssociatedObject(plate,&RightEntryPlateKey,e,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    objc_setAssociatedObject(plate.layer,&RightEntryLayerKey,e,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    applying=YES;[CATransaction begin];[CATransaction setDisableActions:YES];
    @try{
        rightEntryRecord(plate.frame);
        CALayer *presentation=(CALayer *)plate.layer.presentationLayer;if(presentation)rightEntryRecord(presentation.frame);
        for(NSString *key in plate.layer.animationKeys){CAAnimation *a=[plate.layer animationForKey:key];if(rightSizeAnimation(a)){[plate.layer removeAnimationForKey:key];rightEntryAnimDrops++;}}
        CGAffineTransform t=plate.transform;
        if(fabs(t.b)<.001&&fabs(t.c)<.001&&fabs(t.tx)<.001&&fabs(t.ty)<.001&&t.a>0&&t.d>0&&(t.a>1.015||t.d>1.015)){plate.transform=CGAffineTransformIdentity;rightEntryClamps++;}
        if(CGAffineTransformIsIdentity(plate.transform)){
            CGRect f=plate.frame,fixed=rightEntryClamp(f,e.size);
            if(!CGRectEqualToRect(f,fixed)){plate.frame=fixed;rightEntryClamps++;}
        }
    }@catch(__unused NSException *ex){traceEvent(@"right entry geometry exception");}
    @finally{[CATransaction commit];applying=NO;}
}
static void rightEntryBegin(UINavigationBar *bar,UIViewController *vc){
    if(!bar||!vc||objc_getAssociatedObject(bar,&ChatVisualHoldBarKey))return;
    WCGRightEntry *old=objc_getAssociatedObject(bar,&RightEntryKey);if(old)rightEntryEnd(bar,old);
    WCGRightEntry *e=[WCGRightEntry new];e.bar=bar;e.item=vc.navigationItem;e.deadline=CACurrentMediaTime()+.95;
    UIView *right=traceSideItem(e.item,YES),*left=traceSideItem(e.item,NO);
    // The actual diagnostic baseline is 48x44. Prefer incoming custom-view
    // bounds only when they are already valid, not a transient merged platter.
    CGSize size=right.bounds.size;if(!sideSizeOK(size)||size.width>56||size.height>50)size=left.bounds.size;
    e.size=sideSizeOK(size)&&size.width<=56&&size.height<=50?size:CGSizeMake(48,44);
    objc_setAssociatedObject(bar,&RightEntryKey,e,OBJC_ASSOCIATION_RETAIN_NONATOMIC);rightEntryStarts++;
    __weak UINavigationBar *weakBar=bar;
    dispatch_after(dispatch_time(DISPATCH_TIME_NOW,(int64_t)(1.0*NSEC_PER_SEC)),dispatch_get_main_queue(),^{rightEntryEnd(weakBar,e);});
}
static void pushChat(UINavigationController *self,SEL cmd,UIViewController *vc,BOOL animated);
static BOOL emptyFenceReady517(UINavigationController *nav,WCGEmptyReturnFence517 *f){
    UINavigationBar *bar=nav.navigationBar;UIViewController *top=nav.topViewController;
    BOOL ready=f.finished&&top&&top!=f.outgoing&&(!f.destination||top==f.destination)&&
        bar.topItem==top.navigationItem&&bar.topItem!=f.outgoingItem&&
        !nav.transitionCoordinator&&!top.transitionCoordinator&&!visualGestureActive(nav)&&
        !objc_getAssociatedObject(bar,&ChatVisualHoldBarKey)&&!visualFinishing;
    CFTimeInterval now=CACurrentMediaTime();
    if(!ready){f.stableSince=0;return NO;}
    if(!f.stableSince)f.stableSince=now;
    return now-f.stableSince>=.035&&now-f.finishedAt>=.07;
}
static void emptyReplayPush517(UINavigationController *nav,WCGEmptyReturnFence517 *f,UIViewController *vc,BOOL animated,CFTimeInterval deadline){
    UINavigationBar *bar=nav.navigationBar;
    if(!nav||!bar||objc_getAssociatedObject(bar,&EmptyReturnFence517Key)!=f){emptyPushDropped517++;return;}
    UIViewController *top=nav.topViewController;
    BOOL changed=f.finished&&f.destination&&top!=f.destination;
    BOOL expired=CACurrentMediaTime()>=deadline;
    if(changed||expired||!bar.window||[nav.viewControllers containsObject:vc]){
        f.queued=NO;emptyPushDropped517++;
        traceEvent(@"empty rapid reentry dropped (destination changed, duplicate, or timeout)");traceCheckpoint();
        if(changed)objc_setAssociatedObject(bar,&EmptyReturnFence517Key,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
        else if(f.finished)emptyFenceIdle517(nav,f,0);
        return;
    }
    if(emptyFenceReady517(nav,f)){
        f.queued=NO;objc_setAssociatedObject(bar,&EmptyReturnFence517Key,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
        emptyPushReplayed517++;traceEvent(@"empty rapid reentry replayed after native commit");traceCheckpoint();
        pushChat(nav,@selector(pushViewController:animated:),vc,animated);return;
    }
    __weak UINavigationController *weakNav=nav;
    dispatch_after(dispatch_time(DISPATCH_TIME_NOW,(int64_t)(.04*NSEC_PER_SEC)),dispatch_get_main_queue(),^{emptyReplayPush517(weakNav,f,vc,animated,deadline);});
}
static BOOL emptyFencePush517(UINavigationController *nav,UIViewController *vc,BOOL animated){
    UINavigationBar *bar=nav.navigationBar;WCGEmptyReturnFence517 *f=objc_getAssociatedObject(bar,&EmptyReturnFence517Key);
    if(!f)return NO;
    UIViewController *top=nav.topViewController;
    if(f.finished&&f.destination&&top!=f.destination){objc_setAssociatedObject(bar,&EmptyReturnFence517Key,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);return NO;}
    if([nav.viewControllers containsObject:vc]){emptyPushDropped517++;return YES;}
    if(f.queued)return YES; // coalesce repeated taps, never enqueue two pushes
    if(emptyFenceReady517(nav,f)){objc_setAssociatedObject(bar,&EmptyReturnFence517Key,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);return NO;}
    f.queued=YES;emptyPushQueued517++;traceEvent(@"empty rapid reentry queued until native commit");traceCheckpoint();
    __weak UINavigationController *weakNav=nav;
    CFTimeInterval deadline=CACurrentMediaTime()+2.0;
    dispatch_async(dispatch_get_main_queue(),^{emptyReplayPush517(weakNav,f,vc,animated,deadline);});
    return YES;
}
static void pushChat(UINavigationController *self,SEL cmd,UIViewController *vc,BOOL animated) {
    // Public navigation entry, scoped to an incoming chat. Do not disable or
    // alter the user's animation or replace the navigation delegate.
    BOOL chat=isChat(vc)&&NSThread.isMainThread&&self.isViewLoaded&&self.navigationBar.window;
    if(chat&&emptyFencePush517(self,vc,animated))return;
    if(chat&&foldController(self.topViewController)){@try{foldCacheBeforePush(self.topViewController,self.navigationBar);}@catch(__unused NSException *e){foldReturnFallbacks++;}}
    if(chat&&objc_getAssociatedObject(self.navigationBar,&FoldStateKey)){foldClear(self.navigationBar);}
    if(chat){
        objc_setAssociatedObject(vc,&ChatPushEntry522Key,@(CACurrentMediaTime()),OBJC_ASSOCIATION_RETAIN_NONATOMIC);
        sidePruneRetired(self.navigationBar,vc.navigationItem);
        UIViewController *from=self.topViewController;
        if(isMainPage(from))rememberTitleGeometry(self.navigationBar,from,YES);
        if(returnPlusPage511(from)){@try{homeReturnPlusCache(from,self.navigationBar);}@catch(__unused NSException *e){homePlusReturnMisses++;}}
        if(animated)rightEntryBegin(self.navigationBar,vc);
        badgeEntryPushHits++;badgeEntryBegin(self.navigationBar,vc);
    }
    originalPushChat(self,cmd,vc,animated);
    if(chat){rightEntryApply(self.navigationBar);badgeEntryPrime(self.navigationBar);if(self.topViewController==vc){badgeRefresh(self.navigationBar,vc);steadyPrime511(vc);}}
    else if(NSThread.isMainThread&&self.topViewController==vc&&foldPage(vc,self.navigationBar,nil))apply(self.navigationBar,vc);
}
static void badgeFinishDeparture(UINavigationBar *bar,NSObject *token,UIViewController *vc) {
    if(!bar||!token||objc_getAssociatedObject(bar,&BadgeDepartureKey)!=token)return;
    if(objc_getAssociatedObject(bar,&ChatVisualHoldBarKey)){traceEvent(@"badge cleanup deferred to hold");return;}
    traceEvent(@"badge cleanup begin");CFTimeInterval cleanupStart=CACurrentMediaTime();
    objc_setAssociatedObject(bar,&BadgeDepartureKey,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);badgeTransitionEnds++;
    UINavigationController *nav=navForBar(bar);
    if(nav.topViewController==vc&&bar.topItem==vc.navigationItem){
        WCGUnreadState *state=objc_getAssociatedObject(bar,&BadgeKey);state.glass.hidden=NO;badgeRefresh(bar,vc);
    }else{badgeDispose(bar);if(isChat(nav.topViewController))badgeRefresh(bar,nav.topViewController);}
    traceEvent([NSString stringWithFormat:@"badge cleanup end %.1fms",(CACurrentMediaTime()-cleanupStart)*1000]);
}
static void chatWillAppear(UIViewController *self,SEL cmd,BOOL animated) {
    // Timestamp only; never create glass inside the native willAppear stack.
    if(!objc_getAssociatedObject(self,&ChatVisualHoldVCKey)&&!objc_getAssociatedObject(self,&EmptyPageStateKey)){
        objc_setAssociatedObject(self,&EmptyChatLeavingKey,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
        objc_setAssociatedObject(self,&EmptyPageFailedKey,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    }
    if(!objc_getAssociatedObject(self,&EmptyPageStateKey)){
        objc_setAssociatedObject(self,&EmptyEntryStart515Key,@(CACurrentMediaTime()),OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    }
    UINavigationController *nav=self.navigationController;UINavigationBar *bar=nav.navigationBar;
    // Before the native lifecycle builds or snapshots the incoming left item.
    WCGUnreadState *existing=objc_getAssociatedObject(bar,&BadgeKey);
    if(!existing||existing.owner!=self.navigationItem)badgeEntryBegin(bar,self);
    originalWillAppear(self,cmd,animated);
    nav=self.navigationController;bar=nav.navigationBar;
    existing=objc_getAssociatedObject(bar,&BadgeKey);
    if(!existing||existing.owner!=self.navigationItem)badgeEntryBegin(bar,self);
    badgeEntryPrime(bar);
    rightEntryApply(bar);
    if(nav.topViewController==self){
        // An interactive pop can be cancelled; retain the existing suppressed
        // sources until the coordinator completes, rather than showing both.
        apply(bar,self);badgeRefresh(bar,self);[bar setNeedsLayout];
        // Prime from the first native lifecycle instead of waiting for didAppear.
        // Allocation remains outside this stack, coalesced and identity checked.
        if(!objc_getAssociatedObject(self,&EmptyChatLeavingKey)){emptyEntryPrimes515++;steadyPrime511(self);}
    }
}
static NSObject *badgeArmDeparture(UIViewController *vc) {
    UINavigationBar *bar=vc.navigationController.navigationBar;
    WCGUnreadState *state=objc_getAssociatedObject(bar,&BadgeKey);
    if(!bar||!state||state.owner!=vc.navigationItem)return nil;
    WCGBadgeEntry *entry=objc_getAssociatedObject(bar,&BadgeEntryKey);
    if(entry&&entry.owner==vc.navigationItem)badgeEntryFinish(bar,entry);
    NSObject *token=objc_getAssociatedObject(bar,&BadgeDepartureKey);if(token)return token;
    token=[NSObject new];objc_setAssociatedObject(bar,&BadgeDepartureKey,token,OBJC_ASSOCIATION_RETAIN_NONATOMIC);badgeDepartures++;
    [CATransaction begin];[CATransaction setDisableActions:YES];
    // Native host moves with UIKit during pop. Keep its content intact until the transition ends.
    for(UIView *v in state.sources)suppress(v,state.sources);
    [CATransaction commit];
    // Failsafe if a custom navigation handler refuses to start a pop.
    __weak UINavigationBar *weakBar=bar;__weak UIViewController *weakVC=vc;
    dispatch_after(dispatch_time(DISPATCH_TIME_NOW,(int64_t)(1.2*NSEC_PER_SEC)),dispatch_get_main_queue(),^{
        UINavigationBar *b=weakBar;UINavigationController *n=navForBar(b);
        if(!n.transitionCoordinator&&!weakVC.transitionCoordinator)badgeFinishDeparture(b,token,weakVC);
    });
    return token;
}
static void chatWillDisappear(UIViewController *self,SEL cmd,BOOL animated) {
    UINavigationController *nav=self.navigationController;UINavigationBar *bar=nav.navigationBar;
    objc_setAssociatedObject(self,&EmptyChatLeavingKey,@YES,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    objc_setAssociatedObject(self,&ChatPushEntry522Key,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    BOOL emptyMode=emptyPageMode513(self);
    // The prepared empty pair stays on the page. Its title now participates
    // in the visual hold, but the shared-platter side gate stays disabled.
    WCGRightEntry *entry=objc_getAssociatedObject(bar,&RightEntryKey);if(entry&&entry.item==self.navigationItem)rightEntryEnd(bar,entry);
    id<UIViewControllerTransitionCoordinator> before=self.transitionCoordinator?:nav.transitionCoordinator;
    // Arm before WeChat takes transition snapshots. A missing coordinator at
    // this point is common; register again immediately after the native call.
    WCGChatVisualHold *visual=nil;
    UIViewController *to=[before viewControllerForKey:UITransitionContextToViewControllerKey];
    if(emptyMode){
        BOOL pop=self.isMovingFromParentViewController||visualGestureActive(nav)||![nav.viewControllers containsObject:self]||
            (before.initiallyInteractive&&[before viewControllerForKey:UITransitionContextFromViewControllerKey]==self);
        WCGChatVisualHold *existing=objc_getAssociatedObject(bar,&ChatVisualHoldBarKey);
        if(existing.chat==self)visual=existing;
        else if(animated&&pop)visual=visualHoldBegin(self,nav);
        if(!visual){emptyPageBypasses++;traceEvent(@"empty departure fallback (no prepared hold)");traceCheckpoint();}
    }else if(animated&&(!before||before.initiallyInteractive||visualDestination(to)||visualGestureActive(nav)))visual=visualHoldBegin(self,nav);
    NSObject *token=badgeArmDeparture(self);
    CFTimeInterval disappearStart=visual?CACurrentMediaTime():0;
    originalWillDisappear(self,cmd,animated);
    traceSlow(@"native willDisappear",disappearStart);
    if(visual){traceSample(@"after native willDisappear");}
    if(visual){id<UIViewControllerTransitionCoordinator> after=self.transitionCoordinator?:nav.transitionCoordinator;
        visualHoldRegister(visual,after);
        if(!visual.registered){
            // One coalesced main-queue retry for a late native coordinator;
            // the existing hold watchdog is the only further fallback.
            WCGChatVisualHold *pending=visual;
            dispatch_async(dispatch_get_main_queue(),^{visualRegisterRetry518(pending);});
        }
    }
    if(!token||visual)return; // visualHoldFinish is the sole cleanup owner for held transitions.
    id<UIViewControllerTransitionCoordinator> coordinator=self.transitionCoordinator?:nav.transitionCoordinator;
    __weak UINavigationBar *weakBar=bar;__weak UIViewController *weakVC=self;
    BOOL registered=coordinator&&[coordinator animateAlongsideTransition:nil completion:^(__unused id<UIViewControllerTransitionCoordinatorContext> context){badgeFinishDeparture(weakBar,token,weakVC);}];
    if(!registered&&!visual)dispatch_after(dispatch_time(DISPATCH_TIME_NOW,(int64_t)((animated?.65:.05)*NSEC_PER_SEC)),dispatch_get_main_queue(),^{badgeFinishDeparture(weakBar,token,weakVC);});
}
static void chatDidAppear(UIViewController *self,SEL cmd,BOOL animated) {
    originalDidAppear(self,cmd,animated);objc_setAssociatedObject(self,&ChatPushEntry522Key,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);objc_setAssociatedObject(self,&EmptyChatLeavingKey,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);UINavigationBar *bar=self.navigationController.navigationBar;
    WCGRightEntry *entry=objc_getAssociatedObject(bar,&RightEntryKey);
    if(entry&&entry.item==self.navigationItem){rightEntryApply(bar);rightEntryEnd(bar,entry);}
    WCGChatVisualHold *hold=objc_getAssociatedObject(bar,&ChatVisualHoldBarKey);
    if(hold.chat==self&&!self.transitionCoordinator&&!self.navigationController.transitionCoordinator)visualHoldFinish(hold,YES);
    if(self.navigationController.topViewController==self&&bar.topItem==self.navigationItem)rememberTitleGeometry(bar,self,NO);
    NSObject *token=objc_getAssociatedObject(bar,&BadgeDepartureKey);
    if(token&&self.navigationController.topViewController==self)badgeFinishDeparture(bar,token,self);
    badgeRefresh(bar,self);
    // Retry in the next main-queue turn even if the initial content geometry
    // was unavailable; never allocate inside native didAppear.
    steadyPrime511(self);
    __weak UIViewController *weakSelf=self;
    dispatch_async(dispatch_get_main_queue(),^{@try{sideWarm(weakSelf);}@catch(__unused NSException *e){}});
}
static void chatDidDisappear513(UIViewController *self,SEL cmd,BOOL animated){
    originalChatDidDisappear513(self,cmd,animated);
    if(!objc_getAssociatedObject(self,&EmptyPageStateKey)&&!objc_getAssociatedObject(self,&EmptyPageFailedKey))return;
    // Retain the departing owner for exactly one queue turn; a popped controller
    // may otherwise disappear before the original item properties are restored.
    UIViewController *page=self;
    dispatch_async(dispatch_get_main_queue(),^{
        if(!objc_getAssociatedObject(page,&EmptyChatLeavingKey))return;
        if(page.navigationController.topViewController==page&&page.viewIfLoaded.window)return;
        // A completed pop owns cleanup; do not remove a still-visible pair
        // from a custom interactive transition before its completion.
        if(objc_getAssociatedObject(page,&ChatVisualHoldVCKey))return;
        emptyPageRelease513(page);
        objc_setAssociatedObject(page,&EmptyPageFailedKey,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    });
}
static void badgeInstallLife(Class cls,SEL sel,IMP replacement,IMP *previous) {
    if(!cls||*previous)return;Method m=class_getInstanceMethod(cls,sel);if(!m||method_getNumberOfArguments(m)!=3)return;
    char ret[16]={0},arg[16]={0};method_getReturnType(m,ret,sizeof(ret));method_getArgumentType(m,2,arg,sizeof(arg));
    if(strcmp(ret,"v")||(strcmp(arg,"B")&&strcmp(arg,"c")))return;
    *previous=method_getImplementation(m);if(!class_addMethod(cls,sel,replacement,method_getTypeEncoding(m)))method_setImplementation(m,replacement);
}
static void (*originalFoldAppear)(UIViewController *,SEL,BOOL),(*originalFoldDisappear)(UIViewController *,SEL,BOOL),(*originalFoldDidAppear)(UIViewController *,SEL,BOOL);
static void foldWillAppear55(UIViewController *vc,SEL cmd,BOOL animated){
    objc_setAssociatedObject(vc,&FoldLeavingKey,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    originalFoldAppear(vc,cmd,animated);
    UINavigationBar *bar=vc.navigationController.navigationBar;
    if(bar.topItem==vc.navigationItem&&vc.navigationController.topViewController==vc)apply(bar,vc);
}
static void foldWillDisappear55(UIViewController *vc,SEL cmd,BOOL animated){
    objc_setAssociatedObject(vc,&FoldLeavingKey,@YES,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    UINavigationBar *bar=vc.navigationController.navigationBar;
    WCGFoldState *f=objc_getAssociatedObject(bar,&FoldStateKey);
    if(f.owner==vc.navigationItem)foldClear(bar);
    originalFoldDisappear(vc,cmd,animated);
}
static void foldDidAppear55(UIViewController *vc,SEL cmd,BOOL animated){
    originalFoldDidAppear(vc,cmd,animated);objc_setAssociatedObject(vc,&FoldLeavingKey,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    __weak UIViewController *weak=vc;
    void (^refresh)(void)=^{UIViewController *v=weak;UINavigationController *n=v.navigationController;if(v&&n.topViewController==v&&n.navigationBar.topItem==v.navigationItem&&!objc_getAssociatedObject(v,&FoldLeavingKey))apply(n.navigationBar,v);};
    refresh();dispatch_async(dispatch_get_main_queue(),refresh);
    dispatch_after(dispatch_time(DISPATCH_TIME_NOW,(int64_t)(.25*NSEC_PER_SEC)),dispatch_get_main_queue(),refresh);
}
static void (*originalHomeWillAppear59)(UIViewController *,SEL,BOOL),(*originalHomeDidAppear59)(UIViewController *,SEL,BOOL);
static void homeWillAppear59(UIViewController *vc,SEL cmd,BOOL animated){
    originalHomeWillAppear59(vc,cmd,animated);homeAppearPrime(vc);
}
static void homeDidAppear59(UIViewController *vc,SEL cmd,BOOL animated){
    originalHomeDidAppear59(vc,cmd,animated);homeAppearPrime(vc);
}
static void (*originalContactsDidAppear511)(UIViewController *,SEL,BOOL);
static void contactsDidAppear511(UIViewController *vc,SEL cmd,BOOL animated){
    originalContactsDidAppear511(vc,cmd,animated);steadyPrime511(vc);
}
static void installSpecialHooks(void) {
    if(!originalOpacity){Method m=class_getInstanceMethod(CALayer.class,@selector(setOpacity:));if(m){originalOpacity=(void (*)(CALayer *,SEL,float))method_getImplementation(m);method_setImplementation(m,(IMP)layerOpacity);}}
    if(!originalAnimation){Method m=class_getInstanceMethod(CALayer.class,@selector(addAnimation:forKey:));if(m){originalAnimation=(void (*)(CALayer *,SEL,CAAnimation *,NSString *))method_getImplementation(m);method_setImplementation(m,(IMP)layerAnimation);}}
    Class chat=NSClassFromString(@"BaseMsgContentViewController");
    badgeInstallLife(chat,@selector(viewWillAppear:),(IMP)chatWillAppear,(IMP *)&originalWillAppear);
    badgeInstallLife(chat,@selector(viewWillDisappear:),(IMP)chatWillDisappear,(IMP *)&originalWillDisappear);
    badgeInstallLife(chat,@selector(viewDidAppear:),(IMP)chatDidAppear,(IMP *)&originalDidAppear);
    badgeInstallLife(chat,@selector(viewDidDisappear:),(IMP)chatDidDisappear513,(IMP *)&originalChatDidDisappear513);
    Class contacts=NSClassFromString(@"NewContactsViewController")?:NSClassFromString(@"ContactsViewController");
    badgeInstallLife(contacts,@selector(viewDidAppear:),(IMP)contactsDidAppear511,(IMP *)&originalContactsDidAppear511);
    Class fold=NSClassFromString(@"ChatBoxSessionListViewController");
    badgeInstallLife(fold,@selector(viewWillAppear:),(IMP)foldWillAppear55,(IMP *)&originalFoldAppear);
    badgeInstallLife(fold,@selector(viewWillDisappear:),(IMP)foldWillDisappear55,(IMP *)&originalFoldDisappear);
    badgeInstallLife(fold,@selector(viewDidAppear:),(IMP)foldDidAppear55,(IMP *)&originalFoldDidAppear);
    Class item=NSClassFromString(@"MMBarItemCustomView");
    install(item,@selector(layoutSubviews),(IMP)backItemLayout,(IMP *)&originalBackItemLayout);
    install(item,@selector(didMoveToWindow),(IMP)backItemWindow,(IMP *)&originalBackItemWindow);
    if(!originalPushChat){
        Class nav=UINavigationController.class;SEL sel=@selector(pushViewController:animated:);Method m=class_getInstanceMethod(nav,sel);
        if(m&&method_getNumberOfArguments(m)==4){char ret[16]={0},arg[16]={0},flag[16]={0};method_getReturnType(m,ret,sizeof(ret));method_getArgumentType(m,2,arg,sizeof(arg));method_getArgumentType(m,3,flag,sizeof(flag));
            if(!strcmp(ret,"v")&&arg[0]=='@'&&(!strcmp(flag,"B")||!strcmp(flag,"c"))){originalPushChat=(void(*)(UINavigationController *,SEL,UIViewController *,BOOL))method_getImplementation(m);if(!class_addMethod(nav,sel,(IMP)pushChat,method_getTypeEncoding(m)))method_setImplementation(m,(IMP)pushChat);}
        }
    }
}
static void setup(void) {
    installSpecialHooks();
    installNumberHooks();
    cardInstallHooks();
    Class homeClass=NSClassFromString(@"NewMainFrameViewController")?:NSClassFromString(@"MainFrameViewController");
    badgeInstallLife(homeClass,@selector(viewWillAppear:),(IMP)homeWillAppear59,(IMP *)&originalHomeWillAppear59);
    badgeInstallLife(homeClass,@selector(viewDidAppear:),(IMP)homeDidAppear59,(IMP *)&originalHomeDidAppear59);
    Class mf=NSClassFromString(@"MFTitleView");
    install(mf,@selector(layoutSubviews),(IMP)mfTitleLayout,(IMP *)&originalMFTitleLayout);
    install(mf,@selector(didMoveToWindow),(IMP)mfTitleWindow,(IMP *)&originalMFTitleWindow);
    install(UINavigationBar.class,@selector(layoutSubviews),(IMP)barLayout,(IMP *)&originalBarLayout);
    install(NSClassFromString(@"BaseMsgContentViewController"),@selector(viewDidLayoutSubviews),(IMP)chatLayout,(IMP *)&originalChatLayout);
    if (!mainLayoutIMPs) mainLayoutIMPs=[NSMutableDictionary new];
    NSString *home=NSClassFromString(@"NewMainFrameViewController")?@"NewMainFrameViewController":@"MainFrameViewController";
    for (NSString *name in @[home,@"ContactsViewController",@"FindFriendEntryViewController",@"MoreViewController",@"ChatBoxSessionListViewController"]) {
        if (mainLayoutIMPs[name]) continue;
        installMainLayout(NSClassFromString(name),name);
    }
}
__attribute__((constructor)) static void start(void) {
    @autoreleasepool {
        if (![NSBundle.mainBundle.bundleIdentifier isEqualToString:@"com.tencent.xin"]) return;
        dispatch_async(dispatch_get_main_queue(),^{ setup();diagBootstrap(); });
        [NSNotificationCenter.defaultCenter addObserverForName:UIApplicationDidFinishLaunchingNotification object:nil queue:NSOperationQueue.mainQueue usingBlock:^(__unused NSNotification *n){ setup(); }];
        [NSNotificationCenter.defaultCenter addObserverForName:UIApplicationDidBecomeActiveNotification object:nil queue:NSOperationQueue.mainQueue usingBlock:^(__unused NSNotification *n){diagBootstrap();}];
        [NSNotificationCenter.defaultCenter addObserverForName:UIWindowDidBecomeKeyNotification object:nil queue:NSOperationQueue.mainQueue usingBlock:^(__unused NSNotification *n){if(!wcgDiagnosticButton)dispatch_async(dispatch_get_main_queue(),^{diagBootstrap();});}];
    }
}
