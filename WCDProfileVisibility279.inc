// 278: two live buttons lost their foreground together for six 60 Hz
// frames. Keep the model, control and UIKit interaction layers untouched.
static unsigned long glyphPaired279,glyphBridged279,glyphHidden279,glyphUnmatched279,glyphSkipped279,glyphDepth279;
static NSString *const glyphVisibilityKey279=@"WCD.profile279.visibility";
static void profileRelease279(WCDGlobalGlassBar544 *state){
    CALayer *a=state.glyphLeft279,*b=state.glyphRight279;
    if(!a&&!b)return;
    state.glyphLeft279=nil;state.glyphRight279=nil;
    if([a animationForKey:glyphVisibilityKey279])[a removeAnimationForKey:glyphVisibilityKey279];
    if([b animationForKey:glyphVisibilityKey279])[b removeAnimationForKey:glyphVisibilityKey279];
}
// A pair must agree about which property went away. A partially dimmed
// control or a hidden + transparent layer could be a different UI state.
static BOOL profileDrop279(int renewed,double age,int hiddenA,int hiddenB,double alphaA,double alphaB){
    if(!renewed&&!(age>=0&&age<=.25))return NO;
    if(hiddenA!=hiddenB||!(alphaA>=0&&alphaA<=1&&alphaB>=0&&alphaB<=1))return NO;
    if(hiddenA)return alphaA>=.99&&alphaB>=.99;
    return alphaA<=.10&&alphaB<=.10&&fabs(alphaA-alphaB)<=.02;
}
static void profileKeepPair279(WCDGlobalGlassBar544 *state,UIViewController *page,
                               UIImageView *a,UIImageView *b,CALayer *left,CALayer *right,unsigned depth){
    glyphPaired279++;glyphDepth279=depth;
    CFTimeInterval now=CACurrentMediaTime();
    double age=state.settledProfile274==page&&state.glyphSettledAt279>0?now-state.glyphSettledAt279:-1;
    if(!profileDrop279(profileRenewal276(state,page.navigationItem),age,
                       left.hidden,right.hidden,left.opacity,right.opacity)||
       !a||!b||a==b||a.window!=state.bar.window||b.window!=a.window||
       a.isAnimating||b.isAnimating||a.highlighted||b.highlighted||
       (!a.image&&!a.layer.contents)||(!b.image&&!b.layer.contents)||
       !goodRect(a.bounds)||!goodRect(b.bounds)||left.speed!=1||right.speed!=1||
       left.class!=right.class){
        glyphSkipped279++;profileRelease279(state);return;
    }
    if(state.glyphLeft279==left&&state.glyphRight279==right&&
       [left animationForKey:glyphVisibilityKey279]&&[right animationForKey:glyphVisibilityKey279])return;
    profileRelease279(state);
    if(now<state.glyphBridgeUntil279)return;
    // Share one CA clock and one expiry. No display observer, rescheduling,
    // copied pixels or writes to the native opacity/hidden model values.
    BOOL hidden=left.hidden;
    CAKeyframeAnimation *hold=[CAKeyframeAnimation animationWithKeyPath:hidden?@"hidden":@"opacity"];
    hold.values=hidden?@[@NO,@NO]:@[@1,@1];
    hold.calculationMode=kCAAnimationDiscrete;
    hold.duration=.15;
    hold.removedOnCompletion=YES;
    state.glyphLeft279=left;state.glyphRight279=right;
    state.glyphBridgeUntil279=now+.25;
    hold.beginTime=[left convertTime:now fromLayer:nil];
    [left addAnimation:hold forKey:glyphVisibilityKey279];
    hold.beginTime=[right convertTime:now fromLayer:nil];
    [right addAnimation:hold forKey:glyphVisibilityKey279];
    glyphBridged279++;
    if(hidden)glyphHidden279++;
}
