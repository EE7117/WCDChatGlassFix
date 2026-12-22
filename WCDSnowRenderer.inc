#import "WCDRainRenderer297.inc"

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
                CGPathMoveToPoint(path,&tr,0,1.55); CGPathAddLineToPoint(path,&tr,0,9.05);
                CGPathMoveToPoint(path,&tr,0,1.55); CGPathAddLineToPoint(path,&tr,1.34,.775);
                for(int sign=-1;sign<=1;sign+=2){
                    CGPathMoveToPoint(path,&tr,0,4.65); CGPathAddLineToPoint(path,&tr,sign*2.7,6.7);
                    CGPathMoveToPoint(path,&tr,0,6.7); CGPathAddLineToPoint(path,&tr,sign*1.42,7.95);
                }
            }
            CGContextSetLineCap(c,kCGLineCapRound);
            if(!dark){
                CGContextSetRGBStrokeColor(c,.37,.55,.73,.68);
                CGContextSetLineWidth(c,2.10); CGContextAddPath(c,path); CGContextStrokePath(c);
            }
            CGContextSetRGBStrokeColor(c,.965,.99,1,1); CGContextSetLineWidth(c,1.10);
            CGContextAddPath(c,path); CGContextStrokePath(c); CGPathRelease(path);
        }else{
            CGFloat k=dark?.95:.65;
            CGFloat colors[]={.99,1,1,1, k,k+.035,MIN(1,k+.14),dark?.68:.75, .74,.89,1,0};
            CGFloat stops[]={0,type==WSN_SOFT?.16:(type==WSN_PUFF?.43:.77),1};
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

#import "WCDSnowReturn325.inc"

@interface WCDSnowOverlay291 : UIView {
@public
    WSWorld *_world;
    __weak UIWindow *_baseWindow;
    __weak UIViewController *_hostPage316;
    __weak UIView *_hostBody316,*_hostRoot316;
    BOOL _moving316;
    unsigned long _moves316;
    NSArray<WCDSnowSurface291 *> *_items;
    double _nextDiscovery,_nextBase,_deferred,_keyboardUntil;
    BOOL _resetFlights,_transit;
    unsigned long _plans,_checks,_flying,_pauses,_swaps,_resumed;
    unsigned long _saved325,_restored325,_rebuilt325;
    unsigned long _early327,_probes327,_rejoins327;
    unsigned long _dock328,_twins328,_wake328;
    unsigned long _menus329,_covers329,_returns329;
    double _nextPaint,_nextVideo;
    unsigned long _videoSkips,_videoEntries;
    BOOL _movie;
    __weak UIViewController *_videoPage;
@private
    CALayer *_sprites[WSN_COUNT],*_snowClip[WSN_SURFACES];
    CAShapeLayer *_snow[WSN_SURFACES],*_water[WSN_SURFACES],*_light[WSN_SURFACES];
    CAShapeLayer *_splash[WSN_SURFACES];
    UIImage *_rainTrail,*_waterDrop;
    NSArray<UIImage *> *_atlas;
    WSFlight292 _flights[WSN_FLAKES];
    WCDSnowSurface291 *_faces[WSN_SURFACES];
    CGRect _clip[WSN_SURFACES];
    CGFloat _alpha[WSN_SURFACES];
    CGSize _lastSize;
    __weak UIViewController *_page;
    __weak UIView *_body313;
    NSMutableArray<WCDSnowPage325 *> *_shelves325;
    NSArray *_route325;
    NSUInteger _lanes325[WSN_SURFACES];
    __weak UIViewController *_destination327;
    __weak UIView *_incomingBody327;
    __weak UIView *_incomingHost329;
    __weak UINavigationBar *_incomingBar329;
    BOOL _menu329,_cover329;
    WCDSnowPage325 *_arrival327;
    NSMutableArray<WCDSnowTrail327 *> *_trails327;
    unsigned _attempt327;
    BOOL _pending327;
    NSMutableArray<WCDSnowRest325 *> *_waiting325;
    __weak WCDSnowRest325 *_lateDock328[2];
    BOOL _manual,_hasPage,_crossed;
    WSSpan294 _lastSpan;
    unsigned _batch;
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
- (void)transition:(id<UIViewControllerTransitionCoordinator>)context page:(UIViewController *)page;
- (BOOL)follow316:(UIViewController *)front moving:(BOOL)moving;
- (void)clearSnow;
- (void)applyWeather:(WSConfig)config;
- (void)videoCover:(BOOL)covered;
- (BOOL)locallyAttached:(int)slot;
- (WCDSnowSurface291 *)faceAt:(int)index;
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
        // Keep the sprites above the tab bar even when the latter is reinserted
        // later. The native glass then never resamples the animated flakes.
        self.layer.zPosition=1;
#if DEBUG
        _samples=[CAShapeLayer layer]; _samples.fillColor=UIColor.systemTealColor.CGColor;
        _meter=[CATextLayer layer]; _meter.fontSize=13; _meter.foregroundColor=UIColor.systemTealColor.CGColor;
        [self.layer addSublayer:_samples]; [self.layer addSublayer:_meter];
#endif
    }
    return self;
}
- (void)dealloc {
    // Local caps have a parent outside the overlay. Their lifetime is
    // strictly that of this scene, also when Reduce Motion is switched on.
    for(int k=0;k<WSN_SURFACES;k++)[_snowClip[k] removeFromSuperlayer];
    for(WCDSnowTrail327 *trail in _trails327)[trail->cap removeFromSuperlayer];
    free(_world);
}
- (void)didMoveToWindow {
    [super didMoveToWindow];
    // Re-evaluate the visible content host after UIKit attaches or detaches it.
    if(_baseWindow&&!_moving316)
        [NSNotificationCenter.defaultCenter postNotificationName:wsHostChanged291 object:self];
}
- (void)layoutSubviews {
    [super layoutSubviews];
    if(!CGSizeEqualToSize(self.bounds.size,_lastSize)){
        _lastSize=self.bounds.size;
        _nextBase=_nextDiscovery=0;_resetFlights=YES;
    }
}
// Reuse the world, atlas and in-flight CA animations across presentations.
// Resolve ancestry only on an actual page/attachment change, never per sprite.
- (BOOL)follow316:(UIViewController *)front moving:(BOOL)moving {
    UIWindow *window=_baseWindow;
    UIView *root=window.rootViewController.viewIfLoaded;
    UIView *body=front.viewIfLoaded;
    BOOL attached=window&&self.window==window&&self.superview;
    if(attached&&moving)return YES;
    if(attached&&_hostPage316==front&&_hostBody316==body&&_hostRoot316==root&&body.window==window)return YES;
    UIView *host=wsHost316(window,front);
    if(!host)return NO;
    if(self.superview!=host){
        // The old field must never be drawn at its former coordinates in
        // the first frame of a new host. Switch owners before moving the canvas.
        _crossed=YES;
        [self transition:nil page:front];
        _moving316=YES;
        @try{
            self.frame=host.bounds;
            [host addSubview:self];
        }@finally{_moving316=NO;}
        _moves316++;
        _nextDiscovery=_nextBase=_nextVideo=0;
    }
    _hostPage316=body.window==window?front:nil;
    _hostBody316=body;_hostRoot316=root;
    return self.window==window;
}
- (void)prepareAtlas {
    BOOL dark=self.traitCollection.userInterfaceStyle==UIUserInterfaceStyleDark;
    CGFloat scale=self.traitCollection.displayScale;
    BOOL refresh=dark!=_dark||scale!=_displayScale;
    if(_world->config.weather!=WS297_SNOW&&(!_rainTrail||refresh)){
        _rainTrail=wsWaterTexture297(YES,dark,scale);
        _waterDrop=wsWaterTexture297(NO,dark,scale);
    }
    if(_atlas&&!refresh)return;
    _dark=dark; _displayScale=scale;
    NSMutableArray *a=[NSMutableArray array];
    for(int j=0;j<4;j++)[a addObject:wsTexture291(j,dark,scale)];
    _atlas=a;_resetFlights=YES;
    for(int k=0;k<WSN_SURFACES;k++){
        if(_snow[k])[self tint:_snow[k]];
        if(_water[k])[self tintWater:k];
    }
}
- (void)tint:(CAShapeLayer *)s {
    s.contentsScale=_displayScale;
    // Near-white snow with a desaturated blue-grey rim. Keep the existing
    // single path for every surface and do not tint the rain or sprite atlas.
    s.fillColor=[UIColor colorWithRed:_dark?.94:.984 green:_dark?.97:.992 blue:1 alpha:_dark?.73:.96].CGColor;
    s.strokeColor=[UIColor colorWithRed:.51 green:.59 blue:.70 alpha:_dark?.15:.50].CGColor;
    s.lineWidth=_dark?.26:.54;
}
- (void)tintWater:(int)k {
    CAShapeLayer *body=_water[k],*light=_light[k];
    body.contentsScale=light.contentsScale=_displayScale;
    body.fillColor=[UIColor colorWithRed:.42 green:.77 blue:1 alpha:_dark?.45:.36].CGColor;
    body.strokeColor=[UIColor colorWithRed:_dark?.67:.17 green:_dark?.86:.41
                                      blue:_dark?1:.65 alpha:_dark?.60:.52].CGColor;
    body.lineWidth=.47;
    light.fillColor=nil;
    light.strokeColor=[UIColor colorWithWhite:1 alpha:_dark?.86:.95].CGColor;
    light.lineCap=kCALineCapRound;light.lineWidth=.62;
    CAShapeLayer *spark=_splash[k];
    spark.contentsScale=_displayScale;
    spark.fillColor=[UIColor colorWithRed:.82 green:.94 blue:1 alpha:_dark?.68:.80].CGColor;
    spark.strokeColor=[UIColor colorWithRed:_dark?.89:.21 green:_dark?.96:.50
                                       blue:_dark?1:.73 alpha:_dark?.6:.54].CGColor;
    spark.lineWidth=.44;spark.lineJoin=kCALineJoinRound;
}
- (void)waterLayers:(int)k {
    // Keep the transient splash separate from the much slower bead paths.
    // Attaching to the existing cap inherits its keyboard and page motion.
    if(!_water[k]){
        _water[k]=[CAShapeLayer layer];_light[k]=[CAShapeLayer layer];
        _splash[k]=[CAShapeLayer layer];
        _water[k].anchorPoint=_light[k].anchorPoint=_splash[k].anchorPoint=CGPointZero;
        [_snow[k] addSublayer:_water[k]];[_snow[k] addSublayer:_light[k]];
        [_snow[k] addSublayer:_splash[k]];
        [self tintWater:k];
    }
    CGRect b=_snow[k].bounds;
    if(!CGRectEqualToRect(_water[k].bounds,b)){
        _water[k].bounds=_light[k].bounds=_splash[k].bounds=b;
        _water[k].position=_light[k].position=_splash[k].position=b.origin;
    }
}
- (void)makeCap:(int)k {
    CALayer *box=_snowClip[k]=[CALayer layer];
    CAShapeLayer *cap=_snow[k]=[CAShapeLayer layer];
    box.anchorPoint=CGPointZero;
    cap.anchorPoint=CGPointZero;
    cap.lineJoin=kCALineJoinRound;
    [self tint:cap];
    [box addSublayer:cap];
}
// The same navigation bar can serve two controllers. Index by live page
// identity first. For a rebuilt controller verify the route and each rim.
- (void)park325 {
    UIViewController *page=_page;
    UIView *body=_body313;
    if((!_route325&&(!page||!body||body!=page.viewIfLoaded))||_world->config.weather==WS297_RAIN)return;
    NSMutableArray<WCDSnowRest325 *> *rims=nil;
    for(int k=0;k<WSN_SURFACES;k++){
        WSSurface *s=&_world->surfaces[k];
        WCDSnowSurface291 *f=_faces[k];
        if(!s->loaded||!s->n||!f||f.toast318||(!f.anchor&&!_lanes325[k]))continue;
        WCDSnowRest325 *r=[WCDSnowRest325 new];
        r->hint=f;
        r->lane=_lanes325[k];r->anchor=f.anchor;r->part=f.part;r->role=f.role;
        r->interior=f.interior;r->local=f.rect;r->width=s->width;
        if(f.mount&&f.mount!=f.anchor&&f.mount!=body&&!objc_getAssociatedObject(f.mount,&wsCanvas327))
            r->carrier=f.mount;
        r->heights=[NSData dataWithBytes:s->height length:s->n*sizeof(double)];
        if(!rims)rims=[NSMutableArray array];
        [rims addObject:r];_saved325++;
    }
    // A second push may precede discovery of a late-mounted return control.
    for(WCDSnowRest325 *r in _waiting325){
        if(rims.count>=WSN_SURFACES)break;
        if(!r->lane&&!r->anchor&&!r->carrier)continue;
        if(!rims)rims=[NSMutableArray array];
        [rims addObject:r];
    }
    if(!rims.count)return;
    WCDSnowPage325 *entry=[WCDSnowPage325 new];
    entry->owner=page;entry->body=body;entry->route=_route325;entry->rims=rims;
    if(!_shelves325)_shelves325=[NSMutableArray array];
    // At most 12 x 24 x 1024 doubles, normally a few KB per page.
    [_shelves325 addObject:entry];
    if(_shelves325.count>12)[_shelves325 removeObjectAtIndex:_shelves325.firstObject==_arrival327?1:0];
}
// Peek without taking the cache from a destination that may be cancelled.
- (WCDSnowPage325 *)shelf327:(UIViewController *)page route:(NSArray *)route {
    WCDSnowPage325 *match=nil;
    for(WCDSnowPage325 *entry in _shelves325.reverseObjectEnumerator){
        UIViewController *owner=entry->owner;
        if(owner==page&&entry->body==page.viewIfLoaded)return entry;
        if(match||!route||![entry->route isEqual:route]||
           (owner!=page&&(owner.viewIfLoaded.window||owner.navigationController.viewIfLoaded.window)))continue;
        match=entry;
    }
    return match;
}
- (void)take325:(UIViewController *)page {
    if(!page||!_body313||!_world->config.accumulate||_world->config.weather==WS297_RAIN)return;
    _route325=wsRoute325(page);
    if(_waiting325.count)return;
    WCDSnowPage325 *entry=[self shelf327:page route:_route325];
    if(entry){
        _waiting325=entry->rims;
        for(WCDSnowRest325 *r in _waiting325){
            if(r->lane>=1&&r->lane<=2&&r->hint.dock328)_lateDock328[r->lane-1]=r;
        }
        [_shelves325 removeObjectIdenticalTo:entry];
    }
}
static WCDSnowRest325 *wsMatchRest327(NSArray<WCDSnowRest325 *> *rims,WCDSnowSurface291 *f,
                                      NSUInteger lane,BOOL *rebuilt){
    UIView *v=f.anchor;
    if(!v||f.toast318)return nil;
    WCDSnowRest325 *match=nil;
    BOOL ambiguous=NO;
    for(WCDSnowRest325 *r in rims){
        if(r->part!=f.part||r->role!=f.role||r->interior!=f.interior||
           (!f.part&&!CGRectEqualToRect(r->local,f.rect)))continue;
        UIView *old=r->anchor,*carrier=r->carrier;
        if(old==v||(carrier&&carrier==f.mount&&v.superview==carrier&&!old.window)){
            *rebuilt=NO;return r;
        }
        if(!r->lane||r->lane!=lane)continue;
        // A replaced container can still be attached behind the visible one.
        // Only the two dedicated, uniquely discovered dock roles may switch.
        if(old.window&&!(lane<=2&&f.dock328&&r->hint.dock328&&
           f.dockClass328&&f.dockClass328==r->hint.dockClass328&&v.window==old.window))continue;
        if(match)ambiguous=YES;
        match=r;
    }
    *rebuilt=YES;
    return ambiguous?nil:match;
}
- (void)resume325:(WCDSnowSurface291 *)f slot:(int)k {
    if(!_body313)return;
    BOOL rebuilt=NO;
    WCDSnowRest325 *r=wsMatchRest327(_waiting325,f,_lanes325[k],&rebuilt);
    if(!r)return;
    if(wsResume325(_world,&_world->surfaces[k],r->width,r->heights.bytes,r->heights.length)){
        _restored325++;_rebuilt325+=rebuilt;
    }
    if(r->lane>=1&&r->lane<=2)_lateDock328[r->lane-1]=nil;
    [_waiting325 removeObjectIdenticalTo:r];
}
- (void)bind:(WCDSnowSurface291 *)face slot:(int)k {
    WCDSnowSurface291 *old=_faces[k];
    if(!old&&!face)return;
    BOOL sameDock=k<2&&old.dock328&&face.dock328&&old.dockClass328&&
                  old.dockClass328==face.dockClass328&&old.shape==face.shape;
    if(!face||(!sameDock&&old.anchor!=face.anchor)||old.part!=face.part||old.role!=face.role||
       old.interior!=face.interior||(!face.part&&!CGRectEqualToRect(old.rect,face.rect))){
        _lanes325[k]=wsLane325(face,_page,k,_manual);
        // This slot can be reassigned while debris from its previous owner
        // is still airborne. Those particles may land on the replacement.
        if(old){
            for(int p=WSN_FLAKES;p<WSN_COUNT;p++)
                if(_world->particles[p].source==k)_world->particles[p].source=-1;
            WSSurface *previous=&_world->surfaces[k];
            _world->rainOut+=previous->water.film;
            for(int j=0;j<previous->water.count;j++)_world->rainOut+=previous->water.beads[j].mass;
            memset(previous,0,sizeof(WSSurface));
            if(_snowClip[k]){
                _snowClip[k].hidden=YES; _snow[k].path=nil;
                _water[k].path=_light[k].path=_splash[k].path=nil;
                [_snowClip[k] removeFromSuperlayer];
            }
        }
    }
    if(face&&_waiting325.count&&!_world->surfaces[k].loaded)[self resume325:face slot:k];
    _faces[k]=face;
}
- (void)discover:(double)now {
    _checks++;
    if(!_route325)[self take325:_page];
    UIView *root=self.superview;
    NSArray *custom=[wsCustom291 objectForKey:root];
    if(_manual!=(custom!=nil)){
        for(int k=0;k<WSN_SURFACES;k++)[self bind:nil slot:k];
        _items=nil; _manual=custom!=nil; _nextBase=0;
    }
    if(custom){
        for(int k=0;k<WSN_SURFACES;k++){
            WCDSnowSurface291 *face=k<custom.count?custom[k]:nil;
            [self bind:wsOwns313(face.anchor,_page,root)?face:nil slot:k];
        }
        _nextDiscovery=now+.65;return;
    }
    if(now>=_nextBase||(_items.count&&!_items.firstObject.anchor.window)){
        _items=wsDiscover291(root,_page);
        _nextBase=now+(_items.count?1.5:.8);
    }
    for(int k=0;k<2;k++)[self bind:k<_items.count?_items[k]:nil slot:k];
    NSArray<WCDSnowSurface291 *> *visible=wsGlass292(root,_items,_page);
    BOOL used[WSN_SURFACES]={0};
    // Registry order is not stable. Preserve each live view's own height
    // field even if a different card or button appears ahead of it.
    NSUInteger spare=WSN_SURFACES-2-visible.count;
    for(int k=2;k<WSN_SURFACES;k++){
        UIView *v=_faces[k].anchor;
        if(!v){if(_faces[k])[self bind:nil slot:k];continue;}
        WCDSnowSurface291 *match=nil;
        for(NSUInteger j=0;j<visible.count;j++){
            if(!used[j]&&visible[j].anchor==v&&visible[j].part==_faces[k].part){
                match=visible[j];used[j]=YES;break;
            }
        }
        // An attached, uniquely identified search pill can scroll outside
        // the viewport and back. Do not discard its snow on a discovery tick.
        // Never reserve a slot at the expense of a visible rim or a reused row.
        if(!match&&spare&&_faces[k].channel325==91&&_world->surfaces[k].loaded&&
           v.window&&[wsSearchRims327 containsObject:v]&&wsOwns313(v,_page,root)){
            spare--;continue;
        }
        [self bind:match slot:k];
    }
    int slot=2;
    for(NSUInteger j=0;j<visible.count;j++){
        if(used[j])continue;
        while(slot<WSN_SURFACES&&_faces[slot])slot++;
        if(slot==WSN_SURFACES)break;
        [self bind:visible[j] slot:slot++];
    }
    _nextDiscovery=now+.48;
}
- (void)alignCap:(int)k origin:(CGPoint)origin clip:(CGRect)clip opacity:(CGFloat)alpha {
    WSSurface *s=&_world->surfaces[k];
    CALayer *box=_snowClip[k];
    WCDSnowSurface291 *face=_faces[k];
    UIView *mount=face.mount,*anchor=face.anchor;
    // A presentationLayer sample is already a displayed frame. Replaying its
    // position on the next commit leaves the snow behind a moving keyboard.
    // Put just the path into the non-clipping local coordinate system. CA
    // then applies the same ancestor animations to glass and cap atomically.
    BOOL local=NO;
    CGFloat ratio=1;
    if(!_transit&&mount&&(mount.window==self.window||(face.toast318&&wsToastWindow318(mount,self.window)))&&
       !mount.clipsToBounds&&!mount.layer.mask&&
       (mount==anchor||anchor.superview==mount)){
        CGRect r=face.placement;
        if(!CGRectIsEmpty(r)&&s->width>0&&r.size.width>=s->width*.5&&r.size.width<=s->width*2){
            // A pressed pill can be scaled by its ancestor. Undo that scale
            // once in local space, letting CA carry the path with the pill.
            ratio=r.size.width/s->width;
            local=YES;
            origin=r.origin;
            clip=CGRectMake(origin.x-ratio,origin.y-21*ratio,s->width+2,s->radius+23);
            alpha=anchor==mount?1:anchor.alpha;
        }
    }
    CALayer *parent=local?mount.layer:self.layer;
    if(box.superlayer!=parent){
        [box removeFromSuperlayer];
        if(local)[parent addSublayer:box];else [parent insertSublayer:box atIndex:0];
    }
    BOOL cropped=!local&&(CGRectGetMinX(clip)>origin.x+.01||CGRectGetMaxX(clip)<origin.x+s->width-.01);
    if(fabs(box.sublayerTransform.m11-ratio)>.0001)
        box.sublayerTransform=CATransform3DMakeScale(ratio,ratio,1);
    if(box.masksToBounds!=cropped)box.masksToBounds=cropped;
    if(!CGRectEqualToRect(box.frame,clip))box.frame=clip;
    if(fabs(box.opacity-alpha)>.001)box.opacity=alpha;
    CGRect bounds=CGRectMake(-1,-21,s->width+2,s->radius+23);
    if(!CGRectEqualToRect(_snow[k].bounds,bounds))_snow[k].bounds=bounds;
    CGPoint position=local?CGPointZero:CGPointMake(origin.x-clip.origin.x-1,origin.y-clip.origin.y-21);
    if(!CGPointEqualToPoint(_snow[k].position,position))_snow[k].position=position;
    if(box.hidden)box.hidden=NO;
}
#import "WCDSnowArrival327.inc"

// Preserve real water and snow across interactive cancellation, but do
// not freeze a splash in the air or replay it when a movie is closed.
- (void)retireSplashes298 {
    for(int k=0;k<WSN_SURFACES;k++){
        WSSurface *s=&_world->surfaces[k];
        if(!s->water.active&&!_splash[k].path)continue;
        s->water.active=0;
        _splash[k].path=nil;
        if(!wsHasCap297(s))_snowClip[k].hidden=YES;
    }
}
// Custom tab hosts may not expose a selected controller during dismissal.
// Only accept a unique attached child of that endpoint, never a sibling
// from a different tab, an unrelated sheet or a stale route match.
- (UIViewController *)target329:(UIViewController *)endpoint front:(UIViewController *)front {
    UIViewController *leaf=wsLeaf329(endpoint,front);
    if(!leaf||leaf!=endpoint||leaf==front||leaf==_page||!_shelves325.count||
       !endpoint.childViewControllers.count||!endpoint.viewIfLoaded.window)return leaf;
    UIViewController *candidate=nil;
    for(WCDSnowPage325 *entry in _shelves325){
        UIViewController *owner=entry->owner;
        UIView *body=entry->body;
        if(!owner||owner==endpoint||owner==_page||body!=owner.viewIfLoaded||
           !wsContains329(endpoint,owner)||body.window!=self.window||body.hidden||
           ![body isDescendantOfView:endpoint.viewIfLoaded])continue;
        UINavigationController *nav=owner.navigationController;
        if(nav&&nav.topViewController!=owner)continue;
        UIViewController *selected=owner.tabBarController.selectedViewController;
        if(selected&&!wsContains329(selected,owner))continue;
        if(candidate&&candidate!=owner)return leaf;
        candidate=owner;
    }
    return candidate?:leaf;
}
- (void)holdCovered329:(int)k host:(UIView *)host cache:(WSVisibility293 *)cache {
    WSSurface *s=&_world->surfaces[k];
    UIView *mount=_faces[k].mount;
    WCDSnowSurface291 *face=_faces[k];
    UIView *anchor=face.anchor;
    BOOL local=mount&&_snowClip[k].superlayer==mount.layer&&
               (anchor==mount||anchor.superview==mount);
    if(!anchor||anchor.window!=self.window||![anchor isDescendantOfView:host]||
       face.toast318||(!local&&_snowClip[k].superlayer!=self.layer)){
        _snowClip[k].hidden=YES;
    }else if(local){
        _snowClip[k].hidden=anchor.hidden||anchor.alpha<.01;
    }else{
        CGFloat radius=0,alpha=0;CGRect clip=CGRectNull;
        CGRect f=wsReadRect291(face,self,nil,cache,NO,&radius,&alpha,&clip);
        if(CGRectIsNull(f)||fabs(f.size.width-s->width)>1)_snowClip[k].hidden=YES;
        else [self alignCap:k origin:f.origin clip:clip opacity:alpha];
    }
}
// The snow overlay outlives the pages. During the slide, keep the old
// field frozen (including any pending edge mass). Move only the existing
// paths, clipped to the still exposed part of the owner, never over the
// incoming page. The same field can resume on interactive cancellation.
- (void)transition:(id<UIViewControllerTransitionCoordinator>)context page:(UIViewController *)page {
    UIViewController *source=[context viewControllerForKey:UITransitionContextFromViewControllerKey];
    UIViewController *target=[context viewControllerForKey:UITransitionContextToViewControllerKey];
    UIViewController *from=context?wsLeaf329(source,_page):nil;
    UIViewController *to=context?[self target329:target front:page]:nil;
    // Presenting a menu is not leaving the owner. Keep its regular simulation
    // running underneath the native popover on both show and dismiss.
    if(context&&page&&page==_page&&_body313==page.viewIfLoaded&&_body313.window==self.window&&
       ((to!=page&&wsPartial329(target,to,self.window))||
        (from!=page&&wsPartial329(source,from,self.window)))){
        if(!_menu329)_menus329++;
        _menu329=YES;
        if(!_transit)return;
        context=nil;
    }else _menu329=NO;
    if(context){
        if(!_transit){
            _transit=YES;_pauses++;
            [self retireSplashes298];
            _lastSpan=(WSSpan294){0,self.bounds.size.width};
        }
        if(!_world->config.accumulate)return;
        // Back-to-back push and pop can have no idle display tick in between.
        if(_hasPage&&from&&from!=_page&&to==page&&from!=to)_crossed=YES;
        [self arrive327:to from:from];
        BOOL hasSnow=NO;
        for(int k=0;k<WSN_SURFACES;k++){
            _world->surfaces[k].visible=false;
            hasSnow|=wsHasCap297(&_world->surfaces[k]);
        }
        if(!hasSnow)return;
        CALayer *canvas=nil;
        CGRect exposed=CGRectNull;
        BOOL measured=NO,leaving=from==_page&&!_crossed;
        BOOL reversing=_crossed&&to==_page&&to.viewIfLoaded==_body313;
        // A different presentation tree already occludes this whole canvas
        // (including the dock and navigation). A horizontal exposed span
        // would be empty for a sheet sliding vertically over the presenter.
        UIView *host=self.superview,*other=to.viewIfLoaded;
        BOOL separate=leaving&&host&&_body313&&[_body313 isDescendantOfView:host]&&
            other&&![other isDescendantOfView:host]&&![host isDescendantOfView:other]&&
            (other.window==self.window||source.presentingViewController||target.presentingViewController);
        if(separate&&!_cover329)_covers329++;
        _cover329=separate;
        WSVisibility293 cache[64]={0};
        for(int k=0;k<WSN_SURFACES;k++){
            WSSurface *s=&_world->surfaces[k];
            if(!wsHasCap297(s)||!_snowClip[k])continue;
            // Native page stacking already clips a local layer under the
            // incoming page. Do not replay the last presentation frame.
            UIView *mount=_faces[k].mount;
            if(separate){
                [self holdCovered329:k host:host cache:cache];
                continue;
            }
            if((leaving||reversing)&&mount&&mount.window==self.window&&_body313&&
               _snowClip[k].superlayer==mount.layer&&[mount isDescendantOfView:_body313]&&
               (_faces[k].anchor==mount||_faces[k].anchor.superview==mount))continue;
            if(!measured&&leaving){
                canvas=self.layer.presentationLayer;
                exposed=wsExitClip294(from,to,self,canvas,&_lastSpan);
                measured=YES;
            }
            CGFloat radius=0,alpha=0;
            CGRect clip=CGRectNull,f=CGRectNull;
            // A shared bar or a recycled rim can already belong to the
            // incoming controller. Only the source body can carry a path.
            if(!CGRectIsEmpty(exposed)&&[_faces[k].anchor isDescendantOfView:from.viewIfLoaded]){
                f=wsReadRect291(_faces[k],self,canvas,cache,YES,&radius,&alpha,&clip);
                clip=CGRectIntersection(clip,exposed);
            }
            if(CGRectIsNull(f)||!CGRectIntersectsRect(f,clip)||fabs(f.size.width-s->width)>1||
               CGRectGetMinY(f)<CGRectGetMinY(clip)-.5){
                _snowClip[k].hidden=YES;
                continue;
            }
            [self alignCap:k origin:f.origin clip:clip opacity:alpha];
        }
        return;
    }
    if(page==_destination327)for(WCDSnowTrail327 *t in _trails327){
        if(t->cap.superlayer&&!t->cap.hidden){_rejoins327++;break;}
    }
    BOOL changed=_hasPage&&(_crossed||page!=_page||_body313!=page.viewIfLoaded);
    if(changed){
        // Also handles an unanimated switch or two pushes between ticks.
        // A shared navigation item can have exactly the same view identity.
        _swaps++;
        if(_world->config.accumulate){
            [self park325];
            // Release only the shared solver slots and transient runoff.
            // The returning page's snow is consumed once, on real discovery.
            wsLeavePage294(_world);
            [self hideDeposits];
            _waiting325=nil;_route325=nil;
        }
        for(int k=0;k<WSN_SURFACES;k++)_faces[k]=nil;
        _items=nil;
    }else if(_transit&&_hasPage)_resumed++;
    if(_attempt327)[self finishArrival327];
    if(changed||_transit)_nextDiscovery=_nextBase=_nextPaint=0;
    if(!_hasPage||changed){
        _page=page;_body313=page.viewIfLoaded;wsPages313++;
        [self take325:page];
    }
    _hasPage=YES;
    _transit=_crossed=_cover329=NO;
}
- (WCDSnowSurface291 *)faceAt:(int)index { return _faces[index]; }
- (void)hideDeposits {
    [self finishArrival327];
    _lateDock328[0]=nil;_lateDock328[1]=nil;
    for(int k=0;k<WSN_SURFACES;k++)if(_snowClip[k]){
        _snowClip[k].hidden=YES; _snow[k].path=nil;
        _water[k].path=_light[k].path=_splash[k].path=nil;
        [_snowClip[k] removeFromSuperlayer];
    }
    for(int i=WSN_FLAKES;i<WSN_COUNT;i++)if(_sprites[i]&&!_sprites[i].hidden)_sprites[i].hidden=YES;
    _nextDiscovery=_nextPaint=0;
}
- (void)clearSnow {
    _waiting325=nil;_shelves325=nil;_route325=nil;
    wsClear293(_world);
    [self hideDeposits];
}
- (void)applyWeather:(WSConfig)config {
    if(_world->config.weather!=config.weather){
        [CATransaction begin];[CATransaction setDisableActions:YES];
        wsWeather297(_world,config.weather);
        _waiting325=nil;_shelves325=nil;_route325=nil;
        [self hideDeposits];
        for(int i=0;i<WSN_FLAKES;i++)if(_sprites[i]){
            [_sprites[i] removeAllAnimations];_sprites[i].hidden=YES;
        }
        if(config.weather==WS297_SNOW){
            _rainTrail=nil;_waterDrop=nil;
            for(int k=0;k<WSN_SURFACES;k++)if(_water[k]){
                [_water[k] removeFromSuperlayer];[_light[k] removeFromSuperlayer];
                [_splash[k] removeFromSuperlayer];
                _water[k]=_light[k]=_splash[k]=nil;
            }
        }
        _resetFlights=YES;_deferred=0;
        [CATransaction commit];
    }else if(_world->config.accumulate&&!config.accumulate)[self clearSnow];
    _world->config=config;
}
- (BOOL)locallyAttached:(int)k {
    CALayer *parent=_snowClip[k].superlayer;
    return parent&&parent!=self.layer&&!_snowClip[k].hidden;
}
- (void)videoCover:(BOOL)covered {
    _movie=covered;
    self.hidden=covered;
    if(covered){
        [self finishArrival327];
        _videoEntries++;
        [self retireSplashes298];
        for(int k=0;k<WSN_SURFACES;k++){
            if([self locallyAttached:k])[_snowClip[k] removeFromSuperlayer];
        }
        // Stop feeding the compositor while the recording is on screen.
        for(int k=0;k<WSN_FLAKES;k++)if(_sprites[k])[_sprites[k] removeAllAnimations];
    }else{
        _nextDiscovery=_nextBase=_nextPaint=_deferred=0;
        _resetFlights=YES;
    }
}
- (void)updateSurfaces:(double)now {
    WSWorld *w=_world;
    if(!w->config.accumulate||_transit)return;
    // UIKit may unhide/reinsert the real dock *after* the coordinator leaves.
    // Watch at most two known rims until the next scheduled base scan. Wake
    // discovery once on actual visibility, not every tick or after a timeout.
    if(_waiting325.count&&_nextBase>0){
        for(int k=0;k<2;k++){
            WCDSnowRest325 *r=_lateDock328[k];
            if(!r)continue;
            UIView *v=r->anchor;
            if(!v||now>=_nextBase){_lateDock328[k]=nil;continue;}
            if(v.hidden||!v.window||v.alpha<.015||CGRectIsEmpty(v.bounds)||
               !wsDockOwned328(v,_page,self.superview))continue;
            UIView *p=v.superview;
            while(p&&p!=self.superview&&!p.hidden&&p.alpha>=.015)p=p.superview;
            if(p!=self.superview||!CGRectIntersectsRect([v convertRect:v.bounds toView:self],self.bounds))continue;
            _lateDock328[k]=nil;
            _nextBase=_nextDiscovery=0;_wake328++;
            break;
        }
    }
    if(now>=_nextDiscovery)[self discover:now];
    BOOL movingKeyboard=now<_keyboardUntil;
    CGRect keyboard=!movingKeyboard?self.superview.keyboardLayoutGuide.layoutFrame:CGRectZero;
    BOOL raised=keyboard.size.height>self.superview.safeAreaInsets.bottom+1;
    WSVisibility293 cache[64]={0};
    CALayer *canvas=self.layer.presentationLayer;
    for(int k=0;k<WSN_SURFACES;k++){
        WSSurface *s=&w->surfaces[k];
        BOOL entering=!s->visible;
        s->visible=false;
        WCDSnowSurface291 *face=_faces[k];
        if(!face)continue;
        CGFloat radius=0,alpha=0;
        CGRect clip=CGRectZero;
        UIView *port=face.viewport;
        BOOL tracking=[port isKindOfClass:UIScrollView.class]&&
            (((UIScrollView *)port).dragging||((UIScrollView *)port).decelerating);
        // A local search carrier already inherits scrolling and bounce from
        // UIKit. Reading the last rendered frame delays visibility by one tick.
        BOOL moving=movingKeyboard||(!tracking&&face.channel325!=91&&wsHasCap297(s));
        if(face.part==WS295_MAIN&&!movingKeyboard){
            // Text/voice can switch without changing the bar bounds. Check
            // one known child, not its entire hierarchy, between discoveries.
            UIView *field=face.target;
            BOOL replaced=face.method==1&&(!field.window||field.hidden||field.alpha<.02||
                fabs(field.bounds.size.width-face.fieldWidth)>.5*face.rect.size.height);
            if(replaced||!CGSizeEqualToSize(face.measured,face.anchor.bounds.size))_nextDiscovery=0;
        }
        // On handoff the presentation tree can still be parked offscreen.
        // A local cap inherits the real animation, so start from model space.
        BOOL localEntry=entering&&face.dock328&&face.mount&&s->loaded;
        CGRect f=wsReadRect291(face,self,localEntry?nil:canvas,cache,moving,&radius,&alpha,&clip);
        if(CGRectIsNull(f)||(raised&&CGRectContainsPoint(keyboard,CGPointMake(CGRectGetMidX(f),CGRectGetMinY(f))))){
            _snowClip[k].hidden=YES; continue;
        }
        s->interior=face.interior;
        // Subpixel noise from scrolling is translation, not a new contour.
        if(fabs(f.size.width-s->width)<.25)f.size.width=s->width;
        if(fabs(radius-s->radius)<.25)radius=s->radius;
        // A 30 Hz paint can otherwise show the old long path across a new
        // gap for one refresh. Keep the mass, rebuild only the changed rim.
        if(s->width!=f.size.width||s->radius!=radius){
            if(s->loaded)_snow[k].path=nil;
            if(s->water.count)_water[k].path=_light[k].path=nil;
        }
        wsGeometry(w,s,f.origin.x,f.origin.y,f.size.width,radius);
        if(!s->visible){_snowClip[k].hidden=YES;continue;}
        s->visibleMin=MAX(s->visibleMin,CGRectGetMinX(clip));
        s->visibleMax=MIN(s->visibleMax,CGRectGetMaxX(clip));
        _clip[k]=clip; _alpha[k]=alpha;
    }
}
// Allocate the first cap only AFTER the solver accepts a visible impact.
// Place it in that same transaction. Empty rims need no compositing layers.
- (void)placeSnow:(double)now {
    if(!_world->config.accumulate||_transit)return;
    BOOL paint=now>=_nextPaint;
    if(paint)_nextPaint=now+1./30-.002;
    for(int k=0;k<WSN_SURFACES;k++){
        WSSurface *s=&_world->surfaces[k];
        if(!s->visible)continue;
        if(!s->water.active&&_splash[k].path)_splash[k].path=nil;
        if(!s->water.count&&s->water.dirty){
            _water[k].path=_light[k].path=nil;
            s->water.dirty=false;
        }
        if(!wsHasCap297(s)){
            if(_snowClip[k].superlayer){_snowClip[k].hidden=YES;[_snowClip[k] removeFromSuperlayer];}
            continue;
        }
        if(!_snowClip[k])[self makeCap:k];
        [self alignCap:k origin:CGPointMake(s->x,s->y) clip:_clip[k] opacity:_alpha[k]];
        BOOL wet=s->water.count&&(((s->water.dirty||s->dirty)&&paint)||!_water[k].path);
        if(wet||s->water.active)[self waterLayers:k];
        if(wet){
            wsPaintWater297(_water[k],_light[k],s);
            s->water.dirty=false;
        }
        if(s->water.active)wsPaintSplash298(_splash[k],s,_world->time);
        if(s->dirty&&(paint||!_snow[k].path)){
            CGPathRef path=wsSnowPath291(s);
            _snow[k].path=path;
            CGPathRelease(path);
            s->dirty=false;
        }
    }
}
- (void)render:(double)now elapsed:(double)dt gravity:(double)x shake:(double)shake {
    WSWorld *w=_world;
    if(!self.window||CGRectIsEmpty(self.bounds))return;
    // During a push or interactive pop, the compositor still moves the
    // flakes every display frame. Combine only the CPU-side steps.
    dt+=_deferred;
    if(_transit&&dt<1./30-.002&&!_resetFlights){
        _deferred=dt;
        return;
    }
    _deferred=0;
    wsResize(w,self.bounds.size.width,self.bounds.size.height);
    [self prepareAtlas];
    [self updateSurfaces:now];
#if DEBUG
    if(wsSim291)x=wsSim291==1?-.76:wsSim291==2?.76:0;
#endif
    if(w->config.gravity&&w->config.shake&&shake>.83)wsShake(w,shake-.35);
    wsAdvance(w,dt,x);
    [self placeSnow:now];
    _batch++;
    for(int i=0;i<WSN_COUNT;i++){
        WSParticle *p=&w->particles[i];
        if(!p->active){
            if(_sprites[i]&&!_sprites[i].hidden){
                _sprites[i].hidden=YES;
                if(i<WSN_FLAKES){
                    _flights[i].ready=false;
                    [_sprites[i] removeAllAnimations];
                }
            }
            continue;
        }
        BOOL chip=i>=WSN_FLAKES;
        bool birth=false;
        if(!chip){
            _flying++;
            WSFlight292 *flight=&_flights[i];
            if(dt>.09)flight->until=fmin(flight->until,w->time+(i%5)*WSN_DT);
            if(!wsReplan292(flight,p,w,_resetFlights,i+_batch,&birth))continue;
        }
        CALayer *layer=_sprites[i];
        if(!layer){
            layer=_sprites[i]=[CALayer layer];
            [self.layer addSublayer:layer];
        }
        if(layer.hidden)layer.hidden=NO;
        if(chip||birth){
            BOOL rain=p->type==WSN_RAIN;
            UIImage *tex=rain?_rainTrail:(chip&&p->type!=WSN_CHIP?_waterDrop:_atlas[chip?WSN_GRAIN:p->type]);
            if(layer.contents!=(__bridge id)tex.CGImage)layer.contents=(__bridge id)tex.CGImage;
            if(!chip){
                CGPoint anchor=CGPointMake(.5,rain?.95:.5);
                if(!CGPointEqualToPoint(layer.anchorPoint,anchor))layer.anchorPoint=anchor;
            }
            CGRect bounds=CGRectMake(0,0,rain?1.8+1.12*p->depth:p->size,p->size);
            if(!CGRectEqualToRect(layer.bounds,bounds))layer.bounds=bounds;
        }
        if(chip){
            layer.position=CGPointMake(p->x,p->y);
            layer.opacity=wsAlpha(p);
            continue;
        }
        WSPath292 plan;
        wsPredict292(&_flights[i],&plan,p,w,i);
        _plans++;
        CGMutablePathRef path=CGPathCreateMutable();
        CGPathMoveToPoint(path,NULL,plan.x[0],plan.y[0]);
        for(int j=1;j<plan.count;j++)CGPathAddLineToPoint(path,NULL,plan.x[j],plan.y[j]);
        double start=now-w->carry;
        CAKeyframeAnimation *move=[CAKeyframeAnimation animationWithKeyPath:@"position"];
        move.path=path; CGPathRelease(path);
        move.duration=plan.duration; move.beginTime=start;
        move.calculationMode=kCAAnimationLinear;
        layer.position=CGPointMake(plan.x[plan.count-1],plan.y[plan.count-1]);
        [layer addAnimation:move forKey:@"snow.flight"];
        if(birth){
            [layer removeAnimationForKey:@"snow.fade"];
            [layer removeAnimationForKey:@"snow.spin"];
            layer.opacity=p->opacity;
            double fadeTime=wsFade297(p);
            if(p->age<fadeTime){
                CABasicAnimation *fade=[CABasicAnimation animationWithKeyPath:@"opacity"];
                fade.fromValue=@(wsAlpha(p));fade.toValue=@(p->opacity);
                fade.duration=(fadeTime-p->age)/w->config.speed;
                fade.beginTime=start;
                [layer addAnimation:fade forKey:@"snow.fade"];
            }
            if(p->type!=WSN_CRYSTAL)layer.affineTransform=CGAffineTransformIdentity;
        }
        if(p->type==WSN_RAIN)layer.affineTransform=CGAffineTransformMakeRotation(plan.angle);
        if(p->type==WSN_CRYSTAL){
            CABasicAnimation *spin=[CABasicAnimation animationWithKeyPath:@"transform.rotation.z"];
            spin.fromValue=@(p->rotation);spin.toValue=@(plan.angle);
            spin.duration=plan.duration;spin.beginTime=start;
            layer.affineTransform=CGAffineTransformMakeRotation(plan.angle);
            [layer addAnimation:spin forKey:@"snow.spin"];
        }
    }
    _resetFlights=NO;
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
