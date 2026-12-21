// Collect only the visible card subtree. Sender portraits are outside the
// validated plate. Never use the whole message row as a clipping target.
static void contactNodes299(UIView *host,NSMutableArray<UIView *> *nodes,unsigned depth,unsigned *budget){
    if(!depth)return;
    for(UIView *v in host.subviews){
        if(!*budget)return;
        --*budget;
        if(v.hidden||v.alpha<.01||cardOwned(v)||[v isKindOfClass:UIVisualEffectView.class]||
           named(v,@"Refer")||named(v,@"Quote"))continue;
        [nodes addObject:v];
        if(!messageTextNode608(v)&&![v isKindOfClass:UIScrollView.class])
            contactNodes299(v,nodes,depth-1,budget);
    }
}
static BOOL contactFooter299(UIView *v){
    NSString *label=[v isKindOfClass:UILabel.class]?((UILabel *)v).text:nil;
    if(!label.length&&[v isKindOfClass:UITextView.class])label=((UITextView *)v).text;
    return [label isEqualToString:@"个人名片"]||[label isEqualToString:@"個人名片"]||
           [label isEqualToString:@"Contact Card"]||[label isEqualToString:@"Contact card"];
}
static WCGMessageCandidate608 *contactCandidate299(UIView *root,NSArray<WCGMessageSurface608 *> *current){
    if(!On176(G_bubble_card))return nil;
    NSMutableArray<UIView *> *nodes=[NSMutableArray arrayWithCapacity:24];
    unsigned budget=72;
    contactNodes299(root,nodes,5,&budget);
    if(!budget)return nil;
    UIView *footer=nil;
    for(UIView *v in nodes)if(messageTextNode608(v)&&contactFooter299(v)){
        if(footer)return nil;
        footer=v;
    }
    if(!footer)return nil;
    CGRect foot=[footer convertRect:footer.bounds toView:root];
    UIView *skin=nil,*fill=nil;
    CGRect frame=CGRectNull;
    for(UIView *v in nodes){
        if(messageTextNode608(v)||[v isKindOfClass:UIScrollView.class])continue;
        CGRect f=[v convertRect:v.bounds toView:root];
        if(!messageTextChromeBounds611(f,root.bounds,WCGMessageRecord610)||
           !CGRectContainsRect(CGRectInset(f,-2,-2),foot)||!messageAwayFromAvatar608(root,f))continue;
        BOOL image=messageImageView610(v);
        if(image){
            if(v.subviews.count||v.isAccessibilityElement||v.gestureRecognizers.count)continue;
            UIImage *im=messageBackdropImage608(v);
            BOOL valid=(im&&!UIEdgeInsetsEqualToEdgeInsets(im.capInsets,UIEdgeInsetsZero))||
                ((im||v.layer.contents)&&[v isKindOfClass:NSClassFromString(@"YYAsyncImageView")])||
                (v.layer.contents&&v.layer.contentsCenter.size.width<.9&&v.layer.contentsCenter.size.height<.9);
            // The async bubble can be an empty skin until the first draw.
            // Require the observed 5pt tail geometry on the real share row;
            // the footer, portrait and name checks below still must pass.
            if(!valid&&!im&&!v.layer.contents&&!v.layer.mask&&
               root.class==NSClassFromString(@"ShareCardMessageCellView")&&
               v.class==NSClassFromString(@"YYAsyncImageView")){
                CGRect body=[v.superview convertRect:v.superview.bounds toView:root];
                valid=v.superview!=root&&messageWholePaint610(f,body)&&
                    fabs(f.size.width-body.size.width-5)<=1&&
                    (fabs(CGRectGetMinX(f)-CGRectGetMinX(body))<=1||
                     fabs(CGRectGetMaxX(f)-CGRectGetMaxX(body))<=1);
            }
            if(!valid)for(WCGMessageSurface608 *s in current)
                if(s.kind==WCGMessageContact299&&s.paints.firstObject.view==v&&s.paints.firstObject.hidesImage)valid=YES;
            if(!valid)continue;
        }else if(v.layer.contents||(!messageViewTone608(v)&&!messageOwnedTone608(v,current)))continue;
        if(!CGRectIsNull(frame)&&!messageWholePaint610(f,frame))continue;
        if(image){if(skin)return nil;skin=v;}
        else if(!fill)fill=v;
        if(!skin||image)frame=f;
    }
    if(!skin&&!fill)return nil;
    UIView *plate=skin?:fill;
    UIView *anchor=plate.superview;
    while(anchor&&anchor!=root&&![footer isDescendantOfView:anchor])anchor=anchor.superview;
    if(!anchor)return nil;
    BOOL verified=NO;
    NSMutableArray *clips=[NSMutableArray arrayWithCapacity:3];
    for(UIView *photo in nodes){
        if(![photo isDescendantOfView:anchor])continue;
        CGRect f=[photo convertRect:photo.bounds toView:root];
        if(messageWholePaint610(f,frame)&&!messageTextNode608(photo)&&
           !named(photo,@"Avatar")&&!named(photo,@"HeadImage")){
            if(fabs(f.size.width-frame.size.width)<1&&fabs(f.origin.x-frame.origin.x)<1)[clips addObject:photo];
            continue;
        }
        if(!(messageImageView610(photo)||named(photo,@"HeadImage")||named(photo,@"Avatar"))||
           fabs(f.size.width-f.size.height)>5||!CGRectContainsRect(CGRectInset(frame,-1,-1),f))continue;
        for(UIView *name in nodes){
            if(name==footer||!messageTextNode608(name)||![name isDescendantOfView:anchor])continue;
            CGRect n=[name convertRect:name.bounds toView:root];
            if(!CGRectContainsRect(CGRectInset(frame,-1,-1),n)||n.size.height<10)continue;
            if(wcdContact299(frame.size.width,frame.size.height,f.size.width,
                f.origin.x-frame.origin.x,f.origin.y-frame.origin.y,n.origin.x-frame.origin.x,
                CGRectGetMidY(n)-frame.origin.y,CGRectGetMidY(foot)-frame.origin.y)){verified=YES;break;}
        }
    }
    if(!verified)return nil;
    WCGMessageCandidate608 *c=[WCGMessageCandidate608 new];
    c.anchor=anchor;c.rect=frame;c.plate=plate;c.image=skin!=nil;
    c.footer=skin?fill:nil;c.artwork=clips;
    return c;
}
