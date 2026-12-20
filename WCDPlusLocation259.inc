// The incoming page stays a UIKit submenu. Never hide the shared menu or
// move the sheet. Only a verified outgoing page and its backdrop are retired.
static NSString *const plusArrow259=@"WCD.location259.accessory";
static NSString *const plusOut259=@"WCD.location259.out";
static NSString *const plusExit274=@"WCD.location274.page";
static NSString *const plusTitle261=@"WCD.location261.title";
static char plusMotion261;
static NSString *const plusReveal275=@"WCD.location275.firstFrame";
static char plusAccessory259,plusLease259,plusArrival259,plusHidden260;
static const CFTimeInterval plusCollapseDuration261=.20;
// The old list's outer contour can outlive its internal effect and cells.
// Give the entire outgoing page one deadline from the heading's arrival.
static const CFTimeInterval plusExitDuration273=.075;
// Direct taps have a release timestamp. Keep the fold, fade and entrance
// on that clock, even when UIKit attaches the second list a frame late.
static const CFTimeInterval plusTapExit276=.055;
static const CFTimeInterval plusTapFold276=.090;
static const CFTimeInterval plusTapEnter276=.034;
static const CFTimeInterval plusTapRise276=.045;
static double plusRevealTime276(double released,double now){
    // The tail of the fold crossfades into the title. If UIKit
    // is late, start at the current point in the curve, never replay it.
    if(!isfinite(released)||!isfinite(now)||released<=0||now<released||
       now>=released+plusTapEnter276+plusTapRise276)return 0;
    return released+plusTapEnter276;
}
static double plusStartClock274(double arrival,double observed){
    return isfinite(arrival)&&arrival>0&&arrival<=observed?arrival:observed;
}

// In both observed orientations the arrow's untransformed bounds are
// 9.33 x 12.67pt. The 32pt location icon is at the opposite edge.
static BOOL plusChevron259(CGFloat width,CGFloat height,CGFloat x,CGFloat y,CGFloat w,CGFloat h){
    return isfinite(width)&&isfinite(height)&&width>=120&&height>=24&&
        w>=5&&w<=20&&h>=5&&h<=20&&x>width*.7&&width-x>=8&&width-x<=46&&
        fabs(y-height*.5)<=5;
}
static void plusDisclosure259(UIView *content,BOOL location){
    if(!content)return;
    UIView *old=objc_getAssociatedObject(content,&plusAccessory259);
    UIView *arrow=nil;
    if(location){
        for(UIView *image in content.subviews){
            if(image.hidden||![image isKindOfClass:UIImageView.class])continue;
            if(!plusChevron259(CGRectGetWidth(content.bounds),CGRectGetHeight(content.bounds),
                    image.center.x,image.center.y,CGRectGetWidth(image.bounds),CGRectGetHeight(image.bounds)))continue;
            if(arrow){arrow=nil;break;}
            arrow=image;
        }
    }
    if(old!=arrow){
        [old.layer removeAnimationForKey:plusArrow259];
        objc_setAssociatedObject(content,&plusAccessory259,arrow,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    }
    if(!arrow||[arrow.layer animationForKey:plusArrow259])return;
    // Leave the accessory in layout, including the header's back action.
    CAKeyframeAnimation *hide=[CAKeyframeAnimation animationWithKeyPath:@"opacity"];
    hide.values=@[@0,@0];hide.duration=.001;
    hide.fillMode=kCAFillModeBoth;hide.removedOnCompletion=NO;
    [arrow.layer addAnimation:hide forKey:plusArrow259];
    plusChevronCount259++;
}

// UIKit scales a parent _UIContextMenuListView as it opens a submenu.
// Move that entire page, including the outer glass contour. Add a delta
// to that transform, never replace UIKit's transform or touch geometry.
typedef struct { CGFloat scale,dx,dy; } WCDPlusFold261;
static BOOL plusFold261(CGFloat w,CGFloat h,CGFloat ax,CGFloat ay,CGFloat row,
                        CGFloat x,CGFloat y,CGFloat width,CGFloat height,WCDPlusFold261 *fold){
    if(!fold||!isfinite(w)||!isfinite(h)||!isfinite(row)||!isfinite(ax)||!isfinite(ay)||
       !isfinite(x)||!isfinite(y)||!isfinite(width)||!isfinite(height)||
       w<120||h<24||width<80||height<20||ax<0||ax>1||ay<0||ay>1||
       row<0||row>h||fabs(x-w*.5)>w||y < -h||y > 2*h)return NO;
    // Map the selected row to the actual submenu heading. Both far edges
    // finish inside that heading, even for a first/last row or corner anchor.
    CGFloat scale=MIN(.22,MIN(.76*width/w,.38*height/MAX(row,h-row)));
    fold->scale=scale;
    fold->dx=x-ax*w-scale*(w*.5-ax*w);
    fold->dy=y-ay*h-scale*(row-ay*h);
    return YES;
}
static CABasicAnimation *plusContract261(UIView *page,UIView *source,UIView *header){
    CGRect b=page.bounds;
    CGRect title=[header convertRect:header.bounds toView:page];
    CGRect selected=[source convertRect:source.bounds toView:page];
    if(!goodRect(b)||!goodRect(selected))return nil;
    // The title may not have its final bounds on window attachment.
    if(!goodRect(title)||title.size.width<80||title.size.height<20)title=selected;
    CGFloat row=MIN(b.size.height,MAX(0,CGRectGetMidY(selected)-b.origin.y));
    CGPoint anchor=page.layer.anchorPoint;
    WCDPlusFold261 fold;
    if(!plusFold261(b.size.width,b.size.height,anchor.x,anchor.y,row,
                   CGRectGetMidX(title)-b.origin.x,CGRectGetMidY(title)-b.origin.y,
                   title.size.width,title.size.height,&fold))return nil;
    CATransform3D t=CATransform3DMakeScale(fold.scale,fold.scale,1);
    t.m41=fold.dx;t.m42=fold.dy;
    CABasicAnimation *out=[CABasicAnimation animationWithKeyPath:@"transform"];
    out.additive=YES;
    out.fromValue=[NSValue valueWithCATransform3D:CATransform3DIdentity];
    out.toValue=[NSValue valueWithCATransform3D:t];
    out.duration=plusCollapseDuration261;
    out.timingFunction=[CAMediaTimingFunction functionWithControlPoints:.34 :0 :.26 :1];
    out.removedOnCompletion=NO;out.fillMode=kCAFillModeBoth;
    return out;
}

// Centered source rows and UIKit's leading submenu heading have different
// icon insets. Match only the horizontal travel of the foreground. During
// image substitution UIKit can supply two icon views at the same position.
static CGFloat plusIconCenter261(UIView *row){
    CGFloat x=NAN;
    for(UIView *view in row.subviews){
        if(view.hidden||![view isKindOfClass:UIImageView.class]||view.bounds.size.width<=20)continue;
        CGFloat mid=CGRectGetMidX([view convertRect:view.bounds toView:row])-row.bounds.origin.x;
        if(!isfinite(mid)||mid<0||mid>row.bounds.size.width*.5||(isfinite(x)&&fabs(x-mid)>1))return NAN;
        x=mid;
    }
    return x;
}

// Attached to the native submenu heading. Removing it restores the original
// menu even if the deferred menu provider has since been replaced.
@interface WCDPlusHandoff259 : NSObject <CAAnimationDelegate>
@property(nonatomic,weak) UIView *header,*front,*tapRow275,*revealPage275;
@property(nonatomic) BOOL awaiting275,direct276;
@property(nonatomic,strong) NSMapTable<UIView *,UIView *> *backs;
@property(nonatomic,strong) NSHashTable<CALayer *> *motion;
@property(nonatomic,strong) NSHashTable<UIView *> *concealed;
@property(nonatomic) CFTimeInterval foldEnd,arrival274;
- (void)syncBackdrop;
- (void)finish;
@end
@implementation WCDPlusHandoff259
// Both owned keys travel with the outgoing page, never with the shared menu.
- (void)play:(CAAnimation *)anim layer:(CALayer *)layer key:(NSString *)key at:(CFTimeInterval)now{
    [self.motion addObject:layer];
    objc_setAssociatedObject(layer,&plusMotion261,self,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    anim.beginTime=[layer convertTime:now fromLayer:nil];
    [layer addAnimation:anim forKey:key];
}
// Keep model visibility intact until the outgoing page has faded.
- (void)conceal:(UIView *)view{
    if(!view||view.hidden)return;
    id owner=objc_getAssociatedObject(view,&plusHidden260);
    if(owner&&owner!=self)return;
    [self.concealed addObject:view];
    objc_setAssociatedObject(view,&plusHidden260,self,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    view.hidden=YES;
}
- (void)syncBackdrop{
    UIView *front=self.front,*header=self.header;
    UIView *top=front.superview,*menu=top.superview;
    if(!self.backs||!front.window||!menu||top.hidden||front.hidden||
       !header||header.window!=front.window||![header isDescendantOfView:front]||
       objc_getAssociatedObject(header,&plusLease259)!=self||CACurrentMediaTime()<self.foldEnd)return;
    BOOL first=!self.concealed.count;
    if(!self.concealed)self.concealed=[NSHashTable weakObjectsHashTable];
    [UIView performWithoutAnimation:^{
        for(UIView *back in self.backs.keyEnumerator){
            UIView *page=[self.backs objectForKey:back];
            if(!page||back.superview!=page||page==top||page.superview!=menu||back.window!=front.window||
               ![NSStringFromClass(page.class) isEqualToString:@"_UIContextMenuListView"])continue;
            [self conceal:plusChild253(back,@"UIVisualEffectView")];
            [self conceal:page];
        }
    }];
    if(first&&self.concealed.count){
        plusCollapsed260++;
        plusHideMs274=(CACurrentMediaTime()-self.arrival274)*1000;
        if(self.direct276)plusDirectHideMs276=plusHideMs274;
    }
}
- (void)animationDidStop:(CAAnimation *)animation finished:(BOOL)completed{
    if(!NSThread.isMainThread||!self.backs)return;
    if(!completed){
        // UIKit can replace the parent animation as it takes ownership of
        // the submenu. Never restore or conceal an unconfirmed selection.
        if(self.direct276&&!self.awaiting275&&!self.concealed.count&&
           animation.duration==plusTapExit276){
            self.foldEnd=0;plusInterrupted276++;
            @try{[self syncBackdrop];}@catch(__unused NSException *e){[self finish];}
        }
        return;
    }
    // A Core Animation completion can run just before the local clock
    // reaches the last sample. Do not defer until the 200 ms fold callback.
    if(animation.duration==(self.direct276?plusTapExit276:plusExitDuration273))plusFadeStops274++;
    self.foldEnd=0;
    @try{[self syncBackdrop];}@catch(__unused NSException *e){[self finish];}
}
- (void)finish{
    UIView *header=self.header;
    if(!self.backs)return;
    self.backs=nil; // invalidate the animation completion before cancelling
    for(CALayer *layer in self.motion){
        if(objc_getAssociatedObject(layer,&plusMotion261)!=self)continue;
        objc_setAssociatedObject(layer,&plusMotion261,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
        [layer removeAnimationForKey:plusOut259];
        [layer removeAnimationForKey:plusExit274];
    }
    self.motion=nil;
    [self.revealPage275.layer removeAnimationForKey:plusReveal275];
    self.revealPage275=nil;
    if(self.concealed.count){
        [UIView performWithoutAnimation:^{
            for(UIView *view in self.concealed){
                if(objc_getAssociatedObject(view,&plusHidden260)!=self)continue;
                objc_setAssociatedObject(view,&plusHidden260,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
                if(view.hidden)view.hidden=NO;
            }
        }];
        self.concealed=nil;
        plusRestored260++;
    }
    if(self.awaiting275){self.awaiting275=NO;plusAborts275++;}
    else plusReturnCount259++;
    if(header&&objc_getAssociatedObject(header,&plusLease259)==self){
        [header.layer removeAnimationForKey:plusTitle261];
        objc_setAssociatedObject(header,&plusLease259,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    }
}
@end

static UIView *plusHeader259(UICollectionView *list,NSString *name){
    UIView *title=plusChild253(list,@"_UIContextMenuSubmenuTitleView");
    UIView *content=plusChild253(title,@"_UIContextMenuCellContentView");
    UIView *stack=plusChild253(content,@"UIStackView");
    // During the native title change both label copies can be present.
    for(UIView *view in stack.subviews)
        if([view isKindOfClass:UILabel.class]&&[((UILabel *)view).text isEqualToString:name])return content;
    return nil;
}
// Run synchronously on the native heading's first window attachment. The
// prior page has already been matched. A later layout pass must not pull an
// already visible, leading-aligned title back to the center.
static void plusAttachTitle261(UIView *source,UIView *header,NSString *name){
    if(!source||!header.window||source.window!=header.window)return;
    UICollectionView *list=(UICollectionView *)header.superview.superview;
    UIView *page=list.superview.superview,*menu=page.superview;
    if(![list isKindOfClass:UICollectionView.class]||
       ![NSStringFromClass(page.class) isEqualToString:@"_UIContextMenuListView"]||
       ![NSStringFromClass(menu.class) isEqualToString:@"_UIContextMenuView"]||
       ![source isDescendantOfView:menu]||[source isDescendantOfView:page]||
       plusHeader259(list,name)!=header)return;
    plusDisclosure259(header,YES);
    if(UIAccessibilityIsReduceMotionEnabled()||UIAccessibilityIsVoiceOverRunning()||
       [header.layer animationForKey:plusTitle261])return;
    CGFloat dx=plusIconCenter261(source)-plusIconCenter261(header);
    if(!isfinite(dx)||fabs(dx)<=1||fabs(dx)>=header.bounds.size.width*.4)return;
    CABasicAnimation *slide=[CABasicAnimation animationWithKeyPath:@"transform.translation.x"];
    slide.additive=YES;slide.fromValue=@(dx);slide.toValue=@0;
    slide.duration=plusCollapseDuration261;
    slide.timingFunction=[CAMediaTimingFunction functionWithControlPoints:.22 :0 :.22 :1];
    [header.layer addAnimation:slide forKey:plusTitle261];
    plusTitles261++;
}
static BOOL plusPlay275(WCDPlusHandoff259 *effect,UIView *back,UIView *origin,
                        UIView *source,UIView *header,CFTimeInterval now){
    UIView *page=back.superview;
    CABasicAnimation *out=plusContract261(page,source,header);
    if(!out)return NO;
    if(effect.direct276){
        // By the time the title can show, contract the whole contour into
        // the selected row. No change to the native dwell curve or anchor.
        out.duration=plusTapFold276;
        out.timingFunction=[CAMediaTimingFunction functionWithControlPoints:.20 :.28 :.25 :1];
    }
    if(back==origin)out.delegate=effect;
    [effect play:out layer:page.layer key:plusOut259 at:now];

    // Fade the outer list as a unit. The inner UIView alone left
    // a full-height glass rectangle under the new submenu.
    CABasicAnimation *fade=[CABasicAnimation animationWithKeyPath:@"opacity"];
    fade.additive=YES;fade.fromValue=@0;fade.toValue=@(-1);
    fade.duration=effect.direct276?plusTapExit276:plusExitDuration273;
    fade.timingFunction=[CAMediaTimingFunction functionWithName:kCAMediaTimingFunctionEaseOut];
    fade.removedOnCompletion=NO;fade.fillMode=kCAFillModeBoth;
    if(back==origin)fade.delegate=effect;
    [effect play:fade layer:page.layer key:plusExit274 at:now];
    return YES;
}
static WCDPlusHandoff259 *plusStart259(UIView *source,UIView *header,UIView *front,
                                       NSArray<UIView *> *parents,WCDPlusHandoff259 *tap){
    if(!header.window||front.window!=header.window||source.window!=header.window||
       objc_getAssociatedObject(header,&plusLease259)||
       ![header isDescendantOfView:front]||front.hidden||!parents.count||
       UIAccessibilityIsVoiceOverRunning())return nil;
    UIView *origin=nil;
    BOOL adopting=tap.awaiting275&&tap.direct276&&tap.tapRow275==source&&parents.count==1&&
        [tap.backs objectForKey:parents.firstObject]==parents.firstObject.superview&&
        objc_getAssociatedObject(parents.firstObject.superview.layer,&plusMotion261)==tap;
    for(UIView *back in parents){
        UIView *page=back.superview;
        if(back==front||page==front.superview||back.window!=front.window||
           !page.superview||page.superview!=front.superview.superview||
           ![NSStringFromClass(page.class) isEqualToString:@"_UIContextMenuListView"]||
           !goodRect(back.bounds)||!goodRect(page.bounds)||
           (!adopting&&(back.layer.opacity<.99||objc_getAssociatedObject(page.layer,&plusMotion261))))return nil;
        if([source isDescendantOfView:back])origin=back;
    }
    if(!origin||(!adopting&&front.layer.opacity<.99))return nil;
    CFTimeInterval observed=CACurrentMediaTime();
    CFTimeInterval began=[objc_getAssociatedObject(header,&plusArrival259) doubleValue];
    CFTimeInterval now=plusStartClock274(began,observed);
    if(adopting){
        // The primary page is already folding. Transfer its lease without
        // restarting its animations or restoring it for an intermediate frame.
        tap.header=header;tap.front=front;tap.awaiting275=NO;
        objc_setAssociatedObject(header,&plusLease259,tap,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
        plusMatchMs274=(observed-now)*1000;
        plusLeadMs275=(observed-tap.arrival274)*1000;
        // A stopped animation may have completed while the title was
        // unverified. Hide now in that case, not at the next batch check.
        CALayer *old=origin.superview.layer;
        if(![old animationForKey:plusExit274]||![old animationForKey:plusOut259]){
            tap.foldEnd=0;plusInterrupted276++;
        }
        if(observed>=tap.foldEnd){
            plusCaught276++;
            [tap syncBackdrop];
        }
        // UIKit may substitute the transient front list. Retain the
        // verified outgoing page's lease; never replay a late entrance.
        if(tap.revealPage275==front.superview)plusSynced276++;
        else if(tap.revealPage275){
            [tap.revealPage275.layer removeAnimationForKey:plusReveal275];
            tap.revealPage275=nil;
        }
        plusAdopted275++;plusTransitionCount259++;plusFolds261++;
        return tap;
    }
    BOOL early=observed-now<=1.0/30;
    BOOL elapsed=observed>=now+plusExitDuration273;
    BOOL reduced=UIAccessibilityIsReduceMotionEnabled()||elapsed;
    WCDPlusHandoff259 *effect=[WCDPlusHandoff259 new];
    effect.header=header;effect.front=front;
    effect.backs=[NSMapTable weakToWeakObjectsMapTable];
    effect.motion=[NSHashTable weakObjectsHashTable];
    effect.arrival274=now;
    effect.foldEnd=now+(reduced?0:plusExitDuration273);
    @try{
        objc_setAssociatedObject(header,&plusLease259,effect,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
        for(UIView *back in parents){
            UIView *page=back.superview;
            [effect.backs setObject:page forKey:back];
            if(reduced)continue;
            if(!plusPlay275(effect,back,origin,source,header,now)){[effect finish];return nil;}
        }
        if(!reduced){
            plusFolds261++;
            if(!early)plusLate261++;
        }
        [effect syncBackdrop];
        plusMatchMs274=(observed-now)*1000;
        if(elapsed)plusElapsed274++;
        plusTransitionCount259++;
        return effect;
    }@catch(__unused NSException *e){
        [effect finish];return nil;
    }
}
