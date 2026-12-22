// 录音飞出时的临时纯色底板与已落位的语音行分开识别。
// 不沿用聊天图片的颜色限制，深色录音底板的红通道可以为零。
static NSUInteger voiceBitmap331,voiceLayers331,voiceMiss331,voiceInfo331;
static BOOL flightGreen331(CGFloat r,CGFloat g,CGFloat b,CGFloat a){
    return a>.78&&g>.57&&g-r>.19&&g-b>.21&&b>.09&&fabs(r-b)<.45;
}
static BOOL voiceTileGreen624(UIColor *color){
    CGFloat r=0,g=0,b=0,a=0;
    return [color getRed:&r green:&g blue:&b alpha:&a]&&flightGreen331(r,g,b,a);
}
static BOOL voiceBitmapGreen331(CGImageRef image){
    if(!image||CGImageGetWidth(image)>1200||CGImageGetHeight(image)>400)return NO;
    uint8_t pixels[12*12*4]={0};
    CGColorSpaceRef rgb=CGColorSpaceCreateDeviceRGB();
    if(!rgb)return NO;
    CGContextRef ctx=CGBitmapContextCreate(pixels,12,12,8,48,rgb,kCGImageAlphaPremultipliedLast|kCGBitmapByteOrder32Big);
    CGColorSpaceRelease(rgb);
    if(!ctx)return NO;
    CGContextDrawImage(ctx,CGRectMake(0,0,12,12),image);
    CGContextRelease(ctx);
    int good=0;
    for(int y=2;y<10;y++)for(int x=2;x<10;x++){
        const uint8_t *p=pixels+(y*12+x)*4;
        CGFloat a=p[3];
        if(a>0&&flightGreen331(p[0]/a,p[1]/a,p[2]/a,a/255.))good++;
    }
    return good>=60;
}
static BOOL voiceFlightPaint624(CALayer *layer,UIView *view){
    if(layer.backgroundColor&&voiceTileGreen624([UIColor colorWithCGColor:layer.backgroundColor]))return YES;
    if([layer isKindOfClass:CAShapeLayer.class]){
        CGColorRef fill=((CAShapeLayer *)layer).fillColor;
        if(fill&&voiceTileGreen624([UIColor colorWithCGColor:fill]))return YES;
    }
    UIImage *image=layer==view.layer?messageBackdropImage608(view):nil;
    if(image.renderingMode==UIImageRenderingModeAlwaysTemplate)return voiceTileGreen624(view.tintColor);
    CGImageRef bitmap=image.CGImage?:readerSourceImage599(layer.contents);
    if(!voiceBitmapGreen331(bitmap))return NO;
    voiceBitmap331++;
    return YES;
}

// 某些版本只动画独立的 CALayer。获取录音视图的弱引用，不读取录音、转写或消息。
static NSHashTable<UIView *> *recordViews331;
static void installRecord331(void){
    Class cls=NSClassFromString(@"RecordInfoContentView");
    if(recordViews331||!cls||![cls isSubclassOfClass:UIView.class]||cls==UIView.class)return;
    SEL sel=@selector(didMoveToWindow);
    Method m=class_getInstanceMethod(cls,sel);
    if(!m||method_getNumberOfArguments(m)!=2||!wcgArg(m,0,"@")||!wcgArg(m,1,":"))return;
    char ret[8]={0};method_getReturnType(m,ret,sizeof(ret));if(strcmp(ret,"v"))return;
    IMP prior=method_getImplementation(m);
    IMP hook=imp_implementationWithBlock(^(UIView *v){
        ((void(*)(id,SEL))prior)(v,sel);
        if(NSThread.isMainThread&&v.window)[recordViews331 addObject:v];
    });
    if(!class_addMethod(cls,sel,hook,method_getTypeEncoding(m))){
        if(m==class_getInstanceMethod(class_getSuperclass(cls),sel)){imp_removeBlock(hook);return;}
        method_setImplementation(m,hook);
    }
    recordViews331=[NSHashTable weakObjectsHashTable];
}
static UIView *activeRecord331(UIWindow *source){
    UIView *match=nil;
    for(UIView *v in recordViews331){
        if(!v.window||v.hidden||v.alpha<.01||v.window.windowScene!=source.windowScene||v.window.hidden)continue;
        if(v.window==source)return v;
        if(match)return nil;
        match=v;
    }
    return match;
}
static CALayer *recordLayer331(UIView *view){
    SEL sel=NSSelectorFromString(@"fakeAnimateLayer");
    Method m=class_getInstanceMethod(object_getClass(view),sel);
    if(!wcgReturnsObject(m)||method_getNumberOfArguments(m)!=2)return nil;
    id layer=((id(*)(id,SEL))objc_msgSend)(view,sel);
    return [layer isKindOfClass:CALayer.class]?layer:nil;
}
static UIView *flightCarrier331(CALayer *layer,UIWindow *source){
    if(!layer.superlayer||layer.hidden||layer.mask||[layer.delegate isKindOfClass:UIView.class])return nil;
    id parent=layer.superlayer.delegate;
    if(![parent isKindOfClass:UIView.class])return nil;
    UIView *host=parent;
    if(!host.window||host.window.windowScene!=source.windowScene||host.layer!=layer.superlayer||host.hidden||
       [host isKindOfClass:UIScrollView.class]||[host isKindOfClass:UITableViewCell.class]||
       [host isKindOfClass:UIControl.class]||cardOwned(host))return nil;
    CGRect f=[layer convertRect:layer.bounds toLayer:host.window.layer];
    if(!voiceFlightPose624(f,host.window.bounds)||!voiceFlightPaint624(layer,nil))return nil;
    return host;
}
// 玻璃留在 UIKit 视图树内，由原动画的显示层决定位置、大小及淡出。
// 不替换微信动画或已有蒙版，结束时仅撤回本次放置的透明蒙版。
@interface WCDFlightPlate331 : NSObject
@property(nonatomic,weak) CALayer *source;
@property(nonatomic,strong) CALayer *owned;
@property(nonatomic,strong) UIView *glass;
- (BOOL)align;
- (void)detach;
@end
@implementation WCDFlightPlate331
- (void)detach {
    if(_owned&&_source.mask==_owned)_source.mask=nil;
    [_glass removeFromSuperview];
    _glass=nil;_owned=nil;
}
- (BOOL)align {
    CALayer *real=_source;
    UIView *parent=_glass.superview;
    if(!real||!parent.window||real.superlayer!=parent.layer||real.mask!=_owned||real.hidden)return NO;
    CALayer *visible=real.presentationLayer?:real;
    CGRect box=visible.frame;
    if(!goodRect(box)||box.size.height>140||box.size.width>parent.window.bounds.size.width)return NO;
    if(!CGRectEqualToRect(_glass.frame,box))_glass.frame=box;
    if(_glass.alpha!=visible.opacity)_glass.alpha=visible.opacity;
    if(_glass.layer.zPosition!=real.zPosition)_glass.layer.zPosition=real.zPosition;
    return YES;
}
@end
