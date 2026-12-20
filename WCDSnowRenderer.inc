// A sprite atlas per scene. The light-mode outline is baked into the texture,
// so neither shadows nor complex crystal branches are painted every frame.
static UIImage *wsTexture291(int type,BOOL dark,CGFloat scale){
    UIGraphicsImageRendererFormat *format=[UIGraphicsImageRendererFormat preferredFormat];
    format.scale=scale; format.opaque=NO;
    UIGraphicsImageRenderer *renderer=[[UIGraphicsImageRenderer alloc]initWithSize:CGSizeMake(20,20) format:format];
    return [renderer imageWithActions:^(UIGraphicsImageRendererContext *ctx){
        CGContextRef c=ctx.CGContext;
        CGContextTranslateCTM(c,10,10);
        if(type==WSN_CRYSTAL){
            CGMutablePathRef path=CGPathCreateMutable();
            for(int j=0;j<6;j++){
                CGAffineTransform tr=CGAffineTransformMakeRotation(j*M_PI/3);
                CGPathMoveToPoint(path,&tr,0,0); CGPathAddLineToPoint(path,&tr,0,8.8);
                for(int sign=-1;sign<=1;sign+=2){
                    CGPathMoveToPoint(path,&tr,0,4.6); CGPathAddLineToPoint(path,&tr,sign*2.35,6.65);
                }
            }
            CGContextSetLineCap(c,kCGLineCapRound);
            if(!dark){
                CGContextSetRGBStrokeColor(c,.37,.55,.73,.68);
                CGContextSetLineWidth(c,2.35); CGContextAddPath(c,path); CGContextStrokePath(c);
            }
            CGContextSetRGBStrokeColor(c,.965,.99,1,1); CGContextSetLineWidth(c,1.32);
            CGContextAddPath(c,path); CGContextStrokePath(c); CGPathRelease(path);
        }else{
            CGFloat k=dark?.95:.65;
            CGFloat colors[]={.99,1,1,1, k,k+.035,MIN(1,k+.14),dark?.68:.75, .74,.89,1,0};
            CGFloat stops[]={0,type==WSN_SOFT?.21:(type==WSN_PUFF?.52:.79),1};
            CGColorSpaceRef rgb=CGColorSpaceCreateDeviceRGB();
            CGGradientRef g=CGGradientCreateWithColorComponents(rgb,colors,stops,3);
            CGContextDrawRadialGradient(c,g,CGPointZero,0,CGPointZero,10,0);
            CGGradientRelease(g); CGColorSpaceRelease(rgb);
        }
    }];
}

static CGPathRef wsSnowPath291(const WSSurface *s) CF_RETURNS_RETAINED;
static CGPathRef wsSnowPath291(const WSSurface *s){
    CGMutablePathRef p=CGPathCreateMutable();
    double dx=s->dx;
    for(int a=0;a<s->n;){
        if(s->height[a]<.035){a++;continue;}
        int b=a;
        while(b+1<s->n && s->height[b+1]>=.035)b++;
        double x=a*dx;
        CGPathMoveToPoint(p,NULL,x,wsArc(s->width,s->radius,x));
        for(int j=a;j<=b;j++){
            double y=s->base[j]-s->height[j];
            double next=j==b?wsArc(s->width,s->radius,(b+1)*dx):s->base[j+1]-s->height[j+1];
            CGPathAddQuadCurveToPoint(p,NULL,(j+.5)*dx,y,(j+1)*dx,j==b?next:.5*(next+y));
        }
        for(int j=b;j>=a;j--){
            double y=j==a?wsArc(s->width,s->radius,x):.5*(s->base[j-1]+s->base[j]);
            CGPathAddQuadCurveToPoint(p,NULL,(j+.5)*dx,s->base[j]+.2,j*dx,y);
        }
        CGPathCloseSubpath(p);
        a=b+1;
    }
    return p;
}

static NSString *const wsHostChanged291=@"WCDGlass117.Snow.Host";
@interface WCDSnowOverlay291 : UIView {
@public
    WSWorld *_world;
    __weak UIWindow *_baseWindow;
    NSArray<WCDSnowSurface291 *> *_items;
    double _nextDiscovery;
@private
    CALayer *_sprites[WSN_COUNT],*_snowClip[WSN_SURFACES];
    CAShapeLayer *_snow[WSN_SURFACES];
    NSArray<UIImage *> *_atlas;
    BOOL _dark;
    CGFloat _displayScale;
#if DEBUG
    CAShapeLayer *_samples;
    CATextLayer *_meter;
    double _startTime;
    int _frameCount;
#endif
}
- (void)render:(double)now elapsed:(double)dt gravity:(double)x shake:(double)shake;
@end

#if DEBUG
static NSInteger wsSim291;
static BOOL wsBoundaries291;
#endif

@implementation WCDSnowOverlay291
- (instancetype)initWithFrame:(CGRect)rect {
    if((self=[super initWithFrame:rect])){
        _world=calloc(1,sizeof(WSWorld));
        if(!_world)return nil;
        wsInit(_world,arc4random(),wsDefaults());
        self.userInteractionEnabled=NO;
        self.accessibilityElementsHidden=YES;
        self.backgroundColor=UIColor.clearColor;
        self.opaque=NO;
        self.clipsToBounds=YES;
        self.autoresizingMask=UIViewAutoresizingFlexibleWidth|UIViewAutoresizingFlexibleHeight;
        for(int k=0;k<WSN_SURFACES;k++){
            CALayer *box=_snowClip[k]=[CALayer layer];
            box.masksToBounds=YES;
            CAShapeLayer *cap=_snow[k]=[CAShapeLayer layer];
            cap.anchorPoint=CGPointZero;
            cap.lineJoin=kCALineJoinRound;
            [box addSublayer:cap]; [self.layer addSublayer:box];
        }
#if DEBUG
        _samples=[CAShapeLayer layer]; _samples.fillColor=UIColor.systemTealColor.CGColor;
        _meter=[CATextLayer layer]; _meter.fontSize=13; _meter.foregroundColor=UIColor.systemTealColor.CGColor;
        [self.layer addSublayer:_samples]; [self.layer addSublayer:_meter];
#endif
    }
    return self;
}
- (void)dealloc { free(_world); }
- (void)didMoveToWindow {
    [super didMoveToWindow];
    // Full-screen presentations can temporarily detach the entire root view.
    // Keep the field, stop ticking while detached, and resume on attachment.
    if(_baseWindow)
        [NSNotificationCenter.defaultCenter postNotificationName:wsHostChanged291 object:self];
}
- (void)layoutSubviews { [super layoutSubviews]; _nextDiscovery=0; }
- (void)prepareAtlas {
    BOOL dark=self.traitCollection.userInterfaceStyle==UIUserInterfaceStyleDark;
    CGFloat scale=self.traitCollection.displayScale;
    if(_atlas&&dark==_dark&&scale==_displayScale)return;
    _dark=dark; _displayScale=scale;
    NSMutableArray *a=[NSMutableArray array];
    for(int j=0;j<4;j++)[a addObject:wsTexture291(j,dark,scale)];
    _atlas=a;
    for(int k=0;k<WSN_SURFACES;k++){
        CAShapeLayer *s=_snow[k];
        s.contentsScale=scale;
        s.fillColor=[UIColor colorWithRed:.95 green:.977 blue:1 alpha:dark?.73:.94].CGColor;
        s.strokeColor=[UIColor colorWithRed:.41 green:.57 blue:.76 alpha:dark?.13:.44].CGColor;
        s.lineWidth=dark?.26:.52;
    }
}
- (void)updateSurfaces:(double)now {
    WSWorld *w=_world;
    if(w->config.accumulate&&now>=_nextDiscovery){
        NSArray *found=wsDiscover291(self.superview);
        // A hidden or translating bar can return on the next frame. Keep its
        // weak binding until detached instead of waiting for another discovery.
        if(found.count||!_items.firstObject.anchor.window||[wsCustom291 objectForKey:self.superview])
            _items=found;
        _nextDiscovery=now+(found.count?1.4:.45);
    }
    CGRect keyboard=w->config.accumulate&&_items.count?
        self.superview.keyboardLayoutGuide.layoutFrame:CGRectZero;
    BOOL raised=keyboard.size.height>self.superview.safeAreaInsets.bottom+1;
    for(int k=0;k<WSN_SURFACES;k++){
        WSSurface *s=&w->surfaces[k];
        s->visible=false;
        CGFloat radius=0,alpha=0;
        CGRect clip=CGRectZero;
        CGRect f=w->config.accumulate&&k<_items.count?
            wsReadRect291(_items[k],self,&radius,&alpha,&clip):CGRectNull;
        if(CGRectIsNull(f)||(raised&&CGRectIntersectsRect(keyboard,f))){
            _snowClip[k].hidden=YES; continue;
        }
        BOOL initial=s->n==0;
        wsGeometry(w,s,f.origin.x,f.origin.y,f.size.width,radius);
        if(!s->visible){_snowClip[k].hidden=YES;continue;}
        if(initial)wsDust(w,s,_items[k].shape==WCDSnowCircle291?3.25:1.48);
        s->visibleMin=MAX(s->visibleMin,CGRectGetMinX(clip));
        s->visibleMax=MIN(s->visibleMax,CGRectGetMaxX(clip));
        CALayer *box=_snowClip[k];
        if(box.hidden)box.hidden=NO;
        if(!CGRectEqualToRect(box.frame,clip))box.frame=clip;
        if(fabs(box.opacity-alpha)>.001)box.opacity=alpha;
        CGRect bounds=CGRectMake(-1,-21,f.size.width+2,radius+23);
        if(!CGRectEqualToRect(_snow[k].bounds,bounds))_snow[k].bounds=bounds;
        CGPoint position=CGPointMake(f.origin.x-clip.origin.x-1,f.origin.y-clip.origin.y-21);
        if(!CGPointEqualToPoint(_snow[k].position,position))_snow[k].position=position;
    }
}
- (void)render:(double)now elapsed:(double)dt gravity:(double)x shake:(double)shake {
    WSWorld *w=_world;
    if(!self.window||CGRectIsEmpty(self.bounds))return;
    wsResize(w,self.bounds.size.width,self.bounds.size.height);
    [self prepareAtlas];
    [self updateSurfaces:now];
#if DEBUG
    if(wsSim291)x=wsSim291==1?-.76:wsSim291==2?.76:0;
#endif
    if(w->config.gravity&&w->config.shake&&shake>.83)wsShake(w,shake-.35);
    wsAdvance(w,dt,x);
    for(int j=0;j<WSN_SURFACES;j++){
        WSSurface *s=&w->surfaces[j];
        if(s->visible&&s->dirty){
            CGPathRef p=wsSnowPath291(s);
            _snow[j].path=p;
            CGPathRelease(p);
            s->dirty=false;
        }
    }
    for(int i=0;i<WSN_COUNT;i++){
        WSParticle *p=&w->particles[i];
        CALayer *layer=_sprites[i];
        if(!p->active){
            if(layer&&!layer.hidden)layer.hidden=YES;
            continue;
        }
        if(!layer){
            layer=_sprites[i]=[CALayer layer];
            [self.layer addSublayer:layer];
        }
        if(layer.hidden)layer.hidden=NO;
        UIImage *tex=_atlas[p->type==WSN_CHIP?WSN_GRAIN:p->type];
        if(layer.contents!=(__bridge id)tex.CGImage)layer.contents=(__bridge id)tex.CGImage;
        if(layer.bounds.size.width!=p->size)layer.bounds=CGRectMake(0,0,p->size,p->size);
        layer.position=CGPointMake(p->x,p->y);
        float alpha=wsAlpha(p);
        if(fabs(layer.opacity-alpha)>.001)layer.opacity=alpha;
        if(p->type==WSN_CRYSTAL)layer.affineTransform=CGAffineTransformMakeRotation(p->rotation);
    }
#if DEBUG
    _samples.hidden=_meter.hidden=!wsBoundaries291;
    if(wsBoundaries291){
        CGMutablePathRef path=CGPathCreateMutable();
        for(int k=0;k<WSN_SURFACES;k++){
            WSSurface *s=&w->surfaces[k]; if(!s->visible)continue;
            for(int j=0;j<s->n;j++){
                CGFloat px=s->x+(j+.5)*s->dx,py=s->y+s->base[j];
                CGPathAddRect(path,NULL,CGRectMake(px,py,1,1));
                CGPathAddEllipseInRect(path,NULL,CGRectMake(px,py-s->height[j],1.4,1.4));
            }
        }
        _samples.frame=self.bounds; _samples.path=path; CGPathRelease(path); _frameCount++;
        if(now-_startTime>=.5){
            int live=0;
            for(int i=0;i<WSN_COUNT;i++)live+=w->particles[i].active;
            _meter.contentsScale=_displayScale; _meter.frame=CGRectMake(14,self.safeAreaInsets.top+4,280,24);
            _meter.string=[NSString stringWithFormat:@"%.1f FPS   %d 粒子",_frameCount/(now-_startTime),live];
            _frameCount=0; _startTime=now;
        }
    }
#endif
}
@end
