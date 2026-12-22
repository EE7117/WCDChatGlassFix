// Device trace: the native plate, icon and label are siblings. The mask
// can arrive before attachment or be reassigned after the last layout.
static CAShapeLayer *plateShape320(UIView *plate){
    CAShapeLayer *path=[CAShapeLayer layer];
    path.frame=plate.bounds;
    path.path=[UIBezierPath bezierPathWithRoundedRect:plate.bounds cornerRadius:8].CGPath;
    return path;
}
static BOOL clearPlate320(UIView *plate,CAShapeLayer *mask){
    return !plate.opaque&&plate.layer.mask==mask&&
        [plate.backgroundColor isEqual:UIColor.clearColor]&&plate.alpha==1&&!plate.hidden;
}
static void installPlateFixture320(UIWindow *w){
    toastInstall318();
    UIViewController *home=[UIViewController new];
    w.rootViewController=home;
    w.overrideUserInterfaceStyle=UIUserInterfaceStyleLight;
    home.view.backgroundColor=[UIColor colorWithWhite:.92 alpha:1];
    [w makeKeyAndVisible];
    dispatch_async(dispatch_get_main_queue(),^{
        UIView *root=home.view;
        CGRect frame=CGRectMake(CGRectGetMidX(root.bounds)-73.1667,CGRectGetMidY(root.bounds)-65.1667,
                                146.3334,130.3334);
        MMToastView *v=[[MMToastView alloc] initWithFrame:frame];
        UIView *plate=v.backgroundView;
        UIColor *gray=[UIColor colorWithWhite:.30 alpha:1];
        plate.opaque=YES;plate.backgroundColor=gray;
        plate.layer.cornerRadius=0;plate.clipsToBounds=YES;
        v.backgroundColor=UIColor.clearColor;v.clipsToBounds=NO;
        UIImageView *icon=[[UIImageView alloc] initWithImage:[UIImage systemImageNamed:@"checkmark"]];
        icon.frame=CGRectMake(53,28,40,40);[v addSubview:icon];
        [v addSubview:v.textLabel];
        v.textLabel.frame=CGRectMake(19.5,84,107,19);
        v.textLabel.text=@"已保存到系统相册";
        CAShapeLayer *initial=plateShape320(plate);
        plate.layer.mask=initial;
        [root addSubview:v];[v updateFrame];
        WCDToast318 *pill=toastState318(v).pill;
        BOOL pre=toastCenter318(pill,v)&&clearPlate320(plate,initial)&&
            icon.layer.mask&&v.textLabel.layer.mask&&!v.layer.mask&&
            !pill.userInteractionEnabled&&[pill.caption.text isEqual:v.textLabel.text];
        CAShapeLayer *replacement=plateShape320(plate);
        plate.layer.mask=replacement;
        for(int i=0;i<100;i++)[v updateLayout];
        BOOL stable=toastState318(v).pill==pill&&clearPlate320(plate,replacement)&&
            toastMade318==1&&toastClears320==1;
        v.textLabel.text=@"正在保存";[v updateLayout];
        BOOL busy=!toastState318(v).pill&&[plate.backgroundColor isEqual:gray]&&
            plate.opaque&&plate.layer.mask==replacement&&!icon.layer.mask&&!v.textLabel.layer.mask;
        plate.layer.mask=nil;
        v.textLabel.text=@"已保存到系统相册";[v updateFrame];
        WCDToast318 *second=toastState318(v).pill;
        BOOL bare=second&&clearPlate320(plate,nil);
        // Mimic a post-layout style write. No notification or manual refresh.
        CAShapeLayer *late=plateShape320(plate);
        plate.layer.mask=late;
        UIColor *next=[UIColor colorWithWhite:.25 alpha:1];plate.backgroundColor=next;
        dispatch_async(dispatch_get_main_queue(),^{
            BOOL repaint=clearPlate320(plate,late)&&toastState318(v).pill==second&&toastRepaints320>0;
            fixtureEnabled307=NO;toastRefresh318(nil);
            BOOL off=!toastState318(v).pill&&[plate.backgroundColor isEqual:next]&&
                plate.layer.mask==late&&plate.opaque;
            fixtureEnabled307=YES;toastRefresh318(nil);
            BOOL on=toastCenter318(toastState318(v).pill,v)&&clearPlate320(plate,late);
            UIColor *foreign=UIColor.redColor;
            plate.backgroundColor=foreign;
            [v removeFromSuperview];
            BOOL own=[plate.backgroundColor isEqual:foreign]&&!toastState318(v)&&
                plate.layer.mask==late&&!icon.layer.mask&&!v.textLabel.layer.mask;
            plate.opaque=YES;plate.backgroundColor=gray;
            // Exercise the sibling fallback when the getter is not populated.
            v.backgroundView=nil;
            [root addSubview:v];[v updateLayout];
            BOOL sibling=clearPlate320(plate,late)&&toastCenter318(toastState318(v).pill,v);
            UILabel *status=[[UILabel alloc] initWithFrame:CGRectMake(12,88,root.bounds.size.width-24,152)];
            status.numberOfLines=0;status.accessibilityIdentifier=@"plateStats";
            status.text=[NSString stringWithFormat:@"pre=%d stable=%d busy=%d bare=%d repaint=%d off=%d on=%d own=%d sibling=%d errors=%lu",
                 pre,stable,busy,bare,repaint,off,on,own,sibling,toastErrors318];
            [root addSubview:status];
        });
    });
}
