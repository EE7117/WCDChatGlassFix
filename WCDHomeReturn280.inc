static WCDHomeLanding281 *homeBindLanding281(WCGCardState *state,id hold,UIBarButtonItem *item,UINavigationBar *bar){
    WCDHomeLanding281 *ticket=[WCDHomeLanding281 new];
    ticket.hold=hold;ticket.item=item;ticket.host=item.customView;ticket.bar=bar;ticket.window=bar.window;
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
static BOOL homeProof280(WCGCompactPlus635 *record,UIView *host,UIView *plate,CALayer *backing,
                         UINavigationBar *bar,NSUInteger pass,WCDHomeLanding281 *ticket,BOOL *painted,BOOL *aligned){
    id owner=ticket?:objc_getAssociatedObject(bar,&ChatVisualHoldBarKey);
    BOOL same=owner&&record.returnOwner280==owner&&record.returnPlate280==plate&&
              backing&&record.returnBacking280==backing;
    BOOL good=NO;
    if(owner&&backing&&host.window&&host.window==bar.window){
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
    *painted=good;
    if(good){
        CGRect actual=CGRectZero,model=CGRectZero;
        *aligned=plusPresentation515(host,&actual,&model)&&plusRectNear515(actual,model)&&plusIconReady515(host);
        good=*aligned;
    }
    CFTimeInterval now=CACurrentMediaTime();
    int step=wcdProof280(good,same,pass!=record.returnPass280,now-record.returnAt280);
    if(step==WCDReady280){homeConfirmed280++;return YES;}
    if(step==WCDPrime280||step==WCDReset280){
        if(step==WCDReset280&&record.returnBacking280)homeLost280++;
        if(step==WCDPrime280)homePrimed280++;
        record.returnOwner280=owner;record.returnPlate280=plate;
        record.returnBacking280=good?backing:nil;
        record.returnPass280=pass;record.returnAt280=now;
    }
    return NO;
}
