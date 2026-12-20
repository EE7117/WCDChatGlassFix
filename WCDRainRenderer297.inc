// Cached once at the active display scale. The rain position is the bright
// leading tip, so a rotated trail ends on the exact physics contact point.
static UIImage *wsWaterTexture297(BOOL streak,BOOL dark,CGFloat scale){
    UIGraphicsImageRendererFormat *format=[UIGraphicsImageRendererFormat preferredFormat];
    format.scale=MAX(2,scale);format.opaque=NO;
    CGSize size=streak?CGSizeMake(4,20):CGSizeMake(8,8);
    UIGraphicsImageRenderer *renderer=[[UIGraphicsImageRenderer alloc]initWithSize:size format:format];
    return [renderer imageWithActions:^(UIGraphicsImageRendererContext *ctx){
        CGContextRef c=ctx.CGContext;
        CGColorSpaceRef rgb=CGColorSpaceCreateDeviceRGB();
        CGFloat r=dark?.63:.22,g=dark?.83:.46,b=dark?1:.68;
        if(streak){
            // A tapered, softly lit line and a little specular glint.
            CGFloat rgba[]={r,g,b,0, r,g,b,.22, r,g,b,.84, .88,.97,1,.95};
            CGFloat stops[]={0,.38,.92,1};
            CGGradientRef gradient=CGGradientCreateWithColorComponents(rgb,rgba,stops,4);
            CGContextSaveGState(c);
            CGContextMoveToPoint(c,2,0);
            CGContextAddLineToPoint(c,3,18.4);
            CGContextAddQuadCurveToPoint(c,2,20.3,1,18.4);
            CGContextClosePath(c);CGContextClip(c);
            CGContextDrawLinearGradient(c,gradient,CGPointMake(2,0),CGPointMake(2,19.4),0);
            CGContextRestoreGState(c);CGGradientRelease(gradient);
            CGContextSetRGBFillColor(c,1,1,1,.88);
            CGContextFillEllipseInRect(c,CGRectMake(1.4,17.6,.9,1.35));
        }else{
            CGFloat rgba[]={.94,.99,1,.96, r,g,b,.79, r,g,b,0};
            CGFloat stops[]={0,.7,1};
            CGGradientRef gradient=CGGradientCreateWithColorComponents(rgb,rgba,stops,3);
            CGContextDrawRadialGradient(c,gradient,CGPointMake(3.1,2.8),0,CGPointMake(4,4),4,0);
            CGGradientRelease(gradient);
        }
        CGColorSpaceRelease(rgb);
    }];
}

static void wsPaintWater297(CAShapeLayer *body,CAShapeLayer *light,const WSSurface *s){
    CGMutablePathRef drops=CGPathCreateMutable(),glints=CGPathCreateMutable();
    for(int i=0;i<s->water.count;i++){
        WSBead297 b=s->water.beads[i];
        double x=b.u*s->width;
        double radius=wsBeadRadius297(b.mass);
        // Do not paint across a gap, even on very small voice/emoji buttons.
        double spread=fmin(fmin(x,s->width-x),radius*(1.12+fmin(.35,fabs(b.v)*.003)));
        if(spread<.12)continue;
        double left=x-spread,right=x+spread;
        double a=wsBeadBase297(s,left),c=wsBeadBase297(s,right);
        double y=wsBeadBase297(s,x),h=radius*1.35;
        CGPathMoveToPoint(drops,NULL,left,a);
        CGPathAddCurveToPoint(drops,NULL,left+.12*spread,a-h,
                              right-.12*spread,c-h,right,c);
        CGPathAddQuadCurveToPoint(drops,NULL,x,y+.33*radius,left,a);
        CGPathCloseSubpath(drops);
        CGPathMoveToPoint(glints,NULL,x-.58*spread,.65*a+.35*y-.42*h);
        CGPathAddQuadCurveToPoint(glints,NULL,x-.33*spread,.25*a+.75*y-.67*h,
                                  x+.04*spread,y-.59*h);
    }
    body.path=drops;light.path=glints;
    CGPathRelease(drops);CGPathRelease(glints);
}

// One short, local path for all crowns and micro-drops on this piece of
// glass. No animation objects, layers or timers per impact.
static void wsPaintSplash298(CAShapeLayer *layer,const WSSurface *s,double time){
    CGMutablePathRef path=CGPathCreateMutable();
    for(int i=0;i<s->water.active;i++){
        const WSSplash298 *v=s->water.splashes+i;
        double dt=time-v->born;
        if(dt<0||dt>=v->duration)continue;
        double x=v->u*s->width,y=wsBeadBase297(s,x);
        // A thin sheet spreads along the tangent, rises at the two lips
        // and folds back into the wet spot before the ballistic drops land.
        double f=fmin(1,(dt+.006)/(.63*v->duration));
        double lift=(.78+1.78*v->energy)*4*f*(1-f);
        if(lift>.16)for(int side=-1;side<=1;side+=2){
            double bias=1+.28*v->bias*side;
            double reach=side*(1.75+(3.2+1.9*v->energy)*f)*bias;
            double a=wsClamp(x+reach,0,s->width);
            double dx=a-x;
            if(fabs(dx)<.7)continue;
            double b=wsBeadBase297(s,a),h=lift*bias;
            CGPathMoveToPoint(path,NULL,x,y-.35);
            CGPathAddCurveToPoint(path,NULL,x+.6*dx,y-.1*h,a-.25*dx,b-.42*h,a,b-h);
            CGPathAddQuadCurveToPoint(path,NULL,a,b+.23*h,x,y-.35);
            CGPathCloseSubpath(path);
        }
        for(int j=0;j<v->count;j++){
            WSPoint298 p;
            if(!wsJetPoint298(v,j,dt,&p))continue;
            double px=x+p.x,py=y-.68+p.y;
            if(px>=0&&px<=s->width&&py>wsBeadBase297(s,px))continue;
            CGPathAddEllipseInRect(path,NULL,CGRectMake(px-p.r,py-p.r,2*p.r,2*p.r));
        }
    }
    layer.path=path;
    CGPathRelease(path);
}
