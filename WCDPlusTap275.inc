// Classify releases for diagnostics only. Neither gesture starts an animation
// here. The native Location title is the single trigger for both paths.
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
    if(down)screen.releasedRow277=nil;
    if(!row||!touch||touch.window!=window||touch.type!=UITouchTypeDirect||
       (!down&&(!paired||touch.phase!=UITouchPhaseEnded))||
       screen.handoff.backs||UIAccessibilityIsReduceMotionEnabled()||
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
    screen.releasedRow277=row;
    screen.releasedAt277=CACurrentMediaTime();
    plusTapCount275++;
}
