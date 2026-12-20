// Geometry in the foreground's own coordinates. A moving contentView needs
// the inverse translation; a fixed recent-forward viewport does not.
static NSUInteger swipeFades285,forwardFades285,fadeReleases285,fadeConflicts285;

static CGRect swipeBand285(CGRect row,CGRect card,CGFloat travel,CGFloat *ramp){
    *ramp=0;
    if(!goodRect(row)||!goodRect(card)||!isfinite(travel)||travel<=.25||
       CGRectGetMinX(card)<CGRectGetMinX(row)-1||card.size.width<row.size.width*.60||
       CGRectGetMidY(row)<CGRectGetMinY(card)||CGRectGetMidY(row)>CGRectGetMaxY(card))return CGRectZero;
    CGFloat start=MAX(CGRectGetMinX(row),CGRectGetMinX(card))+1.5;
    CGFloat width=CGRectGetMaxX(row)-start;
    if(width<32)return CGRectZero;
    // At rest the avatar starts only four points inside the glass.
    // Match the recent-forward sample's 14.5 pt feather. Grow from
    // the resting avatar margin to avoid a jump on touch-down.
    *ramp=MIN(MIN(14.5,width*.15),2.5+travel*.75);
    return CGRectMake(start,row.origin.y,width,row.size.height);
}

// Live dragging commits the model and its mask together. During an actual
// position spring only, the model can already be at its destination.
static CGFloat swipeTravel286(CGFloat model,CGFloat shown,BOOL spring,BOOL withinLimit){
    if(spring&&withinLimit&&isfinite(shown)&&fabs(shown-model)>.25)return shown;
    return model;
}

// Wait for movement even when the strip arrived first. Stop on a quiet
// foreground, independently of whether the menu remains open.
static BOOL swipeFollow286(CGFloat travel,CGFloat model,double now,double idleUntil){
    return now<idleUntil||fabs(travel-model)>.25;
}

// A native position animation runs on the render server. The mask's
// position is already in the model's coordinates, so cancel only the
// animation's displacement, respecting both absolute and additive inputs.
static CGFloat swipeDelta287(CGFloat value,CGFloat destination,BOOL additive){
    return additive?-value:destination-value;
}

static BOOL swipeRest287(CGFloat model,CGFloat shown,BOOL paired){
    return !paired&&fabs(model)<=.25&&(!isfinite(shown)||fabs(shown)<=.25);
}

// During a cancellation the model may already be at rest before Core
// Animation publishes the returning presentation layer. Only distinct
// display ticks count as evidence of rest, never layout or KVO callbacks.
static CGFloat swipeReturn288(CGFloat shown,CGFloat previous,BOOL tick,unsigned *quiet){
    if(isfinite(shown)&&fabs(shown)>.25){
        *quiet=0;
        return MAX(0,shown);
    }
    if(tick){
        if(!isfinite(shown))*quiet=0;
        else if(*quiet<2)(*quiet)++;
    }
    return *quiet>=2?0:previous;
}

static CGFloat swipeLeft288(CGFloat boundsX,CGFloat rowX,CGFloat edge,CGFloat visibleTravel){
    return boundsX+(edge-rowX)+visibleTravel;
}

// Only the first and last rows share a curved edge with the card.
static CGRect swipeInterior287(CGRect band,CGRect card,BOOL *top,BOOL *bottom){
    CGFloat first=CGRectGetMinY(card)+1.5,last=CGRectGetMaxY(card)-1.5;
    *top=first>=CGRectGetMinY(band);
    *bottom=last<=CGRectGetMaxY(band);
    CGFloat y=MAX(first,CGRectGetMinY(band)),end=MIN(last,CGRectGetMaxY(band));
    return CGRectMake(band.origin.x,y,band.size.width,MAX(0,end-y));
}

static CGRect recentBand285(CGRect viewport,CGRect card,CGFloat margin,CGFloat *ramp){
    *ramp=0;
    if(!goodRect(viewport)||!goodRect(card)||!isfinite(margin)||
       CGRectGetMidY(viewport)<CGRectGetMinY(card)||CGRectGetMidY(viewport)>CGRectGetMaxY(card))return CGRectZero;
    CGFloat left=MAX(CGRectGetMinX(viewport),CGRectGetMinX(card)+1.5);
    CGFloat right=MIN(CGRectGetMaxX(viewport),CGRectGetMaxX(card)-1.5);
    if(right-left<viewport.size.width*.6)return CGRectZero;
    CGFloat inset=MAX(left-CGRectGetMinX(viewport),CGRectGetMaxX(viewport)-right);
    *ramp=MIN((right-left)*.15,MIN(20,MAX(8,margin-inset)));
    return CGRectMake(left,viewport.origin.y,right-left,viewport.size.height);
}

@interface WCDCardFade285 : NSObject
@property(nonatomic,weak) CALayer *owner;
@property(nonatomic,strong) CALayer *mask;
@property(nonatomic,strong) CAGradientLayer *gradient;
@property(nonatomic,strong) CALayer *header;
@property(nonatomic) CGFloat fraction;
- (void)clear;
- (void)apply:(UIView *)target band:(CGRect)band ramp:(CGFloat)width recent:(BOOL)recent;
@end

@implementation WCDCardFade285
- (void)clear {
    CALayer *layer=_owner;
    if(_mask&&layer.mask==_mask){layer.mask=nil;fadeReleases285++;}
    _owner=nil;
}
- (void)dealloc { if(NSThread.isMainThread)[self clear]; }
- (void)apply:(UIView *)target band:(CGRect)band ramp:(CGFloat)width recent:(BOOL)recent {
    CALayer *layer=target.layer;
    if(_owner!=layer)[self clear];
    if(!target.window||!goodRect(band)||!(width>0)||!CGRectIntersectsRect(target.bounds,band)){
        [self clear];return;
    }
    if(layer.mask&&layer.mask!=_mask){fadeConflicts285++;_owner=nil;return;}
    if(!_gradient){
        _gradient=[CAGradientLayer layer];
        _gradient.startPoint=CGPointMake(0,.5);
        _gradient.endPoint=CGPointMake(1,.5);
        id solid=(__bridge id)UIColor.blackColor.CGColor;
        id clear=(__bridge id)UIColor.clearColor.CGColor;
        id soft=(__bridge id)[UIColor colorWithWhite:0 alpha:.16].CGColor;
        id strong=(__bridge id)[UIColor colorWithWhite:0 alpha:.84].CGColor;
        _gradient.colors=recent?@[clear,soft,strong,solid,solid,strong,soft,clear]:@[clear,soft,strong,solid,solid];
        if(recent){
            // The heading is a sibling of the horizontal scroller.
            _mask=[CALayer layer];
            _header=[CALayer layer];
            _header.backgroundColor=UIColor.blackColor.CGColor;
            [_mask addSublayer:_header];
            [_mask addSublayer:_gradient];
        }else _mask=_gradient;
    }
    if(recent){
        if(!CGRectEqualToRect(_mask.frame,target.bounds))_mask.frame=target.bounds;
        band=CGRectOffset(band,-target.bounds.origin.x,-target.bounds.origin.y);
        CGRect header=CGRectMake(0,0,target.bounds.size.width,MAX(0,band.origin.y));
        if(!CGRectEqualToRect(_header.frame,header))_header.frame=header;
    }
    if(!CGRectEqualToRect(_gradient.frame,band))_gradient.frame=band;
    CGFloat t=width/band.size.width;
    if(t!=_fraction){
        _fraction=t;
        _gradient.locations=recent?@[@0,@(t*.25),@(t*.75),@(t),@(1-t),@(1-t*.75),@(1-t*.25),@1]:
                                    @[@0,@(t*.25),@(t*.75),@(t),@1];
    }
    if(layer.mask!=_mask){
        _owner=layer;
        layer.mask=_mask;
        if(recent)forwardFades285++;else swipeFades285++;
    }
}
@end
