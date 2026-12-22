// Use real UIKit views for the spinner, material and preview. The host only
// supplies the progress/result layouts. It never performs a sticker action.
static NSUInteger addingFixture322(UIView *root){
    NSUInteger flags=0;
    MMSnackBarView *v=[[MMSnackBarView alloc] initWithFrame:CGRectMake(16,520,root.bounds.size.width-32,51)];
    v.actionView.hidden=v.actionImageView.hidden=v.actionLabel.hidden=YES;
    v.titleImageView.hidden=YES;
    UIImage *original=v.titleImageView.image;
    [v.indicator removeFromSuperview];
    UIActivityIndicatorView *spinner=[[UIActivityIndicatorView alloc] initWithActivityIndicatorStyle:UIActivityIndicatorViewStyleMedium];
    spinner.frame=CGRectMake(16,12,27,27);
    spinner.color=UIColor.whiteColor;
    v.indicator=(id)spinner;[v addSubview:spinner];
    v.titleLabel.text=@"正在添加";v.alpha=0;v.transform=CGAffineTransformMakeScale(.9,.9);
    unsigned long start=snackMade319,done=snackTransitions322;
    [root addSubview:v];[v applyLayout];
    WCDToast318 *pill=snackState319(v).pill;
    if(pill&&pill.superview==v&&!pill.userInteractionEnabled&&
       [v.backgroundColor isEqual:UIColor.clearColor]&&![pill.layer animationForKey:@"wcgToastScale318"])flags|=1;
    [spinner startAnimating];v.alpha=1;v.transform=CGAffineTransformIdentity;
    for(int i=0;i<100;i++){
        v.backgroundColor=UIColor.darkGrayColor;[v createOrUpdateLayout];
    }
    if(snackState319(v).pill==pill&&spinner.isAnimating&&[spinner.color isEqual:UIColor.secondaryLabelColor]&&
       [v.backgroundColor isEqual:UIColor.clearColor]&&v.titleImageView.image==original)flags|=2;
    v.titleLabel.text=nil;[v applyLayout];
    v.titleLabel.text=@"已添加表情";[v applyLayout];
    if(snackState319(v).pill==pill&&v.titleImageView.image==original&&spinner.isAnimating)flags|=4;
    [spinner stopAnimating];v.titleImageView.hidden=NO;[v applyLayout];
    if(snackMade319==start+1&&snackTransitions322==done+1&&snackState319(v).pill==pill&&
       [spinner.color isEqual:UIColor.whiteColor]&&[v.titleImageView.tintColor isEqual:UIColor.systemGreenColor])flags|=8;
    v.titleLabel.text=@"正在添加表情";v.titleImageView.hidden=YES;[spinner startAnimating];[v applyLayout];
    if(v.titleImageView.image==original&&spinner.isAnimating&&snackState319(v).pill==pill)flags|=16;
    v.titleLabel.text=@"添加失败";v.titleImageView.hidden=NO;[spinner stopAnimating];[v applyLayout];
    if(snackState319(v).pill==pill&&[v.titleImageView.tintColor isEqual:UIColor.systemRedColor]&&snackMade319==start+1)flags|=32;
    v.titleLabel.text=@"正在处理";[spinner startAnimating];[v applyLayout];
    if(!snackState319(v).pill&&spinner.isAnimating&&[v.backgroundColor isEqual:UIColor.darkGrayColor]&&
       v.titleImageView.image==original&&![wsToastRims318 containsObject:pill])flags|=64;
    [spinner stopAnimating];[v removeFromSuperview];
    return flags;
}

static char ContactSelectionRadius560,WCGNativeCardKey578,AddressBookSnapshotKey559;
static unsigned long clearBuilt322,clearUnavailable322,bubbleHits655;
static BOOL clearBubble322,fixtureFlat322;
static BOOL messageNeedsFlat610(void){return fixtureFlat322;}
static UIView *messageMaterial610(CGRect frame,CGFloat radius,BOOL flat){
    return flat?[[UIView alloc] initWithFrame:frame]:wcgUIKitMaterial247(frame,radius,0,nil,YES);
}
#import "BubbleFunctions322.inc"
@interface DragTable322 : UITableView @end
@implementation DragTable322
- (BOOL)isDragging {return YES;}
@end

static int styleOK322,systemTint322,glassFill322,layerFill322,tintAlpha322,refAlpha322,clearObject322;
static int requested322,reported322,reference322;
// Use Apple's factory directly as the independent visual reference. The
// public SDK has a style constructor, but no documented style getter.
static UIVisualEffectView *referenceGlass322(BOOL clear){
#if defined(__IPHONE_26_0) && __IPHONE_OS_VERSION_MAX_ALLOWED >= 260000
    UIGlassEffect *effect=[UIGlassEffect effectWithStyle:clear?UIGlassEffectStyleClear:UIGlassEffectStyleRegular];
    effect.interactive=YES;
    UIVisualEffectView *glass=[[UIVisualEffectView alloc] initWithEffect:effect];
    glass.cornerConfiguration=[UICornerConfiguration configurationWithRadius:[UICornerRadius fixedRadius:17]];
    glass.userInteractionEnabled=NO;
    return glass;
#else
    return (id)wcgUIKitMaterial247(CGRectMake(0,0,94,48),17,clear?1:0,nil,YES);
#endif
}
static void displayGlass322(UIView *root,UIView *sample,UIView *clear,UIView *regular){
    if(!sample||!clear||!regular)return;
    UIView *back=[[UIView alloc] initWithFrame:CGRectMake(0,520,root.bounds.size.width,112)];
    back.backgroundColor=[UIColor colorWithRed:.10 green:.72 blue:.93 alpha:1];
    UIView *stripe=[[UIView alloc] initWithFrame:CGRectMake(0,56,back.bounds.size.width,56)];
    stripe.backgroundColor=[UIColor colorWithRed:.99 green:.62 blue:.15 alpha:1];
    [back addSubview:stripe];[root addSubview:back];
    NSInteger x=floor(back.bounds.size.width*.5)-112;
    for(UIView *glass in @[sample,clear,regular]){
        glass.frame=CGRectMake(x-47,32,94,48);
        [back addSubview:glass];x+=112;
    }
    [back layoutIfNeeded];
}
static int alpha322(UIColor *color){
    return color?(int)lround(CGColorGetAlpha(color.CGColor)*1000):-1;
}
static NSUInteger bubbleFixture322(UIView *root){
    NSUInteger flags=0;
    CGRect b=CGRectMake(0,0,112,36);
    Class cls=NSClassFromString(@"UIGlassEffect");
    clearBubble322=YES;
    UIVisualEffectView *v=(id)bubbleMaterial322(b,17,NO);
    // Compare to a pristine UIKit Clear effect on the same runtime. A
    // transparent view may expose nil instead of a specific UIColor object.
    UIVisualEffectView *reference=referenceGlass322(YES);
    UIVisualEffect *native=reference.effect;
    UIColor *original=[native valueForKey:@"tintColor"],*tint=[v.effect valueForKey:@"tintColor"];
    requested322=[objc_getAssociatedObject(v,&requestedStyle322) intValue];
    reported322=wcgEffectHasStyle566(v.effect,cls,wcgGlassStyle548(YES));
    reference322=wcgEffectHasStyle566(native,cls,wcgGlassStyle548(YES));
    styleOK322=requested322==1&&wcgGlassStyle548(YES)==1&&[v.effect isKindOfClass:cls]&&reported322==reference322;
    tintAlpha322=alpha322(tint);refAlpha322=alpha322(original);
    systemTint322=native&&(original==tint||[original isEqual:tint]||(tintAlpha322<=0&&refAlpha322<=0));
    glassFill322=alpha322(v.backgroundColor);
    layerFill322=v.layer.backgroundColor?(int)lround(CGColorGetAlpha(v.layer.backgroundColor)*1000):-1;
    clearObject322=[v.backgroundColor isEqual:UIColor.clearColor];
    if(v&&styleOK322&&systemTint322&&glassFill322<=0&&layerFill322<=0)flags|=1;
    if(v&&!v.userInteractionEnabled&&v.accessibilityElementsHidden&&v.tag==CardTag&&
       [objc_getAssociatedObject(v,&ContactSelectionRadius560) integerValue]==17&&
       objc_getAssociatedObject(v,&WCGNativeCardKey578))flags|=2;
    UIView *canvas=[[UIView alloc] initWithFrame:CGRectMake(0,0,240,100)];
    [root addSubview:canvas];
    UILabel *label=[[UILabel alloc] initWithFrame:CGRectOffset(b,12,10)];[canvas addSubview:label];
    BOOL light=previewClear322(canvas,label,31205,YES,NO);
    [canvas layoutIfNeeded];
    UIView *preview=[canvas viewWithTag:31205];
    if(light&&preview&&CGRectEqualToRect(preview.frame,label.frame)&&preview.overrideUserInterfaceStyle==UIUserInterfaceStyleLight&&
       previewClear322(canvas,label,31205,YES,YES)&&preview==[canvas viewWithTag:31205]&&
       preview.overrideUserInterfaceStyle==UIUserInterfaceStyleDark)flags|=4;
    fixtureFlat322=YES;
    if(!previewClear322(canvas,label,31205,YES,YES)&&!preview.superview&&
       ![bubbleMaterial322(b,17,YES) isKindOfClass:UIVisualEffectView.class])flags|=8;
    fixtureFlat322=NO;[canvas removeFromSuperview];

    // Both a regular glass and a clear glass can legitimately have nil tint.
    DragTable322 *table=[[DragTable322 alloc] initWithFrame:b style:UITableViewStylePlain];
    [root addSubview:table];textList655=table;
    WCGTextMaterial655 *item=[WCGTextMaterial655 new];
    item.clear322=YES;item.radius=17;item.style=table.traitCollection.userInterfaceStyle;item.glass=v;
    NSMutableArray *pool=[NSMutableArray arrayWithObject:item];
    objc_setAssociatedObject(table,&TextMaterialsKey655,pool,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    clearBubble322=NO;
    UIVisualEffectView *regular=(id)bubbleMaterial322(b,17,NO);
    if(wcgEffectHasStyle566(regular.effect,cls,wcgGlassStyle548(NO))&&
       !textTake655(table,b,17,nil)&&pool.count==1)flags|=16;
    clearBubble322=YES;
    if(!textTake655(table,b,17,UIColor.systemBlueColor)&&pool.count==1)flags|=32;
    if(v&&textTake655(table,b,17,nil)==v&&pool.count==0)flags|=64;
    clearBubble322=NO;textDiscard655();[table removeFromSuperview];
    displayGlass322(root,v,reference,referenceGlass322(NO));
    return flags;
}
