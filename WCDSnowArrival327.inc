// Included in WCDSnowOverlay291. Projection and final restore use the same
// page and rim keys. Preview never consumes a shelf or changes particle mass.
- (void)finishArrival327 {
    for(WCDSnowTrail327 *trail in _trails327)[trail->cap removeFromSuperlayer];
    _trails327=nil;_arrival327=nil;_destination327=nil;_incomingBody327=nil;
    _attempt327=0;_pending327=NO;
}

static BOOL wsIncoming327(WCDSnowSurface291 *f,UIViewController *page,UIView *body,UIWindow *window){
    UIView *v=f.anchor;
    if(!v||v.window!=window||f.toast318||v.hidden||v.alpha<.01)return NO;
    if([v isKindOfClass:UIVisualEffectView.class]&&!((UIVisualEffectView *)v).effect)return NO;
    if([v isDescendantOfView:body])return YES;
    // Never put a destination's snow on a shared navigation bar. A real
    // tab bar can carry its own rim when it slides back with the root.
    UITabBarController *tabs=page.tabBarController;
    return !f.interior&&tabs.isViewLoaded&&!page.hidesBottomBarWhenPushed&&
           !tabs.tabBar.hidden&&[v isDescendantOfView:tabs.tabBar]&&
           !v.clipsToBounds&&!v.layer.mask&&![v isKindOfClass:UIVisualEffectView.class];
}
- (void)project327:(WCDSnowRest325 *)r face:(WCDSnowSurface291 *)f {
    for(WCDSnowTrail327 *t in _trails327){
        if(t->rest==r||(t->face.anchor==f.anchor&&t->face.part==f.part))return;
    }
    if(!_trails327)_trails327=[NSMutableArray array];
    WCDSnowTrail327 *t=[WCDSnowTrail327 new];
    t->rest=r;t->face=f;
    [_trails327 addObject:t];
}
// Use live anchors on a pop. Only a recreated or missing control needs a
// bounded discovery pass. Never walk the view tree on each display tick.
- (void)prepareArrival327:(UIViewController *)page body:(UIView *)body {
    if(!_arrival327){
        _arrival327=[self shelf327:page route:wsRoute325(page)];
        if(!_arrival327){_pending327=YES;return;}
    }
    NSMutableArray *missing=[_arrival327->rims mutableCopy];
    for(WCDSnowTrail327 *t in _trails327)[missing removeObjectIdenticalTo:t->rest];
    BOOL live=_arrival327->owner==page&&_arrival327->body==body;
    for(WCDSnowRest325 *r in _arrival327->rims){
        WCDSnowSurface291 *f=r->hint;
        if(!live||!wsIncoming327(f,page,body,self.window))continue;
        if(f.method==1&&f.part&&!f.target.window)continue;
        [self project327:r face:f];
        [missing removeObjectIdenticalTo:r];
    }
    BOOL needsGlass=NO,needsBar=NO;
    for(WCDSnowRest325 *r in missing){
        if(r->lane==1||r->lane==2)needsBar=YES;
        else if(r->lane&&(r->lane<30||r->lane>90))needsGlass=YES;
    }
    if(!needsGlass&&!needsBar){_pending327=NO;return;}
    UIView *root=self.superview;
    NSArray *custom=[wsCustom291 objectForKey:root];
    NSArray *base=custom?custom:(needsBar?wsDiscover291(root,page):@[]);
    NSArray *glass=custom||!needsGlass?nil:wsGlass292(root,base,page);
    _probes327++;
    for(NSUInteger i=0;i<base.count+glass.count&&missing.count;i++){
        BOOL primary=i<base.count;
        WCDSnowSurface291 *f=primary?base[i]:glass[i-base.count];
        if(!wsIncoming327(f,page,body,self.window))continue;
        NSUInteger lane=wsLane325(f,page,primary?(int)i:2,custom!=nil);
        BOOL rebuilt=NO;
        WCDSnowRest325 *r=wsMatchRest327(missing,f,lane,&rebuilt);
        if(!r)continue;
        [self project327:r face:f];
        [missing removeObjectIdenticalTo:r];
    }
    _pending327=missing.count!=0;
}
- (void)arrive327:(UIViewController *)page from:(UIViewController *)from {
    UIView *body=page.viewIfLoaded;
    if(_destination327!=page||_incomingBody327!=body)[self finishArrival327];
    if(!page||page==from||page==_page||!body||body.window!=self.window||
       !_shelves325.count||_world->config.weather==WS297_RAIN||coldWaiting326(page)){
        if(_arrival327)[self finishArrival327];
        return;
    }
    _destination327=page;_incomingBody327=body;
    if(!_attempt327||(_pending327&&_attempt327==3))[self prepareArrival327:page body:body];
    if(_attempt327<4)_attempt327++;
    if(!_trails327.count)return;
    WSVisibility293 cache[64]={0};
    WSSurface *scratch=NULL;
    for(WCDSnowTrail327 *t in _trails327){
        WCDSnowSurface291 *f=t->face;
        UIView *v=f.anchor,*parent=f.mount;
        if(!wsIncoming327(f,page,body,self.window)){t->cap.hidden=YES;continue;}
        if(!parent||parent.layer.mask||parent.clipsToBounds||
           (parent!=v&&v.superview!=parent)){
            parent=(!v.clipsToBounds&&!v.layer.mask&&![v isKindOfClass:UIVisualEffectView.class]&&
                    ![v isKindOfClass:UIScrollView.class])?v:body;
        }
        // Coordinates stay in the destination tree. Its native animation,
        // z-order, opacity and interactive reversal apply to the path too.
        CGRect local=f.part?wsPartRect295(f,v,nil):(CGRectIsNull(f.rect)?v.bounds:f.rect);
        if(!goodRect(local)){t->cap.hidden=YES;continue;}
        CGRect b=parent==v?local:[v convertRect:local toView:parent];
        CGFloat opacity=parent==v?1:parent==body?wsVisibility293(v,body,cache):v.alpha;
        if(!goodRect(b)||b.size.width<3||opacity<.02||
           (parent==body&&(!CGRectIntersectsRect(b,body.bounds)||CGRectGetMinY(b)<CGRectGetMinY(body.bounds)))){
            t->cap.hidden=YES;continue;
        }
        CGFloat half=MIN(b.size.width,b.size.height)*.5;
        CGFloat radius=f.shape==WCDSnowRounded291?MIN(half,f.radius*b.size.height/MAX(1,local.size.height)):half;
        if(!t->cap||fabs(t->width-b.size.width)>.25||fabs(t->radius-radius)>.25){
            if(!scratch)scratch=calloc(1,sizeof(*scratch));
            else memset(scratch,0,sizeof(*scratch));
            WCDSnowRest325 *r=t->rest;
            if(!scratch||!wsReadRest327(scratch,r->width,r->heights.bytes,r->heights.length))continue;
            scratch->interior=f.interior;
            wsGeometry(_world,scratch,0,0,b.size.width,radius);
            if(!scratch->visible)continue;
            if(!t->cap){
                t->cap=[CAShapeLayer layer];t->cap.anchorPoint=CGPointZero;
                t->cap.lineJoin=kCALineJoinRound;[self tint:t->cap];
                _early327++;
            }
            t->width=b.size.width;t->radius=radius;
            t->cap.bounds=CGRectMake(-1,-21,t->width+2,t->radius+23);
            CGPathRef path=wsSnowPath291(scratch);
            t->cap.path=path;CGPathRelease(path);
        }
        CGPoint position=CGPointMake(b.origin.x-1,b.origin.y-21);
        if(!CGPointEqualToPoint(t->cap.position,position))t->cap.position=position;
        if(fabs(t->cap.opacity-opacity)>.001)t->cap.opacity=opacity;
        if(t->cap.superlayer!=parent.layer)[parent.layer addSublayer:t->cap];
        if(t->cap.hidden)t->cap.hidden=NO;
    }
    free(scratch);
}
