// Only the non-secure amount and count editors inside the existing red-envelope form.
// No keyboard-window lookup and no observation of values or key actions.
static char AmountPadKey336;
static NSUInteger padViews336,padKeys336,padMiss336,padRestores336;
static BOOL amountFieldFrame336(CGRect field,CGRect row){
    return goodRect(field)&&goodRect(row)&&field.size.width>=row.size.width*.52&&
        fabs(CGRectGetMidY(field)-CGRectGetMidY(row))<=3&&
        fabs(field.size.height-row.size.height)<=3&&row.size.height>=40&&row.size.height<=86&&
        CGRectGetMinX(field)>CGRectGetMinX(row)+44&&CGRectGetMaxX(field)<=CGRectGetMaxX(row)+1;
}
static NSUInteger padHosted338,padReused338,padHeld338,padRelayout338,padMissing338,padSize338,padGrid338,padErrors338;
static BOOL countFieldFrame338(CGRect field,CGRect row){
    CGFloat gap=CGRectGetMaxX(row)-CGRectGetMaxX(field);
    return goodRect(field)&&goodRect(row)&&row.size.height>=40&&row.size.height<=86&&
        field.size.width>=64&&field.size.width<=row.size.width*.40&&gap>=24&&gap<=64&&
        CGRectGetMinX(field)>CGRectGetMidX(row)&&fabs(field.size.height-row.size.height)<=3&&
        fabs(CGRectGetMidY(field)-CGRectGetMidY(row))<=3;
}
static BOOL padFrame336(CGSize pad,CGFloat pageWidth){
    return isfinite(pageWidth)&&pageWidth>=280&&pageWidth<=720&&fabs(pad.width-pageWidth)<=2&&
        pad.height>=180&&pad.height<=360;
}
// Occupied slots in a four-column amount keyboard. Allow a narrower zero
// key on variants with an extra utility button. Do not guess on a PIN grid.
static unsigned padSlot336(CGRect rect,CGSize pad){
    if(!goodRect(rect)||rect.origin.y<0||rect.origin.x<0||CGRectGetMaxX(rect)>pad.width+1||
       CGRectGetMaxY(rect)>pad.height+1||!isfinite(pad.width)||!isfinite(pad.height)||pad.width<280||pad.width>720)return 0;
    CGFloat w=pad.width/4;
    if(rect.size.width<w*.65||rect.size.width>w*3.05||rect.size.height<34||rect.size.height>210)return 0;
    if(rect.size.height>90){
        if(rect.size.width>w*1.12||CGRectGetMidX(rect)<w*3||rect.origin.y<36)return 0;
        return 0x8880;
    }
    if(rect.size.height>72)return 0;
    CGFloat pitch=rect.size.height+8;
    int row=(int)floor(CGRectGetMidY(rect)/pitch);
    int column=(int)floor(CGRectGetMidX(rect)/w);
    if(row<0||row>3||column<0||column>3)return 0;
    if(rect.size.width>w*1.25){
        if(row!=3||rect.origin.x>=w*.4)return 0;
        if(rect.size.width>w*2.05)return rect.size.width>=w*2.65?0x7000:0;
        return 0x3000;
    }
    return 1u<<(4*row+column);
}
// Require the tall action at the right and all three rows of digits.
// The count editor may have a wider bottom key or an unused decimal slot.
static BOOL padGridValid338(unsigned slots,unsigned count,BOOL tall,BOOL wide,BOOL integer){
    if(!tall||count>14||count<12||(!integer&&(count<13||wide)))return NO;
    if(slots!=0xffff)return integer&&(slots==0xbfff||slots==0xefff);
    return count>=13||(integer&&wide);
}
static CGRect padLocal338(UIView *key,UIView *pad){
    CGRect r=[key convertRect:key.bounds toView:pad];
    return CGRectOffset(r,-pad.bounds.origin.x,-pad.bounds.origin.y);
}
static void padCollect336(UIView *v,UIView *pad,NSMutableArray<UIView *> *keys,unsigned depth,unsigned *budget){
    if(!*budget||depth>5||v.hidden||v.alpha<.02||v.tag==CardTag||keys.count>16||
       [v isKindOfClass:UITextField.class]||[v isKindOfClass:UITextView.class])return;
    --*budget;
    if(v!=pad&&([v isKindOfClass:UIControl.class]||v.gestureRecognizers.count)){
        unsigned mask=padSlot336(padLocal338(v,pad),pad.bounds.size);
        if(mask){[keys addObject:v];return;}
    }
    for(UIView *child in v.subviews){
        if(!*budget)break;
        padCollect336(child,pad,keys,depth+1,budget);
    }
}
// A view supplied by the current field may move to a keyboard hosting
// scene during presentation. Only follow the field's own input object.
// A transient missing frame must not remove an already verified grid.
typedef enum { PadRelease338, PadWait338, PadReuse338, PadBuild338 } PadStep338;
static PadStep338 padStep338(BOOL active,BOOL candidate,BOOL same,BOOL sized,BOOL intact){
    if(!active)return PadRelease338;
    if(!candidate||!sized)return same&&intact?PadWait338:PadRelease338;
    return same&&intact?PadReuse338:PadBuild338;
}

@interface WCDPadKey336 : NSObject
@property(nonatomic,weak) UIView *button,*paint;
@property(nonatomic,strong) UIColor *before,*applied,*stroke,*originalStroke;
@property(nonatomic) CGFloat radius,rounded,oldAlpha;
@property(nonatomic) BOOL clips,action;
@end
@implementation WCDPadKey336
- (void)apply {
    UIView *key=_button;
    if(!key||key.layer.mask)return;
    CALayer *layer=key.layer;
    if(layer.cornerRadius!=_rounded)layer.cornerRadius=_rounded;
    if(!key.clipsToBounds)key.clipsToBounds=YES;
    if(_action)return; // Preserve the orange confirmation fill and highlighted state.
    if([key isKindOfClass:UIControl.class]&&((UIControl *)key).highlighted)return;
    UIColor *old=key.backgroundColor;
    if(![old isEqual:_applied]&&(!old||CGColorGetAlpha(old.CGColor)<.01||headerColor336(old,key.traitCollection))){
        _before=old;key.backgroundColor=_applied;
    }
    BOOL owned=_stroke&&layer.borderColor&&CGColorEqualToColor(layer.borderColor,_stroke.CGColor);
    if(_stroke&&(!layer.borderWidth||owned)){
        if(!layer.borderWidth)layer.borderWidth=.5;
        if(!owned)layer.borderColor=_stroke.CGColor;
    }
    if(![key isKindOfClass:UIButton.class])return;
    UIButton *button=(id)key;
    UIImage *art=button.currentBackgroundImage;
    if(_paint&&(_paint.superview!=key||((UIImageView *)_paint).image!=art)){
        if(fabs(_paint.alpha-.24)<.001)_paint.alpha=_oldAlpha;
        _paint=nil;
    }
    if(!art||art==button.currentImage)return;
    for(UIView *v in button.subviews){
        if(![v isKindOfClass:UIImageView.class]||((UIImageView *)v).image!=art||
           !contactCardSameFrame566(v.frame,key.bounds)||v.alpha<.95)continue;
        _paint=v;_oldAlpha=v.alpha;v.alpha=.24;break;
    }
}
- (void)restore {
    UIView *view=_button;
    if(!view)return;
    CALayer *layer=view.layer;
    if(_applied&&[view.backgroundColor isEqual:_applied])view.backgroundColor=_before;
    if(_stroke&&layer.borderWidth==.5&&layer.borderColor&&CGColorEqualToColor(layer.borderColor,_stroke.CGColor)){
        layer.borderWidth=0;layer.borderColor=_originalStroke.CGColor;
    }
    if(layer.cornerRadius==_rounded){
        layer.cornerRadius=_radius;
        if(view.clipsToBounds)view.clipsToBounds=_clips;
    }
    if(_paint.superview==view&&fabs(_paint.alpha-.24)<.001)_paint.alpha=_oldAlpha;
}
@end

@class WCDAmountPad336;
@interface WCDPadSurface338 : UIView
@property(nonatomic,weak) WCDAmountPad336 *owner;
@end
@interface WCDAmountPad336 : NSObject
@property(nonatomic,weak) UITextField *amount,*countEditor,*field;
@property(nonatomic,weak) UIViewController *page;
@property(nonatomic,weak) UIView *pad,*host;
@property(nonatomic,strong) WCDPadSurface338 *glass;
@property(nonatomic,strong) NSMutableArray<WCDPadKey336 *> *keys;
@property(nonatomic,strong) NSMapTable<UIView *,NSArray *> *fills;
@property(nonatomic) BOOL busy,queued,hosted;
@property(nonatomic) CGSize measured;
@property(nonatomic) unsigned slots;
- (void)queue;
- (void)sync;
@end
@implementation WCDPadSurface338
- (void)didMoveToWindow {
    [super didMoveToWindow];
    [_owner queue];
}
- (void)layoutSubviews {
    [super layoutSubviews];
    if(self.window&&!_owner.busy)[_owner queue];
}
@end

// Insert above the original plate and below the first real key branch.
// Nothing is inserted into a button or into a system keyboard window.
static UIView *padBranch338(UIView *view,UIView *host){
    while(view&&view.superview!=host)view=view.superview;
    return view;
}
static UIView *padHost338(UIView *pad,NSArray<UIView *> *keys){
    UIView *host=keys.firstObject.superview;
    for(UIView *key in keys){
        while(host&&host!=pad&&!isWithin(key,host))host=host.superview;
    }
    return isWithin(host,pad)&&![host isKindOfClass:UIControl.class]?host:nil;
}
@implementation WCDAmountPad336
- (void)restore {
    if(_glass)padRestores336++;
    _glass.owner=nil;
    for(WCDPadKey336 *key in _keys)[key restore];
    for(UIView *v in _fills){
        NSArray *saved=[_fills objectForKey:v];
        if(![v.backgroundColor isEqual:UIColor.clearColor])continue;
        v.backgroundColor=saved[0]==NSNull.null?nil:saved[0];
        if(!v.opaque)v.opaque=[saved[1] boolValue];
    }
    _fills=nil;_keys=nil;
    [_glass removeFromSuperview];_glass=nil;
    _host=nil;_pad=nil;_field=nil;_hosted=NO;
}
- (void)dealloc {
    [NSNotificationCenter.defaultCenter removeObserver:self];
    [self restore];
}
- (void)queue {
    if(_queued||!NSThread.isMainThread)return;
    _queued=YES;
    __weak WCDAmountPad336 *weak=self;
    dispatch_async(dispatch_get_main_queue(),^{
        WCDAmountPad336 *record=weak;
        record.queued=NO;
        if(record&&objc_getAssociatedObject(record.page,&AmountPadKey336)==record)[record sync];
    });
}
- (void)clearFill:(UIView *)v {
    if(!v||v.layer.contents||v.layer.mask||[v isKindOfClass:UIControl.class]||
       [v isKindOfClass:UIVisualEffectView.class]||v.isAccessibilityElement)return;
    UIColor *color=v.backgroundColor;
    if(!color||!headerColor336(color,v.traitCollection))return;
    NSArray *old=[_fills objectForKey:v];
    [_fills setObject:@[color,old?old[1]:@(v.opaque)] forKey:v];
    v.backgroundColor=UIColor.clearColor;v.opaque=NO;
}
- (void)align {
    UIView *pad=_pad,*host=_host;
    if(!host||!pad||!_glass)return;
    CGRect frame=[pad convertRect:pad.bounds toView:host];
    if(!goodRect(frame))return;
    if(!CGRectEqualToRect(_glass.frame,frame))_glass.frame=frame;
    NSArray<UIView *> *layers=host.subviews;
    NSUInteger first=NSNotFound;
    for(WCDPadKey336 *key in _keys){
        UIView *branch=padBranch338(key.button,host);
        if(!branch)return;
        first=MIN(first,[layers indexOfObjectIdenticalTo:branch]);
        if(branch!=key.button)[self clearFill:branch];
        [key apply];
    }
    if(first==NSNotFound)return;
    for(UIView *v=host;v;v=v.superview){
        [self clearFill:v];
        if(v==pad)break;
    }
    if(_glass.superview!=host||first==0||layers[first-1]!=_glass){
        if(_glass.superview)padRelayout338++;
        [host insertSubview:_glass belowSubview:layers[first]];
    }
}
- (void)sync {
    if(_busy||!NSThread.isMainThread)return;
    _busy=YES;
    [CATransaction begin];[CATransaction setDisableActions:YES];
    @try{
        UIViewController *page=_page;
        UIView *root=page.viewIfLoaded;
        UITextField *field=_amount.isFirstResponder?_amount:_countEditor;
        BOOL active=field&&field.isFirstResponder&&!field.secureTextEntry&&field.window&&
            field.window==root.window&&isWithin(field,root)&&!root.hidden&&!field.hidden&&
            !page.isBeingDismissed&&!page.isMovingFromParentViewController&&
            page.class==NSClassFromString(@"WCRedEnvelopesMakeRedEnvelopesViewController")&&
            On176(G_wallet_red)&&homeAllowed()&&!UIAccessibilityIsReduceTransparencyEnabled()&&
            !NSProcessInfo.processInfo.lowPowerModeEnabled;
        if(!active){[self restore];return;}
        UIView *pad=field.inputView?:field.inputViewController.viewIfLoaded;
        // When UIKit promotes the input into a wrapper, retain the exact
        // already-verified descendant, never style the hosting wrapper.
        if(field==_field&&_pad&&pad!=_pad&&isWithin(_pad,pad)&&![pad isKindOfClass:UIWindow.class])pad=_pad;
        if([pad isKindOfClass:UIWindow.class]||[pad isKindOfClass:UIScrollView.class]||
           [pad isKindOfClass:UITextField.class]||[pad isKindOfClass:UITextView.class]||isWithin(pad,root)){
            [self restore];padMiss336++;return;
        }
        BOOL same=_glass&&field==_field&&_pad&&(!pad||pad==_pad);
        BOOL intact=same&&_keys.count&&isWithin(_host,_pad);
        if(intact)for(WCDPadKey336 *entry in _keys){
            if(!isWithin(entry.button,_host)){intact=NO;break;}
        }
        BOOL sized=pad&&padFrame336(pad.bounds.size,root.bounds.size.width);
        if(!pad)padMissing338++;else if(!sized)padSize338++;
        PadStep338 step=padStep338(active,pad!=nil,same,sized,intact);
        if(step==PadWait338){padHeld338++;return;}
        if(step==PadRelease338){[self restore];padMiss336++;return;}
        if(step==PadReuse338&&CGSizeEqualToSize(_measured,pad.bounds.size)){
            [self align];padReused338++;return;
        }
        _measured=pad.bounds.size;
        NSMutableArray<UIView *> *keys=[NSMutableArray arrayWithCapacity:14];
        unsigned budget=110,slots=0;
        BOOL tall=NO,wide=NO,valid=YES;
        padCollect336(pad,pad,keys,0,&budget);
        for(UIView *key in keys){
            unsigned mask=padSlot336(padLocal338(key,pad),pad.bounds.size);
            if(!mask||(slots&mask)){valid=NO;break;}
            slots|=mask;tall|=mask==0x8880;wide|=mask==0x7000;
        }
        _slots=slots;
        UIView *host=padHost338(pad,keys);
        if(!host||!valid||!padGridValid338(slots,(unsigned)keys.count,tall,wide,field==_countEditor)){
            padGrid338++;padMiss336++;
            if(intact){_measured=CGSizeZero;padHeld338++;}else [self restore];
            return;
        }
        if(intact&&host==_host&&keys.count==_keys.count){
            BOOL unchanged=YES;
            for(NSUInteger i=0;i<keys.count;i++){
                if(keys[i]!=_keys[i].button){unchanged=NO;break;}
            }
            if(unchanged){[self align];padReused338++;return;}
        }
        [self restore];
        NSUInteger existing=32;
        if(contactHasPlateGlass541(pad,pad,NSClassFromString(@"UIGlassEffect"),0,&existing))return;
        CGRect bounds=(CGRect){CGPointZero,pad.bounds.size};
        UIView *material=wcgUIKitMaterial247(bounds,24,wcgGlassStyle548(YES),nil,NO);
        if(!material){padMiss336++;return;}
        WCDPadSurface338 *glass=[[WCDPadSurface338 alloc] initWithFrame:bounds];
        glass.userInteractionEnabled=NO;glass.accessibilityElementsHidden=YES;glass.tag=CardTag;
        glass.opaque=NO;glass.owner=self;
        glass.autoresizingMask=UIViewAutoresizingFlexibleWidth|UIViewAutoresizingFlexibleHeight;
        material.userInteractionEnabled=NO;material.accessibilityElementsHidden=YES;material.tag=CardTag;
        material.autoresizingMask=glass.autoresizingMask;
        [glass addSubview:material];
        _field=field;_pad=pad;_host=host;_glass=glass;
        _fills=[NSMapTable weakToStrongObjectsMapTable];
        _keys=[NSMutableArray arrayWithCapacity:keys.count];
        for(UIView *key in keys){
            WCDPadKey336 *record=[WCDPadKey336 new];
            [_keys addObject:record];
            record.button=key;record.radius=key.layer.cornerRadius;record.clips=key.clipsToBounds;
            record.action=key.bounds.size.height>90;
            record.rounded=record.action?24:MIN(23,round(key.bounds.size.height*.46));
            if(record.action)continue;
            record.applied=[UIColor.labelColor colorWithAlphaComponent:.105];
            if(!key.layer.borderWidth){
                record.originalStroke=key.layer.borderColor?[UIColor colorWithCGColor:key.layer.borderColor]:nil;
                record.stroke=[UIColor colorWithWhite:1 alpha:.26];
            }
            padKeys336++;
        }
        [self align];padViews336++;
    }@catch(__unused NSException *exception){[self restore];padErrors338++;padMiss336++;}
    @finally{
        if(_glass&&!_hosted&&_pad.window&&_pad.window.windowScene!=_field.window.windowScene){
            _hosted=YES;padHosted338++;
        }
        [CATransaction commit];_busy=NO;
    }
}
- (void)changed:(NSNotification *)note {
    if(!NSThread.isMainThread)return;
    if([note.name isEqualToString:UITextFieldTextDidEndEditingNotification]){
        if(note.object==_field)[self restore];
        [self queue];return;
    }
    [self sync];
    if(_amount.isFirstResponder||_countEditor.isFirstResponder)[self queue];
}
@end
static void amountBind336(UIViewController *page,UITextField *amount,UITextField *count){
    WCDAmountPad336 *record=objc_getAssociatedObject(page,&AmountPadKey336);
    if(record&&(!amount||amount!=record.amount||count!=record.countEditor)){
        [NSNotificationCenter.defaultCenter removeObserver:record];
        [record restore];
        objc_setAssociatedObject(page,&AmountPadKey336,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
        record=nil;
    }
    if(!amount)return;
    if(!record){
        record=[WCDAmountPad336 new];record.amount=amount;record.countEditor=count;record.page=page;
        objc_setAssociatedObject(page,&AmountPadKey336,record,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
        NSNotificationCenter *nc=NSNotificationCenter.defaultCenter;
        for(UITextField *editor in count?@[amount,count]:@[amount]){
            for(NSString *event in @[UITextFieldTextDidBeginEditingNotification,UITextFieldTextDidEndEditingNotification])
                [nc addObserver:record selector:@selector(changed:) name:event object:editor];
        }
        for(NSString *event in @[UIKeyboardWillShowNotification,UIKeyboardDidShowNotification,
            UIKeyboardDidChangeFrameNotification,UIKeyboardDidHideNotification,UIApplicationDidBecomeActiveNotification])
            [nc addObserver:record selector:@selector(changed:) name:event object:nil];
    }
    [record sync];
}
