// Recognise the same full reveal as 273 when UIKit supplies sampled values
// or a pure opacity / blur group. Never unwrap a mixed transform or spring.
enum { WCDAlpha275=1, WCDBlur275=2 };
static unsigned long glyphArmed275,glyphTicks275,glyphBlocked275,glyphDim275,glyphOverflow275;
static unsigned long glyphSampled275,glyphGrouped275,glyphBlurPairs275,glyphRepeated275;
static unsigned long glyphMerged276,glyphStale276,glyphChecked276,glyphRematch276;
static BOOL profileCurve275(const double *v,unsigned count,double seconds,int blur,int additive){
    if(!v||count<2||count>128||!profileRange273(v[0],v[count-1],seconds,blur,additive))return NO;
    for(unsigned i=1;i<count;i++){
        if(!isfinite(v[i]))return NO;
        double step=v[i]-v[i-1];
        if(blur?step>.001:step<-.001)return NO;
    }
    return YES;
}
static unsigned profileProperty275(CAAnimation *a){
    if([a isKindOfClass:CABasicAnimation.class]){
        if(profileMotion273((CABasicAnimation *)a,NO))return WCDAlpha275;
        return profileMotion273((CABasicAnimation *)a,YES)?WCDBlur275:0;
    }
    if(![a isKindOfClass:CAKeyframeAnimation.class]||a.autoreverses||a.repeatCount||
       a.repeatDuration||a.speed!=1)return 0;
    CAKeyframeAnimation *curve=(CAKeyframeAnimation *)a;
    NSString *key=curve.keyPath;
    if(![key isKindOfClass:NSString.class])return 0;
    BOOL blur=[key hasPrefix:@"filters."]&&[key hasSuffix:@".inputRadius"]&&
        [key localizedCaseInsensitiveContainsString:@"blur"];
    if(!blur&&![key isEqualToString:@"opacity"])return 0;
    NSArray *values=curve.values;
    if(![values isKindOfClass:NSArray.class]||values.count<2||values.count>128||
       curve.path||curve.cumulative)return 0;
    double points[128];
    for(NSUInteger i=0;i<values.count;i++){
        id value=values[i];
        if(![value isKindOfClass:NSNumber.class])return 0;
        points[i]=[value doubleValue];
    }
    if(!profileCurve275(points,(unsigned)values.count,a.duration,blur,curve.additive))return 0;
    glyphSampled275++;
    return blur?WCDBlur275:WCDAlpha275;
}
static unsigned profileMotion275(CAAnimation *a){
    if(![a isKindOfClass:CAAnimationGroup.class])return profileProperty275(a);
    NSArray<CAAnimation *> *children=((CAAnimationGroup *)a).animations;
    if(![children isKindOfClass:NSArray.class]||!children.count||children.count>2||a.autoreverses||a.repeatCount||a.repeatDuration||
       a.speed!=1||!(a.duration>=.08&&a.duration<=.55))return 0;
    unsigned bits=0;
    for(CAAnimation *child in children){
        unsigned bit=profileProperty275(child);
        if(!bit||(bits&bit)||fabs(child.beginTime)>.034||fabs(child.duration-a.duration)>.025)return 0;
        bits|=bit;
    }
    glyphGrouped275++;
    return bits;
}
