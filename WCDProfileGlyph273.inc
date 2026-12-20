// A refresh can replace both custom foregrounds after the push has ended.
// Keep UIKit in charge of the platters, navigation transitions and touches.
static unsigned long glyphChecks273,glyphPairs273,glyphBlur273;
static BOOL profileIdle273(WCDGlobalGlassBar544 *state,UIViewController *page){
    UINavigationBar *bar=state.bar;
    if(!profilePage525(page)||![objc_getAssociatedObject(page,&ProfileFirstLayoutKey268) isEqual:@2]||
       state.transitioning||visualFinishing||visualHoldForBar(bar)||visualGestureActive(state.nav)||
       !bar.window||bar.hidden||page.viewIfLoaded.window!=bar.window||state.nav.topViewController!=page||
       bar.topItem!=page.navigationItem||!sides176()||!On176(G_contacts_profile))return NO;
    NSArray<UIBarButtonItem *> *items=bar.topItem.rightBarButtonItems;
    if(items.count!=2||items.firstObject.customView==items.lastObject.customView)return NO;
    for(UIBarButtonItem *item in items){
        UIControl *control=declaredControl265(item.customView);
        if(!nativeShape264(item,control)||control.class!=NSClassFromString(@"MMBarButton")||
           !control.enabled||control.highlighted||control.tracking||control.selected)return NO;
    }
    return YES;
}

// No timers or layer-tree scans. Inspect the two short foreground paths
// only during reconciliation. Do not cross into the glass interaction layer.
@interface WCDGlyphMotion273 : NSObject
@property(nonatomic,strong) CALayer *layer;
@property(nonatomic,copy) NSString *key;
@property(nonatomic) double duration,begin;
@end
@implementation WCDGlyphMotion273
@end
static BOOL profileRange273(double from,double to,double duration,int blur,int additive){
    if(!isfinite(from)||!isfinite(to)||!(duration>=.08&&duration<=.55))return NO;
    if(additive&&!blur)return fabs(from+1)<.05&&fabs(to)<.01;
    return blur?(from>=2&&fabs(to)<.01):(fabs(from)<.05&&fabs(to-1)<.01);
}
static BOOL profileMotion273(CABasicAnimation *anim,BOOL blur){
    if(![anim isKindOfClass:CABasicAnimation.class]||anim.autoreverses||
       anim.repeatCount>0||anim.repeatDuration>0||anim.speed!=1||
       ![anim.fromValue isKindOfClass:NSNumber.class]||![anim.toValue isKindOfClass:NSNumber.class])return NO;
    double from=[anim.fromValue doubleValue],to=[anim.toValue doubleValue];
    if(!profileRange273(from,to,anim.duration,blur,anim.additive))return NO;
    if(blur)return [anim.keyPath hasPrefix:@"filters."]&&[anim.keyPath hasSuffix:@".inputRadius"]&&
        [anim.keyPath localizedCaseInsensitiveContainsString:@"blur"];
    return [anim.keyPath isEqualToString:@"opacity"];
}
static BOOL profilePaired273(double d1,double d2,double start1,double start2){
    return fabs(d1-d2)<.025&&fabs(start1-start2)<.034;
}
static void profileForeground273(WCDGlobalGlassBar544 *state,UIViewController *page){
    if(!profileIdle273(state,page)||visualBarLayout518)return;
    UINavigationItem *owner=page.navigationItem;
    NSArray<UIBarButtonItem *> *items=owner.rightBarButtonItems;
    if(profileFlags268(items)!=0)return;
    UIView *plate=nil;
    WCDGlyphMotion273 *fades[2]={nil,nil},*blurs[2]={nil,nil};
    for(unsigned i=0;i<2;i++){
        UIBarButtonItem *item=items[i];
        WCDGlobalGlassItem544 *entry=globalItem544(state,item);
        if(!profileOwner268(entry,item,owner)||entry.host!=item.customView||
           !profileNativeSlot262(page,state.bar,item,YES))return;
        UIView *next=tracePlate(item.customView,state.bar);
        if(!next||next==plate)return;
        plate=next;
        if(!i)glyphChecks273++;
        UIControl *control=declaredControl265(item.customView);
        UIView *icon=nil;
        if(control.subviews.count<=8)for(UIView *v in control.subviews){
            if(v.hidden||![v isKindOfClass:UIImageView.class])continue;
            if(icon){icon=nil;break;}
            icon=v;
        }
        CALayer *layer=(icon?:control).layer;
        for(unsigned depth=0;layer&&layer!=plate.layer&&depth<8;depth++,layer=layer.superlayer){
            if(layer.hidden||layer.opacity<.99)return;
            NSArray *names=layer.animationKeys;
            if(names.count>8)return;
            for(NSString *key in names){
                CABasicAnimation *a=(id)[layer animationForKey:key];
                BOOL blur=profileMotion273(a,YES);
                if(!blur&&!profileMotion273(a,NO))continue;
                if(blur?blurs[i]:fades[i])return;
                WCDGlyphMotion273 *m=[WCDGlyphMotion273 new];
                m.layer=layer;m.key=key;m.duration=a.duration;
                m.begin=a.beginTime?[layer convertTime:a.beginTime toLayer:nil]:0;
                if(blur)blurs[i]=m;else fades[i]=m;
            }
        }
        if(layer!=plate.layer||!fades[i].layer)return;
    }
    if(!profilePaired273(fades[0].duration,fades[1].duration,fades[0].begin,fades[1].begin))return;
    for(unsigned i=0;i<2;i++){
        [fades[i].layer removeAnimationForKey:fades[i].key];
        if(blurs[i].layer&&profilePaired273(fades[i].duration,blurs[i].duration,fades[i].begin,blurs[i].begin)){
            [blurs[i].layer removeAnimationForKey:blurs[i].key];
            glyphBlur273++;
        }
    }
    glyphPairs273++;
}
