static BOOL homeSameTrip282(WCDHomeTrip282 *trip,UIBarButtonItem *item,UINavigationBar *bar){
    return trip&&item&&item==trip.item&&trip.host&&item.customView==trip.host&&
        trip.bar==bar&&bar.window&&bar.window==trip.window;
}
// A SwiftUI backing may not publish a CGImage or backgroundFilters. Learn
// its actual model + presented structure on the way out, with the backup
// hidden. Only match that structure on the same button after pop completion.
static unsigned homeFeatures282(CALayer *layer){
    if(!layer||layer.hidden||layer.opacity<.97||layer.sublayers.count>12)return 0;
    unsigned f=(layer.contents?1:0)|(layer.backgroundFilters.count?2:0)|
        ((layer.backgroundColor&&CGColorGetAlpha(layer.backgroundColor)>.01)?4:0)|
        ((layer.borderWidth>0&&layer.borderColor&&CGColorGetAlpha(layer.borderColor)>.01)?8:0)|
        ((layer.shadowPath&&layer.shadowOpacity>.01)?16:0);
    unsigned visible=0;
    for(CALayer *child in layer.sublayers){
        if(child.hidden||child.opacity<.97||!goodRect(child.bounds))continue;
        if(!profileLayerHasPaint527(child))continue;
        CGRect overlap=CGRectIntersection(child.frame,layer.bounds);
        if(!CGRectIsNull(overlap)&&overlap.size.width>=layer.bounds.size.width*.90&&
           overlap.size.height>=layer.bounds.size.height*.90)visible++;
    }
    return f|(visible<<5);
}
static unsigned homeBacking282(CALayer *layer,UIView *host,UIView *plate){
    @try{
        CALayer *live=layer.presentationLayer,*button=host.layer.presentationLayer;
        CALayer *root=host.window.layer.presentationLayer,*surface=plate.layer.presentationLayer;
        if(!live||!button||!root||!surface||live.bounds.size.width>65||layer.bounds.size.width>65||
           !homePlusLayerVisible(surface,root)||!homePlusLayerVisible(live,root))return 0;
        CGRect target=[button convertRect:button.bounds toLayer:root];
        if(!plusRectNear515([live convertRect:live.bounds toLayer:root],target)||
           !plusRectNear515([surface convertRect:surface.bounds toLayer:root],target))return 0;
        unsigned model=homeFeatures282(layer),shown=homeFeatures282(live);
        return model&&shown?(model<<9)|shown:0;
    }@catch(__unused NSException *e){return 0;}
}
static WCDHomeLanding281 *homeBindLanding281(WCGCardState *state,id hold,UIBarButtonItem *item,UINavigationBar *bar){
    WCDHomeLanding281 *ticket=[WCDHomeLanding281 new];
    ticket.hold=hold;ticket.item=item;ticket.host=item.customView;ticket.bar=bar;ticket.window=bar.window;
    if(homeSameTrip282(state.trip282,item,bar))ticket.source282=state.trip282.source;
    state.plusCheckToken++;state.plusCheckPending=NO;
    state.return281=ticket;homeArmed281++;
    return ticket;
}
// Only visit a small part of the already identified compact background.
// All coordinates here are presentation coordinates. A material sublayer
// may be offset or clipped even though the parent covers the button.
static BOOL homeMaterial280(CALayer *layer,CALayer *button,CALayer *root,
                            CGRect target,CGFloat opacity,unsigned depth,unsigned *budget){
    if(!layer||!*budget)return NO;
    --*budget;
    if(layer==button||layer.hidden||layer.opacity<.97)return NO;
    opacity*=layer.opacity;
    if(opacity<.97)return NO;
    CGRect frame=[layer convertRect:layer.bounds toLayer:root];
    CGRect overlap=CGRectIntersection(frame,target);
    if(!CGRectIsNull(overlap)&&goodRect(overlap)&&
       wcdMaterial280(opacity,overlap.size.width/target.size.width,overlap.size.height/target.size.height,
          layer.contents!=nil,layer.backgroundFilters.count>0,
          layer.backgroundColor?CGColorGetAlpha(layer.backgroundColor):0))return YES;
    if(depth>=3||layer.sublayers.count>12)return NO;
    if(layer.masksToBounds&&(CGRectIsNull(overlap)||overlap.size.width<.90*target.size.width||
                             overlap.size.height<.90*target.size.height))return NO;
    for(CALayer *child in layer.sublayers){
        if(!*budget)break;
        if(homeMaterial280(child,button,root,target,opacity,depth+1,budget))return YES;
    }
    return NO;
}
// Serious thermal state: re-use the candidate which already passed model
// and presentation coverage. Only read the direct 27pt control image and
// the visible backing. No second search, descendant material walk or timer.
static BOOL homeLight283(WCGCompactPlus635 *record,UIView *host,UIView *plate,CALayer *backing,
                         WCDHomeLanding281 *ticket,UIControl *control){
    homeLite283++;
    if(!ticket||!backing||!control||control.superview!=host||control.subviews.count>8||
       !plate.userInteractionEnabled||!named(plate,@"UIPlatformGlassInteractionView")||
       (!ticket.landing&&!record.glass.hidden))return NO;
    CALayer *shown=backing.presentationLayer;
    if(!shown||shown.hidden||shown.opacity<.97||shown.bounds.size.width>65||
       !profileLayerHasPaint527(shown)||!profileLayerHasPaint527(backing))return NO;
    CGRect actual,model;
    BOOL stable=plusPresentation515(host,&actual,&model)&&plusRectNear515(actual,model)&&
        plusPresentation515(plate,&actual,&model)&&plusRectNear515(actual,model);
    if(!stable)return NO;
    UIImageView *icon=nil;
    for(UIView *child in control.subviews){
        if(child.hidden||![child isKindOfClass:UIImageView.class])continue;
        if(icon)return NO;
        icon=(UIImageView *)child;
    }
    BOOL ink=icon.image&&!icon.highlighted&&plusPresentation515(icon,&actual,&model)&&plusRectNear515(actual,model);
    return wcdStable283(YES,tabOwned265(record.page,ticket.item)&&!emptyBackgroundGet513(ticket.item),
                        plate.userInteractionEnabled,stable,ink,ticket.landing,record.glass.hidden);
}
static BOOL homeProof280(WCGCompactPlus635 *record,UIView *host,UIView *plate,CALayer *backing,
                         UINavigationBar *bar,NSUInteger pass,WCDHomeLanding281 *ticket,BOOL *painted,BOOL *aligned,
                         BOOL lite,UIControl *control){
    id owner=ticket?:objc_getAssociatedObject(bar,&ChatVisualHoldBarKey);
    BOOL same=owner&&record.returnOwner280==owner&&record.returnPlate280==plate&&
              backing&&record.returnBacking280==backing;
    BOOL good=NO;
    if(lite){
        good=homeLight283(record,host,plate,backing,ticket,control);
        *aligned=good;
    }else if(owner&&backing&&host.window&&host.window==bar.window){
        @try{
            CALayer *root=host.window.layer.presentationLayer,*button=host.layer.presentationLayer;
            CALayer *live=backing.presentationLayer;
            if(root&&button&&live&&homePlusLayerVisible(button,root)){
                CGRect target=[button convertRect:button.bounds toLayer:root];
                unsigned budget=16;
                good=goodRect(target)&&homeMaterial280(live,button,root,target,1,0,&budget);
            }
        }@catch(__unused NSException *e){good=NO;}
    }
    BOOL matched=NO;
    if(!backing)homeMissing282++;
    else if(!lite&&!good)homeOpaque282++;
    // Keep direct paint as the only proof during the animated pop. The
    // reference path has an additional ownership and foreground check.
    if(!lite&&(good||(ticket.landing&&ticket.source282&&backing))){
        CGRect actual=CGRectZero,model=CGRectZero;
        BOOL atRest=plusPresentation515(host,&actual,&model)&&plusRectNear515(actual,model);
        BOOL icon=atRest&&plusIconReady515(host);
        *aligned=atRest&&icon;
        if(!atRest)homeMoving282++;
        else if(!icon)homeIcon282++;
        if(!good&&icon&&plate.window==bar.window&&named(plate,@"UIPlatformGlassInteractionView")){
            BOOL owned=tabOwned265(record.page,ticket.item)&&!emptyBackgroundGet513(ticket.item);
            matched=wcdMatch282(ticket.source282,homeBacking282(backing,host,plate),
                                 ticket.landing,owned,plate.userInteractionEnabled,atRest,icon);
            if(matched)homeMatch282++;
        }
    }
    same=same&&record.returnMatched282==matched&&record.returnLite283==lite;
    *painted=good||matched;
    good=*painted&&*aligned;
    CFTimeInterval now=CACurrentMediaTime();
    int step=wcdProof280(good,same,pass!=record.returnPass280,now-record.returnAt280);
    if(step==WCDReady280){
        homeConfirmed280++;
        if(matched)homeTake282++;
        if(lite)homeStable283++;
        return YES;
    }
    if(step==WCDPrime280||step==WCDReset280){
        if(step==WCDReset280&&record.returnBacking280)homeLost280++;
        if(step==WCDPrime280)homePrimed280++;
        record.returnOwner280=owner;record.returnPlate280=plate;
        record.returnBacking280=good?backing:nil;
        record.returnMatched282=matched;record.returnLite283=lite;
        record.returnPass280=pass;record.returnAt280=now;
    }
    return NO;
}
