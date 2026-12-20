// Observe a direct tap at the existing window boundary. UIKit still handles
// every event. A slide from another row or a long dwell takes the title path.
static BOOL plusShortTap275(double seconds,double dx,double dy){
    return seconds>=0&&seconds<=.32&&dx*dx+dy*dy<=100;
}
static UIView *plusOrigin275(WCDPlusScreen253 *screen,UIView *source){
    if(!source||source.window!=screen.binding.base||!screen.matched||screen.handoff.backs||
       !screen.locationName||screen.secondary.count!=2||![screen.levels.firstObject containsObject:screen.locationName]||
       !objc_getAssociatedObject(source,&plusMarked258)||![screen active])return nil;
    UIView *list=source.superview.superview,*back=list.superview,*page=back.superview;
    if(![list isKindOfClass:UICollectionView.class]||page.hidden||back.hidden||source.hidden||
       ![NSStringFromClass(page.class) isEqualToString:@"_UIContextMenuListView"]||
       !page.superview||page.superview!=[screen activeMenu274]||
       plusChild253(page.superview,@"_UIContextMenuListView")!=page||
       plusChild253(page,@"UIView")!=back||!goodRect(page.bounds)||
       back.layer.opacity<.99||objc_getAssociatedObject(page.layer,&plusMotion261))return nil;
    UILabel *label=(UILabel *)plusChild253(plusChild253(source,@"UIStackView"),@"UILabel");
    return [label.text isEqualToString:screen.locationName]?back:nil;
}
static void plusLocationEvent275(UIWindow *window,UITouch *touch){
    WCDPlusScreen253 *screen=[plusScreens253 objectForKey:window];
    if(!screen)return;
    BOOL down=touch&&touch.phase==UITouchPhaseBegan;
    UIView *row=screen.sourceRow;
    BOOL paired=touch&&touch==screen.contact275&&row&&row==screen.pressedRow275;
    screen.contact275=nil;screen.pressedRow275=nil;
    if(!row||!touch||touch.window!=window||touch.type!=UITouchTypeDirect||
       (!down&&(!paired||touch.phase!=UITouchPhaseEnded))||
       screen.provisional275||screen.handoff.backs||UIAccessibilityIsReduceMotionEnabled()||
       UIAccessibilityIsVoiceOverRunning())return;
    CGPoint point=[touch locationInView:window];
    if(!CGRectContainsPoint(row.bounds,[touch locationInView:row]))return;
    UIView *back=plusOrigin275(screen,row);
    if(!back)return;
    UIView *page=back.superview;
    if(touch.view&&![touch.view isDescendantOfView:page.superview.superview.superview])return;
    if(down){
        screen.contact275=touch;screen.pressedRow275=row;
        screen.down275=point;screen.stamp275=touch.timestamp;
        return;
    }
    if(!plusShortTap275(touch.timestamp-screen.stamp275,point.x-screen.down275.x,point.y-screen.down275.y))return;
    // No hidden/model writes before the real submenu is verified. The same
    // row anchor as dwell is used on release, on a single tap clock.
    WCDPlusHandoff259 *tap=[WCDPlusHandoff259 new];
    tap.tapRow275=row;tap.awaiting275=YES;tap.direct276=YES;
    tap.backs=[NSMapTable weakToWeakObjectsMapTable];
    [tap.backs setObject:page forKey:back];
    tap.motion=[NSHashTable weakObjectsHashTable];
    tap.arrival274=CACurrentMediaTime();tap.foldEnd=tap.arrival274+plusTapExit276;
    @try{
        if(!plusPlay275(tap,back,back,row,row,tap.arrival274)){[tap finish];return;}
        screen.provisional275=tap;plusTapCount275++;
        [screen schedule];
    }@catch(__unused NSException *e){[tap finish];screen.provisional275=nil;}
}
// Some taps show the entire destination once before UIKit starts expanding
// it. Limit the entrance correction to the first list attached by this tap.
// Keep the native position, transform, size, animation and action handlers.
static void plusFirstFrame275(WCDPlusScreen253 *screen,UIView *content){
    WCDPlusHandoff259 *tap=screen.provisional275;
    if(!tap.awaiting275||!tap.direct276||tap.revealPage275||![screen active])return;
    CFTimeInterval start=plusRevealTime276(tap.arrival274,CACurrentMediaTime());
    if(!start)return;
    UIView *list=content.superview.superview,*top=list.superview.superview;
    UIView *back=tap.backs.keyEnumerator.nextObject,*page=[tap.backs objectForKey:back];
    if(!page||![list isKindOfClass:UICollectionView.class]||top==page||!top.superview||
       top.superview!=page.superview||top.superview!=[screen activeMenu274]||
       ![NSStringFromClass(top.class) isEqualToString:@"_UIContextMenuListView"]||
       [top.layer animationForKey:plusReveal275])return;
    CAKeyframeAnimation *enter=[CAKeyframeAnimation animationWithKeyPath:@"opacity"];
    enter.additive=YES;
    enter.values=@[@(-1),@0];enter.keyTimes=@[@0,@1];
    enter.beginTime=[top.layer convertTime:start fromLayer:nil];
    enter.duration=plusTapRise276;
    enter.timingFunction=[CAMediaTimingFunction functionWithName:kCAMediaTimingFunctionEaseOut];
    enter.fillMode=kCAFillModeBackwards;enter.removedOnCompletion=YES;
    [top.layer addAnimation:enter forKey:plusReveal275];
    tap.revealPage275=top;plusReveals275++;
}
