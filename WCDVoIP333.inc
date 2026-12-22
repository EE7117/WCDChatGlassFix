// WeChat owns the call, the controls, the video renderer and the drag surface.
// Keep only the visual changes made by this host, even across view reuse.
typedef NS_ENUM(unsigned, WCDCallMode333){CallNone333, CallInvite333, CallSmall333, CallResult333};
typedef NS_ENUM(unsigned, WCDPaint333){
    CallFill333, CallRadius333, CallCurve333, CallAlpha333, CallLabel333, CallFrame333,
    CallTitle333, CallTint333, CallGlyph333, CallEffect335
};
@interface WCDChange333 : NSObject
@property(nonatomic,weak) UIView *view;
@property(nonatomic) WCDPaint333 key;
@property(nonatomic,strong) id original,applied;
@property(nonatomic) BOOL used;
@end
@implementation WCDChange333 @end

@interface WCDCall333 : NSObject
@property(nonatomic,weak) UIView *host,*face,*bar,*answer,*decline,*fold,*pressed,*message;
@property(nonatomic,weak) UITouch *touch;
@property(nonatomic,weak) UIWindowScene *scene;
@property(nonatomic) CGPoint down;
@property(nonatomic,strong) NSMutableArray<WCDChange333 *> *changes;
@property(nonatomic,strong) UIView *glass;
@property(nonatomic,strong) UIButton *yes,*no,*hide;
@property(nonatomic) WCDCallMode333 mode;
@property(nonatomic) CGFloat radius;
@property(nonatomic) NSInteger portrait;
@property(nonatomic) BOOL busy,video,dragged,entered,confirmed,scaled;
@end
@implementation WCDCall333 @end

static unsigned long rows335,confirmed335,probes335,miniTaps335,full335,presses335,expired335,reroutes335;
static char callKey333,flightKey333;
static NSHashTable<UIView *> *callHosts333;
static unsigned long callHooks333,invites333,minis333,videoMinis333,results333,reuses333,
    restores333,flights333,expands333,compacts333,drags333,misses333,errors333;
static WCDCall333 *callState333(UIView *v){return objc_getAssociatedObject(v,&callKey333);}
static BOOL callIs333(UIView *view,NSString *name){
    return view&&[NSStringFromClass(view.class) isEqualToString:name];
}
static id callRead333(UIView *v,WCDPaint333 key){
    switch(key){
        case CallFill333:return v.backgroundColor;
        case CallRadius333:return @(v.layer.cornerRadius);
        case CallCurve333:return v.layer.cornerCurve;
        case CallAlpha333:return @(v.alpha);
        case CallLabel333:return ((UILabel *)v).textColor;
        case CallFrame333:return [NSValue valueWithCGRect:v.frame];
        case CallTitle333:return [(UIButton *)v titleColorForState:UIControlStateNormal];
        case CallTint333:return v.tintColor;
        case CallEffect335:return ((UIVisualEffectView *)v).effect;
        case CallGlyph333:return ((UIImageView *)v).image;
    }
    return nil;
}
static void callWrite333(UIView *v,WCDPaint333 key,id value){
    switch(key){
        case CallFill333:v.backgroundColor=value;break;
        case CallRadius333:v.layer.cornerRadius=[value doubleValue];break;
        case CallCurve333:v.layer.cornerCurve=value;break;
        case CallAlpha333:v.alpha=[value doubleValue];break;
        case CallLabel333:((UILabel *)v).textColor=value;break;
        case CallFrame333:v.frame=[value CGRectValue];break;
        case CallTitle333:[(UIButton *)v setTitleColor:value forState:UIControlStateNormal];break;
        case CallTint333:v.tintColor=value;break;
        case CallEffect335:((UIVisualEffectView *)v).effect=value;break;
        case CallGlyph333:((UIImageView *)v).image=value;break;
    }
}
static BOOL callEqual333(id a,id b){return a==b||[a isEqual:b];}
static void callSet333(WCDCall333 *s,UIView *v,WCDPaint333 key,id value){
    if(!v)return;
    WCDChange333 *entry=nil;
    for(WCDChange333 *p in s.changes)if(p.view==v&&p.key==key){entry=p;break;}
    id current=callRead333(v,key);
    if(!entry){
        if(callEqual333(current,value))return;
        entry=[WCDChange333 new];entry.key=key;entry.view=v;entry.original=current;
        [s.changes addObject:entry];
    }else if(!callEqual333(entry.applied,current))entry.original=current;
    entry.used=YES;
    if(!callEqual333(current,value))callWrite333(v,key,value);
    entry.applied=callRead333(v,key);
}
static void callRevert333(WCDCall333 *s,BOOL all){
    for(NSInteger i=(NSInteger)s.changes.count-1;i>=0;i--){
        WCDChange333 *p=s.changes[i];
        UIView *v=p.view;
        if(!all&&p.used&&v)continue;
        if(v&&callEqual333(p.applied,callRead333(v,p.key)))callWrite333(v,p.key,p.original);
        [s.changes removeObjectAtIndex:i];
    }
}
static void callRound333(WCDCall333 *s,UIView *v,CGFloat radius){
    callSet333(s,v,CallRadius333,@(radius));
    callSet333(s,v,CallCurve333,kCACornerCurveContinuous);
}
static void callIcon333(WCDCall333 *s,UIImageView *icon,UIColor *color){
    if(!icon.image||icon.animationImages.count)return;
    UIImage *image=icon.image;
    if(image.renderingMode!=UIImageRenderingModeAlwaysTemplate)
        image=[image imageWithRenderingMode:UIImageRenderingModeAlwaysTemplate];
    callSet333(s,icon,CallGlyph333,image);
    callSet333(s,icon,CallTint333,color);
}
static BOOL callFull333(UIView *part,UIView *parent){
    return part&&bannerSize317(part,parent)&&
        fabs(CGRectGetMinX(part.frame)-CGRectGetMinX(parent.bounds))<2&&
        fabs(CGRectGetMinY(part.frame)-CGRectGetMinY(parent.bounds))<2;
}
static UIView *callPlate333(UIView *host){
    for(UIView *v in host.subviews){
        if(!callFull333(v,host)||![v isKindOfClass:UIImageView.class]||v.subviews.count>3)continue;
        for(UIView *blur in v.subviews)
            if([blur isKindOfClass:UIVisualEffectView.class]&&callFull333(blur,v)&&
               !((UIVisualEffectView *)blur).contentView.subviews.count)return v;
    }
    return nil;
}
static UIButton *callAction333(UIColor *tint,CGRect bounds){
    SEL make=NSSelectorFromString(@"prominentGlassButtonConfiguration");
    Method m=class_getClassMethod(UIButtonConfiguration.class,make);
    if(!wcgReturnsObject(m)||method_getNumberOfArguments(m)!=2)return nil;
    UIButtonConfiguration *style=((id(*)(id,SEL))objc_msgSend)(UIButtonConfiguration.class,make);
    if(![style isKindOfClass:UIButtonConfiguration.class])return nil;
    style.baseBackgroundColor=tint;
    style.cornerStyle=UIButtonConfigurationCornerStyleCapsule;
    style.contentInsets=NSDirectionalEdgeInsetsZero;
    UIButton *b=[UIButton buttonWithConfiguration:style primaryAction:nil];
    b.frame=bounds;b.userInteractionEnabled=NO;b.isAccessibilityElement=NO;b.accessibilityElementsHidden=YES;
    return b;
}
static UIView *callMaterial333(CGRect frame,CGFloat radius,BOOL video){
    UIColor *wash=video?[UIColor colorWithWhite:.04 alpha:.23]:nil;
    UIView *g=wcgUIKitMaterial247(frame,radius,wcgGlassStyle548(video),wash,NO);
    g.userInteractionEnabled=NO;g.isAccessibilityElement=NO;g.accessibilityElementsHidden=YES;
    g.autoresizingMask=UIViewAutoresizingFlexibleWidth|UIViewAutoresizingFlexibleHeight;
    return g;
}
static NSString *const callPop333=@"WCD.call.scale",*const callFade333=@"WCD.call.reveal";
static void callScale333(UIView *v,CGFloat from,CGFloat to,BOOL hold);
static UIView *callBacking335(WCDCall333 *s,UIView *button){
    if(!button)return nil;
    return button==s.fold?s.hide:button==s.answer?s.yes:button==s.decline?s.no:nil;
}
static void callPress335(WCDCall333 *s,BOOL down,BOOL bounce){
    UIView *button=s.pressed;
    BOOL small=s.mode==CallSmall333;
    UIView *front=small?s.bar:button,*back=callBacking335(s,button);
    if(down){
        if(!front||!On176(G_global_press)||!bannerMotion317())return;
        s.scaled=YES;presses335++;
        if([back isKindOfClass:UIButton.class])((UIButton *)back).highlighted=YES;
    }else if(!s.scaled)return;
    CGFloat amount=small?.957:(button==s.answer||button==s.decline)?.908:.95;
    for(unsigned i=0;i<2;i++){
        UIView *part=i?back:front;
        if(!part)continue;
        if(down)callScale333(part,1,amount,YES);
        else if([part.layer animationForKey:callPop333]){
            NSNumber *value=[part.layer.presentationLayer valueForKeyPath:@"transform.scale"];
            CGFloat start=value?value.doubleValue:amount;
            [part.layer removeAnimationForKey:callPop333];
            if(bounce&&start>=.85&&start<=1)callScale333(part,start,1,NO);
        }
    }
    if(!down)s.scaled=NO;
}
static void callEnd333(WCDCall333 *s){
    callPress335(s,NO,NO);
    s.touch=nil;s.pressed=nil;s.dragged=NO;
    if(s.yes.highlighted)s.yes.highlighted=NO;
    if(s.no.highlighted)s.no.highlighted=NO;
    if(s.hide.highlighted)s.hide.highlighted=NO;
}
static void callClearButtons335(WCDCall333 *s){
    UIView *buttons[]={s.answer,s.decline,s.fold,s.message,s.yes,s.no,s.hide};
    for(unsigned i=0;i<sizeof(buttons)/sizeof(*buttons);i++)
        [buttons[i].layer removeAnimationForKey:callPop333];
}
static void callRestore333(WCDCall333 *s){
    callEnd333(s);
    [s.host.layer removeAnimationForKey:callPop333];
    [s.host.layer removeAnimationForKey:callFade333];
    for(UIView *v in s.host.subviews)[v.layer removeAnimationForKey:@"WCD.call.depart"];
    [s.bar.layer removeAnimationForKey:callPop333];
    callClearButtons335(s);
    [s.glass removeFromSuperview];[s.yes removeFromSuperview];[s.no removeFromSuperview];[s.hide removeFromSuperview];
    callRevert333(s,YES);
    if(s.mode)restores333++;
    s.glass=nil;s.yes=nil;s.no=nil;s.hide=nil;
    s.face=nil;s.bar=nil;s.answer=nil;s.decline=nil;s.fold=nil;
    s.mode=CallNone333;s.entered=NO;s.message=nil;s.confirmed=NO;
}
static BOOL callPrepare333(WCDCall333 *s,UIView *face,WCDCallMode333 mode,CGFloat radius,BOOL video){
    if(s.mode&&(s.face!=face||s.mode!=mode||s.video!=video||fabs(s.radius-radius)>.1||
       s.glass.superview!=face))callRestore333(s);
    if(!s.glass){
        UIView *glass=callMaterial333(face.bounds,radius,video&&mode==CallSmall333);
        if(!glass)return NO;
        s.glass=glass;s.face=face;s.mode=mode;s.video=video;s.radius=radius;
        if(mode==CallInvite333){s.portrait=readRatio332();invites333++;}
        if(mode==CallSmall333){minis333++;if(video)videoMinis333++;}
        if(mode==CallResult333)results333++;
        [face insertSubview:glass atIndex:0];
    }else reuses333++;
    if(!CGRectEqualToRect(s.glass.frame,face.bounds))s.glass.frame=face.bounds;
    return YES;
}
// Keep the real button, its hit area, spinner and glyph. Only the coloured
// disk underneath the glyph is replaced, and only after both styles exist.
static UIView *callDisk333(UIView *button){
    UIView *disk=nil;BOOL glyph=NO;
    for(UIView *v in button.subviews)if([v isKindOfClass:UIImageView.class]){
        if(callFull333(v,button))disk=v;
        else if(v.bounds.size.width>=12&&v.bounds.size.width<=button.bounds.size.width*.8)glyph=YES;
    }
    return glyph?disk:nil;
}
static void callUnder333(UIButton *back,UIView *button){
    if(!back)return;
    if(back.superview!=button.superview)[button.superview insertSubview:back belowSubview:button];
    if(!CGRectEqualToRect(back.frame,button.frame))back.frame=button.frame;
}
static BOOL callPair333(CGRect bounds,CGRect avatar,CGFloat rowTop,CGFloat line,CGRect *name,CGRect *type){
    CGFloat x=CGRectGetMaxX(avatar)+12,w=CGRectGetMaxX(bounds)-x-16;
    CGFloat y=CGRectGetMidY(avatar)-line-1;
    if(!isfinite(line)||line<12||w<110||y<CGRectGetMinY(bounds)+8||y+2*line+2>rowTop-4)return NO;
    *name=CGRectMake(x,y,w,line);
    *type=CGRectMake(x,y+line+2,w,line);
    return YES;
}
static BOOL callInvite333(WCDCall333 *s){
    UIView *v=s.host,*plate=callPlate333(v),*avatar=nil,*left=nil,*right=nil;
    UIButton *fold=nil;UILabel *name=nil,*type=nil;UIVisualEffectView *veil=nil;
    if(!plate||!v.clipsToBounds||v.bounds.size.height<100||v.bounds.size.height>210||
       v.bounds.size.width<245||v.subviews.count>24)return NO;
    for(UIView *part in v.subviews){
        if(part==s.glass||part==s.hide||part==s.no||part==s.yes)continue;
        if(callIs333(part,@"MultiTalkHDHeadView"))avatar=part;
        if(callIs333(part,@"VoipDescriptionButton")){
            if(!left)left=part;
            else if(!right)right=part;
            else return NO;
        }
        if([part isKindOfClass:UILabel.class]){
            if(callIs333(part,@"MMUILabel"))name=(id)part;
            if(callIs333(part,@"VoipAutoUpdateLabel"))type=(id)part;
        }
        if([part isKindOfClass:UIButton.class]&&callIs333(part,@"MMUIButton")&&
           part.bounds.size.width>=50&&part.bounds.size.width<v.bounds.size.width*.55&&
           part.bounds.size.height>=28&&part.bounds.size.height<=54)fold=(id)part;
        if([part isKindOfClass:UIVisualEffectView.class]&&callFull333(part,v))veil=(id)part;
    }
    if(!name||!type||!avatar||!left||!right||!fold||!goodRect(avatar.frame)||
       !goodRect(left.frame)||!goodRect(right.frame)||CGRectIntersectsRect(left.frame,right.frame))return NO;
    if(CGRectGetMidX(left.frame)>CGRectGetMidX(right.frame)){UIView *tmp=left;left=right;right=tmp;}
    if(CGRectGetMaxX(fold.frame)>CGRectGetMinX(left.frame))return NO;
    // The captured accept control alone owns the connecting spinner.
    // Follow it on mirrored layouts instead of guessing from the caption.
    for(UIView *part in left.subviews)if(callIs333(part,@"MMUIActivityIndicatorView")){
        UIView *tmp=left;left=right;right=tmp;break;
    }
    BOOL video=veil&&!veil.hidden;
    if(!callPrepare333(s,v,CallInvite333,30,video))return NO;
    callRound333(s,v,s.radius);
    callSet333(s,v,CallFill333,UIColor.clearColor);
    callSet333(s,plate,CallAlpha333,@0);
    // Leave the video stream and its privacy blur behind the glass. Never
    // turn an obscured video preview into an unfiltered frame.
    if(veil&&veil.superview==v&&[v.subviews indexOfObject:s.glass]<[v.subviews indexOfObject:veil])
        [v insertSubview:s.glass aboveSubview:veil];
    if(!veil&&v.subviews.firstObject!=s.glass)[v sendSubviewToBack:s.glass];
    if(s.portrait>0&&!avatar.layer.mask){
        CGFloat r=launchRadius332(avatar.bounds.size,s.portrait);
        if(r>0)callRound333(s,avatar,r);
    }
    callSet333(s,name,CallLabel333,UIColor.labelColor);
    callSet333(s,type,CallLabel333,UIColor.secondaryLabelColor);
    CGRect a,b;
    CGFloat line=ceil(MAX(name.font.lineHeight,type.font.lineHeight));
    if(CGAffineTransformIsIdentity(name.transform)&&CGAffineTransformIsIdentity(type.transform)&&
       callPair333(v.bounds,avatar.frame,MIN(fold.frame.origin.y,MIN(left.frame.origin.y,right.frame.origin.y)),line,&a,&b)){
        callSet333(s,name,CallFrame333,[NSValue valueWithCGRect:a]);
        callSet333(s,type,CallFrame333,[NSValue valueWithCGRect:b]);
    }
    s.fold=fold;s.answer=right;s.decline=left;
    if(!s.hide)s.hide=nativeBacking246(fold.frame,fold.bounds.size.height*.5);
    if(s.hide){
        callUnder333(s.hide,fold);
        callSet333(s,fold,CallFill333,UIColor.clearColor);
        callSet333(s,fold,CallTitle333,UIColor.labelColor);
        callIcon333(s,fold.imageView,UIColor.labelColor);
    }
    UIView *red=callDisk333(left),*green=callDisk333(right);
    if(red&&green){
        if(!s.no)s.no=callAction333(UIColor.systemRedColor,left.frame);
        if(!s.yes)s.yes=callAction333(UIColor.systemGreenColor,right.frame);
        if(s.yes&&s.no){
            callUnder333(s.no,left);callUnder333(s.yes,right);
            callSet333(s,red,CallAlpha333,@0);callSet333(s,green,CallAlpha333,@0);
        }
    }else{
        [s.no removeFromSuperview];[s.yes removeFromSuperview];s.no=nil;s.yes=nil;
    }
    return YES;
}

// The second VoipMinimizeView sits BELOW the clipped face. Never decorate
// that cached copy, the app switcher, or a full-screen video controller.
static BOOL callMiniSize333(CGSize size){
    return size.width>=48&&size.width<=124&&size.height>=48&&size.height<=185&&
        size.height>=size.width*.92&&size.height<=size.width*1.7;
}
static BOOL callSmall333(WCDCall333 *s){
    UIView *v=s.host,*face=nil,*hud=nil,*bar=v.superview;
    if(!callMiniSize333(v.bounds.size)||v.subviews.count>10)return NO;
    for(int k=0;k<6&&bar&&!callIs333(bar,@"MinimizeAbsorbFloatingView");k++)bar=bar.superview;
    if(!callIs333(bar,@"MinimizeAbsorbFloatingView"))return NO;
    for(UIView *p in v.subviews){
        if(!p.clipsToBounds||p.hidden||!callFull333(p,v)||[p isKindOfClass:UIControl.class])continue;
        for(UIView *t in p.subviews)if(callIs333(t,@"VoipMinimizeView")&&callFull333(t,p)){
            face=p;hud=t;break;
        }
        if(face)break;
    }
    if(!face||hud.hidden||hud.subviews.count>12)return NO;
    UIVisualEffectView *blur=nil;UILabel *label=nil,*timer=nil;UIImageView *icon=nil;
    for(UIView *p in hud.subviews){
        if(p==s.glass)continue;
        if([p isKindOfClass:UIVisualEffectView.class]&&callFull333(p,hud))blur=(id)p;
        if([p isKindOfClass:UILabel.class]){
            if(callIs333(p,@"MMTimerLabel"))timer=(id)p;else label=(id)p;
        }
        if([p isKindOfClass:UIImageView.class]&&p.bounds.size.width>=16&&p.bounds.size.width<=40)icon=(id)p;
    }
    if(!timer||(!label&&!icon))return NO;
    BOOL video=v.bounds.size.height>v.bounds.size.width*1.18;
    CGFloat radius=MIN(video?25:22,v.bounds.size.width*.4);
    if(!callPrepare333(s,hud,CallSmall333,radius,video))return NO;
    s.bar=bar;
    callSet333(s,face,CallFill333,UIColor.clearColor);
    callRound333(s,face,radius);
    if(blur&&[hud.subviews indexOfObject:s.glass]<[hud.subviews indexOfObject:blur])
        [hud insertSubview:s.glass aboveSubview:blur];
    // A connected video may remove the waiting veil. Keep live video clear.
    s.glass.hidden=video&&(!timer.hidden||!blur||blur.hidden||blur.alpha<.01);
    static UIColor *green;
    if(!green)green=[UIColor colorWithDynamicProvider:^UIColor *(UITraitCollection *traits){
        return traits.userInterfaceStyle==UIUserInterfaceStyleDark?rgb176(0x35DC8B):rgb176(0x008B50);
    }];
    UIColor *ink=video?UIColor.whiteColor:green;
    callSet333(s,label,CallLabel333,ink);
    if(!timer.hidden)callSet333(s,timer,CallLabel333,ink);
    if(!video)callIcon333(s,icon,ink);
    return YES;
}

static void callSync333(UIView *v);
// Result rows have no verified lifecycle class. Observe only our own
// decoration and release the visual lease when a cached row detaches.
@interface WCDResultLife335 : UIView
@property(nonatomic,weak) UIView *row;
@end
@implementation WCDResultLife335
- (void)didMoveToWindow{
    [super didMoveToWindow];
    if(self.window||!self.row)return;
    __weak UIView *row=self.row;
    __weak UIView *glass=callState333(self.row).glass;
    dispatch_async(dispatch_get_main_queue(),^{
        UIView *v=row;
        if(v&&!v.window&&glass&&callState333(v).glass==glass)callSync333(v);
    });
}
@end

// Both screenshots show a short row with a status on the left and an
// action on the right. The post-dismissal dumps contain neither view.
// Match that structure inside the call panel. Outside it also require
// WeChat's two fixed captions. Do not keep any text in the state or log.
static BOOL callCompactSize333(CGSize b,CGFloat width){
    return b.height>=40&&b.height<=82&&b.width>=width*.68&&b.width<=width&&b.width>3*b.height;
}
static BOOL callResultGuard335(BOOL panel,BOOL pair,BOOL control,BOOL icon,BOOL plate){
    return plate&&((panel&&control)||(pair&&(control||icon)));
}
static BOOL callResult333(WCDCall333 *s){
    UIView *v=s.host;
    if(!callCompactSize333(v.bounds.size,v.window.bounds.size.width)||v.subviews.count>20||
       [v isKindOfClass:UIButton.class]||[v isKindOfClass:UIScrollView.class])return NO;
    rows335++;
    BOOL panel=callIs333(v.window,@"VoIPMainWindow")&&callIs333(v.superview,@"VoIPInvitationBreadthView");
    if(callIs333(v,@"VoIP2PInvitationFullScreenView"))return NO;
    UILabel *label=nil,*link=nil;
    UIControl *action=nil;
    UIImageView *icon=nil,*arrow=nil;
    NSMutableArray<UIView *> *parts=[NSMutableArray arrayWithObject:v];
    NSMutableArray<UIView *> *backdrops=[NSMutableArray arrayWithCapacity:2];
    BOOL fill=settingsHasFill530(v);
    for(NSUInteger k=0;k<parts.count;k++){
        UIView *node=parts[k];
        if(node.subviews.count>20)return NO;
        for(UIView *p in node.subviews){
            if(p==s.glass||p==s.yes||p==s.no||p==s.hide||p.hidden||!goodRect(p.bounds))continue;
            CGRect rect=[p convertRect:p.bounds toView:v];
            if(!CGRectIntersectsRect(rect,v.bounds))continue;
            BOOL full=fabs(rect.size.width-v.bounds.size.width)<4&&fabs(rect.size.height-v.bounds.size.height)<4;
            CGFloat mx=CGRectGetMidX(rect)-CGRectGetMinX(v.bounds);
            BOOL trailing=mx>v.bounds.size.width*.6;
            if([p isKindOfClass:UIVisualEffectView.class]){
                UIVisualEffectView *blur=(id)p;
                if(!full)continue;
                if(blur.contentView.subviews.count){
                    if(parts.count>=36)return NO;
                    [parts addObject:blur.contentView];
                }
                [backdrops addObject:p];continue;
            }
            if([p isKindOfClass:UIImageView.class]){
                if(full){
                    // The image may itself host labels or the action.
                    // Suppress just its bitmap and the nested blur then.
                    if(p.subviews.count){
                        if(parts.count>=36)return NO;
                        [parts addObject:p];
                    }
                    [backdrops addObject:p];
                }else if(rect.size.width<=36&&rect.size.height<=36){
                    if(mx<v.bounds.size.width*.24)icon=(id)p;
                    if(trailing)arrow=(id)p;
                }
                continue;
            }
            if([p isKindOfClass:UILabel.class]){
                if(trailing)link=(id)p;else if(!label)label=(id)p;
                continue;
            }
            if([p isKindOfClass:UIScrollView.class]||callIs333(p,@"VoipDescriptionButton"))return NO;
            if([p isKindOfClass:UIControl.class]&&trailing&&rect.size.width>=30&&rect.size.height>=16)action=(id)p;
            if(full&&settingsHasFill530(p))fill=YES;
            if(p.subviews.count||full){
                if(parts.count>=36)return NO;
                [parts addObject:p];
            }
        }
    }
    if(!label)return NO;
    UIButton *button=[action isKindOfClass:UIButton.class]?(id)action:nil;
    BOOL pair=([label.text isEqualToString:@"已拒绝通话"]||[label.text isEqualToString:@"已拒絕通話"])&&
        ([link.text isEqualToString:@"发消息"]||[button.currentTitle isEqualToString:@"发消息"]||
         [link.text isEqualToString:@"發訊息"]||[button.currentTitle isEqualToString:@"發訊息"]);
    if(!callResultGuard335(panel,pair,action!=nil,icon!=nil,fill||backdrops.count||s.mode==CallResult333))return NO;
    UIView *previous=s.glass;
    if(!callPrepare333(s,v,CallResult333,v.bounds.size.height*.5,NO))return NO;
    if(previous!=s.glass&&[s.glass isKindOfClass:UIVisualEffectView.class]){
        WCDResultLife335 *watch=[WCDResultLife335 new];
        watch.row=v;watch.userInteractionEnabled=NO;watch.accessibilityElementsHidden=YES;
        [((UIVisualEffectView *)s.glass).contentView addSubview:watch];
    }
    for(UIView *p in backdrops){
        if([p isKindOfClass:UIVisualEffectView.class]&&((UIVisualEffectView *)p).contentView.subviews.count)
            callSet333(s,p,CallEffect335,nil);
        else if([p isKindOfClass:UIImageView.class]&&p.subviews.count)
            callSet333(s,p,CallGlyph333,nil);
        else callSet333(s,p,CallAlpha333,@0);
    }
    for(UIView *p in parts)if(p==v||bannerSize317(p,v))callSet333(s,p,CallFill333,UIColor.clearColor);
    callRound333(s,v,s.radius);
    callSet333(s,label,CallLabel333,UIColor.labelColor);
    callIcon333(s,icon,UIColor.systemRedColor);
    callSet333(s,button,CallTitle333,UIColor.systemBlueColor);
    if(!button||!isWithin(link,button))callSet333(s,link,CallLabel333,UIColor.systemBlueColor);
    callIcon333(s,arrow?:button.imageView,UIColor.systemBlueColor);
    s.message=action?:link;
    if(pair&&!s.confirmed){s.confirmed=YES;confirmed335++;}
    return YES;
}

// The invitation lives in VoIPMainWindow, the mini in the app window.
// Store only scene-local geometry between a real tap and the destination.
// A single, empty glass surface can bridge the two clipping hierarchies.
@interface WCDFlight333 : NSObject
@property(nonatomic) CGRect source,sceneBounds;
@property(nonatomic) WCDCallMode333 target;
@property(nonatomic) CFTimeInterval stamp,lastCheck;
@property(nonatomic,assign) CFRunLoopObserverRef observer;
@property(nonatomic) unsigned checks;
@property(nonatomic) BOOL down;
@property(nonatomic) CGFloat radius;
@property(nonatomic,weak) UIView *arrival,*departure;
@property(nonatomic,weak) UIView *carrier;
@end
@implementation WCDFlight333 @end
static WCDFlight333 *flight333(UIWindowScene *scene){
    return objc_getAssociatedObject(scene,&flightKey333);
}
static void callStop335(WCDFlight333 *f);
static void callCancel333(UIWindowScene *scene){
    WCDFlight333 *f=flight333(scene);
    if(!f)return;
    callStop335(f);
    objc_setAssociatedObject(scene,&flightKey333,nil,OBJC_ASSOCIATION_ASSIGN);
    for(UIView *p in f.departure.subviews)[p.layer removeAnimationForKey:@"WCD.call.depart"];
    [f.carrier removeFromSuperview];
    [f.arrival.layer removeAnimationForKey:callFade333];
}
static BOOL callVisible333(UIView *view){
    UIWindow *window=view.window;
    if(!window||window.hidden||window.alpha<.01||!goodRect(view.bounds))return NO;
    for(UIView *p=view;p&&p!=window;p=p.superview)if(p.hidden||p.alpha<.01)return NO;
    CGRect r=[view convertRect:view.bounds toView:window];
    return goodRect(r)&&CGRectContainsPoint(window.bounds,CGPointMake(CGRectGetMidX(r),CGRectGetMidY(r)));
}
static void callProbe335(UIWindowScene *scene,WCDFlight333 *f);
static BOOL callFresh333(CFTimeInterval age,BOOL boundsMatch){
    return boundsMatch&&isfinite(age)&&age>=0&&age<.8;
}
static void callStop335(WCDFlight333 *f){
    if(f.observer){CFRunLoopObserverInvalidate(f.observer);f.observer=NULL;}
}
// No timer or forced redraw. Only listen for an already scheduled UIKit
// transaction while the actual destination is still missing.
static void callWatch335(UIWindowScene *scene,WCDFlight333 *f){
    if(!scene||!f||f.observer||f.arrival||flight333(scene)!=f)return;
    __weak UIWindowScene *weakScene=scene;
    __weak WCDFlight333 *weakFlight=f;
    CFRunLoopObserverRef observer=CFRunLoopObserverCreateWithHandler(NULL,kCFRunLoopBeforeWaiting,true,0,
        ^(CFRunLoopObserverRef token,__unused CFRunLoopActivity activity){
            UIWindowScene *owner=weakScene;
            WCDFlight333 *pending=weakFlight;
            if(!owner||!pending||flight333(owner)!=pending||pending.arrival){
                CFRunLoopObserverInvalidate(token);return;
            }
            CFTimeInterval now=CACurrentMediaTime();
            if(!callFresh333(now-pending.stamp,CGRectEqualToRect(owner.coordinateSpace.bounds,pending.sceneBounds))||
               owner.activationState!=UISceneActivationStateForegroundActive||pending.checks>=48){
                expired335++;callCancel333(owner);return;
            }
            if(now-pending.lastCheck<.012)return;
            pending.lastCheck=now;pending.checks++;
            @try{callProbe335(owner,pending);}
            @catch(__unused NSException *e){errors333++;callCancel333(owner);}
        });
    if(!observer)return;
    f.observer=observer;
    CFRunLoopAddObserver(CFRunLoopGetMain(),observer,kCFRunLoopCommonModes);
    CFRelease(observer);
}
static CGRect callScreenRect335(UIView *v,UIWindow *w){
    CALayer *a=v.layer.presentationLayer,*b=w.layer.presentationLayer;
    if(a&&b&&a.superlayer){
        CGRect actual=[a convertRect:a.bounds toLayer:b];
        if(goodRect(actual)&&CGRectIntersectsRect(actual,w.bounds))return actual;
    }
    return [v convertRect:v.bounds toView:w];
}
static void callArm333(WCDCall333 *s,WCDCallMode333 target){
    UIWindow *w=s.host.window;
    UIWindowScene *scene=w.windowScene;
    if(!scene||!callVisible333(s.host)||scene.activationState!=UISceneActivationStateForegroundActive)return;
    if(!bannerMotion317()&&target!=CallResult333)return;
    WCDFlight333 *prior=flight333(scene);
    UIView *source=s.host;
    if(prior.arrival==source&&prior.carrier.window==w){source=prior.carrier;reroutes335++;}
    CGRect from=callScreenRect335(source,w);
    callCancel333(scene);
    WCDFlight333 *f=[WCDFlight333 new];
    f.source=[w convertRect:from toCoordinateSpace:scene.coordinateSpace];
    f.sceneBounds=scene.coordinateSpace.bounds;f.target=target;f.stamp=CACurrentMediaTime();f.radius=s.radius;
    f.departure=s.host;f.down=YES;
    objc_setAssociatedObject(scene,&flightKey333,f,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
}
static void callCommit335(UIWindowScene *scene,WCDFlight333 *f){
    if(!f||!f.down||f.arrival||flight333(scene)!=f)return;
    f.down=NO;f.stamp=CACurrentMediaTime();
    if(f.target==CallInvite333)miniTaps335++;
    callWatch335(scene,f);
}

static void callScale333(UIView *v,CGFloat from,CGFloat to,BOOL hold){
    if(!v||!CGAffineTransformIsIdentity(v.transform)||!bannerMotion317())return;
    CASpringAnimation *a=[CASpringAnimation animationWithKeyPath:@"transform.scale"];
    a.additive=NO;a.fromValue=@(from);a.toValue=@(to);a.mass=1;a.stiffness=420;a.damping=33;
    a.duration=MIN(hold?.20:.34,a.settlingDuration);
    if(hold){a.fillMode=kCAFillModeForwards;a.removedOnCompletion=NO;}
    [v.layer addAnimation:a forKey:callPop333];
}
static void callEnter333(WCDCall333 *s){
    UIView *v=s.host;UIWindow *w=v.window;UIWindowScene *scene=w.windowScene;
    if(!scene||!callVisible333(v)||scene.activationState!=UISceneActivationStateForegroundActive)return;
    WCDFlight333 *f=flight333(scene);
    if(f&&(!f.down||!callState333(f.departure).touch)&&!callFresh333(CACurrentMediaTime()-f.stamp,CGRectEqualToRect(scene.coordinateSpace.bounds,f.sceneBounds))){
        callCancel333(scene);f=nil;
    }
    if(f.arrival==v&&(f.target!=s.mode||f.carrier.window!=w||
       !CGRectContainsPoint(CGRectInset(f.carrier.frame,-2,-2),[v convertPoint:v.bounds.origin toView:w]))){
        callCancel333(scene);f=nil;
    }
    if(f&&f.down&&f.target==s.mode){
        if(f.departure!=v&&callVisible333(f.departure))return;
        callCommit335(scene,f);
    }
    if(!bannerMotion317()){
        if(f.target==s.mode)callCancel333(scene);
        s.entered=YES;return;
    }
    if(!f||f.target!=s.mode||f.carrier||f.arrival){
        if(!s.entered&&!s.touch&&!v.layer.animationKeys.count){
            if(s.mode==CallInvite333){
                callScale333(v,.948,1,NO);
                // The native button and backing settle as a pair.
                callScale333(s.answer,.87,1,NO);callScale333(s.yes,.87,1,NO);
                callScale333(s.decline,.87,1,NO);callScale333(s.no,.87,1,NO);
            }else if(s.mode==CallResult333)callScale333(v,.97,1,NO);
        }
        s.entered=YES;return;
    }
    CGRect start=[w convertRect:f.source fromCoordinateSpace:scene.coordinateSpace];
    CGRect end=[v convertRect:v.bounds toView:w];
    if(!goodRect(start)||!goodRect(end)||!CGRectContainsRect(CGRectInset(w.bounds,-2,-2),end))return;
    UIView *glass=callMaterial333(start,f.radius,NO);
    if(!glass){callCancel333(scene);return;}
    s.entered=YES;
    callStop335(f);
    f.stamp=CACurrentMediaTime();
    f.arrival=v;f.carrier=glass;
    UIView *old=f.departure;
    if(old&&old!=v&&callVisible333(old)&&callState333(old).mode==CallInvite333){
        CABasicAnimation *out=[CABasicAnimation animationWithKeyPath:@"opacity"];
        out.toValue=@0;out.duration=.115;out.removedOnCompletion=NO;out.fillMode=kCAFillModeForwards;
        for(UIView *p in old.subviews)if(!p.hidden&&!callFull333(p,old))
            [p.layer addAnimation:out forKey:@"WCD.call.depart"];
    }
    [w addSubview:glass];
    [v.layer removeAnimationForKey:callPop333];
    BOOL compact=s.mode==CallResult333;
    CFTimeInterval duration=compact?.26:(s.mode==CallSmall333?.32:.36);
    CAKeyframeAnimation *show=[CAKeyframeAnimation animationWithKeyPath:@"opacity"];
    show.values=@[@0,@0,@(v.layer.opacity)];show.keyTimes=@[@0,compact?@.18:@.39,@1];show.duration=duration;
    [v.layer addAnimation:show forKey:callFade333];
    if(s.mode==CallSmall333)flights333++;else if(s.mode==CallResult333)compacts333++;else expands333++;
    __weak UIWindowScene *weakScene=scene;
    // Layout can run with UIView animations disabled. Use one explicit
    // Core Animation spring for all three properties of our bridge.
    CABasicAnimation *(^spring)(NSString *,id,id)=^CABasicAnimation *(NSString *key,id a,id b){
        CASpringAnimation *part=[CASpringAnimation animationWithKeyPath:key];
        part.fromValue=a;part.toValue=b;
        part.mass=1;part.stiffness=46/(duration*duration);part.damping=12/duration;
        part.duration=duration;
        return part;
    };
    CGPoint target=CGPointMake(CGRectGetMidX(end),CGRectGetMidY(end));
    CAAnimationGroup *move=[CAAnimationGroup animation];
    move.duration=duration;
    move.animations=@[
        spring(@"position",[NSValue valueWithCGPoint:glass.center],[NSValue valueWithCGPoint:target]),
        spring(@"bounds.size",[NSValue valueWithCGSize:start.size],[NSValue valueWithCGSize:end.size]),
        spring(@"cornerRadius",@(f.radius),@(s.radius))
    ];
    CAKeyframeAnimation *fade=[CAKeyframeAnimation animationWithKeyPath:@"opacity"];
    fade.values=@[@1,@1,@0];fade.keyTimes=@[@0,compact?@.28:@.48,@1];fade.duration=duration;
    [CATransaction begin];
    [CATransaction setDisableActions:YES];
    [CATransaction setCompletionBlock:^{
        UIWindowScene *owner=weakScene;
        if(owner&&flight333(owner)==f)callCancel333(owner);
        else [glass removeFromSuperview];
    }];
    @try{
        glass.frame=end;glass.layer.cornerRadius=s.radius;glass.layer.opacity=0;
        [glass.layer addAnimation:move forKey:@"WCD.call.motion"];
        [glass.layer addAnimation:fade forKey:callFade333];
    }@finally{[CATransaction commit];}
}

static BOOL callAllowed333(void){
    return On176(G_global_voip)&&supportsGlassOS661()&&!UIAccessibilityIsReduceTransparencyEnabled()&&
        NSProcessInfo.processInfo.thermalState<NSProcessInfoThermalStateCritical;
}
static void callSync333(UIView *v){
    if(!v||!NSThread.isMainThread)return;
    WCDCall333 *s=callState333(v);
    if(s.busy)return;
    if(s.scaled&&!s.touch)callEnd333(s);
    UIWindow *w=v.window;
    if(!s){
        if(!w)return;
        s=[WCDCall333 new];s.host=v;
        s.changes=[NSMutableArray arrayWithCapacity:16];
        objc_setAssociatedObject(v,&callKey333,s,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
        [callHosts333 addObject:v];
    }
    s.busy=YES;
    @try{
        UIWindowScene *owner=s.scene?:w.windowScene;
        WCDFlight333 *pending=flight333(owner);
        if(pending&&pending.arrival==v&&(!w||w.hidden||owner!=w.windowScene))callCancel333(owner);
        else if(pending.down&&pending.departure==v&&(!w||w.hidden)&&!s.dragged)callCommit335(owner,pending);
        s.scene=w.windowScene;
        BOOL active=w&&!w.hidden&&callAllowed333()&&UIApplication.sharedApplication.applicationState!=UIApplicationStateBackground;
        BOOL mini=callIs333(v,@"VoIPMiniInAppView");
        BOOL invitation=callIs333(w,@"VoIPMainWindow")&&callIs333(v.superview,@"VoIPInvitationBreadthView");
        [UIView performWithoutAnimation:^{
            for(WCDChange333 *entry in s.changes)entry.used=NO;
            BOOL matched=NO;
            if(active&&goodRect(v.bounds)){
                if(mini)matched=callSmall333(s);
                else if(callCompactSize333(v.bounds.size,w.bounds.size.width)&&
                        (callIs333(w,@"VoIPMainWindow")||s.mode==CallResult333||
                         (pending.target==CallResult333&&!pending.down&&w.isKeyWindow)))matched=callResult333(s);
                else if(invitation&&callIs333(v,@"VoIPNewMTInvitationBreadthInviteView"))matched=callInvite333(s);
                if(!matched)misses333++;
            }
            if(matched)callRevert333(s,NO);
            else if(s.mode)callRestore333(s);
        }];
        if(!s.mode&&pending.arrival==v&&flight333(owner)==pending)callCancel333(owner);
        if(!w||(!s.mode&&!mini&&!callIs333(v,@"VoIPNewMTInvitationBreadthInviteView"))){
            [callHosts333 removeObject:v];
            objc_setAssociatedObject(v,&callKey333,nil,OBJC_ASSOCIATION_ASSIGN);
        }else if(s.mode)callEnter333(s);
    }@catch(__unused NSException *e){
        errors333++;
        @try{callCancel333(w.windowScene);callRestore333(s);}@catch(__unused NSException *ignored){}
    }@finally{s.busy=NO;}
}

static void callPanel333(UIView *panel){
    if(!panel.window){
        for(UIView *v in panel.subviews)if(callState333(v)&&!v.window)callSync333(v);
        return;
    }
    if(!callIs333(panel.window,@"VoIPMainWindow")||panel.subviews.count>14)return;
    for(UIView *v in panel.subviews){
        if(callIs333(v,@"VoIP2PInvitationFullScreenView"))continue;
        if(callState333(v)||callIs333(v,@"VoIPNewMTInvitationBreadthInviteView")||
           callCompactSize333(v.bounds.size,panel.window.bounds.size.width))callSync333(v);
    }
}
// Look only in the top shells of the call window. During a confirmed
// decline the transient feedback can also be a window-level overlay.
static BOOL callScan335(UIView *parent,unsigned depth,unsigned *budget){
    if(!parent||!*budget||parent.hidden||parent.subviews.count>24||[parent isKindOfClass:UIScrollView.class])return NO;
    UIWindow *w=parent.window;
    for(UIView *part in parent.subviews.reverseObjectEnumerator){
        if(!*budget)break;
        (*budget)--;
        if(part.hidden||[part isKindOfClass:UIScrollView.class]||[part isKindOfClass:UIButton.class]||
           [part isKindOfClass:UIImageView.class]||[part isKindOfClass:UILabel.class]||
           [part isKindOfClass:UIVisualEffectView.class]||callIs333(part,@"VoIP2PInvitationFullScreenView")||
           (callIs333(part,@"VoIPNewMTInvitationBreadthInviteView")&&callState333(part).mode==CallInvite333)||
           part.bounds.size.width<w.bounds.size.width*.68)continue;
        if(callCompactSize333(part.bounds.size,w.bounds.size.width)){
            CGRect row=[part convertRect:part.bounds toView:w];
            if(CGRectGetMidY(row)>CGRectGetMinY(w.bounds)+w.safeAreaInsets.top+110||!callVisible333(part))continue;
            callSync333(part);
            if(callState333(part).mode==CallResult333)return YES;
        }else if(depth&&callScan335(part,depth-1,budget))return YES;
    }
    return NO;
}
static void callLookup335(UIWindow *w){
    if(!w||w.hidden||!callAllowed333())return;
    BOOL voip=callIs333(w,@"VoIPMainWindow");
    unsigned budget=voip?42:14;
    if(voip&&callScan335(w.rootViewController.viewIfLoaded,3,&budget))return;
    callScan335(w,0,&budget);
}
static void callProbe335(UIWindowScene *scene,WCDFlight333 *f){
    if(!callAllowed333()){callCancel333(scene);return;}
    probes335++;
    for(UIView *v in callHosts333.allObjects){
        if(v.window.windowScene!=scene||!callVisible333(v))continue;
        if(callState333(v).mode!=f.target&&!(f.target==CallResult333&&v==f.departure)&&
           !(f.target==CallSmall333&&callIs333(v,@"VoIPMiniInAppView")))continue;
        callSync333(v);
        if(f.arrival||flight333(scene)!=f)return;
    }
    if(f.target==CallSmall333)return;
    for(UIWindow *w in scene.windows){
        if(w.hidden||!callIs333(w,@"VoIPMainWindow"))continue;
        if(f.target==CallResult333)callLookup335(w);
        else{
            UIView *root=w.rootViewController.viewIfLoaded;
            if(root.subviews.count<=16)for(UIView *panel in root.subviews){
                if(!callIs333(panel,@"VoIPInvitationBreadthView"))continue;
                callPanel333(panel);
                if(f.arrival||flight333(scene)!=f)return;
                // A tap may reopen directly to the live call instead of
                // reusing the compact invite. Leave its video layer intact.
                for(UIView *view in panel.subviews){
                    if(!callIs333(view,@"VoIP2PInvitationFullScreenView")||!callVisible333(view)||
                       !view.subviews.count||view.alpha<.5||view.bounds.size.height<w.bounds.size.height*.65)continue;
                    if(bannerMotion317()){
                        CGRect from=[w convertRect:f.source fromCoordinateSpace:scene.coordinateSpace];
                        CGFloat shift=CGRectGetMidX(from)-CGRectGetMidX(w.bounds);
                        CASpringAnimation *a=[CASpringAnimation animationWithKeyPath:@"position.x"];
                        a.additive=YES;a.fromValue=@(shift*.12);a.toValue=@0;
                        a.stiffness=360;a.damping=34;a.duration=.32;
                        [view.layer addAnimation:a forKey:@"WCD.call.open"];
                        callScale333(view,.947,1,NO);
                    }
                    full335++;callCancel333(scene);return;
                }
            }
        }
        if(f.arrival||flight333(scene)!=f)return;
    }
    if(f.target==CallResult333&&!callIs333(scene.keyWindow,@"VoIPMainWindow"))callLookup335(scene.keyWindow);
}
static void callAfter333(UIView *v){
    if(!NSThread.isMainThread)return;
    @try{
        if(callIs333(v,@"VoIPInvitationBreadthView")){
            callPanel333(v);
            if(callIs333(v.window,@"VoIPMainWindow"))callLookup335(v.window);
        }else if(callIs333(v,@"VoipMinimizeView")){
            UIView *mini=v.superview.superview;
            if(callIs333(mini,@"VoIPMiniInAppView")&&callFull333(v.superview,mini))callSync333(mini);
        }else callSync333(v);
    }@catch(__unused NSException *e){errors333++;}
}
static void voipInstall333(void){
    if(!callHosts333)callHosts333=[NSHashTable weakObjectsHashTable];
    if(callHooks333==8)return;
    static IMP original[4][2];
    NSString *names[]={@"VoIPNewMTInvitationBreadthInviteView",@"VoIPMiniInAppView",
                       @"VoIPInvitationBreadthView",@"VoipMinimizeView"};
    for(unsigned i=0;i<4;i++){
        Class cls=NSClassFromString(names[i]);
        if(!cls||cls==UIView.class||![cls isSubclassOfClass:UIView.class])continue;
        for(unsigned j=0;j<2;j++){
            IMP *imp=&original[i][j];
            if(*imp)continue;
            SEL sel=j?@selector(didMoveToWindow):@selector(layoutSubviews);
            IMP hook=imp_implementationWithBlock(^(UIView *view){
                ((void(*)(UIView *,SEL))*imp)(view,sel);
                if(view.class==cls)callAfter333(view);
            });
            if(!hook)continue;
            if(install(cls,sel,hook,imp))callHooks333++;
            else imp_removeBlock(hook);
        }
    }
}
static void voipPause333(UIWindowScene *scene){
    if(scene)callCancel333(scene);
    else for(UIScene *item in UIApplication.sharedApplication.connectedScenes)
        if([item isKindOfClass:UIWindowScene.class])callCancel333((id)item);
    for(UIView *v in callHosts333.allObjects){
        if(scene&&v.window.windowScene!=scene)continue;
        WCDCall333 *s=callState333(v);
        callEnd333(s);
        callClearButtons335(s);
        [v.layer removeAnimationForKey:callPop333];[v.layer removeAnimationForKey:callFade333];
        [s.bar.layer removeAnimationForKey:callPop333];
    }
}
static void voipRefresh333(UIWindow *window){
    if(callHooks333<8)voipInstall333();
    if(!window&&(!callAllowed333()||!bannerMotion317()))voipPause333(nil);
    if(window.hidden&&flight333(window.windowScene).arrival.window==window)callCancel333(window.windowScene);
    for(UIView *v in callHosts333.allObjects)if(!window||v.window==window)callSync333(v);
    if(callIs333(window,@"VoIPMainWindow")&&!window.hidden){
        UIView *root=window.rootViewController.viewIfLoaded;
        if(root.subviews.count<=16)for(UIView *v in root.subviews)
            if(callIs333(v,@"VoIPInvitationBreadthView"))callPanel333(v);
        callLookup335(window);
    }
}
static BOOL callDrag333(CGPoint start,CGPoint point){
    return hypot(start.x-point.x,start.y-point.y)>6;
}
// Observe the existing sendEvent: path. No replacement targets, simulated
// taps or additional gesture recognizers. Record the source before dispatch.
static BOOL callFinish335(BOOL ended,BOOL inside,BOOL dragged){
    return ended&&inside&&!dragged;
}
static void callDisarm335(WCDCall333 *s){
    WCDFlight333 *f=flight333(s.scene);
    if(f.down&&f.departure==s.host)callCancel333(s.scene);
    callEnd333(s);
}
static void voipTouch333(UIWindow *w,UITouch *t){
    if(!callHosts333.count||!NSThread.isMainThread)return;
    if(!t){
        for(UIView *v in callHosts333.allObjects)if(v.window==w)callDisarm335(callState333(v));
        return;
    }
    if(t.phase==UITouchPhaseStationary)return;
    for(UIView *v in callHosts333.allObjects){
        if(v.window!=w)continue;
        WCDCall333 *s=callState333(v);
        if(!s.mode)continue;
        BOOL small=s.mode==CallSmall333;
        if(t.phase==UITouchPhaseBegan){
            if(s.touch||!callVisible333(v))continue;
            if(small){
                if(!isWithin(t.view,s.bar)||!CGRectContainsPoint(v.bounds,[t locationInView:v]))continue;
            }else if(!isWithin(t.view,v))continue;
            UIView *button=small?v:nil;
            if(s.mode==CallResult333){
                if(s.message&&(isWithin(t.view,s.message)||CGRectContainsPoint(s.message.bounds,[t locationInView:s.message])))button=s.message;
            }else if(!small){
                // The full-size native responder sometimes receives the
                // initial hit. Geometry is only used for visual feedback.
                UIView *actions[]={s.fold,s.decline,s.answer};
                for(unsigned i=0;i<3;i++){
                    UIView *part=actions[i];
                    if(!part||part.hidden||part.alpha<.01)continue;
                    if(isWithin(t.view,part)||CGRectContainsPoint(part.bounds,[t locationInView:part])){button=part;break;}
                }
            }
            if(!button)continue;
            s.touch=t;s.pressed=button;s.down=[t locationInView:w];s.dragged=NO;
            if(small)callArm333(s,CallInvite333);
            else if(button==s.fold)callArm333(s,CallSmall333);
            else if(button==s.decline)callArm333(s,CallResult333);
            else callCancel333(w.windowScene);
            callPress335(s,YES,NO);
            return;
        }
        if(s.touch!=t)continue;
        UIView *button=s.pressed;
        if(small&&t.phase==UITouchPhaseMoved&&callDrag333(s.down,[t locationInView:w])){
            s.dragged=YES;drags333++;
            callPress335(s,NO,YES);
            callDisarm335(s);return;
        }
        BOOL inside=button&&!button.hidden&&CGRectContainsPoint(button.bounds,[t locationInView:button]);
        if(t.phase==UITouchPhaseMoved&&inside)return;
        WCDFlight333 *f=flight333(w.windowScene);
        if(f.down&&f.departure==v&&callFinish335(t.phase==UITouchPhaseEnded,inside,s.dragged))
            callCommit335(w.windowScene,f);
        callPress335(s,NO,YES);
        callDisarm335(s);
        return;
    }
}

static void voipReport333(NSMutableString *out){
    unsigned long live=0,buttons=0;
    for(UIView *v in callHosts333){
        WCDCall333 *s=callState333(v);
        if(s.glass.window&&callVisible333(v)){live++;if(s.yes.window&&s.no.window)buttons++;}
    }
    [out appendFormat:@"voip335 confirmed=%lu presses=%lu miniTaps=%lu fullscreen=%lu probes=%lu timeout=%lu interrupted=%lu rowChecks=%lu\n",
        confirmed335,presses335,miniTaps335,full335,probes335,expired335,reroutes335,rows335];
    [out appendFormat:@"voip333 hooks=%lu enabled=%d live=%lu actions=%lu invites=%lu minis=%lu videoMinis=%lu results=%lu reuse=%lu restores=%lu fold=%lu expand=%lu compact=%lu drag=%lu miss=%lu errors=%lu\n",
        callHooks333,On176(G_global_voip),live,buttons,invites333,minis333,videoMinis333,results333,
        reuses333,restores333,flights333,expands333,compacts333,drags333,misses333,errors333];
}
