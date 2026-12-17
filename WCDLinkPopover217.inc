// The only input is a released message view. Do not inspect or store any
// message string or URL. A hint can never open a menu on its own.
static NSUInteger linkJoined217;
static void linkReport217(NSMutableString *out){
    [out appendFormat:@"link217 matches=%lu popovers=%lu joined=%lu closed=%lu fallback=%lu\n",
        (unsigned long)menuTaps656[WCGLink217],(unsigned long)menuMounts656[WCGLink217],
        (unsigned long)linkJoined217,(unsigned long)linkClosed217,(unsigned long)linkRejected217];
    [out appendFormat:@"link218 below=%lu above=%lu paused=%lu kept=%lu reopened=%lu invalid=%lu\n",
        (unsigned long)linkBelow218,(unsigned long)linkAbove218,(unsigned long)linkParks218,
        (unsigned long)linkKept218,(unsigned long)linkReopened218,(unsigned long)linkInvalid218];
    [out appendFormat:@"link219 systemWindow=%lu settling=%lu noView=%lu lostHost=%lu stale=%lu\n",
        (unsigned long)linkOtherWindow219,(unsigned long)linkWait219,(unsigned long)linkNoView219,
        (unsigned long)linkUnbound219,(unsigned long)linkStale219];
    [out appendFormat:@"link220 original=%lu rebound=%lu layout=%lu lost=%lu missing=%lu visible=%lu\n",
        (unsigned long)linkCancelOriginal220,(unsigned long)linkCancelRebound220,(unsigned long)linkCancelLayout220,
        (unsigned long)linkCancelLost220,(unsigned long)linkCancelMissing220,(unsigned long)linkCancelVisible220];
}

// Keep the command vocabulary verified by the previous release. Only read
// action labels inside the native chooser. A third action rejects the sheet.
static WCGCallRole652 linkKind217(NSString *title){
    if(!title.length||title.length>48)return WCGCallUnknown652;
    NSString *k=[[[title componentsSeparatedByCharactersInSet:NSCharacterSet.whitespaceAndNewlineCharacterSet]
                  componentsJoinedByString:@""] lowercaseString];
    if([@[@"用safari打开",@"用safari打開",@"在safari中打开",@"在safari中打開",@"openinsafari"] containsObject:k])return WCGSafari217;
    if([@[@"用微信浏览器打开",@"用微信瀏覽器打開",@"在微信中打开",@"在微信中打開",
          @"openinwechat",@"openinwechatbrowser"] containsObject:k])return WCGWechat217;
    if([@[@"取消",@"cancel"] containsObject:k])return WCGCallCancel652;
    return WCGCallUnknown652;
}
static NSString *linkTitle217(UIButton *button){
    NSString *title=button.currentAttributedTitle.string?:button.currentTitle;
    if(linkKind217(title))return title;
    if(linkKind217(button.accessibilityLabel))return button.accessibilityLabel;
    for(UIView *label in button.subviews)if([label isKindOfClass:UILabel.class]&&!label.hidden){
        title=labelText((UILabel *)label);
        if(linkKind217(title))return title;
    }
    return nil;
}
static BOOL linkCommands217(UIView *v,NSUInteger depth,NSUInteger *budget,NSMutableDictionary<NSNumber *,UIButton *> *parts){
    if(v.hidden)return YES;
    if(!*budget||depth>7||[v isKindOfClass:UIVisualEffectView.class])return NO;
    --*budget;
    if([v isKindOfClass:UIButton.class]){
        UIButton *button=(UIButton *)v;
        WCGCallRole652 kind=linkKind217(linkTitle217(button));
        if(!kind||parts[@(kind)]||!callEvent652(button))return NO;
        parts[@(kind)]=button;
        return YES;
    }
    if([v isKindOfClass:UIControl.class])return NO;
    if([v isKindOfClass:UILabel.class]){
        NSString *heading=labelText((UILabel *)v);
        return !heading.length||[@[@"选择打开方式",@"選擇打開方式",@"Open With",@"Choose how to open"]
                                  containsObject:[heading stringByTrimmingCharactersInSet:NSCharacterSet.whitespaceAndNewlineCharacterSet]];
    }
    for(UIView *child in v.subviews)if(!linkCommands217(child,depth+1,budget,parts))return NO;
    return YES;
}

// Prefer a whole visible bubble. On a long message without room on either
// edge, let UIPopoverPresentationController point at the tapped line.
static int linkAnchor217(CGRect safe,CGRect bubble,CGPoint hit,CGFloat height,CGRect *source){
    if(!goodRect(safe)||!goodRect(bubble)||!isfinite(hit.x)||!isfinite(hit.y)||
       !isfinite(height)||height<=0||safe.size.width<100)return 0;
    CGRect visible=CGRectIntersection(safe,bubble);
    if(!goodRect(visible))return 0;
    CGFloat room=height+28;
    CGFloat above=CGRectGetMinY(visible)-CGRectGetMinY(safe);
    CGFloat below=CGRectGetMaxY(safe)-CGRectGetMaxY(visible);
    if(MAX(above,below)<room){
        CGFloat y=MIN(CGRectGetMaxY(visible)-1,MAX(CGRectGetMinY(visible)+1,hit.y));
        if(visible.size.height<2)return 0;
        visible.origin.y=y-1;visible.size.height=2;
        above=CGRectGetMinY(visible)-CGRectGetMinY(safe);
        below=CGRectGetMaxY(safe)-CGRectGetMaxY(visible);
    }
    CGFloat x=MIN(CGRectGetMaxX(visible),MAX(CGRectGetMinX(visible),hit.x));
    CGFloat width=MIN(32,visible.size.width);
    visible.origin.x=MAX(CGRectGetMinX(visible),MIN(CGRectGetMaxX(visible)-width,x-width*.5));
    visible.size.width=width;
    *source=visible;
    // Compare the two gaps in the actual reading area, after keyboard,
    // pinned content and safe insets. Positive means the arrow points up.
    return below>above?1:-1;
}
static CGRect linkSource217(WCGCallTap652 *tap){
    UITableViewCell *cell=tap.linkCell217;
    UIView *source=tap.source;
    UITableView *table=pressTable651(cell);
    UIWindow *base=tap.base;
    if(!cell||!source||!table||!base||cell.hidden||source.hidden||source.window!=base||
       !isWithin(source,cell.contentView)||!isWithin(table,tap.page.viewIfLoaded)||
       ![tap.linkPath217 isEqual:[table indexPathForCell:cell]]||table.dragging||table.decelerating)return CGRectNull;
    CGRect bubble=inRoot(source,base);
    // WeChat splits the example into two text cells. The existing run owns
    // their true union. No matching on sender, wording, adjacency or width.
    for(WCGMessageSurface608 *surface in objc_getAssociatedObject(cell,&MessageGlassKey608)){
        if(surface.anchor!=source||surface.kind!=WCGMessageText608)continue;
        for(WCGMessageRun610 *run in objc_getAssociatedObject(table,&MessageRunsKey610)){
            if(![run.segments containsObject:surface.glass]||run.glass.window!=base||run.glass.hidden)continue;
            CGRect joined=inRoot(run.glass,base);
            if(goodRect(joined)&&CGRectIntersectsRect(joined,bubble)){
                bubble=joined;
                if(!tap.linkJoined217){tap.linkJoined217=YES;linkJoined217++;}
            }
            break;
        }
        break;
    }
    CGRect viewport=inRoot(table,base);
    CGRect content=UIEdgeInsetsInsetRect(viewport,table.adjustedContentInset);
    CGPoint point=[source convertPoint:tap.linkPoint217 toView:base];
    if(goodRect(content)&&CGRectContainsPoint(content,point))viewport=CGRectIntersection(viewport,content);
    if(!CGRectContainsPoint(CGRectInset(viewport,-2,-2),point))return CGRectNull;
    CGRect safe=CGRectIntersection(viewport,UIEdgeInsetsInsetRect(base.bounds,base.safeAreaInsets));
    if(@available(iOS 15.0,*)){
        UIView *root=tap.page.viewIfLoaded;
        CGRect keyboard=[root convertRect:root.keyboardLayoutGuide.layoutFrame toView:base];
        if(goodRect(keyboard)&&keyboard.size.width>=safe.size.width*.8&&
           CGRectGetMinY(keyboard)>point.y&&CGRectIntersectsRect(safe,keyboard))
            safe.size.height=MIN(safe.size.height,CGRectGetMinY(keyboard)-CGRectGetMinY(safe));
    }
    CGRect anchor=CGRectNull;
    int side=linkAnchor217(safe,bubble,point,tap.linkHeight217?:120,&anchor);
    if(!side)return CGRectNull;
    tap.linkUnder217=side>0;
    return anchor;
}
static void linkTouch217(UIWindow *window,UITouch *touch){
    UIWindowScene *scene=window.windowScene;
    if(!scene||window.windowLevel!=UIWindowLevelNormal||[window isKindOfClass:NSClassFromString(@"WCActionSheet")])return;
    WCGCallTap652 *old=objc_getAssociatedObject(scene,&LinkTapKey217);
    if(old&&old.base==window)objc_setAssociatedObject(scene,&LinkTapKey217,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    if(!touch||touch.phase!=UITouchPhaseEnded||touch.view.window!=window||!On176(G_actions))return;
    UIView *hit=touch.view;
    UITableViewCell *cell=nil;
    for(NSUInteger depth=0;hit&&depth<18;depth++,hit=hit.superview){
        if([hit isKindOfClass:UITableViewCell.class]){cell=(UITableViewCell *)hit;break;}
        if([hit isKindOfClass:UITableView.class]){
            UITableView *list=(UITableView *)hit;
            NSIndexPath *path=[list indexPathForRowAtPoint:[touch locationInView:list]];
            if(path)cell=[list cellForRowAtIndexPath:path];
            break;
        }
    }
    if(!cell||cell.hidden||cell.window!=window)return;
    BOOL chat=cell.class==NSClassFromString(@"ChatTableViewCell");
    if(!chat&&![cell isKindOfClass:NSClassFromString(@"MMTableViewCell")])return;
    UITableView *table=pressTable651(cell);
    if(table.class!=NSClassFromString(@"MMTableView")||table.dragging||table.decelerating||table.editing)return;
    UIView *source=nil;
    if(chat){
        for(WCGMessageSurface608 *item in objc_getAssociatedObject(cell,&MessageGlassKey608)){
            if(item.kind!=WCGMessageText608||!item.anchor||item.anchor.hidden)continue;
            if(CGRectContainsPoint(CGRectInset(item.anchor.bounds,-2,-2),[touch locationInView:item.anchor])){
                source=item.anchor;break;
            }
        }
    }
    if(!source){
        // Also supports a disabled chat bubble option and nested records.
        for(UIView *node in cell.contentView.subviews){
            if(node.hidden||node.alpha<.02)continue;
            if(chat?messageRowKind608(node)!=WCGMessageText608:
               ![NSStringFromClass(node.class) isEqualToString:@"FavRecordTextNodeView"])continue;
            for(UIView *body in node.subviews){
                if(body.hidden||body.alpha<.02||!goodRect(body.bounds)||named(body,@"HeadImage")||
                   !CGRectContainsPoint(CGRectInset(body.bounds,-2,-2),[touch locationInView:body]))continue;
                if(named(body,@"RichText")||remarkChild538(body,@"RichTextView")){source=body;break;}
            }
            if(!source&&CGRectContainsPoint(node.bounds,[touch locationInView:node]))source=node;
            if(source)break;
        }
    }
    if(!source)return;
    UIViewController *page=diagCurrent(window);
    if((chat?!isChat(page):!forwardPage212(page))||page.presentedViewController||!isWithin(table,page.viewIfLoaded))return;
    WCGCallTap652 *tap=[WCGCallTap652 new];
    tap.kind=WCGLink217;tap.base=window;tap.page=page;tap.source=source;
    tap.linkCell217=cell;tap.linkPath217=[table indexPathForCell:cell];tap.linkPoint217=[touch locationInView:source];
    if(!tap.linkPath217||!callLive652(tap))return;
    tap.deadline=CACurrentMediaTime()+.90;
    objc_setAssociatedObject(scene,&LinkTapKey217,tap,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
}
