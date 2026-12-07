#import <UIKit/UIKit.h>
#import <QuartzCore/QuartzCore.h>
#import <objc/runtime.h>
#import <objc/message.h>
#import <math.h>
#import <string.h>

// WCDChatGlassFix 0.4.2: independent, visual-only companion to WCDuoStyle.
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
@class WCGGlassSurface;
@interface WCGUnreadState : NSObject
@property(nonatomic, weak) UILabel *label;
@property(nonatomic, weak) UIView *sourceView;
@property(nonatomic, strong) UIButton *hitButton;
@property(nonatomic, strong) WCGGlassSurface *glass;
@property(nonatomic, strong) UILabel *display;
@property(nonatomic, strong) UIImageView *arrow;
@property(nonatomic, strong) NSMutableArray<UIView *> *sources;
@property(nonatomic) CFTimeInterval missingSince;
@end
@implementation WCGUnreadState
@end
// Only layers explicitly selected by this tweak are suppressed. The source
// views remain in their original hierarchy and keep their hit testing/actions.
static void layerOpacity(CALayer *layer, SEL cmd, float value) {
    if (objc_getAssociatedObject(layer,&SuppressKey)) {
        objc_setAssociatedObject(layer,&SuppressKey,@(value),OBJC_ASSOCIATION_RETAIN_NONATOMIC);
        originalOpacity(layer,cmd,0);
    } else originalOpacity(layer,cmd,value);
}
static void layerAnimation(CALayer *layer, SEL cmd, CAAnimation *animation, NSString *key) {
    if (objc_getAssociatedObject(layer,&SuppressKey) && [animation isKindOfClass:CAPropertyAnimation.class] && [((CAPropertyAnimation *)animation).keyPath isEqualToString:@"opacity"]) return;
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
    layer.opacity=saved.floatValue;
}
static void restoreSources(NSArray<UIView *> *sources) {for (UIView *v in sources) unsuppress(v);}
static void reconcileSources(NSMutableArray<UIView *> *old, NSArray<UIView *> *desired) {
    for (UIView *v in [old copy]) if (![desired containsObject:v]) {unsuppress(v);[old removeObject:v];}
    for (UIView *v in desired) suppress(v,old);
}
static char PinnedKey;
static char PinnedBackgroundKey, PinnedSourcesKey, PinnedLayerStyleKey, PinnedContainerStyleKey;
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
static void updateGlass(UINavigationBar *bar,UIViewController *vc,UIView *title,NSArray<UIView *> *views) {
    BOOL main=isMainPage(vc);CGFloat y=rowCenter(bar,views,main),x=CGRectGetMidX(bar.bounds),width=CGRectGetWidth(bar.bounds);
    NSArray<UILabel *> *labels=main?@[]:titleLabels(title,bar);
    if(main){UILabel *l=mainTitleLabel(vc,bar,views,y);if(l)labels=@[l];}
    if(!labels.count){removeGlass(bar);return;}
    CGFloat left=CGRectGetMinX(bar.bounds)+6,right=CGRectGetMaxX(bar.bounds)-6;
    for(UIView *v in views){if(isWithin(v,title)||isWithin(title,v))continue;if(!(originalGlass(v)||named(v,@"BarButton")||named(v,@"BarItem")||[v isKindOfClass:UIButton.class]))continue;CGRect r=inBar(v,bar);if(!goodRect(r)||r.size.width>150||r.size.height>65||fabs(CGRectGetMidY(r)-y)>22)continue;if(CGRectGetMidX(r)<width*.30&&CGRectGetMaxX(r)<x)left=MAX(left,CGRectGetMaxX(r)+5);if(CGRectGetMidX(r)>width*.70&&CGRectGetMinX(r)>x)right=MIN(right,CGRectGetMinX(r)-5);}
    CGFloat maxWidth=2*MIN(x-left,right-x);
    if(!renderTitle(bar,bar,&GlassKey,&TitleSourcesKey,labels,x,y,maxWidth,main))removeGlass(bar);
}
static void restoreBadge(UINavigationBar *bar) {
    WCGUnreadState *state=objc_getAssociatedObject(bar,&BadgeKey);if(!state)return;
    restoreSources(state.sources);[state.hitButton removeFromSuperview];[state.glass removeFromSuperview];objc_setAssociatedObject(bar,&BadgeKey,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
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
// Badge overlay is attached to the bar, not the original small button. This
// makes room for the count even when UIKit keeps a circular source button.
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
        BOOL exact=originalGlass(v);BOOL effect=[v isKindOfClass:UIVisualEffectView.class];if(!exact&&!effect)continue;
        CGRect r=inBar(v,bar);if(!leftFrame(r,bar))continue;
        CGFloat sc=(exact?100:0)-fabs(r.size.height-40)-fabs(CGRectGetMidX(r)-26)*.5;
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
static void fixBadge(UINavigationBar *bar,UIView *title,NSArray<UIView *> *views) {
    WCGUnreadState *state=objc_getAssociatedObject(bar,&BadgeKey);
    UIView *plate=leftPlate(bar,views,title),*button=leftButton(bar,plate,views,title);
    CGRect base=plate?inBar(plate,bar):(button?inBar(button,bar):CGRectNull);
    if(!leftFrame(base,bar))return;
    // Find both standard UILabel badges and the actual badge container with a
    // numeric accessibility value / CATextLayer, independently of arrow type.
    UILabel *label=findBadgeLabel(bar,title,views);UIView *source=nil;NSString *count=nil;
    if(label){CGRect lr=inBar(label,bar);if(CGRectIntersectsRect(CGRectInset(base,-24,-25),lr)){count=badgeViewText(label);source=badgeSource(label,bar);}}
    if(!count){CGFloat best=-CGFLOAT_MAX;for(UIView *v in views){if(isWithin(v,title)||isWithin(title,v))continue;NSString *t=badgeViewText(v);if(!t)continue;CGRect r=inBar(v,bar);if(!goodRect(r)||r.size.width>64||r.size.height>42||!CGRectIntersectsRect(CGRectInset(base,-24,-25),r))continue;CGFloat q=(named(v,@"Badge")||named(v,@"Unread")?60:0)-fabs(CGRectGetMidX(r)-CGRectGetMaxX(base));if(q>best){best=q;count=t;source=[v isKindOfClass:UILabel.class]?badgeSource((UILabel *)v,bar):v;label=[v isKindOfClass:UILabel.class]?(UILabel *)v:nil;}}}
    if(!count||!source){
        if(!state)return;
        if(state.sourceView&&state.sourceView.superview&&state.label&&!badgeViewText(state.label)){restoreBadge(bar);return;}
        if(!state.missingSince){state.missingSince=CACurrentMediaTime();__weak UINavigationBar *weakBar=bar;dispatch_after(dispatch_time(DISPATCH_TIME_NOW,(int64_t)(0.24*NSEC_PER_SEC)),dispatch_get_main_queue(),^{[weakBar setNeedsLayout];});}
        if(CACurrentMediaTime()-state.missingSince>=0.22)restoreBadge(bar);return;
    }
    UIView *arrow=backArrow(bar,title,source,views);
    if(arrow&&!CGRectIntersectsRect(CGRectInset(base,-5,-5),inBar(arrow,bar)))arrow=nil;
    if(!arrow&&!button)return;
    // If the arrow is custom drawn, replace the visual of the known back
    // control rather than requiring an UIImageView. Never modify its frame.
    CGRect ar=arrow?inBar(arrow,bar):CGRectMake(0,0,12,20);
    CGFloat h=base.size.height,ah=MIN(22,MAX(15,ar.size.height)),aw=MIN(18,MAX(11,ar.size.width));
    UIFont *font=[UIFont systemFontOfSize:12 weight:UIFontWeightSemibold];CGFloat bh=17,bw=MAX(bh,ceil([count sizeWithAttributes:@{NSFontAttributeName:font}].width)+7),gap=5,pad=8;
    CGFloat w=MAX(base.size.width,aw+gap+bw+pad*2),x=CGRectGetMinX(base),y=CGRectGetMidY(base);
    UIView *existingTitle=objc_getAssociatedObject(bar,&GlassKey);
    CGFloat right=CGRectGetMidX(bar.bounds)-12;
    if(existingTitle.superview==bar)right=MIN(right,CGRectGetMinX(existingTitle.frame)-4);
    else if(title){CGRect tr=inBar(title,bar);if(goodRect(tr)&&CGRectGetMinX(tr)>x+base.size.width)right=MIN(right,CGRectGetMinX(tr)-3);}
    if(x+w>right){pad=4;gap=3;w=MAX(base.size.width,aw+gap+bw+2*pad);}
    if(x<CGRectGetMinX(bar.bounds)-1||x+w>right)return;
    CGRect f=CGRectMake(x,y-h/2,w,h);
    if(!state){state=[WCGUnreadState new];state.sources=[NSMutableArray array];state.glass=newSharedGlass(BadgeTag,f,h/2);if(!state.glass)return;
        state.display=[UILabel new];state.display.textAlignment=NSTextAlignmentCenter;state.display.font=font;state.display.clipsToBounds=YES;state.display.backgroundColor=UIColor.labelColor;state.display.textColor=UIColor.systemBackgroundColor;state.display.layer.cornerRadius=bh/2;state.display.userInteractionEnabled=NO;
        state.arrow=[UIImageView new];state.arrow.contentMode=UIViewContentModeScaleAspectFit;state.arrow.userInteractionEnabled=NO;[state.glass.contentView addSubview:state.arrow];[state.glass.contentView addSubview:state.display];
        objc_setAssociatedObject(bar,&BadgeKey,state,OBJC_ASSOCIATION_RETAIN_NONATOMIC);[bar addSubview:state.glass];}
    state.label=label;state.sourceView=source;state.missingSince=0;
    UIImage *image=[arrow isKindOfClass:UIImageView.class]?((UIImageView *)arrow).image:nil;
    state.arrow.image=image?:[UIImage systemImageNamed:@"chevron.left" withConfiguration:[UIImageSymbolConfiguration configurationWithPointSize:20 weight:UIImageSymbolWeightMedium]];
    state.arrow.tintColor=arrow.tintColor?:UIColor.labelColor;
    if(![state.display.text isEqualToString:count])state.display.text=count;
    if(!CGRectEqualToRect(state.glass.frame,f))state.glass.frame=f;
    if(fabs(state.glass.appliedRadius-h/2)>.25)applyRadiusConfig(state.glass,h/2);
    CGFloat gx=(w-aw-gap-bw)/2;
    state.arrow.frame=CGRectMake(gx,(h-ah)/2,aw,ah);state.display.frame=CGRectMake(gx+aw+gap,(h-bh)/2,bw,bh);
    NSMutableArray *desired=[NSMutableArray arrayWithObject:source];
    if(plate)[desired addObject:plate];
    if(arrow)[desired addObject:arrow];else if(button)[desired addObject:button];
    // Cover other instances of the same badge, including a BadgeView wrapper.
    for(UIView *v in views){if(v==source||isWithin(v,title)||isWithin(title,v))continue;NSString *t=badgeViewText(v);CGRect r=inBar(v,bar);if([t isEqualToString:count]&&goodRect(r)&&r.size.width<65&&r.size.height<42&&CGRectIntersectsRect(CGRectInset(base,-24,-25),r)){UIView *other=[v isKindOfClass:UILabel.class]?badgeSource((UILabel *)v,bar):v;if(![desired containsObject:other])[desired addObject:other];}}
    reconcileSources(state.sources,desired);
    keepAboveOriginal(bar,state.glass);
    // Use a real button to cover the complete expanded capsule. This only
    // applies to the ordinary private/group chat back navigation.
    if(!state.hitButton){state.hitButton=[UIButton buttonWithType:UIButtonTypeCustom];state.hitButton.tag=BadgeTag;state.hitButton.backgroundColor=UIColor.clearColor;state.hitButton.accessibilityLabel=@"返回";__weak UINavigationBar *weakBar=bar;
        [state.hitButton addAction:[UIAction actionWithHandler:^(__unused UIAction *action){UINavigationBar *b=weakBar;id d=b.delegate;UINavigationController *n=[d isKindOfClass:UINavigationController.class]?d:nil;if(!n){for(UIResponder *r=b.nextResponder;r;r=r.nextResponder){if([r isKindOfClass:UINavigationController.class]){n=(id)r;break;}if([r isKindOfClass:UIViewController.class]&&((UIViewController *)r).navigationController.navigationBar==b){n=((UIViewController *)r).navigationController;break;}}}if(isChat(n.topViewController)&&n.viewControllers.count>1)[n popViewControllerAnimated:YES];}] forControlEvents:UIControlEventTouchUpInside];[bar addSubview:state.hitButton];}
    state.hitButton.frame=f;state.hitButton.accessibilityValue=count;if(bar.subviews.lastObject!=state.hitButton)[bar bringSubviewToFront:state.hitButton];
#if WCG_DEBUG
    NSLog(@"[WCDChatGlassFix] back source=%@ plate=%@ button=%@",NSStringFromClass(source.class),NSStringFromClass(plate.class),NSStringFromClass(button.class));
#endif
}

static BOOL pinnedName(UIView *v){return named(v,@"Pinned")||named(v,@"PinMessage")||named(v,@"TopMsg")||named(v,@"TopMessage")||named(v,@"MsgTop")||named(v,@"StickMsg")||named(v,@"StickMessage")||named(v,@"ChatNotice")||named(v,@"GroupNotice")||named(v,@"MessageNotice");}
static BOOL inListCell(UIView *v,UIView *root){for(UIView *a=v;a&&a!=root;a=a.superview)if([a isKindOfClass:UITableViewCell.class]||[a isKindOfClass:UICollectionViewCell.class]||named(a,@"MessageCell")||named(a,@"MsgCell"))return YES;return NO;}
static BOOL insideScroll(UIView *v,UIView *root){for(UIView *a=v.superview;a&&a!=root;a=a.superview)if([a isKindOfClass:UIScrollView.class])return YES;return NO;}
static CGFloat rectArea(CGRect r){return MAX(0,r.size.width)*MAX(0,r.size.height);} 
static CGFloat overlapRatio(CGRect a,CGRect b){CGRect i=CGRectIntersection(a,b);CGFloat ia=rectArea(i),ma=MIN(rectArea(a),rectArea(b));return ma>0?ia/ma:0;}
static NSDictionary *captureLayerStyle(UIView *v){return @{@"bw":@(v.layer.borderWidth),@"bc":v.layer.borderColor?(__bridge id)v.layer.borderColor:NSNull.null,@"so":@(v.layer.shadowOpacity),@"sr":@(v.layer.shadowRadius),@"sx":@(v.layer.shadowOffset.width),@"sy":@(v.layer.shadowOffset.height)};}
static void restoreLayerStyle(UIView *v,NSDictionary *style){if(!v||!style)return;v.layer.borderWidth=[style[@"bw"] doubleValue];id bc=style[@"bc"];v.layer.borderColor=(bc&&bc!=NSNull.null)?(__bridge CGColorRef)bc:nil;v.layer.shadowOpacity=[style[@"so"] floatValue];v.layer.shadowRadius=[style[@"sr"] doubleValue];v.layer.shadowOffset=CGSizeMake([style[@"sx"] doubleValue],[style[@"sy"] doubleValue]);}
static NSArray<UIView *> *findPinnedInRoot(UIViewController *chatVC,UIView *root){
    if(!root||!root.window||CGRectGetWidth(root.bounds)<200)return @[];
    NSMutableArray<UIView *> *views=[NSMutableArray array];collect(root,root,views,0);
    UINavigationBar *bar=chatVC.navigationController.navigationBar;
    CGFloat top=MAX(0,root.safeAreaInsets.top-6);if(bar.window==root.window){CGRect nr=[bar convertRect:bar.bounds toView:root];if(goodRect(nr))top=MAX(0,CGRectGetMaxY(nr)-8);} 
    CGFloat width=CGRectGetWidth(root.bounds),maxY=top+280;NSMutableArray<NSDictionary *> *candidates=[NSMutableArray array];
    for(UIView *v in views){if(v==root||isWithin(v,bar)||isWithin(bar,v)||v.tag==PinnedGlassTag||[v isKindOfClass:UIScrollView.class]||inListCell(v,root))continue;
        CGRect r=inRoot(v,root);if(!goodRect(r)||r.origin.y<top-7||r.origin.y>maxY||r.size.width<width*.72||r.size.width>width+2||r.size.height<26||r.size.height>150||r.origin.x<-1||CGRectGetMaxX(r)>width+1)continue;
        BOOL explicitName=pinnedName(v);for(UIView *a=v.superview;a&&a!=root;a=a.superview){if(pinnedName(a)){explicitName=YES;break;}if([a isKindOfClass:UIScrollView.class])break;}
        BOOL explicitText=labelsContainKeyword(v,@[@"置顶消息",@"置頂訊息",@"Pinned message"]);
        if(insideScroll(v,root)&&!explicitName&&!explicitText)continue;
        NSMutableArray *children=[NSMutableArray array];collect(v,v,children,0);BOOL text=NO,icon=NO,opaque=NO;NSUInteger labelCount=0;
        for(UIView *c in children){CGRect q=inRoot(c,v);if(!goodRect(q))continue;
            if([c isKindOfClass:UILabel.class]&&labelText((UILabel *)c).length){labelCount++;if(q.origin.x>=18&&q.size.width>=18)text=YES;}
            if(c!=v&&q.origin.x>=0&&q.origin.x<45&&q.size.width>=10&&q.size.width<=40&&q.size.height>=10&&q.size.height<=40&&([c isKindOfClass:UIImageView.class]||[c isKindOfClass:UIButton.class]||named(c,@"Icon")))icon=YES;
            if(q.size.width>=r.size.width*.82&&q.size.height>=r.size.height*.62&&((c.backgroundColor&&CGColorGetAlpha(c.backgroundColor.CGColor)>.10)||([c isKindOfClass:UIImageView.class]&&((UIImageView *)c).image)))opaque=YES;
        }
        BOOL installed=NO;for(UIView *child in v.subviews)if(child.tag==PinnedGlassTag){installed=YES;break;}
        BOOL shape=text&&icon&&(opaque||installed)&&labelCount<=8&&r.origin.y<top+140;
        if(!explicitName&&!explicitText&&!shape)continue;
        if(!text&&!explicitText&&!explicitName)continue;
        CGFloat score=(explicitName?100:0)+(explicitText?100:0)+(shape?65:0)+(icon?14:0)+(opaque?10:0)+(installed?30:0);
        score-=fabs(r.origin.y-top-5)*.6;
        score-=fabs(r.size.height-42)*1.25;
        if(r.size.height<=56)score+=18; else score-=MAX(0,r.size.height-56)*4.0;
        [candidates addObject:@{@"view":v,@"rect":[NSValue valueWithCGRect:r],@"score":@(score)}];
    }
    NSMutableArray<NSDictionary *> *filtered=[NSMutableArray array];
    for(NSDictionary *candidate in candidates){CGRect r=[candidate[@"rect"] CGRectValue];NSInteger childCount=0;for(NSDictionary *other in candidates){if(candidate==other)continue;CGRect or=[other[@"rect"] CGRectValue];if(CGRectContainsRect(CGRectInset(r,-1,-1),or)&&or.size.height<r.size.height*.78&&or.size.width>r.size.width*.74)childCount++;}if(!(childCount>=2&&r.size.height>90))[filtered addObject:candidate];}
    [filtered sortUsingComparator:^NSComparisonResult(NSDictionary *a,NSDictionary *b){CGFloat sa=[a[@"score"] doubleValue], sb=[b[@"score"] doubleValue];if(fabs(sa-sb)>.01)return sa>sb?NSOrderedAscending:NSOrderedDescending;CGRect ra=[a[@"rect"] CGRectValue],rb=[b[@"rect"] CGRectValue];if(fabs(ra.size.height-rb.size.height)>.5)return ra.size.height<rb.size.height?NSOrderedAscending:NSOrderedDescending;return ra.origin.y<rb.origin.y?NSOrderedAscending:NSOrderedDescending;}];
    NSMutableArray<NSDictionary *> *selected=[NSMutableArray array];
    for(NSDictionary *item in filtered){UIView *v=item[@"view"];CGRect r=[item[@"rect"] CGRectValue];BOOL skip=NO;for(NSDictionary *kept in selected){UIView *ov=kept[@"view"];CGRect or=[kept[@"rect"] CGRectValue];if(overlapRatio(r,or)>.55||isWithin(v,ov)||isWithin(ov,v)){skip=YES;break;}}if(!skip)[selected addObject:item];if(selected.count>=6)break;}
    [selected sortUsingComparator:^NSComparisonResult(NSDictionary *a,NSDictionary *b){CGFloat ay=[a[@"rect"] CGRectValue].origin.y, by=[b[@"rect"] CGRectValue].origin.y;return ay<by?NSOrderedAscending:ay>by?NSOrderedDescending:NSOrderedSame;}];
    NSMutableArray<UIView *> *result=[NSMutableArray array];for(NSDictionary *item in selected){UIView *v=item[@"view"];if(v&&![result containsObject:v])[result addObject:v];}
    return result;
}
static NSArray<UIView *> *findPinnedContainers(UIViewController *vc){
    NSMutableArray<UIView *> *result=[NSMutableArray array];
    for(UIView *v in findPinnedInRoot(vc,vc.view)) if(v&&![result containsObject:v]) [result addObject:v];
    UIView *root=vc.navigationController.view;
    if(root&&root!=vc.view) for(UIView *v in findPinnedInRoot(vc,root)) if(v&&![result containsObject:v]) [result addObject:v];
    return result;
}
static void clearPinnedGlass(UIView *container){
    if(!container)return;
    restoreSources(objc_getAssociatedObject(container,&PinnedSourcesKey));objc_setAssociatedObject(container,&PinnedSourcesKey,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    NSMapTable *colors=objc_getAssociatedObject(container,&PinnedBackgroundKey);for(UIView *v in colors){id color=[colors objectForKey:v];v.backgroundColor=color==NSNull.null?nil:color;}
    objc_setAssociatedObject(container,&PinnedBackgroundKey,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    NSMapTable *styles=objc_getAssociatedObject(container,&PinnedLayerStyleKey);for(UIView *v in styles){NSDictionary *style=[styles objectForKey:v];if([style isKindOfClass:NSDictionary.class])restoreLayerStyle(v,style);} 
    objc_setAssociatedObject(container,&PinnedLayerStyleKey,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    NSDictionary *cStyle=objc_getAssociatedObject(container,&PinnedContainerStyleKey);if([cStyle isKindOfClass:NSDictionary.class])restoreLayerStyle(container,cStyle);objc_setAssociatedObject(container,&PinnedContainerStyleKey,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    for(UIView *sub in [container.subviews copy])if(sub.tag==PinnedGlassTag)[sub removeFromSuperview];
}
static void updatePinnedGlass(UIViewController *vc){
    NSArray<UIView *> *current=findPinnedContainers(vc), *previous=objc_getAssociatedObject(vc,&PinnedKey);
    if(![previous isKindOfClass:NSArray.class]) previous=@[];
    for(UIView *old in previous) if(![current containsObject:old]) clearPinnedGlass(old);
    objc_setAssociatedObject(vc,&PinnedKey,current,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    for(UIView *container in current){
        if(!container.superview) continue;
        CGRect b=container.bounds;if(!goodRect(b))continue;CGFloat radius=MIN(b.size.width,b.size.height)/2;
        WCGGlassSurface *glass=nil;for(UIView *sub in container.subviews)if(sub.tag==PinnedGlassTag&&[sub isKindOfClass:WCGGlassSurface.class]){glass=(id)sub;break;}
        if(!glass){glass=newGlass(PinnedGlassTag,b,radius);if(!glass)glass=newSharedGlass(PinnedGlassTag,b,radius);if(!glass)continue;glass.autoresizingMask=UIViewAutoresizingFlexibleWidth|UIViewAutoresizingFlexibleHeight;[container insertSubview:glass atIndex:0];}
        if(!CGRectEqualToRect(glass.frame,b))glass.frame=b;if(fabs(glass.appliedRadius-radius)>.25)applyRadiusConfig(glass,radius);
        NSMapTable *colors=objc_getAssociatedObject(container,&PinnedBackgroundKey);if(!colors){colors=[NSMapTable weakToStrongObjectsMapTable];objc_setAssociatedObject(container,&PinnedBackgroundKey,colors,OBJC_ASSOCIATION_RETAIN_NONATOMIC);} 
        NSMapTable *styles=objc_getAssociatedObject(container,&PinnedLayerStyleKey);if(!styles){styles=[NSMapTable weakToStrongObjectsMapTable];objc_setAssociatedObject(container,&PinnedLayerStyleKey,styles,OBJC_ASSOCIATION_RETAIN_NONATOMIC);} 
        NSMutableArray *sources=objc_getAssociatedObject(container,&PinnedSourcesKey);if(!sources){sources=[NSMutableArray array];objc_setAssociatedObject(container,&PinnedSourcesKey,sources,OBJC_ASSOCIATION_RETAIN_NONATOMIC);} 
        if(!objc_getAssociatedObject(container,&PinnedContainerStyleKey)) objc_setAssociatedObject(container,&PinnedContainerStyleKey,captureLayerStyle(container),OBJC_ASSOCIATION_RETAIN_NONATOMIC);
        if(container.backgroundColor&&CGColorGetAlpha(container.backgroundColor.CGColor)>.02){if(![colors objectForKey:container])[colors setObject:container.backgroundColor forKey:container];container.backgroundColor=UIColor.clearColor;}
        container.opaque=NO; container.clipsToBounds=NO; container.layer.borderWidth=0; container.layer.borderColor=nil; container.layer.shadowOpacity=0; container.layer.shadowRadius=0; container.layer.shadowOffset=CGSizeZero;
        NSMutableArray *views=[NSMutableArray array];collect(container,container,views,0);NSMutableArray *desired=[NSMutableArray array];
        for(UIView *v in views){if(v==glass||isWithin(v,glass)||[v isKindOfClass:UILabel.class])continue;CGRect r=inRoot(v,container);if(!goodRect(r)||r.size.width<b.size.width*.70||r.size.height<b.size.height*.52)continue;
            BOOL widePanel = r.size.width>=b.size.width*.74 && r.size.height>=b.size.height*.54;
            if(widePanel && v.backgroundColor && CGColorGetAlpha(v.backgroundColor.CGColor)>.02){if(![colors objectForKey:v])[colors setObject:v.backgroundColor forKey:v];v.backgroundColor=UIColor.clearColor;}
            if(widePanel && (v.layer.borderWidth>0.01 || v.layer.shadowOpacity>0.001 || v.layer.shadowRadius>0.01 || v.layer.borderColor)){if(![styles objectForKey:v])[styles setObject:captureLayerStyle(v) forKey:v];v.layer.borderWidth=0;v.layer.borderColor=nil;v.layer.shadowOpacity=0;v.layer.shadowRadius=0;v.layer.shadowOffset=CGSizeZero;}
            if(v!=container&&((([v isKindOfClass:UIImageView.class]&&v.subviews.count==0&&!v.userInteractionEnabled))||originalGlass(v))){BOOL foreground=NO;NSMutableArray *subs=[NSMutableArray array];collect(v,v,subs,0);for(UIView *sub in subs)if(sub!=v&&([sub isKindOfClass:UILabel.class]||[sub isKindOfClass:UIControl.class])){foreground=YES;break;}if(!foreground)[desired addObject:v];}
        }
        reconcileSources(sources,desired);if(container.subviews.firstObject!=glass)[container sendSubviewToBack:glass];
    }
#if WCG_DEBUG
    NSLog(@"[WCDChatGlassFix] pin count=%lu",(unsigned long)current.count);
#endif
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
    UIView *glass=objc_getAssociatedObject(vc,&MainRootGlassKey);[glass removeFromSuperview];restoreSources(objc_getAssociatedObject(vc,&RootSourcesKey));objc_setAssociatedObject(vc,&RootSourcesKey,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);objc_setAssociatedObject(vc,&MainRootGlassKey,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
}
static void updateMainRootGlass(UIViewController *vc) {
    if(!isMainPage(vc)){clearMainRootGlass(vc);return;}
    if(!vc.isViewLoaded||!vc.view.window||busy)return;
    UINavigationBar *bar=vc.navigationController.navigationBar;
    if(bar&&objc_getAssociatedObject(bar,&GlassKey)){clearMainRootGlass(vc);return;}
    UIView *root=vc.view;NSMutableArray *views=[NSMutableArray array];collect(root,root,views,0);
    CGFloat x=CGRectGetMidX(root.bounds),y=root.safeAreaInsets.top+22+referenceOffset;
    if(bar.window&&bar.window==root.window){NSMutableArray *bv=[NSMutableArray array];collect(bar,bar,bv,0);CGPoint center=[bar convertPoint:CGPointMake(CGRectGetMidX(bar.bounds),rowCenter(bar,bv,YES)) toView:root];if(center.y>=15&&center.y<=root.safeAreaInsets.top+60)y=center.y;}
    UILabel *l=mainTitleLabel(vc,root,views,y);if(!l){clearMainRootGlass(vc);return;}
    CGFloat limit=CGRectGetWidth(root.bounds)*.64;
    busy=YES;[CATransaction begin];[CATransaction setDisableActions:YES];
    @try{[UIView performWithoutAnimation:^{if(!renderTitle(root,vc,&MainRootGlassKey,&RootSourcesKey,@[l],x,y,limit,YES))clearMainRootGlass(vc);}];}@finally{[CATransaction commit];busy=NO;}
}
static void apply(UINavigationBar *bar,UIViewController *vc) {
    if(!bar||busy||!NSThread.isMainThread)return;
    BOOL chat=isChat(vc),main=isMainPage(vc);
    if(!chat&&!main){removeGlass(bar);restoreBadge(bar);if(vc)clearMainRootGlass(vc);objc_setAssociatedObject(bar,&TitleOwnerKey,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);return;}
    if(bar.topItem!=vc.navigationItem)return;
    if(bar.hidden||!bar.window||CGRectGetWidth(bar.bounds)<200)return;
    busy=YES;[CATransaction begin];[CATransaction setDisableActions:YES];
    @try{[UIView performWithoutAnimation:^{
        if(objc_getAssociatedObject(bar,&TitleOwnerKey)!=vc.navigationItem){removeGlass(bar);restoreBadge(bar);objc_setAssociatedObject(bar,&TitleOwnerKey,vc.navigationItem,OBJC_ASSOCIATION_RETAIN_NONATOMIC);}
        NSMutableArray *views=[NSMutableArray array];collect(bar,bar,views,0);UIView *title=findTitle(bar,views);
        if(!chat)restoreBadge(bar);
        updateGlass(bar,vc,title,views);
        if(chat){fixBadge(bar,title,views);updatePinnedGlass(vc);}if(main&&objc_getAssociatedObject(bar,&GlassKey))clearMainRootGlass(vc);
    }];}@finally{[CATransaction commit];busy=NO;}
}
static void barLayout(UINavigationBar *self, SEL cmd) {
    originalBarLayout(self,cmd);
    UINavigationController *nav=navForBar(self);
    if (nav) apply(self,nav.topViewController);
}
static void chatLayout(UIViewController *self, SEL cmd) {
    originalChatLayout(self,cmd);
    UINavigationController *nav=self.navigationController;
    if (nav.topViewController==self) {apply(nav.navigationBar,self);if(!busy&&self.isViewLoaded&&self.view.window){busy=YES;[CATransaction begin];[CATransaction setDisableActions:YES];@try{[UIView performWithoutAnimation:^{updatePinnedGlass(self);}];}@finally{[CATransaction commit];busy=NO;}}}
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
    if (!isMainPage(self)) {clearMainRootGlass(self);if(mainPageKind(self)==4&&self.navigationController.topViewController==self)apply(self.navigationController.navigationBar,self);return;}
    UINavigationController *nav=self.navigationController;
    if (nav.topViewController==self) apply(nav.navigationBar,self);
    updateMainRootGlass(self);
}
static void chatWillAppear(UIViewController *self,SEL cmd,BOOL animated) {
    originalWillAppear(self,cmd,animated);
    UINavigationController *nav=self.navigationController;
    if(nav.topViewController==self){apply(nav.navigationBar,self);[nav.navigationBar setNeedsLayout];}
}
static void installSpecialHooks(void) {
    if(!originalOpacity){Method m=class_getInstanceMethod(CALayer.class,@selector(setOpacity:));if(m){originalOpacity=(void (*)(CALayer *,SEL,float))method_getImplementation(m);method_setImplementation(m,(IMP)layerOpacity);}}
    if(!originalAnimation){Method m=class_getInstanceMethod(CALayer.class,@selector(addAnimation:forKey:));if(m){originalAnimation=(void (*)(CALayer *,SEL,CAAnimation *,NSString *))method_getImplementation(m);method_setImplementation(m,(IMP)layerAnimation);}}
    Class chat=NSClassFromString(@"BaseMsgContentViewController");SEL sel=@selector(viewWillAppear:);
    if(chat&&!originalWillAppear){Method m=class_getInstanceMethod(chat,sel);if(m&&method_getNumberOfArguments(m)==3){originalWillAppear=(void (*)(UIViewController *,SEL,BOOL))method_getImplementation(m);if(!class_addMethod(chat,sel,(IMP)chatWillAppear,method_getTypeEncoding(m)))method_setImplementation(m,(IMP)chatWillAppear);}}
}
static void setup(void) {
    installSpecialHooks();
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
