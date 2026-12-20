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
