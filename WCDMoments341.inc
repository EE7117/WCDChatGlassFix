// Timeline-only decorations. The source views retain their hit regions,
// images, accessibility and actions. The existing feed owns their lifetime.
typedef NS_ENUM(NSUInteger,WCDMomentKind341){
    MomentTag341=1,MomentShare341,MomentDots341,MomentReplies341,MomentLikes342
};
@interface WCDMomentPiece341 : WCGSettingsPanel592
@property(nonatomic) WCDMomentKind341 kind;
@property(nonatomic) CGFloat radius341;
@property(nonatomic,weak) UITableViewCell *cell341;
@end
@implementation WCDMomentPiece341 @end

static NSUInteger momentHash341(NSUInteger hash,UIView *item){
    if(!item)return hash*31;
    CGRect f=item.frame;
    if(!goodRect(f)||item.hidden||item.alpha<.05)return hash*31;
    hash=hash*31+(NSUInteger)(__bridge const void *)item;
    hash=hash*31+(NSUInteger)llround(f.origin.x*3);
    hash=hash*31+(NSUInteger)llround(f.origin.y*3);
    hash=hash*31+(NSUInteger)llround(f.size.width*3);
    hash=hash*31+(NSUInteger)llround(f.size.height*3);
    return hash;
}
static UIView *momentGlass341(CGRect frame,CGFloat radius){
    UIView *v=wcgBuildSearchStyle661(frame,radius,NULL,NULL,NO);
    v.tag=CardTag;
    return v;
}
static void momentPiece341(WCGSettingsCards530 *state,NSMutableSet<UIView *> *kept,WCDMomentKind341 kind,
    UIView *key,UIView *host,UIView *below,CGRect frame,CGFloat radius,NSArray<UIView *> *fills){
    if(!key||!host||!goodRect(frame)||radius<1||(below&&below.superview!=host)||kept.count>=32)return;
    for(UIView *paint in fills)if(!addressBookNeutral558(paint))return;
    WCDMomentPiece341 *piece=[state.pieces341 objectForKey:key];
    if(!piece||piece.kind!=kind||fabs(piece.radius341-radius)>.25){
        UIView *glass=momentGlass341(frame,radius);
        if(!glass)return;
        [piece clear];
        piece=[WCDMomentPiece341 new];
        piece.fills=[NSMapTable weakToStrongObjectsMapTable];
        piece.surface=glass;piece.kind=kind;piece.radius341=radius;
        [state.pieces341 setObject:piece forKey:key];
    }
    UIView *glass=piece.surface;
    if(glass.superview!=host||(below&&[host.subviews indexOfObjectIdenticalTo:glass]>
                                      [host.subviews indexOfObjectIdenticalTo:below])){
        if(below)[host insertSubview:glass belowSubview:below];
        else [host addSubview:glass];
    }
    if(!CGRectEqualToRect(glass.frame,frame))glass.frame=frame;
    UIView *owner=kind==MomentLikes342?key:below;
    piece.cell341=owner?contactSelectionCell560(owner):nil;
    [piece updatePlates642:fills protect:YES];
    [kept addObject:key];
}
// A news card contains a small leading preview and text. Other versions
// render music, links and favorites with the same arrangement. Exclude
// standalone media and require a text/preview pair for unknown templates.
static NSArray<UIView *> *momentShare341(UIView *item,UIView *post){
    NSString *name=NSStringFromClass(item.class);
    if(!momentShareSize341(post.bounds,item.frame)||!addressBookNeutral558(item)||
       item.layer.contents||item.subviews.count>36||[item isKindOfClass:UIButton.class]||
       [item isKindOfClass:UIScrollView.class]||[name hasSuffix:@"TextView"])return nil;
    for(NSString *skip in @[@"Grid",@"Video",@"Live",@"Finder",@"Photo",@"Advert",@"Image"])
        if([name containsString:skip])return nil;
    BOOL news=[name isEqualToString:@"WCContentItemViewTemplateNews"];
    BOOL typed=news||(([name containsString:@"WCContentItem"]||[name hasPrefix:@"WC"])&&
        ([name containsString:@"Music"]||[name containsString:@"Fav"]||
         [name containsString:@"Link"]||[name containsString:@"Article"]));
    CGFloat textX=0,previewEnd=0;
    NSMutableArray<UIView *> *fills=[NSMutableArray arrayWithObject:item];
    for(UIView *v in item.subviews){
        if(v.hidden||v.alpha<.05||cardOwned(v)||!goodRect(v.frame))continue;
        NSString *cls=NSStringFromClass(v.class);
        if([v isKindOfClass:UILabel.class]||[cls hasSuffix:@"RichTextView"]){
            textX=MAX(textX,CGRectGetMinX(v.frame));
            if(addressBookNeutral558(v))[fills addObject:v];
        }else if(([cls isEqualToString:@"MMImageGridView"]||[v isKindOfClass:UIImageView.class]||
                  [cls isEqualToString:@"WCImageView"])&&v.bounds.size.width<=item.bounds.size.width*.42&&
                 v.bounds.size.height>=24&&CGRectGetMinX(v.frame)<=20)
            previewEnd=MAX(previewEnd,CGRectGetMaxX(v.frame));
        else if(v.class==UIView.class&&contactCardSameFrame566(v.frame,item.bounds)&&
                !v.layer.contents&&addressBookNeutral558(v))[fills addObject:v];
    }
    if(!typed&&!(previewEnd>0&&textX>=previewEnd-1))return nil;
    if(!item.subviews.count||!groupRoomNoExistingGlass545(item,item,48))return nil;
    return fills;
}
static void momentPost341(WCGSettingsCards530 *state,UIView *post,NSMutableSet<UIView *> *kept,BOOL replies){
    if(!post||post.hidden||post.alpha<.05||!post.superview||post.subviews.count>72)return;
    UIView *action=remarkChild538(post,@"WCTimeLineOperateButtonView");
    if(replies&&action&&action.alpha>.05){
        UIView *icon=remarkChild538(action,@"UIImageView");
        CGRect slot=momentDots341(action.bounds,icon.frame);
        if(goodRect(slot)&&icon.alpha>.05&&groupRoomNoExistingGlass545(action,icon,16))
            momentPiece341(state,kept,MomentDots341,action,action,icon,slot,slot.size.height/2,@[icon]);
    }
    for(UIView *item in [post.subviews copy]){
        if(item.hidden||item.alpha<.05||cardOwned(item))continue;
        NSString *cls=NSStringFromClass(item.class);
        BOOL inlineTag=[cls isEqualToString:@"InteractionLabel"];
        if(inlineTag||[cls isEqualToString:@"UrlLabel"]){
            CGRect frame=momentTag341(post.bounds,item.frame,action.frame,inlineTag);
            if(!goodRect(frame)||!groupRoomNoExistingGlass545(item,item,12))continue;
            NSArray *plates=[state.fills objectForKey:item]?@[]:@[item];
            momentPiece341(state,kept,MomentTag341,item,post,item,frame,frame.size.height/2,plates);
        }else if([cls containsString:@"WCContentItem"]||[cls containsString:@"Music"]||
                 [cls containsString:@"Fav"]||[cls containsString:@"Share"]){
            NSArray *fills=momentShare341(item,post);
            if(fills)momentPiece341(state,kept,MomentShare341,item,post,item,item.frame,
                MIN(14,floor(item.bounds.size.height*.25)),fills);
        }
    }
}
// Likes follow their own cell. Adjacent comments share a separate piece
// keyed by the post, so recycling the like row leaves the comments intact.
static void momentReactions341(WCGSettingsCards530 *state,WCGSettingsGroup530 *group,
    UIView *outer,NSMutableSet<UIView *> *kept){
    WCGGroupBackdrop546 *back=(WCGGroupBackdrop546 *)state.profileBackdrop;
    if(![back isKindOfClass:WCGGroupBackdrop546.class])return;
    UIView *like=group.momentsLikePanels589.count==1?group.momentsLikePanels589.firstObject:nil;
    UIView *rich=remarkChild538(like,@"RichTextView");
    CGRect likes=rich&&addressBookNeutral558(rich)?[like convertRect:like.bounds toView:state.table]:CGRectZero;
    WCDMomentRegions342 boxes=momentRegions342(likes,group.brokenComments342?CGRectZero:group.comments342,group.frame);
    BOOL showLikes=goodRect(boxes.likes)&&CGRectIntersectsRect(boxes.likes,state.table.bounds);
    BOOL showComments=goodRect(boxes.comments)&&CGRectIntersectsRect(boxes.comments,state.table.bounds);
    if(!showLikes&&!showComments)return;
    if(!back.reactionPlane341){
        UIView *plane=[[UIView alloc] initWithFrame:(CGRect){CGPointZero,state.table.bounds.size}];
        plane.bounds=state.table.bounds;plane.clipsToBounds=YES;plane.opaque=NO;
        plane.accessibilityElementsHidden=YES;plane.userInteractionEnabled=NO;
        [back addSubview:plane];back.reactionPlane341=plane;
    }
    if(showLikes)momentPiece341(state,kept,MomentLikes342,like,back.reactionPlane341,nil,
        boxes.likes,MIN(14,boxes.likes.size.height*.5),@[like,rich]);
    if(showComments)momentPiece341(state,kept,MomentReplies341,outer,back.reactionPlane341,nil,
        boxes.comments,MIN(14,boxes.comments.size.height*.5),@[]);
}
static void momentsClear341(WCGSettingsCards530 *state){
    for(WCDMomentPiece341 *piece in state.pieces341.objectEnumerator)[piece clear];
    state.pieces341=nil;
    WCGGroupBackdrop546 *back=(WCGGroupBackdrop546 *)state.profileBackdrop;
    if([back isKindOfClass:WCGGroupBackdrop546.class]){
        [back.reactionPlane341 removeFromSuperview];back.reactionPlane341=nil;
    }
}
static void momentsSync341(WCGSettingsCards530 *state,NSArray<WCGSettingsGroup530 *> *groups){
    if(!groups.count||flatListMaterials592()){
        momentsClear341(state);
        return;
    }
    if(!state.pieces341)state.pieces341=[NSMapTable weakToStrongObjectsMapTable];
    NSMutableSet<UIView *> *kept=[NSMutableSet set];
    BOOL replies=On176(G_moments_reply);
    for(WCGSettingsGroup530 *group in groups){
        UIView *outer=state.surfaces[group.firstRow];
        if(!outer.superview||outer.hidden||group.momentsUpdate589||group.momentsTip622)continue;
        momentPost341(state,group.post341,kept,replies);
        if(replies)momentReactions341(state,group,outer,kept);
    }
    for(UIView *key in state.pieces341.keyEnumerator.allObjects){
        if([kept containsObject:key])continue;
        [[state.pieces341 objectForKey:key] clear];[state.pieces341 removeObjectForKey:key];
    }
    WCGGroupBackdrop546 *back=(WCGGroupBackdrop546 *)state.profileBackdrop;
    if([back isKindOfClass:WCGGroupBackdrop546.class]&&!back.reactionPlane341.subviews.count){
        [back.reactionPlane341 removeFromSuperview];back.reactionPlane341=nil;
    }
}
static void momentReuse341(WCGSettingsCards530 *state,UITableViewCell *cell){
    for(UIView *key in state.pieces341.keyEnumerator.allObjects){
        WCDMomentPiece341 *part=[state.pieces341 objectForKey:key];
        if(part.cell341!=cell)continue;
        [part clear];[state.pieces341 removeObjectForKey:key];
    }
}
static void momentsReport341(WCGSettingsCards530 *state,NSMutableString *out){
    NSUInteger counts[MomentLikes342+1]={0};
    for(WCDMomentPiece341 *part in state.pieces341.objectEnumerator){
        if(part.surface.superview&&part.kind>=MomentTag341&&part.kind<=MomentLikes342)counts[part.kind]++;
    }
    [out appendFormat:@"moments342 tags=%lu shares=%lu dots=%lu likes=%lu comments=%lu\n",
        (unsigned long)counts[MomentTag341],(unsigned long)counts[MomentShare341],(unsigned long)counts[MomentDots341],
        (unsigned long)counts[MomentLikes342],(unsigned long)counts[MomentReplies341]];
}
