// Only called by the two existing home-row callbacks. WeChatX owns the style.
// Never install a hook on an avatar, retain an image, or change another plug-in's defaults.
typedef struct {
    CFTimeInterval deadline;
    BOOL sawReal, ended;
} WCDLaunchWindow332;
static WCDLaunchWindow332 avatarWindow332;
static NSInteger launchRatio332;
static BOOL checkedRatio332;
static NSUInteger fakeRepairs332,realRepairs332,transitions332;

static NSInteger enabledRatio332(BOOL enabled,BOOL snapshotAllows,NSInteger percent){
    return enabled&&snapshotAllows&&percent>0?MIN(percent,100):0;
}
static NSInteger readRatio332(void){
    if(!objc_lookUpClass("WXRoundAvatarHeadState"))return 0;
    NSUserDefaults *suite=[[NSUserDefaults alloc] initWithSuiteName:@"com.wkk.WeChatX"];
    id active=[suite objectForKey:@"wkkRoundAvatar"];
    id snapshot=[suite objectForKey:@"wkkLaunchSnapshot.wkkRoundAvatar"];
    id percent=[suite objectForKey:@"wkkAvatarRadius"];
    if(![active isKindOfClass:NSNumber.class]||![percent isKindOfClass:NSNumber.class]||
       (snapshot&&![snapshot isKindOfClass:NSNumber.class]))return 0;
    return enabledRatio332([active boolValue],!snapshot||[snapshot boolValue],[percent integerValue]);
}
// A prewarmed process can wait for activation. Allow the first batch of real rows
// to replace placeholders, including rows created later in the same layout pass.
static BOOL allowRow332(WCDLaunchWindow332 *state,CFTimeInterval now,BOOL real){
    if(state->ended)return NO;
    if(state->deadline>0&&now>=state->deadline){state->ended=YES;return NO;}
    if(real&&!state->sawReal){
        state->sawReal=YES;
        if(state->deadline>0)state->deadline=MIN(state->deadline,now+.6);
    }
    return YES;
}
static void activateColdAvatar332(void){
    if(avatarWindow332.ended||avatarWindow332.deadline>0)return;
    avatarWindow332.deadline=CACurrentMediaTime()+(avatarWindow332.sawReal ? .6 : 8.);
    // Late injection or protected preferences may have made the early check inconclusive.
    if(!launchRatio332)checkedRatio332=NO;
}
static void endColdAvatar332(void){avatarWindow332.ended=YES;}
static CGFloat launchRadius332(CGSize size,NSInteger percent){
    CGFloat edge=MIN(size.width,size.height);
    if(!isfinite(size.width)||!isfinite(size.height)||edge<6||percent<1||percent>100)return 0;
    return edge*percent/200.;
}
static BOOL guardLayer332(UIView *view){
    CALayer *layer=view.layer;
    CGFloat target=launchRadius332(view.bounds.size,launchRatio332);
    if(!target||layer.mask)return NO;
    // Never shrink a stronger existing clip. A model layer may already be round
    // while a normal implicit cornerRadius transition is still starting at zero.
    if(layer.cornerRadius>target+.01)return NO;
    BOOL change=!layer.masksToBounds||fabs(layer.cornerRadius-target)>.01;
    CABasicAnimation *anim=(CABasicAnimation *)[layer animationForKey:@"cornerRadius"];
    BOOL pending=[anim isKindOfClass:CABasicAnimation.class]&&[anim.keyPath isEqualToString:@"cornerRadius"]&&
        !anim.byValue&&!anim.additive&&!anim.autoreverses&&!anim.repeatCount&&!anim.repeatDuration&&
        [anim.fromValue isKindOfClass:NSNumber.class]&&[anim.fromValue doubleValue]<target-.01&&
        (!anim.toValue||([anim.toValue isKindOfClass:NSNumber.class]&&fabs([anim.toValue doubleValue]-target)<.01));
    if(!change&&!pending)return NO;
    [CATransaction begin];[CATransaction setDisableActions:YES];
    if(change){layer.cornerRadius=target;layer.masksToBounds=YES;}
    if(pending){[layer removeAnimationForKey:@"cornerRadius"];transitions332++;}
    [CATransaction commit];
    return YES;
}
static BOOL guardHead332(UIView *head){
    CGRect b=head.bounds;
    BOOL badge=NO,changed=NO;
    for(UIView *v in head.subviews){
        CGRect f=v.frame;
        if([v isKindOfClass:UIImageView.class]&&fabs(CGRectGetMidX(f)-CGRectGetMidX(b))<=1&&
           fabs(CGRectGetMidY(f)-CGRectGetMidY(b))<=1&&fabs(f.size.width-b.size.width)<=2&&
           fabs(f.size.height-b.size.height)<=2)changed|=guardLayer332(v);
        else if(!CGRectIsEmpty(f)&&(!CGRectContainsRect(b,f)||f.size.width<b.size.width*.7||
                f.size.height<b.size.height*.7))badge=YES;
    }
    if(!badge)changed|=guardLayer332(head);
    return changed;
}
static UIView *launchHead332(UIView *parent,Class head,NSUInteger depth){
    // FakeMainFrameItemView is directly in contentView. MainFrameItemView
    // can be one plain wrapper deeper. Never walk the row's other branches.
    for(UIView *v in parent.subviews){
        if(v.class==head)return v;
        if(!depth||!(v.class==UIView.class||v.class==objc_lookUpClass("FakeMainFrameItemView")||
                     v.class==objc_lookUpClass("MainFrameItemView")))continue;
        UIView *found=launchHead332(v,head,depth-1);
        if(found)return found;
    }
    return nil;
}
static void coldAvatarRow332(UITableViewCell *cell){
    if(!NSThread.isMainThread||avatarWindow332.ended||!cell.window)return;
    CFTimeInterval now=CACurrentMediaTime();
    if(!allowRow332(&avatarWindow332,now,NO))return;
    BOOL real=cell.class==objc_lookUpClass("NewMainFrameCell");
    if(!real&&cell.class!=objc_lookUpClass("FakeMainFrameCell"))return;
    if(!On176(G_global)){endColdAvatar332();return;}
    if(!checkedRatio332){
        checkedRatio332=YES;
        launchRatio332=readRatio332();
        if(!launchRatio332&&avatarWindow332.deadline>0)endColdAvatar332();
    }
    if(!launchRatio332)return;
    Class headClass=objc_lookUpClass(real?"MMHeadImageView":"FakeHeadImageView");
    if(!headClass)return;
    UIView *head=launchHead332(cell.contentView,headClass,2);
    if(!head||CGRectIsEmpty(head.bounds))return;
    if(real&&!avatarWindow332.sawReal)allowRow332(&avatarWindow332,now,YES);
    if(guardHead332(head)){
        if(real)realRepairs332++;else fakeRepairs332++;
    }
}
static void reportColdAvatar332(NSMutableString *out){
    [out appendFormat:@"coldAvatar332 enabled=%d percent=%ld placeholder=%lu real=%lu transitions=%lu finished=%d\n",
        launchRatio332>0,(long)launchRatio332,(unsigned long)fakeRepairs332,(unsigned long)realRepairs332,
        (unsigned long)transitions332,avatarWindow332.ended||
        (avatarWindow332.deadline>0&&CACurrentMediaTime()>=avatarWindow332.deadline)];
}
