// Two system platters and two original controls. Only the two confirmed
// square image views get an extra point of breathing room on each edge.
// UIKit still owns the animation, alignment, hit regions and accessibility.
static void profileRestoreIcon281(WCDProfileClaim268 *claim){
    UIImageView *v=claim.icon281;
    claim.icon281=nil;
    if(!v||v.superview!=claim.control281||!CGRectEqualToRect(v.bounds,claim.applied281))return;
    v.bounds=claim.original281;
}
static UIImageView *profileIcon281(UIControl *control){
    if(!control.enabled||control.highlighted||control.selected||control.tracking||
       control.class!=NSClassFromString(@"MMBarButton")||control.subviews.count>8)return nil;
    UIImageView *icon=nil;
    for(UIView *view in control.subviews){
        if(view.hidden||![view isKindOfClass:UIImageView.class])continue;
        if(icon)return nil;
        icon=(UIImageView *)view;
    }
    if(!icon.image||icon.highlighted||icon.isAnimating||icon.subviews.count||
       !CGAffineTransformIsIdentity(icon.transform)||
       (icon.contentMode!=UIViewContentModeScaleAspectFit&&icon.contentMode!=UIViewContentModeScaleToFill)||
       fabs(icon.center.x-CGRectGetMidX(control.bounds))>.5||
       fabs(icon.center.y-CGRectGetMidY(control.bounds))>.5)return nil;
    return icon;
}
static void profileArtwork281(WCDGlobalGlassBar544 *state,UIViewController *page){
    if(!state||state.priming666||state.reconciling596||state.glyphBusy276||visualFinishing||
       !profilePage525(page)||!sides176()||!On176(G_contacts_profile)||!topPage176(page)||
       state.nav.topViewController!=page||state.bar.topItem!=page.navigationItem||!state.bar.window||
       visualGestureActive(state.nav)||UIApplication.sharedApplication.applicationState!=UIApplicationStateActive)return;
    NSArray<UIBarButtonItem *> *pair=page.navigationItem.rightBarButtonItems;
    if(pair.count!=2||pair.firstObject==pair.lastObject)return;
    WCDProfileClaim268 *claims[2]={nil,nil};
    UIImageView *icons[2]={nil,nil};
    UIControl *controls[2]={nil,nil};
    BOOL larger=UIContentSizeCategoryIsAccessibilityCategory(UIApplication.sharedApplication.preferredContentSizeCategory);
    BOOL changed=NO;
    for(unsigned i=0;i<2;i++){
        UIBarButtonItem *item=pair[i];
        WCDGlobalGlassItem544 *entry=globalItem544(state,item);
        if(!profileOwner268(entry,item,page.navigationItem)||entry.host!=item.customView||
           entry.host.window!=state.bar.window||item.buttonGroup.barButtonItems.count>1)return;
        WCDProfileClaim268 *claim=(WCDProfileClaim268 *)entry.backgroundClaim;
        claims[i]=claim;
        UIControl *control=declaredControl265(entry.host);
        UIImageView *v=profileIcon281(control);
        if(!v||!nativeShape264(item,control))return;
        icons[i]=v;controls[i]=control;
        BOOL fitted=claim.icon281==v&&CGRectEqualToRect(v.bounds,claim.applied281);
        if(!wcdArtwork281(entry.host.bounds.size.width,entry.host.bounds.size.height,
                          control.bounds.size.width,control.bounds.size.height,
                          v.bounds.size.width,v.bounds.size.height,fitted))return;
        changed|=!fitted;
    }
    if((!changed&&!larger)||icons[0]==icons[1])return;
    if(profileFlags268(pair)!=0)return;
    state.glyphBusy276=YES;
    [CATransaction begin];[CATransaction setDisableActions:YES];
    @try{
        // If a custom layout keeps taking ownership back, yield both
        // rather than invalidating layout on every pass.
        if(larger||claims[0].fits281>=3||claims[1].fits281>=3){
            for(unsigned i=0;i<2;i++)profileRestoreIcon281(claims[i]);
            return;
        }
        for(unsigned i=0;i<2;i++){
            WCDProfileClaim268 *claim=claims[i];
            UIImageView *v=icons[i];
            if(claim.icon281==v&&CGRectEqualToRect(v.bounds,claim.applied281))continue;
            if(claim.icon281!=v)profileRestoreIcon281(claim);
            claim.icon281=v;claim.control281=controls[i];
            claim.original281=v.bounds;
            claim.applied281=CGRectMake(v.bounds.origin.x,v.bounds.origin.y,25,25);
            claim.fits281++;
            v.bounds=claim.applied281;
        }
        artworkPairs281++;
    }@catch(__unused NSException *e){
        for(unsigned i=0;i<2;i++)profileRestoreIcon281(claims[i]);
    }@finally{[CATransaction commit];state.glyphBusy276=NO;}
}
