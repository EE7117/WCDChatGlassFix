// Only the non-secure amount editor inside the existing red-envelope form.
// No keyboard-window lookup and no observation of values or key actions.
static char AmountPadKey336;
static NSUInteger padViews336,padKeys336,padMiss336,padRestores336;
static BOOL amountFieldFrame336(CGRect field,CGRect row){
    return goodRect(field)&&goodRect(row)&&field.size.width>=row.size.width*.52&&
        fabs(CGRectGetMidY(field)-CGRectGetMidY(row))<=3&&
        fabs(field.size.height-row.size.height)<=3&&row.size.height>=40&&row.size.height<=86&&
        CGRectGetMinX(field)>CGRectGetMinX(row)+44&&CGRectGetMaxX(field)<=CGRectGetMaxX(row)+1;
}
static BOOL padFrame336(CGSize pad,CGFloat pageWidth){
    return isfinite(pageWidth)&&pageWidth>=280&&pageWidth<=720&&fabs(pad.width-pageWidth)<=2&&
        pad.height>=180&&pad.height<=360;
}
// Occupied slots in a four-column amount keyboard. Allow a narrower zero
// key on variants with an extra utility button. Do not guess on a PIN grid.
static unsigned padSlot336(CGRect rect,CGSize pad){
    if(!goodRect(rect)||rect.origin.y<0||rect.origin.x<0||CGRectGetMaxX(rect)>pad.width+1||
       CGRectGetMaxY(rect)>pad.height+1||pad.width<280||pad.width>720)return 0;
    CGFloat w=pad.width/4;
    if(rect.size.width<w*.65||rect.size.width>w*2.05||rect.size.height<34||rect.size.height>210)return 0;
    if(rect.size.height>90){
        if(rect.size.width>w*1.12||CGRectGetMidX(rect)<w*3||rect.origin.y<36)return 0;
        return 0x8880;
    }
    if(rect.size.height>72)return 0;
    CGFloat pitch=rect.size.height+8;
    int row=(int)floor(CGRectGetMidY(rect)/pitch);
    int column=(int)floor(CGRectGetMidX(rect)/w);
    if(row<0||row>3||column<0||column>3)return 0;
    if(rect.size.width>w*1.25)return row==3&&rect.origin.x<w*.4?0x3000:0;
    return 1u<<(4*row+column);
}
static void padCollect336(UIView *v,UIView *pad,NSMutableArray<UIView *> *keys,unsigned depth,unsigned *budget){
    if(!*budget||depth>5||v.hidden||v.alpha<.02||v.tag==CardTag||keys.count>16||
       [v isKindOfClass:UITextField.class]||[v isKindOfClass:UITextView.class])return;
    --*budget;
    if(v!=pad&&([v isKindOfClass:UIControl.class]||v.gestureRecognizers.count)){
        unsigned mask=padSlot336([v convertRect:v.bounds toView:pad],pad.bounds.size);
        if(mask){[keys addObject:v];return;}
    }
    for(UIView *child in v.subviews){
        if(!*budget)break;
        padCollect336(child,pad,keys,depth+1,budget);
    }
}
@interface WCDPadKey336 : NSObject
@property(nonatomic,weak) UIView *button,*paint;
@property(nonatomic,strong) UIColor *before,*applied;
@property(nonatomic) CGFloat radius,rounded,oldAlpha;
@property(nonatomic) BOOL clips;
@end
@implementation WCDPadKey336
- (void)restore {
    UIView *view=_button;
    if(_applied&&[view.backgroundColor isEqual:_applied])view.backgroundColor=_before;
    if(view.layer.cornerRadius==_rounded){
        view.layer.cornerRadius=_radius;
        if(view.clipsToBounds)view.clipsToBounds=_clips;
    }
    if(_paint.superview==view&&fabs(_paint.alpha-.32)<.001)_paint.alpha=_oldAlpha;
}
@end
@interface WCDAmountPad336 : NSObject
@property(nonatomic,weak) UITextField *field;
@property(nonatomic,weak) UIViewController *page;
@property(nonatomic,strong) UIView *glass;
@property(nonatomic,strong) NSMutableArray<WCDPadKey336 *> *keys;
@property(nonatomic) BOOL busy;
@end
@implementation WCDAmountPad336
- (void)restore {
    if(_glass)padRestores336++;
    for(WCDPadKey336 *key in _keys)[key restore];
    _keys=nil;
    [_glass removeFromSuperview];_glass=nil;
}
- (void)dealloc {
    [NSNotificationCenter.defaultCenter removeObserver:self];
    [self restore];
}
- (void)sync {
    if(_busy||!NSThread.isMainThread)return;
    _busy=YES;
    [CATransaction begin];[CATransaction setDisableActions:YES];
    @try{
        UITextField *field=_field;
        UIViewController *page=_page;
        UIView *root=page.viewIfLoaded;
        if(!field||!field.isFirstResponder||field.secureTextEntry||!field.window||!isWithin(field,root)||
           page.class!=NSClassFromString(@"WCRedEnvelopesMakeRedEnvelopesViewController")||
           !On176(G_wallet_red)||!homeAllowed()||UIAccessibilityIsReduceTransparencyEnabled()||
           NSProcessInfo.processInfo.lowPowerModeEnabled){[self restore];return;}
        UIView *pad=field.inputView?:field.inputViewController.viewIfLoaded;
        if(!pad||[pad isKindOfClass:UIWindow.class]||[pad isKindOfClass:UIScrollView.class]||
           (pad.window&&pad.window.windowScene!=field.window.windowScene)||
           !padFrame336(pad.bounds.size,root.bounds.size.width)){
            [self restore];padMiss336++;return;
        }
        if(_glass.superview==pad&&CGRectEqualToRect(_glass.frame,pad.bounds)&&_keys.count){
            BOOL intact=YES;
            for(WCDPadKey336 *entry in _keys)if(!entry.button||!isWithin(entry.button,pad)){intact=NO;break;}
            if(intact)return;
        }
        [self restore];
        NSUInteger existing=32;
        if(contactHasPlateGlass541(pad,pad,NSClassFromString(@"UIGlassEffect"),0,&existing))return;
        NSMutableArray<UIView *> *keys=[NSMutableArray arrayWithCapacity:13];
        unsigned budget=110,slots=0;
        padCollect336(pad,pad,keys,0,&budget);
        if(keys.count<13||keys.count>14){padMiss336++;return;}
        for(UIView *key in keys){
            unsigned mask=padSlot336([key convertRect:key.bounds toView:pad],pad.bounds.size);
            if(!mask||(slots&mask)){padMiss336++;return;}
            slots|=mask;
        }
        if(slots!=0xffff){padMiss336++;return;}
        UIView *glass=wcgUIKitMaterial247(pad.bounds,23,wcgGlassStyle548(YES),nil,NO);
        if(!glass)return;
        glass.userInteractionEnabled=NO;glass.accessibilityElementsHidden=YES;glass.tag=CardTag;
        glass.autoresizingMask=UIViewAutoresizingFlexibleWidth|UIViewAutoresizingFlexibleHeight;
        [pad insertSubview:glass atIndex:0];_glass=glass;padViews336++;
        _keys=[NSMutableArray arrayWithCapacity:keys.count];
        for(UIView *key in keys){
            if(key.layer.mask||key.layer.cornerRadius>18)continue;
            WCDPadKey336 *record=[WCDPadKey336 new];
            [_keys addObject:record];
            record.button=key;record.radius=key.layer.cornerRadius;record.clips=key.clipsToBounds;
            record.rounded=MIN(18,round(key.bounds.size.height*.32));
            key.layer.cornerRadius=record.rounded;key.clipsToBounds=YES;
            if(key.bounds.size.height>90)continue; // Keep the confirmation key's artwork.
            UIColor *old=key.backgroundColor;
            if(!old||CGColorGetAlpha(old.CGColor)<.01||headerColor336(old,key.traitCollection)){
                record.before=old;
                record.applied=[UIColor.labelColor colorWithAlphaComponent:.105];
                key.backgroundColor=record.applied;
            }
            // Only a verified stretchable background, never a foreground
            // icon, title, highlighted image or the key itself.
            if([key isKindOfClass:UIButton.class]){
                UIButton *button=(id)key;
                UIImage *art=button.currentBackgroundImage;
                if(art&&art!=button.currentImage&&!button.highlighted)for(UIView *v in button.subviews){
                    if(![v isKindOfClass:UIImageView.class]||((UIImageView *)v).image!=art||
                       !contactCardSameFrame566(v.frame,key.bounds)||v.alpha<.95)continue;
                    record.paint=v;record.oldAlpha=v.alpha;v.alpha=.32;break;
                }
            }
            padKeys336++;
        }
    }@catch(__unused NSException *exception){[self restore];padMiss336++;}
    @finally{[CATransaction commit];_busy=NO;}
}
- (void)changed:(NSNotification *)note {
    if(!NSThread.isMainThread)return;
    if([note.name isEqualToString:UITextFieldTextDidEndEditingNotification]){[self restore];return;}
    if(_field.isFirstResponder)[self sync];
}
@end
static void amountBind336(UIViewController *page,UITextField *field){
    WCDAmountPad336 *record=objc_getAssociatedObject(page,&AmountPadKey336);
    if(record&&(!field||field!=record.field)){
        [record restore];
        objc_setAssociatedObject(page,&AmountPadKey336,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
        record=nil;
    }
    if(!field)return;
    if(!record){
        record=[WCDAmountPad336 new];record.field=field;record.page=page;
        objc_setAssociatedObject(page,&AmountPadKey336,record,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
        NSNotificationCenter *nc=NSNotificationCenter.defaultCenter;
        for(NSString *event in @[UITextFieldTextDidBeginEditingNotification,UITextFieldTextDidEndEditingNotification])
            [nc addObserver:record selector:@selector(changed:) name:event object:field];
        for(NSString *event in @[UIKeyboardWillShowNotification,UIKeyboardDidShowNotification,UIKeyboardDidChangeFrameNotification])
            [nc addObserver:record selector:@selector(changed:) name:event object:nil];
    }
    [record sync];
}
