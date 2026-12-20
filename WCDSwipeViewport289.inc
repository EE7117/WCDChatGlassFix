// When the row is stationary and its glass lives outside the cell, use the
// row itself as a viewport. Neither spring velocity nor a stale presentation
// sample can translate its edge. Sampling affects only the feather width.
static NSUInteger fixedMounts289,fixedTransfers289,fixedRest289,fixedTicks289,fixedInterrupts289;

static CGRect swipeViewportBand289(CGRect row,CGRect card,BOOL *top,BOOL *bottom){
    // Keep the leading edge even while the model and presentation layers
    // momentarily agree during an interruption. Only the width varies.
    CGFloat ignored=0;
    CGRect band=swipeBand285(row,card,1,&ignored);
    return goodRect(band)?swipeInterior287(band,card,top,bottom):CGRectZero;
}

static CGFloat swipeFeather289(CGFloat travel,CGFloat prior,double elapsed){
    CGFloat t=MIN(1,MAX(0,travel)/18.);
    CGFloat target=2.25+13.75*t*t*(3-2*t);
    if(prior<=0)return target;
    CGFloat step=MIN(6,MAX(0,elapsed)*300);
    return prior+MIN(step,MAX(-step,target-prior));
}

static BOOL swipeQuiet289(CGFloat model,CGFloat shown,BOOL animating,CGFloat feather,unsigned *frames){
    if(animating||!isfinite(shown)||fabs(model)>.25||fabs(shown)>.25||feather>2.26)*frames=0;
    else if(*frames<3)(*frames)++;
    return *frames>=3;
}

@interface WCDSwipeViewport289 : NSObject
@property(nonatomic,weak) CALayer *owner;
@property(nonatomic,strong) CALayer *mask;
@property(nonatomic,strong) CAGradientLayer *edge;
@property(nonatomic,strong) CALayer *body;
@property(nonatomic) CGFloat feather;
@property(nonatomic) CGFloat fraction;
@property(nonatomic) unsigned quiet;
@property(nonatomic) BOOL returning;
@property(nonatomic) CFTimeInterval lastTick;
- (void)clear;
- (void)install:(CALayer *)owner row:(CGRect)row band:(CGRect)band radius:(CGFloat)radius corners:(CACornerMask)corners;
@end
@implementation WCDSwipeViewport289
- (void)clear {
    if(_mask&&_owner.mask==_mask){_owner.mask=nil;fadeReleases285++;}
    _owner=nil;
}
- (void)dealloc {if(NSThread.isMainThread)[self clear];}
- (void)install:(CALayer *)owner row:(CGRect)row band:(CGRect)band radius:(CGFloat)radius corners:(CACornerMask)corners {
    if(!owner||(owner.mask&&owner.mask!=_mask))return;
    if(!_mask){
        _mask=[CALayer layer];_edge=[CAGradientLayer layer];_body=[CALayer layer];
        _edge.startPoint=CGPointMake(0,.5);_edge.endPoint=CGPointMake(1,.5);
        id black=(__bridge id)UIColor.blackColor.CGColor;
        _edge.colors=@[(__bridge id)UIColor.clearColor.CGColor,
            (__bridge id)[UIColor colorWithWhite:0 alpha:.16].CGColor,
            (__bridge id)[UIColor colorWithWhite:0 alpha:.84].CGColor,black,black];
        _edge.cornerCurve=kCACornerCurveContinuous;
        _body.backgroundColor=UIColor.blackColor.CGColor;
        [_mask addSublayer:_edge];[_mask addSublayer:_body];
    }
    // Only the narrow left strip has a curved cutoff. Keep the right
    // action glass, its shadow and the rest of the row fully opaque.
    CGRect extent=CGRectMake(row.origin.x,row.origin.y-32,row.size.width+32,row.size.height+64);
    CGRect local=CGRectOffset(band,-extent.origin.x,-extent.origin.y);
    CGFloat solid=local.origin.x+MAX(18,radius+1);
    CGRect body=CGRectMake(solid,0,extent.size.width-solid,extent.size.height);
    if(!CGRectEqualToRect(_mask.frame,extent))_mask.frame=extent;
    if(!CGRectEqualToRect(_edge.frame,local))_edge.frame=local;
    if(!CGRectEqualToRect(_body.frame,body))_body.frame=body;
    if(_edge.maskedCorners!=corners||_edge.cornerRadius!=radius){
        _edge.maskedCorners=corners;_edge.cornerRadius=radius;_edge.masksToBounds=radius>0;
    }
    CGFloat f=_feather/local.size.width;
    if(_fraction!=f){
        _edge.locations=@[@0,@(f*.25),@(f*.75),@(f),@1];
        _fraction=f;
    }
    if(owner.mask!=_mask){_owner=owner;owner.mask=_mask;fixedMounts289++;swipeFades285++;}
}
@end
