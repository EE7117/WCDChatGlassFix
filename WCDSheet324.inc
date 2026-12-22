// These two strips share the presentation container but have different
// owners. Never use a controller's underlying navigation bar as a proxy.
static char ReplyGlass324;
static NSHashTable<UIView *> *replyBars324;
static NSUInteger replyMounts324,replyRestores324,forwardMounts324,forwardMoves324;

static UILabel *replyName324(UIView *bar){
    if(!bar.window||bar.hidden||bar.class!=NSClassFromString(@"MMPageSheetNavigationBar"))return nil;
    UIView *host=bar.superview;
    if(host.subviews.count>16)return nil;
    UIView *slot=remarkChild538(bar,@"MMTitleView");
    UIView *label=remarkChild538(slot,@"MMUILabel");
    if(![label isKindOfClass:UILabel.class]||slot.clipsToBounds||slot.layer.mask||!goodRect(label.bounds))return nil;
    for(UIView *body in host.subviews){
        if(body==bar||body.hidden||body.class!=UIView.class||body.subviews.count>48||
           fabs(body.bounds.size.width-bar.bounds.size.width)>2)continue;
        // The normal chat bar is collapsed in a sheet. The live input belongs
        // to this body, never to the conversation behind the presentation.
        if(!remarkChild538(body,@"MMInputToolView"))continue;
        if(isChat((id)body.nextResponder)||remarkChild538(body,@"MMMsgContentNavBar"))return (id)label;
    }
    return nil;
}
static CGRect replyFrame324(UIView *bar,UILabel *label){
    if(!label)return CGRectZero;
    CGRect r=[label convertRect:label.bounds toView:bar];
    CGFloat mid=CGRectGetMidX(r),width=bar.bounds.size.width;
    if(!goodRect(r)||fabs(mid-CGRectGetMidX(bar.bounds))>width*.18)return CGRectZero;
    CGFloat left=CGRectGetMinX(bar.bounds)+6,right=CGRectGetMaxX(bar.bounds)-6;
    for(UIView *side in bar.subviews){
        if(side.hidden||![side isKindOfClass:UIStackView.class]||!goodRect(side.frame))continue;
        if(CGRectGetMidX(side.frame)<mid)left=MAX(left,CGRectGetMaxX(side.frame)+2);
        else right=MIN(right,CGRectGetMinX(side.frame)-2);
    }
    CGFloat available=2*MIN(mid-left,right-mid);
    CGFloat w=MIN(available,MAX(64,ceil(r.size.width)+28));
    CGFloat h=MIN(40,MAX(34,ceil(r.size.height)));
    if(w<MAX(42,r.size.width)||bar.bounds.size.height<h)return CGRectZero;
    CGRect frame=CGRectMake(mid-w*.5,CGRectGetMidY(r)-h*.5,w,h);
    return [bar convertRect:frame toView:label.superview];
}
static void replyTitle324(UIView *bar){
    static __thread BOOL busy;
    if(!bar||busy||!NSThread.isMainThread)return;
    busy=YES;
    [CATransaction begin];[CATransaction setDisableActions:YES];
    @try{
        WCDTitleSurface289 *glass=objc_getAssociatedObject(bar,&ReplyGlass324);
        UILabel *name=title176()&&On176(G_chat_top)&&listCardsAllowed592()?replyName324(bar):nil;
        CGRect frame=replyFrame324(bar,name);
        if(glass&&(!goodRect(frame)||glass.superview!=name.superview||
           [titleAnchors288 objectForKey:glass]!=name||fabs(glass.bounds.size.height-frame.size.height)>.5)){
            if(titleTracking288==glass)titleReset288();
            [glass removeFromSuperview];
            objc_setAssociatedObject(bar,&ReplyGlass324,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
            glass=nil;replyRestores324++;
        }
        if(!goodRect(frame))return;
        if(!glass){
            if(!groupRoomNoExistingGlass545(name.superview,name,24))return;
            for(UIView *child in name.superview.subviews)
                if(child.tag==CardTag||[child isKindOfClass:WCDTitleSurface289.class])return;
            glass=titleBacking288(frame,frame.size.height*.5,name);
            if(!glass)return;
            glass.tag=CardTag;
            [name.superview insertSubview:glass belowSubview:name];
            objc_setAssociatedObject(bar,&ReplyGlass324,glass,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
            if(!replyBars324)replyBars324=[NSHashTable weakObjectsHashTable];
            [replyBars324 addObject:bar];replyMounts324++;
        }
        if(!CGRectEqualToRect(glass.frame,frame))glass.frame=frame;
        titleCaption290(glass,name,name);
    }@finally{[CATransaction commit];busy=NO;}
}

// The header can change parent on pin. Its *contents* are the anchor. An
// adjacent background in the old wrapper cannot follow that handoff.
static BOOL recentPlate324(UIView *v,CGFloat width){
    if(v.class!=UIView.class||v.hidden||v.tag==CardTag||v.layer.contents||v.subviews.count>14||
       v.bounds.size.height<30||v.bounds.size.height>68||v.bounds.size.width<width*.8||
       v.bounds.size.width>width+1||!remarkChild538(v,@"MMUILabel"))return NO;
    for(UIView *item in v.subviews)
        if([item isKindOfClass:UIButton.class])return YES;
    return NO;
}
static UIView *recentHeader324(UITableView *table,UIView *last){
    CGFloat width=table.bounds.size.width;
    UIView *root=table.superview.superview;
    if(!root||!table.window||width<100)return nil;
    // A pin may move the same plate into a floating sibling. Keep its
    // material even during intermediate alpha and bounds animations.
    if(last&&last.window==table.window&&isWithin(last,root)&&recentPlate324(last,width)&&
       !last.superview.hidden&&CGRectIntersectsRect([last convertRect:last.bounds toView:table],table.bounds))return last;
    UIView *owner=table;
    for(unsigned level=0;level<3&&owner;level++,owner=owner.superview){
        NSArray *children=owner.subviews;
        if(children.count>(level?24:96))continue;
        for(UIView *child in children){
            if(child.hidden||child.bounds.size.height<30||child.bounds.size.height>80||
               child.bounds.size.width<width*.8)continue;
            UIView *v=[child isKindOfClass:UITableViewHeaderFooterView.class]?
                ((UITableViewHeaderFooterView *)child).contentView:child;
            if(![child isKindOfClass:UITableViewHeaderFooterView.class]&&child.class!=UIView.class)continue;
            if(recentPlate324(v,width))return v;
            for(UIView *plate in v.subviews)if(recentPlate324(plate,width))return plate;
        }
    }
    return nil;
}
static void recentMount324(UIView *plate,NSMapTable *panels,NSMutableSet *kept){
    if(!plate||!addressBookNeutral558(plate)||!goodRect(plate.bounds))return;
    WCGSettingsPanel592 *panel=[panels objectForKey:plate];
    if(!panel){
        if(!groupRoomNoExistingGlass545(plate,plate,40))return;
        panel=[WCGSettingsPanel592 new];
        panel.fills=[NSMapTable weakToStrongObjectsMapTable];
        [panels setObject:panel forKey:plate];
    }
    BOOL flat=flatListMaterials592();
    UIView *glass=panel.surface;
    if(!glass||[glass isKindOfClass:WCGFlatListCard592.class]!=flat){
        UIView *next=listCardSurface592(plate.bounds,MIN(18,plate.bounds.size.height*.5),flat);
        if(!next)return;
        next.autoresizingMask=UIViewAutoresizingFlexibleWidth|UIViewAutoresizingFlexibleHeight;
        next.userInteractionEnabled=NO;next.accessibilityElementsHidden=YES;
        [glass removeFromSuperview];
        panel.surface=glass=next;forwardMounts324++;
    }
    if(glass.superview!=plate||plate.subviews.firstObject!=glass){
        [plate insertSubview:glass atIndex:0];forwardMoves324++;
    }
    if(!CGRectEqualToRect(glass.frame,plate.bounds))glass.frame=plate.bounds;
    if(![panel.watched642 objectForKey:plate.layer]||settingsHasFill530(plate))
        [panel updatePlates642:@[plate] protect:YES];
    [kept addObject:plate];
}
