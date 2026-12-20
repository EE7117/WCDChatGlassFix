// A refresh can replace both custom foregrounds after the push has ended.
// Keep UIKit in charge of the platters, navigation transitions and touches.
static unsigned long glyphChecks273,glyphPairs273,glyphBlur273;
static unsigned long glyphSettled274,glyphQueued274,glyphProbes274,glyphVerified274;
static unsigned long glyphReplaced274,glyphChanged274,glyphGaps274,glyphHolds274,glyphImplicit274;
static BOOL profileReady274(WCDGlobalGlassBar544 *state,UIViewController *page){
    // Some builds don't deliver the hooked viewDidAppear. An actual
    // coordinator completion plus the first layout also proves readiness.
    return [objc_getAssociatedObject(page,&ProfileFirstLayoutKey268) isEqual:@2]||
        (state.settledProfile274==page&&[objc_getAssociatedObject(page,&ProfileFirstLayoutKey268) isEqual:@1]);
}
static BOOL profileIdle273(WCDGlobalGlassBar544 *state,UIViewController *page){
    UINavigationBar *bar=state.bar;
    if(!profilePage525(page)||!profileReady274(state,page)||!topPage176(page)||
       page.presentedViewController||page.viewIfLoaded.hidden||state.nav.navigationBarHidden||
       UIApplication.sharedApplication.applicationState!=UIApplicationStateActive||
       NSProcessInfo.processInfo.lowPowerModeEnabled||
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
// on refresh. Do not cross into the glass interaction layer.
@interface WCDGlyphMotion273 : NSObject
@property(nonatomic,strong) CALayer *layer;
@property(nonatomic,copy) NSString *key;
@property(nonatomic) double duration,begin;
@property(nonatomic) unsigned depth,kind;
@property(nonatomic) BOOL implicit;
@end
@implementation WCDGlyphMotion273
@end
static BOOL profileRange273(double from,double to,double duration,int blur,int additive){
    if(!isfinite(from)||!isfinite(to)||!(duration>=.08&&duration<=.55))return NO;
    if(additive&&!blur)return fabs(from+1)<.05&&fabs(to)<.01;
    return blur?(from>=2&&fabs(to)<.01):(fabs(from)<.05&&fabs(to-1)<.01);
}
static BOOL profileMotion273(CABasicAnimation *anim,BOOL blur){
    if(![anim isKindOfClass:CABasicAnimation.class]||[anim isKindOfClass:CASpringAnimation.class]||
       ![anim.keyPath isKindOfClass:NSString.class]||anim.autoreverses||
       anim.repeatCount>0||anim.repeatDuration>0||anim.speed!=1||
       ![anim.fromValue isKindOfClass:NSNumber.class]||anim.byValue)return NO;
    // Missing toValue resolves to the visible model opacity checked below.
    // Never infer a filter endpoint, a relative value or a spring.
    BOOL implicit=!anim.toValue&&!blur&&!anim.additive&&[anim.keyPath isEqualToString:@"opacity"];
    if(!implicit&&![anim.toValue isKindOfClass:NSNumber.class])return NO;
    double from=[anim.fromValue doubleValue],to=implicit?1:[anim.toValue doubleValue];
    if(!profileRange273(from,to,anim.duration,blur,anim.additive))return NO;
    if(blur)return [anim.keyPath hasPrefix:@"filters."]&&[anim.keyPath hasSuffix:@".inputRadius"]&&
        [anim.keyPath localizedCaseInsensitiveContainsString:@"blur"];
    return [anim.keyPath isEqualToString:@"opacity"];
}
static BOOL profilePaired273(double d1,double d2,double start1,double start2){
    return fabs(d1-d2)<.025&&fabs(start1-start2)<.034;
}
#import "WCDProfileMotion275.inc"
// Keep only weak identity evidence, never a screenshot or a cached bitmap.
@interface WCDGlyphSample274 : NSObject
@property(nonatomic,weak) UIControl *control;
@property(nonatomic,weak) UIImageView *icon;
@property(nonatomic,weak) UIImage *image;
@property(nonatomic) BOOL hadContents;
@end
@implementation WCDGlyphSample274
@end
static char glyphSampleKey274;
static NSString *const glyphHoldKey274=@"WCD.profile274.contents";
static BOOL profileHold274(int same,int previouslyDrawn,int empty,int presented,int animated){
    return same&&previouslyDrawn&&empty&&presented&&!animated;
}
// The 273 trace also contains a two-frame blank with no gradual fade.
// Bridge only a proven loss of BOTH backing images on the same live buttons,
// and only while UIKit still declares the same images. All model values,
// highlighting, transforms and hit targets remain native.
static id profileSampleGlyph274(WCDGlobalGlassItem544 *entry,UIControl *control,UIImageView *icon){
    WCDGlyphSample274 *sample=objc_getAssociatedObject(entry,&glyphSampleKey274);
    BOOL button=[control isKindOfClass:UIButton.class];
    UIImage *image=button?((UIButton *)control).currentImage:icon.image;
    if(!sample){
        sample=[WCDGlyphSample274 new];
        objc_setAssociatedObject(entry,&glyphSampleKey274,sample,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    }else if(sample.control!=control||sample.icon!=icon)glyphReplaced274++;
    else if(sample.image!=image)glyphChanged274++;
    CALayer *layer=icon.layer;
    BOOL same=icon&&image&&sample.control==control&&sample.icon==icon&&sample.image==image;
    BOOL empty=icon&&!layer.contents;
    BOOL drawn=sample.hadContents;
    sample.control=control;sample.icon=icon;sample.image=image;
    sample.hadContents=layer.contents!=nil;
    if([layer animationForKey:glyphHoldKey274]){
        if(!same||!empty)[layer removeAnimationForKey:glyphHoldKey274];
        return nil;
    }
    if(!drawn||!same||!empty||!goodRect(icon.bounds))return nil;
    CALayer *visible=layer.presentationLayer;
    id previous=visible.contents;
    BOOL animated=icon.isAnimating||icon.highlighted||layer.animationKeys.count>0;
    return profileHold274(same,drawn,empty,previous&&visible.opacity>=.99&&!visible.hidden,animated)?previous:nil;
}
static void profileBridge274(UIImageView *a,UIImageView *b,id left,id right){
    if(!left||!right||!a||!b||a==b)return;
    @try{
        for(unsigned i=0;i<2;i++){
            CALayer *target=(i?b:a).layer;
            CAKeyframeAnimation *hold=[CAKeyframeAnimation animationWithKeyPath:@"contents"];
            id pixels=i?right:left;
            hold.values=@[pixels,pixels];
            hold.calculationMode=kCAAnimationDiscrete;
            hold.duration=.05;
            hold.removedOnCompletion=YES;
            [target addAnimation:hold forKey:glyphHoldKey274];
        }
        glyphHolds274++;
    }@catch(__unused NSException *e){
        [a.layer removeAnimationForKey:glyphHoldKey274];
        [b.layer removeAnimationForKey:glyphHoldKey274];
    }
}
static BOOL profileRenewal276(WCDGlobalGlassBar544 *state,UINavigationItem *owner){
    if(!owner||state.glyphOwner275!=owner||CACurrentMediaTime()>=state.glyphUntil275)return NO;
    NSArray<UIBarButtonItem *> *pair=owner.rightBarButtonItems;
    return pair.count==2&&state.glyphFirst276==pair.firstObject&&state.glyphSecond276==pair.lastObject;
}
#import "WCDProfileVisibility279.inc"
// Animation keys have no stable ordering. A local extra key on one side
// must not mask the matching pair on a different foreground ancestor.
static BOOL profileTwin276(unsigned kind,unsigned depth,double duration,double start,
                           unsigned otherKind,unsigned otherDepth,double otherDuration,double otherStart){
    return (kind&WCDAlpha275)&&kind==otherKind&&depth==otherDepth&&
        profilePaired273(duration,otherDuration,start,otherStart);
}
static BOOL profileMatch276(WCDGlyphMotion273 *a,WCDGlyphMotion273 *b){
    return a&&b&&profileTwin276(a.kind,a.depth,a.duration,a.begin,b.kind,b.depth,b.duration,b.begin);
}
static void profileInspect280(WCDGlobalGlassBar544 *state,UIViewController *page,BOOL boundary){
    if(!boundary)glyphProbes274++;
    if(!profileIdle273(state,page)||(!boundary&&visualBarLayout518)){profileRelease279(state);return;}
    UINavigationItem *owner=page.navigationItem;
    NSArray<UIBarButtonItem *> *items=owner.rightBarButtonItems;
    if(items.count!=2||profileFlags268(items)!=0){profileRelease279(state);return;}
    CALayer *dim[2]={nil,nil};
    BOOL presented[2]={NO,NO};
    unsigned depths[2]={0,0};
    BOOL multiple=NO;
    UIView *plate=nil;
    UIImageView *icons[2]={nil,nil};
    id previous[2]={nil,nil};
    WCDGlyphMotion273 *fades[2]={nil,nil},*blurs[2]={nil,nil};
    NSMutableArray<WCDGlyphMotion273 *> *extra[2]={nil,nil};
    for(unsigned i=0;i<2;i++){
        UIBarButtonItem *item=items[i];
        WCDGlobalGlassItem544 *entry=globalItem544(state,item);
        if(!profileOwner268(entry,item,owner)||entry.host!=item.customView||
           !profileNativeSlot262(page,state.bar,item,YES)){glyphBlocked275++;return;}
        UIView *next=tracePlate(item.customView,state.bar);
        if(!next||next==plate)return;
        plate=next;
        if(!i&&!boundary)glyphChecks273++;
        UIControl *control=declaredControl265(item.customView);
        UIView *icon=nil,*onlyImage=nil;
        unsigned imageCount=0;
        if(control.subviews.count<=8)for(UIView *v in control.subviews){
            if(![v isKindOfClass:UIImageView.class])continue;
            onlyImage=v;imageCount++;
            if(v.hidden)continue;
            if(icon){icon=nil;break;}
            icon=v;
        }
        // Preserve the ordinary visible-image path when UIKit keeps a
        // hidden alternate. Only a unique hidden icon proves a drop.
        if(!icon&&imageCount==1)icon=onlyImage;
        icons[i]=(UIImageView *)icon;
        CALayer *layer=(icon?:control).layer;
        for(unsigned depth=0;layer&&layer!=plate.layer&&depth<8;depth++,layer=layer.superlayer){
            // UIKit may restore the model in the same turn as the drop.
            // Only the verified foreground immediately inside its own
            // independent platter can provide presentation-only evidence.
            BOOL live=depth==6&&layer.superlayer==plate.layer&&icon&&!layer.hidden&&
                [NSStringFromClass([layer.delegate class]) isEqualToString:@"SwiftUI._UIInheritedView"]&&
                profileCarrier281(layer)==2;
            if(layer.hidden||layer.opacity<.99||live){
                if(dim[i])multiple=YES;
                presented[i]=live;
                dim[i]=layer;depths[i]=depth;
                continue;
            }
            if(boundary||dim[i])continue;
            NSArray *names=layer.animationKeys;
            if(names.count>16){glyphOverflow275++;return;}
            for(NSString *key in names){
                CAAnimation *a=[layer animationForKey:key];
                unsigned kind=profileMotion275(a);
                if(!kind)continue;
                WCDGlyphMotion273 *m=[WCDGlyphMotion273 new];
                m.layer=layer;m.key=key;m.duration=a.duration;m.depth=depth;m.kind=kind;
                m.implicit=[a isKindOfClass:CABasicAnimation.class]&&!((CABasicAnimation *)a).toValue;
                m.begin=a.beginTime?[layer convertTime:a.beginTime toLayer:nil]:0;
                if((kind&WCDAlpha275)&&!fades[i])fades[i]=m;
                else if(kind==WCDBlur275&&!blurs[i])blurs[i]=m;
                else{
                    if(!extra[i])extra[i]=[NSMutableArray array];
                    if(extra[i].count>=4){glyphOverflow275++;return;}
                    [extra[i] addObject:m];
                }
            }
        }
        if(layer!=plate.layer)return;
        if(boundary){
            // Only the observed 279 opacity drop directly inside each
            // independent platter. Never walk or remove animations here.
            if(!icon||!dim[i]||depths[i]!=6||dim[i].superlayer!=plate.layer||
               dim[i].hidden||(!presented[i]&&dim[i].opacity>.10)||
               ![NSStringFromClass([dim[i].delegate class]) isEqualToString:@"SwiftUI._UIInheritedView"])return;
        }else if(!dim[i])previous[i]=profileSampleGlyph274(entry,control,icons[i]);
    }
    if(dim[0]||dim[1]){
        if(!boundary)glyphDim275++;
        if(!multiple&&dim[0]&&dim[1]&&dim[0]!=dim[1]&&depths[0]==depths[1]&&presented[0]==presented[1]){
            unsigned long installed=glyphBridged279;
            profileKeepPair279(state,page,icons[0],icons[1],dim[0],dim[1],depths[0],presented[0]);
            if(boundary&&installed!=glyphBridged279)glyphEarly280++;
        }else{glyphUnmatched279++;profileRelease279(state);}
        return;
    }
    profileRecover280(state,icons[0],icons[1]);
    glyphVerified274++;
    if(icons[0]&&icons[1]&&!icons[0].layer.contents&&!icons[1].layer.contents)glyphGaps274++;
    if(!fades[0]&&!fades[1]&&!blurs[0]&&!blurs[1])
        profileBridge274(icons[0],icons[1],previous[0],previous[1]);
    // A pure paired blur-in can replace a fade when the model is already
    // opaque. Limit that case to a confirmed repeat on the same page.
    BOOL renewal=profileRenewal276(state,owner);
    if(!fades[0].layer||!fades[1].layer){
        if(renewal&&!fades[0]&&!fades[1]&&blurs[0]&&blurs[1]&&blurs[0].depth==blurs[1].depth&&
           profilePaired273(blurs[0].duration,blurs[1].duration,blurs[0].begin,blurs[1].begin)){
            for(unsigned i=0;i<2;i++)[blurs[i].layer removeAnimationForKey:blurs[i].key];
            glyphBlurPairs275++;
        }
        return;
    }
    if(renewal&&!profileMatch276(fades[0],fades[1])){
        // Include the original candidates in the exchange. No more than
        // five candidates per side; unmatched animations stay in place.
        BOOL found=NO;
        for(NSUInteger x=0;x<=extra[0].count&&!found;x++){
            WCDGlyphMotion273 *a=x?extra[0][x-1]:fades[0];
            for(NSUInteger y=0;y<=extra[1].count;y++){
                WCDGlyphMotion273 *b=y?extra[1][y-1]:fades[1];
                if(!profileMatch276(a,b))continue;
                if(x)extra[0][x-1]=fades[0];
                if(y)extra[1][y-1]=fades[1];
                fades[0]=a;fades[1]=b;
                found=YES;glyphRematch276++;
                break;
            }
        }
        if(!found)return;
    }
    if(fades[0].kind!=fades[1].kind||fades[0].depth!=fades[1].depth)return;
    if(!profilePaired273(fades[0].duration,fades[1].duration,fades[0].begin,fades[1].begin))return;
    for(unsigned i=0;i<2;i++){
        if(fades[i].implicit)glyphImplicit274++;
        if(fades[i].kind&WCDBlur275)glyphBlur273++;
        [fades[i].layer removeAnimationForKey:fades[i].key];
        if(blurs[i].layer&&profilePaired273(fades[i].duration,blurs[i].duration,fades[i].begin,blurs[i].begin)){
            [blurs[i].layer removeAnimationForKey:blurs[i].key];
            glyphBlur273++;
        }
    }
    if(renewal)for(WCDGlyphMotion273 *a in extra[0]){
        if(!profilePaired273(a.duration,fades[0].duration,a.begin,fades[0].begin))continue;
        for(WCDGlyphMotion273 *b in extra[1]){
            if(a.kind!=b.kind||a.depth!=b.depth||!profilePaired273(a.duration,b.duration,a.begin,b.begin))continue;
            [a.layer removeAnimationForKey:a.key];[b.layer removeAnimationForKey:b.key];
            glyphRepeated275++;
            break;
        }
    }
    glyphPairs273++;
}

static void profileForeground273(WCDGlobalGlassBar544 *state,UIViewController *page){
    profileInspect280(state,page,NO);
}
// Synchronous only at an existing layout / real completion boundary. The
// cheap carrier check keeps all ordinary bar layout calls off this path.
static void profileBoundary280(WCDGlobalGlassBar544 *state,UIViewController *page){
    if(!state||!page||!NSThread.isMainThread||state.glyphBusy276||state.transitioning||
       state.reconciling596||visualFinishing||state.nav.topViewController!=page||
       state.bar.topItem!=page.navigationItem||!state.bar.window)return;
    double age=CACurrentMediaTime()-state.glyphSettledAt279;
    if(!(state.settledProfile274==page&&age>=0&&age<=.25)&&!profileRenewal276(state,page.navigationItem))return;
    NSArray<UIBarButtonItem *> *pair=page.navigationItem.rightBarButtonItems;
    int work=wcdWork283(NSProcessInfo.processInfo.thermalState,NSProcessInfo.processInfo.lowPowerModeEnabled);
    if(pair.count!=2||work==WCDOff283)return;
    if(work==WCDLight283)profileLite283++;
    state.glyphBusy276=YES;
    @try{
        for(UIBarButtonItem *button in pair){
            UIView *carrier=button.customView;
            for(unsigned i=0;i<4&&carrier;i++)carrier=carrier.superview;
            if(!carrier||carrier.hidden||!profileCarrier281(carrier.layer)||
               ![NSStringFromClass(carrier.class) isEqualToString:@"SwiftUI._UIInheritedView"])return;
        }
        if(profileFlags268(pair)==0){
            unsigned long before=glyphBridged279;
            profileInspect280(state,page,YES);
            if(work==WCDLight283&&before!=glyphBridged279)profileBridged283++;
        }
    }@catch(__unused NSException *e){profileRelease279(state);}
    @finally{state.glyphBusy276=NO;}
}
