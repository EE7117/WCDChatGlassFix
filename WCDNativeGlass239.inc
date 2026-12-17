// The timeline and WCListViewController use UIKit bars. Keep the original
// UIBarButtonItems, custom views, highlight tracking and gesture ownership.
// UIKit owns the artwork and material together, including mid-drag changes.
#import "WCDNativeGlass239.h"
static char NativeBarKey239;
@interface WCDNativeBar239 : NSObject
@property(nonatomic,weak) UIViewController *page;
@property(nonatomic,weak) UINavigationBar *bar;
@property(nonatomic,strong) NSMapTable<UIBarButtonItem *,NSNumber *> *changes;
@end
@implementation WCDNativeBar239
@end

static BOOL sharingAPI239(UIBarButtonItem *item){
    Method get=class_getInstanceMethod(item.class,NSSelectorFromString(@"sharesBackground"));
    Method set=class_getInstanceMethod(item.class,NSSelectorFromString(@"setSharesBackground:"));
    if(!get||!set||method_getNumberOfArguments(get)!=2||method_getNumberOfArguments(set)!=3||
       !wcgArg(set,2,"Bc"))return NO;
    char g[16]={0},s[16]={0};
    method_getReturnType(get,g,sizeof(g));method_getReturnType(set,s,sizeof(s));
    return (!strcmp(g,"B")||!strcmp(g,"c"))&&!strcmp(s,"v");
}
static void nativeApply239(WCDNativeBar239 *state,UIBarButtonItem *item,unsigned requested){
    unsigned held=[[state.changes objectForKey:item] unsignedIntValue];
    if(!(held|requested))return;
    BOOL hideAPI=emptyBackgroundAPI513(item);
    BOOL shareAPI=((held|requested)&WCDSeparate239)&&sharingAPI239(item);
    unsigned current=(hideAPI&&emptyBackgroundGet513(item))?WCDHidden239:0;
    if(shareAPI&&!((BOOL(*)(id,SEL))objc_msgSend)(item,NSSelectorFromString(@"sharesBackground")))
        current|=WCDSeparate239;
    WCDChanges239 plan=wcdChanges239(held,current,requested);
    if(plan.show&&!held&&addressBookKind558(state.page)==WCGMomentsFriend628){
        UIView *host=item.customView;
        WCDGlobalBacking544 proof=globalBacking544(host,state.bar,tracePlate(host,state.bar));
        if(proof.native||proof.foreign||proof.legacy||proof.other||proof.exhausted)return;
    }
    if(plan.held!=held&&plan.held)[state.changes setObject:@(plan.held) forKey:item];
    if(shareAPI&&((plan.show|plan.restore)&WCDSeparate239))
        ((void(*)(id,SEL,BOOL))objc_msgSend)(item,NSSelectorFromString(@"setSharesBackground:"),
                                           (plan.show&WCDSeparate239)!=0);
    if(hideAPI&&((plan.show|plan.restore)&WCDHidden239))
        emptyBackgroundSet513(item,(plan.restore&WCDHidden239)!=0);
    if(!plan.held&&held)[state.changes removeObjectForKey:item];
}
static void nativeClear239(WCDNativeBar239 *state){
    if(!state)return;
    BOOL busy=momentsNavBusy622;momentsNavBusy622=YES;
    @try{
        if(objc_getAssociatedObject(state.bar,&NativeBarKey239)==state)
            objc_setAssociatedObject(state.bar,&NativeBarKey239,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
        if(objc_getAssociatedObject(state.page,&NativeBarKey239)==state)
            objc_setAssociatedObject(state.page,&NativeBarKey239,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
        for(UIBarButtonItem *item in state.changes.keyEnumerator.allObjects){
            @try{nativeApply239(state,item,0);}
            @catch(__unused NSException *e){}
        }
    }@finally{momentsNavBusy622=busy;}
}
// The album used a second overlay with copied icons for two MMBarButtons.
// Limit the shared-background request to those actual controls. Never cover
// a local material or a third-party surface with another background.
static unsigned nativeKind241(UIBarButtonItem *item,UINavigationBar *bar,Class mm,BOOL album){
    UIView *host=item.customView;
    if(!host||!mm)return WCDOther241;
    if(host.class!=mm)return host.class==UIButton.class?WCDButton241:WCDOther241;
    if(!album)return WCDMM241;
    if(!bar.window||host.window!=bar.window||!isWithin(host,bar)||
       ![NSStringFromClass(globalForeground544(host).class) isEqualToString:@"MMBarButton"])return WCDOther241;
    return WCDMM241;
}
static void nativeTimeline239(UIViewController *page,UINavigationBar *bar){
    WCDNativeBar239 *state=objc_getAssociatedObject(page,&NativeBarKey239);
    if(state&&state.bar!=bar){nativeClear239(state);state=nil;}
    momentsNavBusy622=YES;
    @try{
        NSArray<UIBarButtonItem *> *left=globalSideItems544(bar,NO),*right=globalSideItems544(bar,YES);
        Class mm=NSClassFromString(@"MMBarItemCustomView");
        BOOL album=addressBookKind558(page)==WCGMomentsFriend628;
        BOOL back=left.count==1&&nativeKind241(left.firstObject,bar,mm,album)==WCDMM241;
        BOOL pair=right.count==2&&right.firstObject!=right.lastObject&&
            right.firstObject.customView!=right.lastObject.customView&&
            wcdPair241(album,nativeKind241(right.firstObject,bar,mm,album),
                       nativeKind241(right.lastObject,bar,mm,album));
        if(!back&&!pair){nativeClear239(state);return;}
        if(!state){
            state=[WCDNativeBar239 new];state.bar=bar;state.page=page;
            state.changes=[NSMapTable mapTableWithKeyOptions:NSPointerFunctionsWeakMemory|NSPointerFunctionsObjectPointerPersonality
                                               valueOptions:NSPointerFunctionsStrongMemory];
            objc_setAssociatedObject(page,&NativeBarKey239,state,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
            objc_setAssociatedObject(bar,&NativeBarKey239,state,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
        }
        for(UIBarButtonItem *old in state.changes.keyEnumerator.allObjects){
            if((back&&old==left.firstObject)||(pair&&(old==right.firstObject||old==right.lastObject)))continue;
            nativeApply239(state,old,0);
        }
        // Never key off animated dimensions, alpha, or the presentation frame.
        for(unsigned side=0;side<2;side++){
            if(!(side?pair:back))continue;
            for(UIBarButtonItem *item in (side?right:left)){
                UIView *host=item.customView;
                BOOL local=(!host.window||host.window==bar.window)&&(!host.window||isWithin(host,bar));
                unsigned request=wcdRequest239(local,item.buttonGroup.barButtonItems.count>1,
                                               emptyBackgroundAPI513(item),side&&sharingAPI239(item),side);
                // The shared owner still manages grouping. A staged item
                // already has exactly one restorer for its visibility.
                if(objc_getAssociatedObject(item,&GlobalNavBackgroundClaim546))request&=~WCDHidden239;
                nativeApply239(state,item,request);
            }
        }
    }@catch(__unused NSException *e){nativeClear239(state);}
    @finally{momentsNavBusy622=NO;}
}
