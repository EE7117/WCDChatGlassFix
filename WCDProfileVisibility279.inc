// 278: two live buttons lost their foreground together for six 60 Hz
// frames. Keep the model, control and UIKit interaction layers untouched.
static unsigned long glyphPaired279,glyphBridged279,glyphHidden279,glyphUnmatched279,glyphSkipped279,glyphDepth279;
static NSString *const glyphVisibilityKey279=@"WCD.profile279.visibility";
static unsigned long glyphEarly280,glyphRejoin280,glyphWait280,glyphRecovered280,glyphExpired280;
static void profileRelease279(WCDGlobalGlassBar544 *state){
    CALayer *a=state.glyphLeft279,*b=state.glyphRight279;
    state.glyphBrightAt280=0;
    state.glyphBridgeUntil279=0;
    if(!a&&!b)return;
    state.glyphLeft279=nil;state.glyphRight279=nil;
    if([a animationForKey:glyphVisibilityKey279])[a removeAnimationForKey:glyphVisibilityKey279];
    if([b animationForKey:glyphVisibilityKey279])[b removeAnimationForKey:glyphVisibilityKey279];
}
// A bright model can precede a still-dark render tree. An opacity key
// installed by us can itself account for a bright presentation. Require
// the native model to be ready as well, with no other active carrier
// animation, on two distinct observations. Otherwise let the key expire.
static BOOL profileBright280(CALayer *layer){
    CALayer *actual=layer.presentationLayer;
    if(!actual||layer.hidden||layer.opacity<.99||actual.hidden||actual.opacity<.99)return NO;
    for(NSString *key in layer.animationKeys)if(![key isEqualToString:glyphVisibilityKey279])return NO;
    return YES;
}
static void profileRecover280(WCDGlobalGlassBar544 *state,UIImageView *a,UIImageView *b){
    if(!state.glyphBridgeUntil279)return;
    CALayer *left=state.glyphLeft279,*right=state.glyphRight279;
    CFTimeInterval now=CACurrentMediaTime();
    if(!(now<state.glyphBridgeUntil279)){
        glyphExpired280++;profileRelease279(state);return;
    }
    if(!left||!right||!a||!b||!left.superlayer||!right.superlayer){
        profileRelease279(state);return;
    }
    CALayer *x=a.layer,*y=b.layer;
    for(unsigned i=0;i<8&&x!=left;i++)x=x.superlayer;
    for(unsigned i=0;i<8&&y!=right;i++)y=y.superlayer;
    if(x!=left||y!=right){profileRelease279(state);return;}
    BOOL bright=profileBright280(left)&&profileBright280(right);
    int proof=wcdProof280(bright,state.glyphBrightAt280>0,YES,now-state.glyphBrightAt280);
    if(proof==WCDReady280){glyphRecovered280++;profileRelease279(state);return;}
    if(proof==WCDPrime280)state.glyphBrightAt280=now;
    if(proof==WCDReset280)state.glyphBrightAt280=0;
    glyphWait280++;
}
// A pair must agree about which property went away. A partially dimmed
// control or a hidden + transparent layer could be a different UI state.
static BOOL profileDrop279(int renewed,double age,int hiddenA,int hiddenB,double alphaA,double alphaB){
    if(!renewed&&!(age>=0&&age<=.25))return NO;
    if(hiddenA!=hiddenB||!(alphaA>=0&&alphaA<=1&&alphaB>=0&&alphaB<=1))return NO;
    if(hiddenA)return alphaA>=.99&&alphaB>=.99;
    return alphaA<=.10&&alphaB<=.10&&fabs(alphaA-alphaB)<=.02;
}
static int profileCarrier281(CALayer *layer){
    if(!layer||layer.hidden)return 0;
    if(layer.opacity<=.10)return 1;
    CALayer *live=layer.presentationLayer;
    if(!live||live.hidden||!live.superlayer||live.superlayer.hidden||live.superlayer.opacity<.99||
       [layer animationForKey:glyphVisibilityKey279])return 0;
    return wcdCarrier281(layer.opacity,live.opacity);
}
static void profileKeepPair279(WCDGlobalGlassBar544 *state,UIViewController *page,
                               UIImageView *a,UIImageView *b,CALayer *left,CALayer *right,unsigned depth,BOOL presented){
    glyphPaired279++;glyphDepth279=depth;
    CFTimeInterval now=CACurrentMediaTime();
    double age=state.settledProfile274==page&&state.glyphSettledAt279>0?now-state.glyphSettledAt279:-1;
    CALayer *x=presented?left.presentationLayer:left,*y=presented?right.presentationLayer:right;
    if(!x||!y||(presented&&(profileCarrier281(left)!=2||profileCarrier281(right)!=2))||
       !profileDrop279(profileRenewal276(state,page.navigationItem),age,
                       x.hidden,y.hidden,x.opacity,y.opacity)||
       !a||!b||a==b||a.window!=state.bar.window||b.window!=a.window||
       a.isAnimating||b.isAnimating||a.highlighted||b.highlighted||
       (!a.image&&!a.layer.contents)||(!b.image&&!b.layer.contents)||
       !goodRect(a.bounds)||!goodRect(b.bounds)||left.speed!=1||right.speed!=1||
       left.class!=right.class){
        glyphSkipped279++;profileRelease279(state);return;
    }
    state.glyphBrightAt280=0;
    BOOL same=state.glyphLeft279==left&&state.glyphRight279==right;
    BOOL active=same&&[left animationForKey:glyphVisibilityKey279]&&[right animationForKey:glyphVisibilityKey279];
    CFTimeInterval until=state.glyphBridgeUntil279;
    double duration=wcdBridge280(now,until,active);
    if(duration<=0)return;
    if(until>0)glyphRejoin280++;
    profileRelease279(state);
    // Share one CA clock and one expiry. No display observer, rescheduling,
    // copied pixels or writes to the native opacity/hidden model values.
    BOOL hidden=left.hidden;
    CAKeyframeAnimation *hold=[CAKeyframeAnimation animationWithKeyPath:hidden?@"hidden":@"opacity"];
    hold.values=hidden?@[@NO,@NO]:@[@1,@1];
    hold.calculationMode=kCAAnimationDiscrete;
    hold.duration=duration;
    hold.removedOnCompletion=YES;
    state.glyphLeft279=left;state.glyphRight279=right;
    state.glyphBridgeUntil279=until>0?until:now+duration;
    hold.beginTime=[left convertTime:now fromLayer:nil];
    [left addAnimation:hold forKey:glyphVisibilityKey279];
    hold.beginTime=[right convertTime:now fromLayer:nil];
    [right addAnimation:hold forKey:glyphVisibilityKey279];
    glyphBridged279++;
    if(presented)liveGlyph281++;
    if(hidden)glyphHidden279++;
}
