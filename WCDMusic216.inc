// Retained only for the lifetime of an active Ting glass. A reused label or a
// player changing from play to pause always owns its new content.
static NSUInteger musicInk216,articleMounts216;
static double musicChannel216(double x){
    return x<=.04045?x/12.92:pow((x+.055)/1.055,2.4);
}
static double musicLight216(double r,double g,double b){
    return .2126*musicChannel216(r)+.7152*musicChannel216(g)+.0722*musicChannel216(b);
}
static int musicNeedsInk216(double bg,double r,double g,double b,double alpha){
    if(alpha<=.02||fabs(r-g)>.16||fabs(r-b)>.16||fabs(g-b)>.16)return 0;
    double fg=musicLight216(r,g,b)*alpha+bg*(1-alpha);
    return (fmax(bg,fg)+.05)/(fmin(bg,fg)+.05)<4.5;
}

@interface WCDMusicInk216 : NSObject
@property(nonatomic,weak) UIView *view;
@property(nonatomic,strong) UIColor *original,*ink;
@property(nonatomic,strong) NSAttributedString *before,*after;
@property(nonatomic,strong) UIImage *originalImage,*templateImage;
@property(nonatomic) double backdrop;
- (void)restore;
@end
@implementation WCDMusicInk216
- (void)restore {
    UIView *v=self.view;
    if([v isKindOfClass:UILabel.class]){
        UILabel *label=(UILabel *)v;
        if(self.after){
            if(label.attributedText==self.after)label.attributedText=self.before;
        }else if(self.ink&&[label.textColor isEqual:self.ink])label.textColor=self.original;
    }else{
        if([v isKindOfClass:UIImageView.class]&&self.templateImage&&((UIImageView *)v).image==self.templateImage)
            ((UIImageView *)v).image=self.originalImage;
        if(self.ink&&[v.tintColor isEqual:self.ink])v.tintColor=self.original;
    }
}
@end

static BOOL musicPoor216(UIColor *color,UITraitCollection *traits,double light){
    CGFloat r,g,b,a;
    return [color isKindOfClass:UIColor.class]&&
        [[color resolvedColorWithTraitCollection:traits] getRed:&r green:&g blue:&b alpha:&a]&&
        musicNeedsInk216(light,r,g,b,a);
}
static void musicRestore216(WCGMessageSurface608 *surface){
    for(WCDMusicInk216 *style in surface.music216)[style restore];
    surface.music216=nil;
}
static double musicBase216(WCGMessageSurface608 *surface,UITraitCollection *traits){
    CGFloat r=0,g=0,b=0,a=0,x=0,y=0,z=0;
    BOOL dark=traits.userInterfaceStyle==UIUserInterfaceStyleDark;
    UIColor *base=[sharedPageBase586(traits) resolvedColorWithTraitCollection:traits];
    if(![base getRed:&x green:&y blue:&z alpha:NULL])x=y=z=dark?.10:.95;
    UIColor *tint=[surface.tint resolvedColorWithTraitCollection:traits];
    if(![tint getRed:&r green:&g blue:&b alpha:&a])a=0;
    return musicLight216(x+(r-x)*a,y+(g-y)*a,z+(b-z)*a);
}
static void musicApply216(WCGMessageSurface608 *surface,WCGMessageCandidate608 *candidate){
    if(!candidate.music216.count||surface.glass.superview!=candidate.anchor){musicRestore216(surface);return;}
    UITraitCollection *traits=candidate.anchor.traitCollection;
    double bg=musicBase216(surface,traits);
    UIColor *ink=bg>.179?UIColor.blackColor:UIColor.whiteColor;
    NSMutableArray *old=[surface.music216 mutableCopy],*next=[NSMutableArray array];
    for(UIView *v in candidate.music216){
        UILabel *label=[v isKindOfClass:UILabel.class]?(UILabel *)v:nil;
        UIImageView *icon=[v isKindOfClass:UIImageView.class]?(UIImageView *)v:nil;
        WCDMusicInk216 *prior=nil;
        for(WCDMusicInk216 *entry in old)if(entry.view==v){prior=entry;break;}
        if(prior){
            [old removeObjectIdenticalTo:prior];
            BOOL current=label?(prior.after?label.attributedText==prior.after:[label.textColor isEqual:prior.ink]):
                ([v.tintColor isEqual:prior.ink]&&(!prior.templateImage||icon.image==prior.templateImage));
            if(current&&fabs(prior.backdrop-bg)<.001){[next addObject:prior];continue;}
            [prior restore];
        }
        WCDMusicInk216 *style=[WCDMusicInk216 new];
        style.view=v;style.ink=ink;style.backdrop=bg;
        if(label){
            NSAttributedString *attributed=label.attributedText;
            style.original=label.textColor;
            if(attributed.length){
                __block NSMutableAttributedString *copy=nil;
                [attributed enumerateAttribute:NSForegroundColorAttributeName inRange:NSMakeRange(0,attributed.length)
                                      options:0 usingBlock:^(id value,NSRange range,BOOL *stop){
                    if(!musicPoor216(value?:label.textColor,traits,bg))return;
                    if(!copy)copy=[attributed mutableCopy];
                    [copy addAttribute:NSForegroundColorAttributeName value:ink range:range];
                }];
                if(!copy)continue;
                style.before=attributed;
                label.attributedText=copy;
                style.after=label.attributedText;
            }else{
                if(!musicPoor216(label.textColor,traits,bg))continue;
                label.textColor=ink;
            }
            musicInk216++;
        }else{
            style.original=v.tintColor;
            if(icon.image&&!icon.animationImages.count&&icon.image.renderingMode!=UIImageRenderingModeAlwaysTemplate){
                style.originalImage=icon.image;
                style.templateImage=[icon.image imageWithRenderingMode:UIImageRenderingModeAlwaysTemplate];
                icon.image=style.templateImage;
            }
            v.tintColor=ink;
        }
        [next addObject:style];
    }
    for(WCDMusicInk216 *unused in old)[unused restore];
    surface.music216=next;
}

// Color is intentionally not an eligibility test. A cover-derived brown,
// red, or purple backing is just as opaque as the default neutral one.
static BOOL musicFill217(CGRect r,CGRect body){
    return goodRect(r)&&goodRect(body)&&fabs(r.origin.x-body.origin.x)<=1&&fabs(r.origin.y-body.origin.y)<=1&&
        fabs(r.size.width-body.size.width)<=1&&fabs(r.size.height-body.size.height)<=1;
}
static NSUInteger musicBindings217,musicFills217,musicChecks217;
static char musicObservation217;
static void musicRecheck217(UITableViewCell *cell,WCGMessageSurface608 *item);
@interface WCDMusicWatch217 : NSObject
@property(nonatomic,weak) WCGMessageSurface608 *item;
@property(nonatomic,weak) UITableViewCell *cell;
@property(nonatomic,weak) UIView *player;
@property(nonatomic,strong) NSMapTable<NSObject *,NSArray<NSString *> *> *keys;
@property(nonatomic) BOOL busy,queued;
- (void)bind:(NSObject *)target keys:(NSArray<NSString *> *)keys;
- (void)invalidate;
@end
@implementation WCDMusicWatch217
- (void)bind:(NSObject *)target keys:(NSArray<NSString *> *)keys {
    if(!target||[_keys objectForKey:target])return;
    NSMutableArray *valid=[NSMutableArray array];
    for(NSString *key in keys)@try{
        [target addObserver:self forKeyPath:key options:0 context:&musicObservation217];
        [valid addObject:key];
    }@catch(__unused NSException *e){}
    [_keys setObject:valid forKey:target];
}
- (void)unbind:(NSObject *)target {
    for(NSString *key in [_keys objectForKey:target])@try{
        [target removeObserver:self forKeyPath:key context:&musicObservation217];
    }@catch(__unused NSException *e){}
    [_keys removeObjectForKey:target];
}
- (void)invalidate {
    _busy=YES;
    _item=nil;_cell=nil;
    for(NSObject *v in _keys.keyEnumerator.allObjects)[self unbind:v];
}
- (void)dealloc {[self invalidate];}
- (void)observeValueForKeyPath:(NSString *)key ofObject:(id)object change:(NSDictionary *)change context:(void *)context {
    if(context!=&musicObservation217){
        [super observeValueForKeyPath:key ofObject:object change:change context:context];return;
    }
    if(!NSThread.isMainThread||_busy||!On176(G_bubble_audio))return;
    WCGMessageSurface608 *item=_item;
    UITableViewCell *cell=_cell;
    if(!item||!cell.window||item.musicWatch217!=self||item.glass.superview!=item.anchor||
       ![item.anchor isDescendantOfView:cell.contentView])return;
    WCGMessagePaint608 *skin=item.paints.firstObject,*fill=item.paints.count==2?item.paints.lastObject:nil;
    if(object==fill.view.layer||object==skin.view.layer){
        UIView *view=object==fill.view.layer?fill.view:skin.view;
        if(!view||![view isDescendantOfView:item.anchor])return;
        _busy=YES;
        [CATransaction begin];[CATransaction setDisableActions:YES];
        @try{
            if(object==skin.view.layer&&skin.imageMask&&skin.view.layer.mask!=skin.imageMask)[skin clear];
            if(object==fill.view.layer&&musicFill217([view convertRect:view.bounds toView:item.anchor],item.anchor.bounds)){
                CGColorRef c=view.layer.backgroundColor;
                if(c&&CGColorGetAlpha(c)>.01){
                    // Preserve the last actual native paint, including a late
                    // direct CALayer assignment, before hiding just its color.
                    [fill rememberFill:[UIColor colorWithCGColor:c]];
                    [fill clear];
                    if(view.layer.backgroundColor&&CGColorGetAlpha(view.layer.backgroundColor)>.01){
                        view.backgroundColor=UIColor.clearColor;view.layer.backgroundColor=nil;view.opaque=NO;
                    }
                    [view.layer removeAnimationForKey:@"backgroundColor"];
                    musicFills217++;
                }
            }
        }@finally{[CATransaction commit];_busy=NO;}
    }
    // Re-evaluate after UIKit has committed all of this palette's labels.
    // Multiple KVO deliveries in the same pass only schedule one local check.
    if(_queued)return;
    _queued=YES;
    __weak WCDMusicWatch217 *weak=self;
    dispatch_async(dispatch_get_main_queue(),^{
        WCDMusicWatch217 *watch=weak;
        if(!watch||!watch.item||watch.item.musicWatch217!=watch)return;
        watch.queued=NO;
        musicChecks217++;
        musicRecheck217(watch.cell,watch.item);
    });
}
@end
static void musicSync217(WCGMessageSurface608 *item,WCGMessageCandidate608 *candidate,UITableViewCell *cell){
    WCDMusicWatch217 *watch=item.musicWatch217;
    if(!watch){
        watch=[WCDMusicWatch217 new];
        watch.item=item;watch.cell=cell;
        watch.keys=[NSMapTable weakToStrongObjectsMapTable];
        item.musicWatch217=watch;
        musicBindings217++;
    }
    watch.player=candidate.music216.firstObject;
    watch.busy=YES;
    @try{
        for(id target in watch.keys.keyEnumerator.allObjects)
            if(target!=candidate.plate.layer&&target!=candidate.footer.layer&&![candidate.music216 containsObject:target])
                [watch unbind:target];
        [watch bind:candidate.footer.layer keys:@[@"backgroundColor"]];
        [watch bind:candidate.plate.layer keys:@[@"mask"]];
        for(UIView *v in candidate.music216)if([v isKindOfClass:UILabel.class])
            [watch bind:v keys:@[@"textColor",@"attributedText"]];
        musicApply216(item,candidate);
    }@finally{watch.busy=NO;}
}
