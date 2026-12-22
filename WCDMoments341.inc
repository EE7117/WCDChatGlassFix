// Timeline-only decorations. The source views retain their hit regions,
// images, accessibility and actions. The existing feed owns their lifetime.
typedef NS_ENUM(NSUInteger,WCDMomentKind341){
    MomentTag341=1,MomentShare341,MomentDots341,MomentReplies341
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
    piece.cell341=below?contactSelectionCell560(below):nil;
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
// A post can have a like cell and many independent comment cells. Composite
// one bounded glass above the post card and below the table, with the same
// content origin as its scroll viewport. Never place text inside the glass.
static void momentReactions341(WCGSettingsCards530 *state,WCGSettingsGroup530 *group,
    UIView *outer,NSMutableSet<UIView *> *kept){
    WCGGroupBackdrop546 *back=(WCGGroupBackdrop546 *)state.profileBackdrop;
    if(![back isKindOfClass:WCGGroupBackdrop546.class]||group.split341||!goodRect(group.reactions341))return;
    CGRect frame=CGRectIntersection(group.reactions341,group.frame);
    if(!goodRect(frame)||frame.size.height<20||!CGRectIntersectsRect(frame,state.table.bounds))return;
    if(!back.reactionPlane341){
        UIView *plane=[[UIView alloc] initWithFrame:(CGRect){CGPointZero,state.table.bounds.size}];
        plane.bounds=state.table.bounds;plane.clipsToBounds=YES;plane.opaque=NO;
        plane.accessibilityElementsHidden=YES;plane.userInteractionEnabled=NO;
        [back addSubview:plane];back.reactionPlane341=plane;
    }
    NSMutableArray<UIView *> *fills=[NSMutableArray array];
    for(UIView *like in group.momentsLikePanels589){
        UIView *rich=remarkChild538(like,@"RichTextView");
        if(!rich||!addressBookNeutral558(rich))return;
        [fills addObject:like];[fills addObject:rich];
    }
    momentPiece341(state,kept,MomentReplies341,outer,back.reactionPlane341,nil,
        frame,MIN(14,frame.size.height*.5),fills);
}
static void momentMenu341(WCGSettingsCards530 *state,UIView *menu){
    BOOL eligible=menu&&menu.superview==state.table&&!menu.hidden&&menu.alpha>.01&&
        goodRect(menu.bounds)&&menu.bounds.size.width>=76&&menu.bounds.size.width<=state.table.bounds.size.width&&
        menu.bounds.size.height>=32&&menu.bounds.size.height<=70&&On176(G_moments_reply)&&
        listCardsAllowed592()&&!flatListMaterials592();
    // WCOperateFloatView can already supply a full Regular glass. Preserve
    // the native expand/collapse animation and the variable number of actions.
    state.nativeMenu341=eligible&&!groupRoomNoExistingGlass545(menu,menu,48);
    if(!eligible||state.nativeMenu341||!addressBookNeutral558(menu)){
        [state.menu341 clear];state.menu341=nil;return;
    }
    WCGSettingsPanel592 *record=state.menu341;
    if(record.surface.superview!=menu||fabs(record.surface.bounds.size.height-menu.bounds.size.height)>.25){
        [record clear];state.menu341=nil;
        UIView *glass=momentGlass341(menu.bounds,menu.bounds.size.height/2);
        if(!glass)return;
        glass.autoresizingMask=UIViewAutoresizingFlexibleWidth|UIViewAutoresizingFlexibleHeight;
        record=[WCGSettingsPanel592 new];record.fills=[NSMapTable weakToStrongObjectsMapTable];
        record.surface=glass;state.menu341=record;
        [menu insertSubview:glass atIndex:0];
    }
    if(!CGRectEqualToRect(record.surface.frame,menu.bounds))record.surface.frame=menu.bounds;
    NSMutableArray *fills=[NSMutableArray arrayWithObject:menu];
    for(UIView *v in menu.subviews){
        if((v.class==UIView.class||v.class==UIImageView.class)&&!v.layer.contents&&
            !cardOwned(v)&&contactCardSameFrame566(v.frame,menu.bounds)&&addressBookNeutral558(v))[fills addObject:v];
    }
    [record updatePlates642:fills protect:YES];
}
static IMP priorMomentFloat341;
static void momentFloatLayout341(UIView *menu,SEL cmd){
    ((void(*)(id,SEL))priorMomentFloat341)(menu,cmd);
    static __thread BOOL busy;
    if(busy||!NSThread.isMainThread||menu.superview.class!=NSClassFromString(@"WCTimelineTableView"))return;
    UITableView *table=(UITableView *)menu.superview;
    UIViewController *page=[addressBookOwners558 objectForKey:table];
    WCGSettingsCards530 *state=objc_getAssociatedObject(page,&AddressBookStateKey558);
    if(!page||state.table!=table||!momentsFeedKind626(addressBookKind558(page)))return;
    busy=YES;
    @try{[UIView performWithoutAnimation:^{momentMenu341(state,menu);}];}
    @finally{busy=NO;}
}
static void momentsClear341(WCGSettingsCards530 *state){
    for(WCDMomentPiece341 *piece in state.pieces341.objectEnumerator)[piece clear];
    state.pieces341=nil;
    [state.menu341 clear];state.menu341=nil;state.nativeMenu341=NO;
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
    momentMenu341(state,replies?remarkChild538(state.table,@"WCOperateFloatView"):nil);
}
static void momentReuse341(WCGSettingsCards530 *state,UITableViewCell *cell){
    for(UIView *key in state.pieces341.keyEnumerator.allObjects){
        WCDMomentPiece341 *part=[state.pieces341 objectForKey:key];
        if(part.cell341!=cell)continue;
        [part clear];[state.pieces341 removeObjectForKey:key];
    }
}
static void momentsReport341(WCGSettingsCards530 *state,NSMutableString *out){
    NSUInteger counts[5]={0};
    for(WCDMomentPiece341 *part in state.pieces341.objectEnumerator){
        if(part.surface.superview&&part.kind>=1&&part.kind<=4)counts[part.kind]++;
    }
    [out appendFormat:@"moments341 tags=%lu shares=%lu dots=%lu reactions=%lu nativeMenu=%d menu=%d\n",
        (unsigned long)counts[1],(unsigned long)counts[2],(unsigned long)counts[3],(unsigned long)counts[4],
        state.nativeMenu341,state.menu341.surface.superview!=nil];
}
