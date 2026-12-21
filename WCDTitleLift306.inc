// UIKit highlighted state alone need not change the size of a glass button.
// Keep a single glass control, and move its contents and material together.
// The parent surface (hit contour) and navigation transition stay stationary.
static NSUInteger titleLift306,titleDrop306,titleTap306,titleReduced306;
static NSUInteger titleSample306,titleMoved306;
static CGFloat titleWidthDelta306;

@interface WCDTitleLift306 : UIView
- (void)raise306:(CGPoint)point;
- (void)lower306:(BOOL)tap;
- (void)reset306;
@end

@implementation WCDTitleLift306 {
    UIViewPropertyAnimator *_spring;
    CFTimeInterval _start;
    BOOL _raised;
    BOOL _releaseAtPeak;
}
- (void)stop306 {
    UIViewPropertyAnimator *old=_spring;
    _spring=nil;
    _releaseAtPeak=NO;
    // An interrupted UIKit property animator leaves the view at its current
    // position. Never remove the animations on the button or the bar.
    if(old.state==UIViewAnimatingStateActive)[old stopAnimation:YES];
}
- (void)reset306 {
    [self stop306];
    _raised=NO;
    if(!CGAffineTransformIsIdentity(self.transform))
        [UIView performWithoutAnimation:^{self.transform=CGAffineTransformIdentity;}];
}
- (void)didMoveToWindow {
    [super didMoveToWindow];
    if(!self.window)[self reset306];
}
- (void)animate306:(CGAffineTransform)target {
    [self stop306];
    __weak typeof(self) weakSelf=self;
    UIViewPropertyAnimator *spring=[[UIViewPropertyAnimator alloc]
        initWithDuration:_raised?.17:.33 dampingRatio:_raised?.88:.74
        animations:^{weakSelf.transform=target;}];
    spring.userInteractionEnabled=YES;
    __weak UIViewPropertyAnimator *owner=spring;
    [spring addCompletion:^(UIViewAnimatingPosition position){
        WCDTitleLift306 *view=weakSelf;
        if(!view||view->_spring!=owner)return;
        view->_spring=nil;
        if(view->_releaseAtPeak)[view lower306:NO];
    }];
    _spring=spring;
    [spring startAnimation];
}
- (void)raise306:(CGPoint)point {
    if(!self.window||self.hidden)return;
    if(UIAccessibilityIsReduceMotionEnabled()){
        titleReduced306++;
        [self reset306];
        return;
    }
    _releaseAtPeak=NO;
    if(_raised)return;
    CGRect box=self.bounds;
    CGFloat w=box.size.width,h=box.size.height;
    if(w<=0||h<=0)return;
    // Uniform magnification protects glyph proportions. Long chat names
    // gain at most 18 pt in width. Never resize the hit surface itself.
    CGFloat gain=MIN(.14,18/w);
    CGFloat bias=MAX(-1,MIN(1,(point.x-CGRectGetMidX(box))/(w*.5)));
    CGFloat dx=bias*MIN(2,w*gain*.22);
    _raised=YES;
    _start=CACurrentMediaTime();
    titleLift306++;
    [self animate306:CGAffineTransformMake(1+gain,0,0,1+gain,dx,0)];
}
- (void)lower306:(BOOL)tap {
    if(!_raised||(tap&&_releaseAtPeak))return;
    if(!self.window||UIAccessibilityIsReduceMotionEnabled()){[self reset306];return;}
    // A very short tap can end before the first display commit. Let that
    // spring reach its peak. Drag exits and cancellations reverse immediately.
    if(tap&&_spring.running&&CACurrentMediaTime()-_start<.065){
        _releaseAtPeak=YES;
        titleTap306++;
        return;
    }
    // One presentation sample at release, never a recurring frame observer.
    CALayer *visible=self.layer.presentationLayer;
    if(visible){
        titleSample306++;
        titleWidthDelta306=(visible.affineTransform.a-1)*self.bounds.size.width;
        if(titleWidthDelta306>1)titleMoved306++;
    }
    _raised=NO;
    titleDrop306++;
    [self animate306:CGAffineTransformIdentity];
}
@end

static void titleReport306(NSMutableString *out){
    [out appendFormat:@"title306 lift=%lu drop=%lu fastTap=%lu reduced=%lu sampled=%lu moved=%lu lastWidthDelta=%.2f\n",
        (unsigned long)titleLift306,(unsigned long)titleDrop306,(unsigned long)titleTap306,
        (unsigned long)titleReduced306,(unsigned long)titleSample306,(unsigned long)titleMoved306,
        titleWidthDelta306];
}
