// Included in WCDSnowOverlay291. Projection and final restore use the same
// page and rim keys. Preview never consumes a shelf or changes particle mass.
- (void)finishArrival327 {
    for(WCDSnowTrail327 *trail in _trails327)[trail->cap removeFromSuperlayer];
    _trails327=nil;_arrival327=nil;_destination327=nil;_incomingBody327=nil;
    _incomingHost329=nil;_incomingBar329=nil;
    _attempt327=0;_pending327=NO;
}

static BOOL wsIncoming327(WCDSnowSurface291 *f,UIViewController *page,UIView *body,UIView *root,UINavigationBar *bar){
    UIView *v=f.anchor;
    if(!v||v.window!=root.window||f.toast318||v.hidden||v.alpha<.01)return NO;
    if(f.method==1&&f.part&&!f.target.window)return NO;
    if(f.dock328){
        if(!wsDockOwned328(v,page,root))return NO;
        // A shared material may itself have no effect (outer container).
        // Its verified local parent, never the page canvas, owns the path.
        if(![v isDescendantOfView:body]){
            UIView *p=f.mount;
            return wsLocalDock328(p)&&(p==v||p==v.superview);
        }
    }else if([v isKindOfClass:UIVisualEffectView.class]&&!((UIVisualEffectView *)v).effect)return NO;
    if([v isDescendantOfView:body])return YES;
    // Only a verified navigation item of a separate stack may borrow its bar.
    // A shared push/pop bar still belongs to the active navigation transition.
    return bar&&f.channel325>=30&&f.channel325<=90&&bar.topItem==page.navigationItem&&
           !bar.hidden&&bar.window==root.window&&[v isDescendantOfView:bar];
}

// While the shared bar is tucked away, the incoming page can contain its
// own moving copy. Require the same non-generic shell, rim size and bottom
// position. Never paint at an old window coordinate or follow a tab lens.
static UIView *wsDockReplica328(WCDSnowTrail327 *t,UIView *body){
    Class type=t->rest->hint.dockClass328;
    if(!type||[body isKindOfClass:UIScrollView.class])return nil;
    UIView *copy=t->replica328;
    NSUInteger count=body.subviews.count;
    if(!t->checked328||count!=t->childCount328||(copy&&copy.superview!=body)){
        t->childCount328=count;t->checked328=YES;
        copy=nil;
        if(count<=40)for(UIView *child in body.subviews){
            if(child.class!=type||child==t->face.anchor)continue;
            if(copy){copy=nil;break;}
            copy=child;
        }
        t->replica328=copy;
    }
    if(!copy||copy.hidden||copy.alpha<.01||copy.window!=body.window)return nil;
    CGSize z=copy.bounds.size;
    CGFloat gap=CGRectGetMaxY(body.bounds)-CGRectGetMaxY(copy.frame);
    if(z.height<30||z.height>110||fabs(z.width-t->rest->width)>MAX(3,.1*t->rest->width)||
       gap>body.safeAreaInsets.bottom+z.height||gap< -z.height)return nil;
    return copy;
}
- (void)project327:(WCDSnowRest325 *)r face:(WCDSnowSurface291 *)f {
    for(WCDSnowTrail327 *t in _trails327){
        if(t->rest==r){
            if(t->face!=f){t->face=f;t->checked328=NO;}
            return;
        }
        if(f.anchor&&t->face.anchor==f.anchor&&t->face.part==f.part)return;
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
    UIView *root=_incomingHost329;
    NSMutableArray *missing=[_arrival327->rims mutableCopy];
    for(WCDSnowTrail327 *t in _trails327){
        t->checked328=NO;
        if(wsIncoming327(t->face,page,body,root,_incomingBar329))[missing removeObjectIdenticalTo:t->rest];
    }
    BOOL live=_arrival327->owner==page&&_arrival327->body==body;
    for(WCDSnowRest325 *r in _arrival327->rims){
        WCDSnowSurface291 *f=r->hint;
        if(!live||![missing containsObject:r])continue;
        // Keep a weak watch even when the first two probes see no window,
        // a hidden carrier or an incomplete composer. Visibility is rechecked
        // on the existing display tick without any further discovery passes.
        if(f.dock328||f.anchor)[self project327:r face:f];
        if(wsIncoming327(f,page,body,root,_incomingBar329))[missing removeObjectIdenticalTo:r];
    }
    BOOL needsGlass=NO,needsBar=NO;
    for(WCDSnowRest325 *r in missing){
        if(r->lane==1||r->lane==2)needsBar=YES;
        else if(r->lane&&(_incomingBar329||r->lane<30||r->lane>90))needsGlass=YES;
    }
    if(!needsGlass&&!needsBar){_pending327=NO;return;}
    NSArray *custom=[wsCustom291 objectForKey:root];
    NSArray *base=custom?custom:(needsBar?wsDiscover291(root,page):@[]);
    NSArray *glass=custom||!needsGlass?nil:wsGlass292(root,base,page);
    _probes327++;
    for(NSUInteger i=0;i<base.count+glass.count&&missing.count;i++){
        BOOL primary=i<base.count;
        WCDSnowSurface291 *f=primary?base[i]:glass[i-base.count];
        if(!wsIncoming327(f,page,body,root,_incomingBar329))continue;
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
    // A modal may enter in an independent stack. Look up its glass and
    // dock in that stack, not in the outgoing overlay's current superview.
    UIView *root=_incomingHost329;
    if(!root||root.window!=self.window||![body isDescendantOfView:root]){
        root=[body isDescendantOfView:self.superview]?self.superview:wsHost316(self.window,page);
        if(!root||![body isDescendantOfView:root])root=body;
        [self finishArrival327];
        _incomingHost329=root;
    }
    _destination327=page;_incomingBody327=body;
    UINavigationController *nav=page.navigationController;
    _incomingBar329=root!=self.superview&&nav&&nav!=from.navigationController&&
        nav.isViewLoaded&&nav.topViewController==page&&!nav.isNavigationBarHidden&&
        [nav.navigationBar isDescendantOfView:root]?nav.navigationBar:nil;
    if(!_attempt327||(_pending327&&_attempt327==3))[self prepareArrival327:page body:body];
    if(_attempt327<4)_attempt327++;
    if(!_trails327.count)return;
    WSVisibility293 cache[64]={0};
    WSSurface *scratch=NULL;
    for(WCDSnowTrail327 *t in _trails327){
        WCDSnowSurface291 *f=t->face;
        UIView *v=f.anchor,*parent=f.mount;
        UIView *copy=f.dock328&&!page.hidesBottomBarWhenPushed?wsDockReplica328(t,body):nil;
        if(copy){
            v=copy;
            parent=wsLocalDock328(copy)?copy:body;
        }else if(!wsIncoming327(f,page,body,root,_incomingBar329)){
            WCDSnowSurface291 *original=t->rest->hint;
            if(!f.dock328||f==original||!wsIncoming327(original,page,body,root,_incomingBar329)){
                t->cap.hidden=YES;continue;
            }
            t->face=f=original;v=f.anchor;parent=f.mount;
        }
        BOOL chrome=_incomingBar329&&!copy&&!f.dock328&&[v isDescendantOfView:_incomingBar329];
        if(chrome)parent=_incomingBar329;
        else if(!parent||parent.layer.mask||parent.clipsToBounds||
           (parent!=v&&v.superview!=parent)){
            parent=(!v.clipsToBounds&&!v.layer.mask&&![v isKindOfClass:UIVisualEffectView.class]&&
                    ![v isKindOfClass:UIScrollView.class])?v:body;
        }
        // Coordinates stay in the destination tree. Its native animation,
        // z-order, opacity and interactive reversal apply to the path too.
        CGRect local=f.part?wsPartRect295(f,v,nil):(CGRectIsNull(f.rect)?v.bounds:f.rect);
        if(!goodRect(local)){t->cap.hidden=YES;continue;}
        CGRect b=parent==v?local:[v convertRect:local toView:parent];
        CGFloat opacity=parent==v?1:(parent==body||chrome)?wsVisibility293(v,parent,cache):v.alpha;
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
                if(root!=self.superview)_returns329++;
            }
            t->width=b.size.width;t->radius=radius;
            t->cap.bounds=CGRectMake(-1,-21,t->width+2,t->radius+23);
            CGPathRef path=wsSnowPath291(scratch);
            t->cap.path=path;CGPathRelease(path);
        }
        CGPoint position=CGPointMake(b.origin.x-1,b.origin.y-21);
        if(!CGPointEqualToPoint(t->cap.position,position))t->cap.position=position;
        if(fabs(t->cap.opacity-opacity)>.001)t->cap.opacity=opacity;
        if(t->cap.superlayer!=parent.layer){
            [parent.layer addSublayer:t->cap];
            if(f.dock328){_dock328++;if(copy)_twins328++;}
        }
        if(t->cap.hidden)t->cap.hidden=NO;
    }
    free(scratch);
}
