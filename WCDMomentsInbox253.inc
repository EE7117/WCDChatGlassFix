// The inbox uses a different template from both the feed and the detail page.
// Keep the table, its real rows, avatar, post preview, rich text and hover views.
static id inboxGetter253(id object,NSString *name){
    if(!object)return nil;
    SEL selector=NSSelectorFromString(name);
    Method method=class_getInstanceMethod([object class],selector);
    if(!method||method_getNumberOfArguments(method)!=2)return nil;
    char type[16]={0};
    method_getReturnType(method,type,sizeof(type));
    return !strcmp(type,"@")?((id(*)(id,SEL))objc_msgSend)(object,selector):nil;
}
static BOOL inboxKeyValid253(id key){
    if([key isKindOfClass:NSString.class])
        return [(NSString *)key length]>0&&[(NSString *)key length]<=128&&![key isEqualToString:@"0"];
    return [key isKindOfClass:NSNumber.class]&&[key unsignedLongLongValue]!=0;
}
// Equality of the referenced post only. Never use a notification id,
// avatar, displayed text or image. No identity is retained across passes.
static id inboxPost253(UIView *body){
    @try{
        id post=inboxGetter253(body,@"dataItem");
        if([post isKindOfClass:NSClassFromString(@"WCDataItem")]){
            id key=inboxGetter253(post,@"itemID");
            if(inboxKeyValid253(key))return key;
        }
        id message=inboxGetter253(body,@"message");
        if([message isKindOfClass:NSClassFromString(@"WCSNSMessage")]){
            id key=inboxGetter253(message,@"objID");
            if(inboxKeyValid253(key))return key;
        }
    }@catch(__unused NSException *e){}
    return nil;
}
static BOOL inboxJoin253(BOOL samePost,NSInteger section,NSInteger lastSection,NSInteger row,NSInteger previous,
                         CGFloat gap,CGFloat height,CGFloat limit){
    return samePost&&section==lastSection&&row>0&&previous==row-1&&isfinite(gap)&&fabs(gap)<=1&&
        isfinite(height)&&height>0&&height<=limit;
}
static CGRect inboxFrame253(CGRect row){
    if(!goodRect(row)||row.size.width<180||row.size.height<44)return CGRectZero;
    // At 440pt the thumbnail and avatar are both 13.67pt from the edge.
    // Keep all native hit targets and leave padding inside the glass.
    return CGRectInset(row,MIN(7,floor(row.size.width*.016)),4);
}
static UIView *inboxBody253(UITableViewCell *cell){
    if(!cell||cell.hidden||cell.alpha<.01||cell.contentView.hidden||!goodRect(cell.bounds))return nil;
    // The new and history lists can insert an extra, unpainted wrapper.
    // Identify the post by its native content, not the cell reuse class.
    NSUInteger budget=28;
    UIView *body=addressBookFind558(cell.contentView,@"WCCommentListContentView",3,&budget);
    if(!body||body.hidden||body.alpha<.01||body.bounds.size.width<cell.bounds.size.width*.8)return nil;
    if(![cell isKindOfClass:NSClassFromString(@"MMMultiMenuTableViewCell")]&&
       !remarkChild538(body,@"MMHeadImageView")&&!remarkChild538(body,@"WCCommentRichTextView"))return nil;
    return body;
}
// Record only full row backgrounds. Do not alter thumbnails, labels, the
// native highlight view, or a footer that navigates to the full history.
static void inboxPlates254(WCGSettingsGroup530 *group,UITableViewCell *cell,UIView *body){
    for(UIView *view=body;view;view=view.superview){
        if(addressBookNeutral558(view))[group.plates addObject:view];
        if(view==cell)break;
        for(UIView *line in view.subviews){
            if(line.class==UIView.class&&!line.subviews.count&&!line.layer.contents&&line.bounds.size.height<=1&&
               line.bounds.size.width>=cell.bounds.size.width*.8&&addressBookNeutral558(line))[group.plates addObject:line];
        }
    }
    if(cell.backgroundView&&addressBookNeutral558(cell.backgroundView))[group.plates addObject:cell.backgroundView];
    for(UIView *view in cell.subviews){
        if(view.class!=UIView.class||!remarkFillsRow538(view,cell)||!addressBookNeutral558(view))continue;
        for(UIView *child in view.subviews)if([NSStringFromClass(child.class) isEqualToString:@"WCHoverBackgroundView"]){
            [group.plates addObject:view];break;
        }
    }
}
// Resolve just the rows already obtained by addressBookSignature558. Only
// row membership and view identities enter the geometry cache, never post keys.
static uint64_t inboxRuns253(NSArray<NSIndexPath *> *paths,WCGRowBatch655 rows,UITableView *table,
                             NSUInteger *signature,UIView *__strong *bodies){
    id last=nil;
    NSIndexPath *prev=nil;
    CGFloat bottom=0,top=0;
    uint64_t joins=0;
    for(NSUInteger i=0;i<paths.count&&i<WCGRowLimit655;i++){
        UITableViewCell *cell=rows[i];
        UIView *body=inboxBody253(cell);
        bodies[i]=body;
        *signature=*signature*31+(NSUInteger)(__bridge const void *)body;
        if(!body){last=nil;prev=nil;continue;}
        id key=inboxPost253(body);
        NSIndexPath *path=paths[i];
        CGRect row=[table rectForRowAtIndexPath:path];
        BOOL join=inboxJoin253(prev&&key&&[last isEqual:key],path.section,prev.section,path.row,prev.row,
                               CGRectGetMinY(row)-bottom,CGRectGetMaxY(row)-top,table.bounds.size.height+128);
        if(join)joins|=UINT64_C(1)<<i;
        else top=CGRectGetMinY(row);
        last=key;prev=path;bottom=CGRectGetMaxY(row);
    }
    *signature=*signature*31+(NSUInteger)joins;
    return joins;
}
static NSArray<WCGSettingsGroup530 *> *inboxGroups253(UITableView *table,NSArray<NSIndexPath *> *paths,
    WCGRowBatch655 rows,UIView *__strong *bodies,uint64_t joins){
    NSMutableArray *cards=[NSMutableArray array];
    WCGSettingsGroup530 *current=nil;
    for(NSUInteger i=0;i<paths.count&&i<WCGRowLimit655;i++){
        UIView *body=bodies[i];
        UITableViewCell *cell=rows[i];
        CGRect frame=inboxFrame253([table rectForRowAtIndexPath:paths[i]]);
        if(!body||!goodRect(frame)||cell.superview!=table){current=nil;continue;}
        if(current&&(joins&(UINT64_C(1)<<i))){
            current.frame=CGRectUnion(current.frame,frame);
        }else{
            current=groupRoomCard545(paths[i],frame,20,@[]);
            if(!current)continue;
            [cards addObject:current];
        }
        inboxPlates254(current,cell,body);
    }
    return cards;
}

// Use table content coordinates on this template. The opaque MMTableView
// stays in place and supplies the same base color above and below the rows.
static UIView *inboxFirst254(NSArray<UIView *> *siblings){
    for(UIView *child in siblings)if([child isKindOfClass:UITableViewCell.class])return child;
    return nil;
}
static BOOL inboxMounted254(WCGSettingsCards530 *state,UITableView *table){
    if(!state.surfaces.count)return NO;
    NSArray<UIView *> *siblings=table.subviews;
    UIView *first=inboxFirst254(siblings);
    if(!first)return NO;
    NSUInteger front=[siblings indexOfObjectIdenticalTo:first];
    for(UIView *glass in state.surfaces.allValues)
        if(glass.superview!=table||glass.hidden||glass.alpha<.01||
           [siblings indexOfObjectIdenticalTo:glass]>=front)return NO;
    return YES;
}
static void inboxRender254(WCGSettingsCards530 *state,UITableView *table,NSArray<WCGSettingsGroup530 *> *groups){
    NSArray<UIView *> *siblings=table.subviews;
    UIView *first=inboxFirst254(siblings);
    if(groups.count&&!first)return;
    if(!state.roomSpareGlass)state.roomSpareGlass=[NSMutableArray arrayWithCapacity:2];
    [UIView performWithoutAnimation:^{
        contactCardsApply531(state,groups,table,siblings,first,&addressBookMounts558,&addressBookRestores558);
        if(state.surfaces.count)syncTableScrollEdge587(state);
        else homeScrollEdgeRestore585(state);
    }];
}
