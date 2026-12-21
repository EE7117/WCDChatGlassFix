// Read real UIControl events from our own title buttons. A hit-test query
// on a visual effect is not evidence that UIKit began tracking a press.
static NSUInteger titleButtons305,titleFallback305,titleBypass305;
static NSUInteger titleDown305,titleTrack305,titleHighlight305,titleUnhighlight305;
static NSUInteger titleExit305,titleEnter305,titleUpIn305,titleUpOut305,titleCancel305;

static WCDTitleLift306 *titleLiftForButton306(UIButton *button){
    UIView *parent=button.superview;
    return [parent isKindOfClass:WCDTitleLift306.class]?(WCDTitleLift306 *)parent:nil;
}

@interface WCDTitleEvents305 : NSObject
@end
@implementation WCDTitleEvents305
+ (void)down:(UIButton *)button event:(UIEvent *)event {
    titleDown305++;
    if(!button.tracking)return;
    titleTrack305++;
    WCDTitleLift306 *lift=titleLiftForButton306(button);
    UITouch *touch=[event touchesForView:button].anyObject;
    CGRect b=lift.bounds;
    CGPoint p=touch?[touch locationInView:lift.superview]:CGPointMake(CGRectGetMidX(b),CGRectGetMidY(b));
    [lift raise306:p];
}
+ (void)exit:(UIButton *)button {
    titleExit305++;
    [titleLiftForButton306(button) lower306:NO];
}
+ (void)enter:(UIButton *)button {titleEnter305++;}
+ (void)upInside:(UIButton *)button {
    titleUpIn305++;
    [titleLiftForButton306(button) lower306:YES];
}
+ (void)upOutside:(UIButton *)button {
    titleUpOut305++;
    [titleLiftForButton306(button) lower306:NO];
}
+ (void)cancel:(UIButton *)button {
    titleCancel305++;
    // A parent gesture may cancel the UIControl before the touch ends.
    [titleLiftForButton306(button) lower306:NO];
}
@end

// Same native configuration as the folded-chat back button. No primary
// command. The original navigation item remains the accessibility owner.
static UIButton *titleButton305(CGRect bounds){
    @try{
        UIButtonConfiguration *style=nativeStyle246();
        if(!style)return nil;
        style.cornerStyle=UIButtonConfigurationCornerStyleCapsule;
        style.contentInsets=NSDirectionalEdgeInsetsZero;
        UIButton *button=[UIButton buttonWithConfiguration:style primaryAction:nil];
        if(!button.configuration||!button.enabled||!button.userInteractionEnabled)return nil;
        button.frame=bounds;
        button.autoresizingMask=UIViewAutoresizingFlexibleWidth|UIViewAutoresizingFlexibleHeight;
        button.isAccessibilityElement=NO;
        button.accessibilityElementsHidden=YES;
        // UIKit alone owns the control's state and material. The surrounding
        // title animates separately without writing the button's transform.
        Class events=WCDTitleEvents305.class;
        [button addTarget:events action:@selector(down:event:) forControlEvents:UIControlEventTouchDown];
        [button addTarget:events action:@selector(exit:) forControlEvents:UIControlEventTouchDragExit];
        [button addTarget:events action:@selector(enter:) forControlEvents:UIControlEventTouchDragEnter];
        [button addTarget:events action:@selector(upInside:) forControlEvents:UIControlEventTouchUpInside];
        [button addTarget:events action:@selector(upOutside:) forControlEvents:UIControlEventTouchUpOutside];
        [button addTarget:events action:@selector(cancel:) forControlEvents:UIControlEventTouchCancel];
        __block BOOL prior=NO;
        button.configurationUpdateHandler=^(UIButton *sender){
            BOOL current=sender.highlighted;
            if(current==prior)return;
            prior=current;
            if(current)titleHighlight305++;else titleUnhighlight305++;
        };
        wsRememberButton292(button,0);
        titleButtons305++;
        return button;
    }@catch(__unused NSException *e){return nil;}
}

static void titleReport305(NSMutableString *out){
    [out appendFormat:@"title305 buttons=%lu fallback=%lu bypass=%lu down=%lu tracking=%lu highlight=%lu release=%lu exit=%lu enter=%lu upIn=%lu upOut=%lu cancel=%lu\n",
        (unsigned long)titleButtons305,(unsigned long)titleFallback305,(unsigned long)titleBypass305,
        (unsigned long)titleDown305,(unsigned long)titleTrack305,(unsigned long)titleHighlight305,
        (unsigned long)titleUnhighlight305,(unsigned long)titleExit305,(unsigned long)titleEnter305,
        (unsigned long)titleUpIn305,(unsigned long)titleUpOut305,(unsigned long)titleCancel305];
}
