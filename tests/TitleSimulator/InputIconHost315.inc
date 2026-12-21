// Standalone UIKit fixture. The paired artwork API is simulated, not bundled.
static NSHashTable *chats176;
#import "WCDInputIcons315.inc"

@interface MMInputToolView : UIView
@property(nonatomic,weak) UIView *slotGlassContainerView;
@end
@implementation MMInputToolView @end
@interface InputToolContainerView : UIView @end
@implementation InputToolContainerView @end
@interface InputToolViewBar : UIView @end
@implementation InputToolViewBar @end
@interface WCGlassEffectTransitionView : UIView @end
@implementation WCGlassEffectTransitionView @end
@interface MMUIButton : UIButton @end
@implementation MMUIButton @end

static char paired315;
@interface UIImage (Fixture315)
- (BOOL)isDynamicImage;
@end
@implementation UIImage (Fixture315)
- (BOOL)isDynamicImage {return objc_getAssociatedObject(self,&paired315)!=nil;}
@end

@interface FixtureIcon315 : UIImageView
@property(nonatomic) BOOL forceUpdateOnTraitChange;
@property(nonatomic) NSInteger assignments315;
@property(nonatomic) UIUserInterfaceStyle selected315;
@end
@implementation FixtureIcon315
- (void)setImage:(UIImage *)image {
    [super setImage:image];
    self.assignments315++;
    self.selected315=UITraitCollection.currentTraitCollection.userInterfaceStyle;
}
@end
@interface BadSignature315 : NSObject
- (double)isDynamicImage;
@end
@implementation BadSignature315
- (double)isDynamicImage {return 1.;}
@end

static FixtureIcon315 *addIcon315(UIView *parent,CGFloat x,BOOL dynamic){
    MMUIButton *button=[[MMUIButton alloc] initWithFrame:CGRectMake(x,12,48,48)];
    [parent addSubview:button];
    FixtureIcon315 *glyph=[[FixtureIcon315 alloc] initWithFrame:CGRectMake(10,10,28,28)];
    [button addSubview:glyph];
    UIGraphicsImageRenderer *r=[[UIGraphicsImageRenderer alloc] initWithSize:glyph.bounds.size];
    UIImage *image=[r imageWithActions:^(UIGraphicsImageRendererContext *c){
        [UIColor.labelColor setFill];[c fillRect:CGRectMake(12,3,4,22)];[c fillRect:CGRectMake(3,12,22,4)];
    }];
    if(dynamic)objc_setAssociatedObject(image,&paired315,@YES,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    glyph.image=image;
    glyph.assignments315=0;
    glyph.selected315=UIUserInterfaceStyleUnspecified;
    return glyph;
}

static BOOL fixtureInput315(void){
    return [NSProcessInfo.processInfo.arguments containsObject:@"-Input315"];
}
static void installInputFixture315(UIWindow *w){
    BaseMsgContentViewController *chat=[BaseMsgContentViewController new];
    w.rootViewController=chat;
    [w makeKeyAndVisible];
    w.overrideUserInterfaceStyle=UIUserInterfaceStyleLight;
    chats176=[NSHashTable weakObjectsHashTable];[chats176 addObject:chat];
    UIView *root=chat.view;root.backgroundColor=UIColor.systemBackgroundColor;
    MMInputToolView *tool=[[MMInputToolView alloc] initWithFrame:root.bounds];[root addSubview:tool];
    UIView *container=[[InputToolContainerView alloc] initWithFrame:tool.bounds];[tool addSubview:container];
    UIView *bar=[[InputToolViewBar alloc] initWithFrame:CGRectMake(0,400,root.bounds.size.width,80)];
    [container addSubview:bar];
    UIView *slot=[[WCGlassEffectTransitionView alloc] initWithFrame:bar.bounds];[bar addSubview:slot];
    tool.slotGlassContainerView=slot;
    UIView *host=slot;
    for(int n=0;n<9;n++){
        UIView *next=n==3?[[UIControl alloc] initWithFrame:slot.bounds]:[[UIView alloc] initWithFrame:slot.bounds];[host addSubview:next];host=next;
    }
    FixtureIcon315 *voice=addIcon315(host,12,YES),*emoji=addIcon315(host,180,YES),*plus=addIcon315(host,239,YES);
    emoji.forceUpdateOnTraitChange=YES;
    UIButton *button=(UIButton *)plus.superview;
    button.menu=[UIMenu menuWithChildren:@[[UIAction actionWithTitle:@"Item" image:nil identifier:nil handler:^(__unused UIAction *a){}]]];
    button.showsMenuAsPrimaryAction=YES;
    UIMenu *menu=button.menu;
    FixtureIcon315 *plain=addIcon315(host,85,NO),*outside=addIcon315(bar,140,YES),*hidden=addIcon315(host,40,YES);
    hidden.superview.hidden=YES;
    UILabel *status=[[UILabel alloc] initWithFrame:CGRectMake(12,115,root.bounds.size.width-24,260)];
    status.numberOfLines=0;
    status.accessibilityIdentifier=@"inputReady";status.text=@"Ready";[root addSubview:status];
    // Observe the real test app's background/activation once. Then exercise
    // overlap and replacement deterministically before reporting the result.
    __block BOOL wentBack=NO,done=NO;
    NSNotificationCenter *nc=NSNotificationCenter.defaultCenter;
    [nc addObserverForName:UIApplicationWillResignActiveNotification object:nil queue:nil usingBlock:^(__unused NSNotification *n){
        if(done)return;
        wentBack=YES;inputIconPause315(nil);
    }];
    [nc addObserverForName:UIApplicationWillEnterForegroundNotification object:nil queue:nil usingBlock:^(__unused NSNotification *n){
        if(!done)inputIconForeground315(w.windowScene,NO);
    }];
    [nc addObserverForName:UIApplicationDidBecomeActiveNotification object:nil queue:nil usingBlock:^(__unused NSNotification *n){
        if(!wentBack||done)return;
        done=YES;
        inputIconForeground315(nil,YES);
        inputIconForeground315(w.windowScene,YES);
        dispatch_async(dispatch_get_main_queue(),^{
            BOOL light=iconActive315==1&&voice.selected315==UIUserInterfaceStyleLight&&
                emoji.selected315==voice.selected315&&plus.selected315==voice.selected315&&
                voice.assignments315==1+iconEarly315&&voice.forceUpdateOnTraitChange&&iconForced315==2;
            emoji.superview.overrideUserInterfaceStyle=UIUserInterfaceStyleLight;
            w.overrideUserInterfaceStyle=UIUserInterfaceStyleDark;
            [root layoutIfNeeded];
            voice.selected315=UIUserInterfaceStyleLight;
            int observed=(int)voice.traitCollection.userInterfaceStyle;
            int requested=(int)w.overrideUserInterfaceStyle;
            int derived=(int)iconTraits315(voice).userInterfaceStyle;
            unsigned early=iconEarly315;
            inputIconPause315(nil);
            inputIconForeground315(nil,NO);
            inputIconForeground315(w.windowScene,NO);
            BOOL dark=voice.selected315==UIUserInterfaceStyleDark&&iconEarly315==early+1;
            int selected=(int)voice.selected315;
            BOOL local=emoji.selected315==UIUserInterfaceStyleLight&&
                voice.overrideUserInterfaceStyle==UIUserInterfaceStyleUnspecified;
            inputIconForeground315(nil,YES);
            // Obsolete the queued operation, replace the host and activate twice.
            inputIconPause315(nil);
            [slot removeFromSuperview];
            UIView *alternate=[[UIView alloc] initWithFrame:bar.bounds];[bar addSubview:alternate];
            tool.slotGlassContainerView=alternate;
            FixtureIcon315 *fresh=addIcon315(alternate,11,YES);
            FixtureIcon315 *pressed=addIcon315(alternate,200,YES);
            ((UIButton *)pressed.superview).highlighted=YES;
            inputIconForeground315(nil,YES);inputIconForeground315(nil,YES);
            dispatch_async(dispatch_get_main_queue(),^{
                BOOL replaced=fresh.assignments315==1&&fresh.selected315==UIUserInterfaceStyleDark&&
                    iconActive315==2&&iconForced315==3;
                BOOL invalid=NO;
                BOOL guard=!iconBool315([BadSignature315 new],NSSelectorFromString(@"isDynamicImage"),&invalid)&&
                    !plain.assignments315&&!outside.assignments315&&!hidden.assignments315&&!pressed.assignments315&&
                    button.menu==menu&&button.showsMenuAsPrimaryAction;
                inputIconPause315(nil);inputIconForeground315(nil,YES);
                fixtureEnabled307=NO;inputIconSettings315();
                dispatch_async(dispatch_get_main_queue(),^{
                    BOOL restore=!fresh.forceUpdateOnTraitChange&&!voice.forceUpdateOnTraitChange&&
                        !plus.forceUpdateOnTraitChange&&emoji.forceUpdateOnTraitChange&&
                        fresh.assignments315==1&&iconRestored315==3;
                    NSMutableString *report=[NSMutableString stringWithFormat:@"light=%d dark=%d replaced=%d guard=%d restore=%d local=%d observed=%d requested=%d derived=%d selected=%d ",
                        light,dark,replaced,guard,restore,local,observed,requested,derived,selected];
                    inputIconReport315(report);
                    status.text=report;status.accessibilityIdentifier=@"inputStats";
                });
            });
        });
    }];
}
