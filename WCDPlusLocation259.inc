// The incoming page stays a UIKit submenu. Never hide the shared menu or
// move the sheet. Only a verified outgoing page and its backdrop are retired.
static NSString *const plusArrow259=@"WCD.location259.accessory";
static NSString *const plusOut259=@"WCD.location259.out";
static NSString *const plusExit274=@"WCD.location274.page";
static NSString *const plusTitle261=@"WCD.location261.title";
static char plusMotion261;
static char plusAccessory259,plusLease259,plusArrival259,plusHidden260;
static const CFTimeInterval plusCollapseDuration261=.20;
// The old list's outer contour can outlive its internal effect and cells.
// Give the entire outgoing page one deadline from the heading's arrival.
static const CFTimeInterval plusExitDuration273=.075;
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

// During the first two frames a full-size surface can be legitimate.
// In the reported trace the old list instead followed UIKit's 1 -> .97
// background scale while its content was already gone. Only consider a
// still-opaque, nearly full-size presentation during our active fold.
static BOOL plusStalled277(double age,double installed,double x,double y,double opacity){
    return age>=1.0/30&&age<plusExitDuration273&&installed>=.012&&installed<=age&&
        x>=.94&&x<=1.01&&y>=.94&&y<=1.01&&fabs(x-y)<.02&&opacity>=.85&&opacity<=1;
}

// Attached to the native submenu heading. Removing it restores the original
// menu even if the deferred menu provider has since been replaced.
@interface WCDPlusHandoff259 : NSObject <CAAnimationDelegate>
@property(nonatomic,weak) UIView *header,*front,*source277;
@property(nonatomic,strong) NSMapTable<UIView *,UIView *> *backs;
@property(nonatomic,strong) NSHashTable<CALayer *> *motion;
@property(nonatomic,strong) NSHashTable<UIView *> *concealed;
@property(nonatomic) CFTimeInterval foldEnd,arrival274,installed277;
- (void)guardFold277:(UIView *)top at:(CFTimeInterval)now;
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
// If the system transition holds the page at its stack scale, transfer
// only our fold to the original clipped wrapper containing the effect and
// the list. Keep the title clock and deadline. Never stack two folds.
- (void)guardFold277:(UIView *)top at:(CFTimeInterval)now{
    if(self.backs.count!=1||now>=self.foldEnd||now-self.installed277<.012||now-self.arrival274<1.0/30||
       UIAccessibilityIsReduceMotionEnabled()||UIAccessibilityIsVoiceOverRunning())return;
    UIView *back=self.backs.keyEnumerator.nextObject,*source=self.source277;
    UIView *page=back?[self.backs objectForKey:back]:nil;
    if(!page||page==top||page.superview!=top.superview||back.superview!=page||
       page.hidden||back.hidden||!back.clipsToBounds||back.window!=top.window||
       source.window!=top.window||![source isDescendantOfView:back]||
       objc_getAssociatedObject(page.layer,&plusMotion261)!=self||
       objc_getAssociatedObject(back.layer,&plusMotion261)||
       !CGAffineTransformIsIdentity(back.transform)||
       !plusChild253(back,@"UIVisualEffectView")||!plusChild253(back,@"UICollectionView"))return;
    CALayer *visible=page.layer.presentationLayer;
    if(!visible||visible.hidden||!CATransform3DIsAffine(visible.transform))return;
    CGAffineTransform m=CATransform3DGetAffineTransform(visible.transform);
    if(fabs(m.b)>.001||fabs(m.c)>.001||
       !plusStalled277(now-self.arrival274,now-self.installed277,m.a,m.d,visible.opacity))return;
    CABasicAnimation *fold=plusContract261(back,source,self.header);
    if(!fold)return;
    [self play:fold layer:back.layer key:plusOut259 at:self.arrival274];
    [page.layer removeAnimationForKey:plusOut259];
    plusGuards277++;
}
- (void)syncBackdrop{
    UIView *front=self.front,*header=self.header;
    UIView *top=front.superview,*menu=top.superview;
    if(!self.backs||!front.window||!menu||top.hidden||front.hidden||
       !header||header.window!=front.window||![header isDescendantOfView:front]||
       objc_getAssociatedObject(header,&plusLease259)!=self)return;
    if(CACurrentMediaTime()<self.foldEnd)return;
    BOOL first=!self.concealed.count;
    if(!self.concealed)self.concealed=[NSHashTable weakObjectsHashTable];
    [UIView performWithoutAnimation:^{
        for(UIView *back in self.backs.keyEnumerator){
            UIView *page=[self.backs objectForKey:back];
            if(!page||back.superview!=page||page==top||page.superview!=menu||back.window!=front.window||
               ![NSStringFromClass(page.class) isEqualToString:@"_UIContextMenuListView"])continue;
            [self conceal:plusChild253(back,@"UIVisualEffectView")];
            [self conceal:back];
            [self conceal:page];
        }
    }];
    if(first&&self.concealed.count){
        plusCollapsed260++;
        plusHideMs274=(CACurrentMediaTime()-self.arrival274)*1000;
    }
}
- (void)animationDidStop:(CAAnimation *)animation finished:(BOOL)completed{
    if(!NSThread.isMainThread||!self.backs)return;
    if(!completed){
        // Only a verified title owns this effect. A cancelled fade must
        // not leave an old surface up until the 200 ms transform ends.
        if(animation.duration!=plusExitDuration273||self.concealed.count)return;
        plusInterrupted277++;
    }else if(animation.duration==plusExitDuration273)plusFadeStops274++;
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
    plusReturnCount259++;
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
static BOOL plusPlay275(WCDPlusHandoff259 *effect,UIView *page,BOOL primary,
                        UIView *source,UIView *header,CFTimeInterval now){
    CABasicAnimation *out=plusContract261(page,source,header);
    if(!out)return NO;
    if(primary)out.delegate=effect;
    [effect play:out layer:page.layer key:plusOut259 at:now];

    // Fade the surface as a unit. Fading the inner cells alone leaves
    // a full-height glass rectangle under the new submenu.
    CABasicAnimation *fade=[CABasicAnimation animationWithKeyPath:@"opacity"];
    fade.additive=YES;fade.fromValue=@0;fade.toValue=@(-1);
    fade.duration=plusExitDuration273;
    fade.timingFunction=[CAMediaTimingFunction functionWithName:kCAMediaTimingFunctionEaseOut];
    fade.removedOnCompletion=NO;fade.fillMode=kCAFillModeBoth;
    if(primary)fade.delegate=effect;
    [effect play:fade layer:page.layer key:plusExit274 at:now];
    return YES;
}

// During a plus-to-menu morph UIKit can render the glass separately from
// the list. In the opening trace the window has a pair of morph leaves:
// the 250 x 272 menu at its actual position, and a contracted 48 x 48
// button. The closing trace has a tiny menu and a full-size button.
// Compare model geometry, allowing for the parent's .97 stack transform.
static BOOL plusMorphFit278(CGRect page,CGRect glass,CGRect button,CGRect peer){
    if(!goodRect(page)||!goodRect(glass)||!goodRect(button)||!goodRect(peer)||
       page.size.width<120||page.size.height<80||button.size.width<20||button.size.height<20)return NO;
    return fabs(glass.size.width-page.size.width)<=page.size.width*.05&&
        fabs(glass.size.height-page.size.height)<=page.size.height*.05&&
        fabs(CGRectGetMidX(glass)-CGRectGetMidX(page))<=MAX(10,page.size.width*.05)&&
        fabs(CGRectGetMidY(glass)-CGRectGetMidY(page))<=MAX(10,page.size.height*.05)&&
        peer.size.width<=button.size.width*.55&&peer.size.height<=button.size.height*.55&&
        fabs(CGRectGetMidX(peer)-CGRectGetMidX(button))<=button.size.width*.85&&
        fabs(CGRectGetMidY(peer)-CGRectGetMidY(button))<=button.size.height*.85;
}
// Follow the two native transform wrappers only. No traversal into app
// content, no reliance on the ordering of the two branches.
static UIView *plusMorphContent278(UIView *container){
    UIView *node=container;
    for(int depth=0;depth<2;depth++){
        if(node.subviews.count!=1)return nil;
        node=node.subviews.firstObject;
        NSString *name=NSStringFromClass(node.class);
        if(node.hidden||![name containsString:@"MorphAnimationContainerView"]||
           ![name hasSuffix:@"TransformView"])return nil;
    }
    return node;
}
static UIView *plusMorphLeaf278(UIView *branch){
    if(branch.hidden||![NSStringFromClass(branch.class) isEqualToString:@"UIKit._UIMorphAnimationContainerView"])return nil;
    UIView *node=plusMorphContent278(branch);
    if(node.subviews.count!=1)return nil;
    UIView *leaf=plusChild253(node,@"UIKit.MagicMorphView");
    if(!leaf||leaf.subviews.count||leaf.layer.sublayers.count>4)return nil;
    for(CALayer *child in leaf.layer.sublayers)
        if([NSStringFromClass(child.class) isEqualToString:@"AnimationKit.MagicMorphLayer"])return leaf;
    return nil;
}
static UIView *plusOpening278(UIView *page,UIButton *button){
    UIWindow *base=page.window;
    if(!base||button.window!=base||base.subviews.count>64)return nil;
    CGRect pageBox=[page convertRect:page.bounds toView:base];
    CGRect buttonBox=[button convertRect:button.bounds toView:base];
    UIView *match=nil;
    for(UIView *root in base.subviews){
        if(root.hidden||![NSStringFromClass(root.class) isEqualToString:@"UIKit._UIMorphAnimationContainerView"])continue;
        plusMorphRoots278++;
        NSArray<UIView *> *pair=plusMorphContent278(root).subviews;
        if(pair.count!=2)continue;
        UIView *a=plusMorphLeaf278(pair.firstObject),*b=plusMorphLeaf278(pair.lastObject);
        if(!a||!b||a==b)continue;
        plusMorphLeaves278++;
        UIView *glass=a.bounds.size.width>b.bounds.size.width?a:b;
        UIView *peer=glass==a?b:a;
        if(glass.window!=base||peer.window!=base||
           fabs(peer.bounds.size.width-button.bounds.size.width)>2||
           fabs(peer.bounds.size.height-button.bounds.size.height)>2||
           !plusMorphFit278(pageBox,[glass convertRect:glass.bounds toView:base],
                            buttonBox,[peer convertRect:peer.bounds toView:base]))continue;
        if(match){plusMorphAmbiguous278++;return nil;}
        match=glass;
    }
    return match;
}

// The extra surface is temporary. Give it exactly the primary page's
// timeline, without another completion delegate, timer or visibility write.
// The usual motion lease removes only our two additive animation keys.
static void plusJoinOpening278(WCDPlusHandoff259 *effect,UIButton *button){
    if(effect.backs.count!=1||!button||effect.foldEnd<=effect.arrival274)return;
    UIView *back=effect.backs.keyEnumerator.nextObject;
    UIView *page=back?[effect.backs objectForKey:back]:nil;
    if(!page||back.superview!=page||page.hidden||page.superview!=effect.front.superview.superview||
       effect.header.window!=page.window||effect.source277.window!=page.window||
       objc_getAssociatedObject(effect.header,&plusLease259)!=effect||
       objc_getAssociatedObject(page.layer,&plusMotion261)!=effect)return;
    UIView *glass=plusOpening278(page,button);
    if(!glass||objc_getAssociatedObject(glass.layer,&plusMotion261))return;
    plusMorphPairs278++;
    if(plusPlay275(effect,glass,NO,effect.source277,effect.header,effect.arrival274)){
        plusMorphJoined278++;
        plusLastJoined278=YES;
    }
}

static WCDPlusHandoff259 *plusStart259(UIView *source,UIView *header,UIView *front,
                                       NSArray<UIView *> *parents){
    if(!header.window||front.window!=header.window||source.window!=header.window||
       objc_getAssociatedObject(header,&plusLease259)||
       ![header isDescendantOfView:front]||front.hidden||!parents.count||
       UIAccessibilityIsVoiceOverRunning())return nil;
    UIView *origin=nil;
    for(UIView *back in parents){
        UIView *page=back.superview;
        if(back==front||page==front.superview||back.window!=front.window||
           !page.superview||page.superview!=front.superview.superview||
           ![NSStringFromClass(page.class) isEqualToString:@"_UIContextMenuListView"]||
           !goodRect(back.bounds)||!goodRect(page.bounds)||
           back.layer.opacity<.99||objc_getAssociatedObject(page.layer,&plusMotion261))return nil;
        if([source isDescendantOfView:back])origin=back;
    }
    if(!origin||front.layer.opacity<.99)return nil;
    CFTimeInterval observed=CACurrentMediaTime();
    CFTimeInterval began=[objc_getAssociatedObject(header,&plusArrival259) doubleValue];
    CFTimeInterval now=plusStartClock274(began,observed);
    BOOL early=observed-now<=1.0/30;
    BOOL elapsed=observed>=now+plusExitDuration273;
    BOOL reduced=UIAccessibilityIsReduceMotionEnabled()||elapsed;
    WCDPlusHandoff259 *effect=[WCDPlusHandoff259 new];
    effect.header=header;effect.front=front;effect.source277=source;
    effect.backs=[NSMapTable weakToWeakObjectsMapTable];
    effect.motion=[NSHashTable weakObjectsHashTable];
    effect.arrival274=now;effect.installed277=observed;
    effect.foldEnd=now+(reduced?0:plusExitDuration273);
    @try{
        objc_setAssociatedObject(header,&plusLease259,effect,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
        for(UIView *back in parents){
            UIView *page=back.superview;
            [effect.backs setObject:page forKey:back];
            if(reduced)continue;
            if(!plusPlay275(effect,page,back==origin,source,header,now)){[effect finish];return nil;}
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
