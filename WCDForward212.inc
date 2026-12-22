// Visual changes only. The original table, navigation, recipients, editor and
// preview buttons keep their native ownership and all interaction.
#import "WCDForwardRules212.h"

static char ForwardCardsKey212,ForwardViewKey212;
static NSUInteger forwardMounts212,forwardRestores212,forwardClips212,forwardSearches212,forwardNotes212,forwardSkips212;
static NSHashTable *forwardOwners212;

@interface WCDForwardView212 : NSObject
@property(nonatomic,weak) UITableView *table;
@property(nonatomic,weak) id source;
@property(nonatomic) NSInteger sections;
@property(nonatomic,strong) NSMutableDictionary<NSIndexPath *,NSNumber *> *starts;
@property(nonatomic,strong) NSMapTable<UIView *,WCGMessageClip610 *> *clips;
@property(nonatomic,strong) NSMapTable<UIImageView *,UIImage *> *backgrounds;
@property(nonatomic,strong) NSMapTable<UIView *,WCGSettingsPanel592 *> *panels;
@property(nonatomic,strong) NSIndexPath *recent;
@property(nonatomic,strong) WCDCardFade285 *recentFade;
@property(nonatomic,weak) UIView *header324;
@property(nonatomic) BOOL flat;
@property(nonatomic,strong) UIView *note;
@property(nonatomic,weak) UIView *noteImage;
@property(nonatomic) float opacity;
@property(nonatomic) BOOL busy;
@end

static WCDForwardView212 *forwardState212(id owner){
    WCDForwardView212 *state=objc_getAssociatedObject(owner,&ForwardViewKey212);
    if(!state){
        state=[WCDForwardView212 new];
        state.clips=[NSMapTable weakToStrongObjectsMapTable];
        state.backgrounds=[NSMapTable weakToStrongObjectsMapTable];
        state.panels=[NSMapTable weakToStrongObjectsMapTable];
        objc_setAssociatedObject(owner,&ForwardViewKey212,state,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
        if(!forwardOwners212)forwardOwners212=[NSHashTable weakObjectsHashTable];
        [forwardOwners212 addObject:owner];
    }
    return state;
}
static void forwardNoteClear212(WCDForwardView212 *s){
    [s.note removeFromSuperview];
    if(s.noteImage.layer.opacity==0)s.noteImage.layer.opacity=s.opacity;
    s.noteImage=nil;
    s.note=nil;
}
static void forwardRestoreBackground212(WCDForwardView212 *s,UIView *view){
    UIImageView *image=(UIImageView *)view;
    if(!image.image)image.image=[s.backgrounds objectForKey:image];
    [s.backgrounds removeObjectForKey:image];
}
static void forwardFinish212(WCDForwardView212 *s,NSSet *wanted,NSSet *paint){
    for(UIView *v in s.clips.keyEnumerator.allObjects)if(![wanted containsObject:v]){
        [[s.clips objectForKey:v] restore];
        [s.clips removeObjectForKey:v];
    }
    for(UIView *v in s.backgrounds.keyEnumerator.allObjects)
        if(![paint containsObject:v])forwardRestoreBackground212(s,v);
}
@implementation WCDForwardView212
- (void)dealloc {
    if(NSThread.isMainThread){
        [_recentFade clear];
        for(WCGMessageClip610 *clip in _clips.objectEnumerator)[clip restore];
        for(UIImageView *v in _backgrounds.keyEnumerator)
            if(!v.image)v.image=[_backgrounds objectForKey:v];
        if(_noteImage.layer.opacity==0)_noteImage.layer.opacity=_opacity;
        [_note removeFromSuperview];
        for(WCGSettingsPanel592 *panel in _panels.objectEnumerator)[panel clear];
    }
}
@end

static BOOL forwardMediaOn212(WCGMessagePlateKind608 kind){
    switch(kind){
        case WCGMessagePicture609:return On176(G_media_photo);
        case WCGMessageVideo609:return On176(G_media_video);
        case WCGMessageSticker609:return On176(G_media_sticker);
        case WCGMessageFile608:case WCGMessageRecord610:case WCGMessageLocation608:
        case WCGMessageMini608:case WCGMessageArticle610:case WCGMessageAudio184:
            return bubble176(kind,YES,NO);
        default:return NO;
    }
}
static void forwardClip212(WCDForwardView212 *s,NSMutableSet *wanted,UIView *view,CGFloat radius){
    if(!view||radius<=0||!goodRect(view.bounds)||[wanted containsObject:view]||
       objc_getAssociatedObject(view,&MessageMediaSourceKey613))return;
    WCGMessageClip610 *clip=[s.clips objectForKey:view];
    CGRect art=messageImageView610(view)?boardArtwork654(view):view.bounds;
    BOOL fitted=goodRect(art)&&!contactCardSameFrame566(art,view.bounds)&&
        (!view.layer.mask||view.layer.mask==clip.mediaMask);
    if(fitted)radius=MIN(radius,MIN(art.size.width,art.size.height)/4);
    if(clip&&(clip.apertureOnly631!=fitted||fabs(clip.radius-radius)>.25)){[clip restore];clip=nil;}
    if(!clip){
        clip=messageClip610(view,radius,NO);
        clip.apertureOnly631=fitted;
        [s.clips setObject:clip forKey:view];
        forwardClips212++;
    }
    if(fitted)clip.returnAperture620=art;
    if(!fitted&&view.layer.maskedCorners!=WCDAllCorners216){
        clip.recordCorners216=@(view.layer.maskedCorners);
        view.layer.maskedCorners=WCDAllCorners216;
    }
    [wanted addObject:view];
    [clip apply];
}
static BOOL forwardPlayable212(UIView *view){
    return named(view,@"Video")||named(view,@"PlayIcon")||named(view,@"PlayButton")||
           [view.layer isKindOfClass:NSClassFromString(@"AVPlayerLayer")];
}
// The exported record's attachment host is 360pt wide, but the visible
// file, note or embedded record can be only 275pt. Rounding the host alone
// leaves both right corners square. Use the real content box and its skin.
static void forwardInner216(WCDForwardView212 *s,NSMutableSet *wanted,UIView *box,WCGMessagePlateKind608 kind){
    NSMutableArray<UIView *> *parts=[NSMutableArray arrayWithCapacity:12];
    NSUInteger budget=58;
    messageProbeViews608(box,5,&budget,parts);
    CGFloat width=CGRectGetWidth(box.bounds),height=CGRectGetHeight(box.bounds);
    for(UIView *v in parts){
        if([v isKindOfClass:UIControl.class]||messageTextNode608(v)||named(v,@"Play")||named(v,@"Progress"))continue;
        CGRect r=[v convertRect:v.bounds toView:box];
        if(!goodRect(r)||!CGRectContainsRect(CGRectInset(box.bounds,-10,-2),r))continue;
        BOOL image=messageImageView610(v);
        BOOL skin=image||v.class==UIView.class||named(v,@"ContentView")||settingsHasFill530(v);
        if(skin&&recordInner216(r.size.width,r.size.height,width,height)){
            forwardClip212(s,wanted,v,messageRadius610(kind,r.size));
        }else if(image&&On176(G_media_photo)&&r.size.width>=38&&r.size.height>=38&&
                 !named(v,@"Icon")&&!named(v,@"Badge")&&!named(v,@"Avatar")&&
                 CGRectContainsRect(CGRectInset(box.bounds,-1,-1),r)){
            forwardClip212(s,wanted,v,MIN(12,MIN(r.size.width,r.size.height)/4));
        }
    }
}
static WCGMessagePlateKind608 forwardKind216(UIView *box){
    if([NSStringFromClass(box.class) isEqualToString:@"AppNoteMessageCellView"])return WCGMessageRecord610;
    return messageRowKind608(box);
}
static void forwardAttachment212(WCDForwardView212 *s,NSMutableSet *wanted,UIView *box,WCGMessagePlateKind608 kind){
    if(!forwardMediaOn212(kind)||!goodRect(box.bounds)||box.hidden)return;
    if(kind!=WCGMessagePicture609&&kind!=WCGMessageVideo609&&kind!=WCGMessageSticker609){
        forwardClip212(s,wanted,box,messageRadius610(kind,box.bounds.size));
        forwardInner216(s,wanted,box,kind);
        return;
    }
    if(messageImageView610(box)){
        forwardClip212(s,wanted,box,messageThumbnailRadius212(kind,box.bounds.size));
        return;
    }
    NSMutableArray<UIView *> *parts=[NSMutableArray array];
    NSUInteger budget=40;
    messageProbeViews608(box,4,&budget,parts);
    UIView *image=messageMediaImage609(box,parts,kind,nil);
    // A record uses content-local coordinates. Chat thumbnails can instead
    // be aligned around an avatar. Only inspect this attachment's subtree.
    if(!image){
        CGFloat area=0;
        for(UIView *v in parts){
            CGSize size=v.bounds.size;
            if(!messageImageView610(v)||!forwardPreviewSize212(size.width,size.height,box.bounds.size.width,box.bounds.size.height))continue;
            if(size.width*size.height>area){image=v;area=size.width*size.height;}
        }
    }
    if(!image)image=box;
    CGFloat radius=messageThumbnailRadius212(kind,image.bounds.size);
    if(image==box||contactCardSameFrame566([image convertRect:image.bounds toView:box],box.bounds))
        forwardClip212(s,wanted,box,radius);
    if(image!=box)for(UIView *v in messageMediaClipViews610(box,image,parts))forwardClip212(s,wanted,v,radius);
}
static UIView *forwardNode212(UITableViewCell *cell){
    if(cell.hidden||cell.bounds.size.height<1)return nil;
    Class base=NSClassFromString(@"MsgRecordBaseNodeView");
    for(UIView *view in cell.contentView.subviews){
        if(view.hidden||view.alpha<.02)continue;
        if([view isKindOfClass:base]||[NSStringFromClass(view.class) isEqualToString:@"FavRecordTextNodeView"])return view;
        NSString *type=NSStringFromClass(view.class);
        if(([type hasPrefix:@"FavRecord"]||[type hasPrefix:@"MsgRecord"])&&[type hasSuffix:@"NodeView"])return view;
    }
    return nil;
}
static void forwardMedia212(WCDForwardView212 *s,NSMutableSet *wanted,UIView *node){
    if([NSStringFromClass(node.class) isEqualToString:@"FavRecordTextNodeView"])return;
    for(UIView *box in node.subviews){
        if([box isKindOfClass:UILabel.class]||box.hidden||named(box,@"HeadImage"))continue;
        WCGMessagePlateKind608 role=forwardKind216(box);
        if(role){forwardAttachment212(s,wanted,box,role);continue;}
        // The record wrapper begins below the sender/time pair. Avatars,
        // inline rich-text glyphs and download buttons are not attachments.
        if(box.class!=UIView.class||box.frame.origin.y<20||box.bounds.size.height<28)continue;
        BOOL video=NO;
        for(UIView *item in box.subviews)if(forwardPlayable212(item)){video=YES;break;}
        for(UIView *item in box.subviews){
            WCGMessagePlateKind608 kind=forwardKind216(item);
            if(!kind&&messageImageView610(item)&&forwardPreviewSize212(item.bounds.size.width,item.bounds.size.height,
               box.bounds.size.width,box.bounds.size.height))kind=video?WCGMessageVideo609:WCGMessagePicture609;
            if(kind)forwardAttachment212(s,wanted,item,kind);
        }
    }
}

static NSIndexPath *forwardPath212(NSIndexPath *path,NSInteger row){
    return [NSIndexPath indexPathForRow:row inSection:path.section];
}
static CGRect forwardFrame212(UITableView *table,NSIndexPath *key,WCDForwardView212 *s){
    NSInteger first=key.row,end=first,count=[table numberOfRowsInSection:key.section];
    for(NSInteger i=first+1;i<MIN(first+WCDRecordLimit212,count);i++){
        NSNumber *start=s.starts[forwardPath212(key,i)];
        if(!start||start.integerValue!=first)break;
        end=i;
    }
    CGRect frame=CGRectUnion([table rectForRowAtIndexPath:key],[table rectForRowAtIndexPath:forwardPath212(key,end)]);
    if(!goodRect(frame)||frame.size.height<32)return CGRectNull;
    // Overscan tall text runs. Keep both artificial ends off screen.
    CGFloat height=table.bounds.size.height;
    if(frame.size.height>height*2)frame=CGRectIntersection(frame,CGRectInset(table.bounds,0,-height*.5));
    if(!goodRect(frame))return CGRectNull;
    return CGRectInset(frame,8,4);
}
// A full-width decoration behind the content may contain the native press
// feedback. Clear only the resting fill/image, never hide the parent or child.
static UIImageView *recordResting216(UITableViewCell *cell){
    for(UIView *v in cell.subviews){
        if(v==cell.contentView)break;
        if(v.class!=UIImageView.class||v==cell.selectedBackgroundView||v.isAccessibilityElement||
           v.gestureRecognizers.count||!contactCardSameFrame566(v.frame,cell.bounds))continue;
        if(v.subviews.count>1)continue;
        UIView *hover=v.subviews.firstObject;
        if(hover&&(![NSStringFromClass(hover.class) isEqualToString:@"WCHoverBackgroundView"]||
                   !contactCardSameFrame566(hover.frame,v.bounds)))continue;
        return (UIImageView *)v;
    }
    return nil;
}
// Short transcripts add a screen-sized filler below the 49pt end marker.
// It belongs to the table footer, not to the last message or the root view.
static UIView *recordTail216(UITableView *table){
    UIView *footer=table.tableFooterView;
    if(footer&&footer.superview!=table)footer=nil;
    for(UIView *host in footer?@[footer]:table.subviews){
        if(host.class!=UIView.class||host.hidden||host.bounds.size.height<24||host.bounds.size.height>80||
           fabs(host.bounds.size.width-table.bounds.size.width)>1||host.subviews.count>5)continue;
        for(UIView *v in host.subviews){
            if(v.class!=UIView.class||v.subviews.count||v.gestureRecognizers.count||v.isAccessibilityElement||
               v.layer.contents||v.hidden||!recordTailMatches216(v.frame.origin.x,v.frame.origin.y,v.bounds.size.width,
               v.bounds.size.height,host.bounds.size.width,host.bounds.size.height,table.bounds.size.height))continue;
            return v;
        }
    }
    return nil;
}
static void forwardCards212(UIViewController *page,WCDForwardView212 *s,UITableView *table,
                            NSArray<NSIndexPath *> *paths,WCGRowBatch655 rows,UIView *__strong *nodes,NSUInteger signature){
    WCGSettingsCards530 *old=objc_getAssociatedObject(page,&ForwardCardsKey212);
    if(old.table&&old.table!=table){contactCardsClear531(page,&ForwardCardsKey212,&forwardRestores212);old=nil;}
    UIView *back=objc_getAssociatedObject(table,&ProfileBackdropKey532);
    if(back&&back!=old.profileBackdrop){
        if(old)contactCardsClear531(page,&ForwardCardsKey212,&forwardRestores212);
        for(UIView *v in s.backgrounds.keyEnumerator.allObjects)forwardRestoreBackground212(s,v);
        return;
    }
    if(old.profileBackdrop.superview==table.superview){
        if(old.profileBackdrop.hidden)old.profileBackdrop.hidden=NO;
        profileBackdropAlign532(old.profileBackdrop,table);
    }
    BOOL picker=[table isKindOfClass:NSClassFromString(@"SessionSelectPageSheetTableView")];
    UIView *tail=picker?nil:recordTail216(table);
    UIImageView *__strong resting[WCGRowLimit655]={nil};
    if(!picker){
        signature=signature*31+(NSUInteger)(__bridge const void *)tail;
        for(NSUInteger i=0;i<paths.count;i++)if(nodes[i]){
            UIImageView *v=recordResting216(rows[i]);
            resting[i]=v;
            signature=signature*31+(NSUInteger)(__bridge const void *)v;
            // A native repaint of an originally clear background is also significant.
            if(v.image||settingsHasFill530(v))signature=signature*31+1;
        }
    }
    BOOL valid=old.surfaces.count&&old.groupLayoutSignature==signature&&old.flatMaterial592==flatListMaterials592()&&
        profileBackdropBehind532(old.profileBackdrop,table)&&!profileCardsHaveRepaint535(old)&&!settingsHasFill530(table);
    if(valid){
        for(UIImageView *view in s.backgrounds.keyEnumerator.allObjects)if(view.image){
            [s.backgrounds setObject:view.image forKey:view];view.image=nil;
        }
        return;
    }
    NSMutableDictionary *groups=[NSMutableDictionary dictionary];
    NSMutableDictionary *images=[NSMutableDictionary dictionary];
    BOOL tall=NO;
    for(NSUInteger i=0;i<paths.count;i++){
        UIView *node=nodes[i];
        UITableViewCell *cell=rows[i];
        if(!node||cell.superview!=table||cell.alpha<.95)continue;
        NSIndexPath *path=paths[i],*key=path,*last=path;
        BOOL recent=picker&&[s.recent isEqual:path];
        if(picker&&!recent){
            NSUInteger first=s.recent&&s.recent.section==path.section?s.recent.row+1:0;
            NSRange span=ftsBucket198(path.row,[table numberOfRowsInSection:path.section],first);
            if(!span.length)continue;
            key=forwardPath212(path,span.location);
            last=forwardPath212(path,NSMaxRange(span)-1);
        }else if(!picker)key=forwardPath212(path,s.starts[path].integerValue);
        WCGSettingsGroup530 *group=groups[key];
        if(!group){
            CGRect frame;
            if(picker){
                frame=CGRectUnion([table rectForRowAtIndexPath:key],[table rectForRowAtIndexPath:last]);
                if(recent){frame.origin.y-=9;frame.size.height+=6;}
                else frame=CGRectInset(frame,0,3);
                frame=CGRectInset(frame,16,0);
            }else frame=forwardFrame212(table,key,s);
            if(!goodRect(frame))continue;
            if(!picker&&frame.size.height>=table.bounds.size.height*1.45)tall=YES;
            group=groupRoomCard545(key,frame,MIN(20,frame.size.height/2),@[]);
            if(!group)continue;
            groups[key]=group;
        }
        [group.plates addObjectsFromArray:@[cell,cell.contentView,node]];
        if(picker)continue;
        UIImageView *v=resting[i];
        if(v){
            [group.plates addObject:v];
            if(v.image||[s.backgrounds objectForKey:v]){
                if(!images[key])images[key]=[NSMutableArray array];
                [images[key] addObject:v];
            }
        }
        if(tail)[group.plates addObject:tail];
    }
    if(!groups.count){
        contactCardsClear531(page,&ForwardCardsKey212,&forwardRestores212);
        for(UIView *v in s.backgrounds.keyEnumerator.allObjects)forwardRestoreBackground212(s,v);
        return;
    }
    WCGSettingsCards530 *cards=contactCardsState531(page,&ForwardCardsKey212,table,&forwardRestores212);
    if(!cards.groupIdleGlass)cards.groupIdleGlass=[NSMutableDictionary dictionary];
    if(!cards.roomSpareGlass)cards.roomSpareGlass=[NSMutableArray arrayWithCapacity:2];
    WCGGroupBackdrop546 *host=(id)profileBackdropMount532(cards,table);
    if(host.canvas&&profileBackdropBehind532(host,table))
        contactCardsApply531(cards,groups.allValues,host.canvas,nil,nil,&forwardMounts212,&forwardRestores212);
    if(!cards.surfaces.count||!host.canvas||!profileBackdropBehind532(host,table)){
        contactCardsClear531(page,&ForwardCardsKey212,&forwardRestores212);
        for(UIView *v in s.backgrounds.keyEnumerator.allObjects)forwardRestoreBackground212(s,v);
        return;
    }
    contactDetailsTableFill539(cards,table,host);
    NSMutableSet *paint=[NSMutableSet set];
    for(NSIndexPath *key in images)if(cards.surfaces[key])for(UIImageView *v in images[key]){
        [paint addObject:v];
        if(v.image){[s.backgrounds setObject:v.image forKey:v];v.image=nil;}
    }
    for(UIView *v in s.backgrounds.keyEnumerator.allObjects)if(![paint containsObject:v])forwardRestoreBackground212(s,v);
    cards.groupLayoutSignature=tall||cards.surfaces.count!=groups.count?0:signature;
}

// SessionSelectController presents its own sheet bar and its own search
// panel. Keep both native side capsules, the field and the action targets.
static void forwardPanels212(WCDForwardView212 *s,UITableView *table,BOOL enabled){
    NSMutableSet *kept=[NSMutableSet set];
    if(enabled){
        UIView *root=table.superview.superview;
        UIView *nav=remarkChild538(root.superview,@"MMPageSheetNavigationBar");
        UIView *title=remarkChild538(nav,@"UILabel");
        if(title176()&&title&&title.bounds.size.width<nav.bounds.size.width*.54){
            CGFloat width=MAX(80,title.bounds.size.width+28);
            CGRect frame=CGRectMake(title.center.x-width/2,title.center.y-18,width,36);
            settingsPanelSync592(title,nav,frame,@[],s.panels,kept);
        }
        for(UIView *v in root.subviews){
            if(v.hidden||v.class!=UIView.class)continue;
            UIView *panel=remarkChild538(v,@"SessionSelectPageSheetSearchPanelView");
            if(!panel||!remarkChild538(panel,@"SearchPanelTextField")||panel.bounds.size.height>60)continue;
            BOOL fresh=![s.panels objectForKey:panel];
            settingsPanelSync592(panel,v,panel.frame,@[panel],s.panels,kept);
            if(fresh&&[kept containsObject:panel])forwardSearches212++;
            break;
        }
        s.header324=recentHeader324(table,s.header324);
        recentMount324(s.header324,s.panels,kept);
    }else s.header324=nil;
    for(UIView *v in s.panels.keyEnumerator.allObjects)if(![kept containsObject:v]){
        [[s.panels objectForKey:v] clear];
        [s.panels removeObjectForKey:v];
    }
}
static void forwardClear212(id owner){
    WCDForwardView212 *s=objc_getAssociatedObject(owner,&ForwardViewKey212);
    if(!s)return;
    if([owner isKindOfClass:UIViewController.class]){
        contactCardsClear531(owner,&ForwardCardsKey212,&forwardRestores212);
        if(forwardPage212(owner))settingsTitleClear529(owner);
    }
    forwardFinish212(s,nil,nil);
    forwardNoteClear212(s);
    [s.recentFade clear];
    forwardPanels212(s,nil,NO);
    // The weak registry also lets the master switch restore a still-visible sheet.
    if(On176(G_master))[forwardOwners212 removeObject:owner];
    objc_setAssociatedObject(owner,&ForwardViewKey212,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
}
// The recent strip scrolls inside a stationary title + viewport container.
// Resolve the real mounted card even when forwardCards212 reused its layout.
static void forwardFade285(UIViewController *page,WCDForwardView212 *s,UIView *recent){
    WCGSettingsCards530 *cards=objc_getAssociatedObject(page,&ForwardCardsKey212);
    UIView *surface=recent&&s.recent?cards.surfaces[s.recent]:nil;
    if(!surface.superview||surface.hidden||!recent.window||surface.window!=recent.window||
       cards.table!=s.table||!isWithin(recent,s.table)){[s.recentFade clear];return;}
    UIView *strip=remarkChild538(recent,@"MMActionSheetScrollView");
    if(![strip isKindOfClass:UIScrollView.class]||strip.superview!=recent||!goodRect(strip.bounds)){
        [s.recentFade clear];return;
    }
    CGRect viewport=[strip convertRect:strip.bounds toView:recent];
    CGRect card=[surface convertRect:surface.bounds toView:recent];
    UIEdgeInsets insets=((UIScrollView *)strip).adjustedContentInset;
    CGFloat ramp=0;
    CGRect band=recentBand285(viewport,card,MIN(insets.left,insets.right),&ramp);
    if(!goodRect(band)){[s.recentFade clear];return;}
    if(!s.recentFade)s.recentFade=[WCDCardFade285 new];
    [s.recentFade apply:recent band:band ramp:ramp recent:YES];
}
static void forwardList212(UIViewController *page,UITableView *table,BOOL picker){
    if(!NSThread.isMainThread||!table.window||table.hidden||!isWithin(table,page.viewIfLoaded)||
       page.isMovingFromParentViewController||page.isBeingDismissed||
       UIApplication.sharedApplication.applicationState==UIApplicationStateBackground)return;
    WCDForwardView212 *s=forwardState212(page);
    if(s.busy)return;
    s.busy=YES;
    [CATransaction begin];[CATransaction setDisableActions:YES];
    @try{
        if(!On176(G_master)){forwardClear212(page);return;}
        BOOL cards=listCardsAllowed592()&&On176(picker?G_contacts_picker:G_bubble_record);
        if(picker)forwardPanels212(s,table,cards);
        if(!cards)contactCardsClear531(page,&ForwardCardsKey212,&forwardRestores212);
        if(picker&&!cards){[s.recentFade clear];return;}
        NSArray<NSIndexPath *> *paths=table.indexPathsForVisibleRows;
        if(!paths.count&&page.transitionCoordinator)return;
        if(!paths.count||paths.count>WCGRowLimit655){
            contactCardsClear531(page,&ForwardCardsKey212,&forwardRestores212);
            [s.recentFade clear];
            forwardFinish212(s,nil,nil);
            return;
        }
        if(s.table!=table||s.source!=table.dataSource||s.sections!=table.numberOfSections){
            s.table=table;s.source=table.dataSource;s.sections=table.numberOfSections;
            s.starts=[NSMutableDictionary dictionary];s.recent=nil;
        }
        for(NSUInteger i=1;i<paths.count;i++)if([paths[i-1] compare:paths[i]]==NSOrderedDescending){
            paths=[paths sortedArrayUsingSelector:@selector(compare:)];break;
        }
        UIView *visibleRecent=nil;
        WCGRowBatch655 rows={nil};
        UIView *__strong nodes[WCGRowLimit655]={nil};
        NSUInteger signature=addressBookSignature558(table,paths,rows)*31+revision176;
        NSMutableSet *wanted=[NSMutableSet set];
        for(NSUInteger i=0;i<paths.count;i++){
            UITableViewCell *cell=rows[i];
            if(!cell||cell.hidden)continue;
            NSIndexPath *path=paths[i];
            if(picker){
                if(![cell isKindOfClass:NSClassFromString(@"SessionSelectListCell")])continue;
                UIView *recent=remarkChild538(cell.contentView,@"RecentForwardScrollView");
                if(recent){s.recent=path;visibleRecent=recent;}
                else if([s.recent isEqual:path])s.recent=nil;
                nodes[i]=recent?:contactGroupedRowPlate594(cell,YES,40,NO);
            }else{
                UIView *node=forwardNode212(cell);
                if(!node){[s.starts removeObjectForKey:path];continue;}
                nodes[i]=node;
                // The native hidden-avatar flag marks a continuation. Do not
                // use remarkChild538 here: it deliberately skips hidden views.
                UIView *head=nil;
                for(UIView *v in node.subviews)if([v isKindOfClass:NSClassFromString(@"MMHeadImageView")]){head=v;break;}
                NSNumber *prev=path.row?s.starts[forwardPath212(path,path.row-1)]:nil;
                NSInteger start=forwardStart212(path.row,head&&head.hidden,prev?prev.integerValue:-1);
                if(!s.starts[path]||[s.starts[path] integerValue]!=start)s.starts[path]=@(start);
                signature=signature*31+(NSUInteger)start;
                forwardMedia212(s,wanted,node);
            }
            signature=signature*31+(NSUInteger)(__bridge const void *)nodes[i];
        }
        for(UIView *v in s.clips.keyEnumerator.allObjects)if(![wanted containsObject:v]){
            [[s.clips objectForKey:v] restore];[s.clips removeObjectForKey:v];
        }
        if(cards)forwardCards212(page,s,table,paths,rows,nodes,signature?:1);
        else forwardFinish212(s,wanted,nil);
        if(picker)forwardFade285(page,s,visibleRecent);
    }@catch(__unused NSException *error){
        forwardSkips212++;
        forwardClear212(page);
    }@finally{[CATransaction commit];s.busy=NO;}
}
static void forwardRecord212(UIViewController *page,UITableView *table){
    if(!forwardPage212(page)||table.class!=NSClassFromString(@"MMTableView")||
       table.superview!=page.viewIfLoaded)return;
    forwardList212(page,table,NO);
}

static void forwardNote212(WCDForwardView212 *s,UIView *sheet,BOOL enabled){
    NSUInteger budget=72;
    UIView *input=enabled?addressBookFind558(sheet,@"MMGrowTextView",5,&budget):nil;
    UIView *text=remarkChild538(input,@"MMTextView");
    UIView *image=remarkChild538(input,@"UIImageView");
    if(!input||!text||input.hidden||!goodRect(input.bounds)||input.bounds.size.width<120||
       input.bounds.size.height<30||!image||image.isAccessibilityElement||image.gestureRecognizers.count||
       !contactCardSameFrame566(image.frame,input.bounds)){
        forwardNoteClear212(s);
        return;
    }
    BOOL flat=flatListMaterials592();
    if(s.note&&(s.noteImage!=image||s.note.superview!=input||s.flat!=flat))forwardNoteClear212(s);
    if(!s.note){
        if(!groupRoomNoExistingGlass545(input,input,30))return;
        UIView *glass=listCardSurface592(input.bounds,MIN(22,input.bounds.size.height/2),flat);
        if(!glass)return;
        glass.userInteractionEnabled=NO;
        glass.accessibilityElementsHidden=YES;
        glass.autoresizingMask=UIViewAutoresizingFlexibleWidth|UIViewAutoresizingFlexibleHeight;
        [input insertSubview:glass belowSubview:image];
        s.note=glass;s.flat=flat;s.noteImage=image;s.opacity=image.layer.opacity;
        forwardNotes212++;
    }
    if(!CGRectEqualToRect(s.note.frame,input.bounds))s.note.frame=input.bounds;
    if(image.layer.opacity!=0)image.layer.opacity=0;
}
static void forwardSheet212(UIView *sheet){
    if(!sheet||!NSThread.isMainThread)return;
    if(!sheet.window){forwardClear212(sheet);return;}
    if(!On176(G_master)){
        forwardClear212(sheet);
        if(!forwardOwners212)forwardOwners212=[NSHashTable weakObjectsHashTable];
        [forwardOwners212 addObject:sheet];
        return;
    }
    WCDForwardView212 *s=forwardState212(sheet);
    if(s.busy)return;
    s.busy=YES;
    [CATransaction begin];[CATransaction setDisableActions:YES];
    @try{
        forwardNote212(s,sheet,On176(G_contacts_picker)&&listCardsAllowed592());
        NSUInteger budget=90;
        UIView *container=addressBookFind558(sheet,@"SharePreConfirmContentContainerView",8,&budget);
        NSMutableSet *wanted=[NSMutableSet set];
        if(container&&goodRect(container.bounds)){
            BOOL video=NO;
            for(UIView *v in container.subviews){
                if(forwardPlayable212(v)||messageRowKind608(v)==WCGMessageVideo609)video=YES;
                for(UIView *child in v.subviews)if(forwardPlayable212(child))video=YES;
            }
            for(UIView *v in container.subviews){
                WCGMessagePlateKind608 kind=messageRowKind608(v);
                if(kind){forwardAttachment212(s,wanted,v,kind);continue;}
                if(v.hidden||[v isKindOfClass:UIControl.class])continue;
                NSArray *images=messageImageView610(v)?@[v]:v.subviews;
                for(UIView *image in images){
                    if(!messageImageView610(image)||image.hidden)continue;
                    CGSize size=image.bounds.size;
                    if(!forwardPreviewSize212(size.width,size.height,container.bounds.size.width,container.bounds.size.height))continue;
                    forwardAttachment212(s,wanted,image,video?WCGMessageVideo609:WCGMessagePicture609);
                }
            }
        }
        forwardFinish212(s,wanted,nil);
    }@catch(__unused NSException *error){
        forwardSkips212++;forwardClear212(sheet);
    }@finally{[CATransaction commit];s.busy=NO;}
}
static void forwardPageSync212(UIViewController *page){
    UIView *root=page.viewIfLoaded;
    if(!root.window)return;
    if(forwardPage212(page)){
        UINavigationBar *bar=page.navigationController.navigationBar;
        if(bar.topItem==page.navigationItem&&page.navigationController.topViewController==page&&
           bar.window==root.window&&!visualHoldForBar(bar)){
            settingsTitleSync529(page,bar,globalGlassEnabled544());
            if(!visualBarLayout518&&!visualFinishing)globalGlassObserve544(bar,page.navigationController);
        }
        UIView *table=remarkChild538(root,@"MMTableView");
        if([table isKindOfClass:UITableView.class])forwardRecord212(page,(UITableView *)table);
    }else if([page isKindOfClass:NSClassFromString(@"SessionSelectController")]){
        UIView *host=[root isKindOfClass:NSClassFromString(@"SessionSelectView")]?root:remarkChild538(root,@"SessionSelectView");
        UIView *table=remarkChild538(host,@"SessionSelectPageSheetTableView");
        if([table isKindOfClass:UITableView.class])forwardList212(page,(UITableView *)table,YES);
    }
}
static void forwardRefresh212(void){
    if(!NSThread.isMainThread)return;
    for(id owner in forwardOwners212.allObjects){
        if(!On176(G_master)){forwardClear212(owner);continue;}
        if([owner isKindOfClass:UIViewController.class])forwardPageSync212(owner);
        else forwardSheet212(owner);
    }
}
static void forwardReport212(NSMutableString *out){
    NSUInteger record=0,picker=0,panels=0,notes=0,clips=0;
    NSUInteger following=0,reply=0;
    for(UIView *bar in replyBars324.allObjects){
        UIView *glass=objc_getAssociatedObject(bar,&ReplyGlass324);
        if(glass.window&&glass.superview.superview==bar)reply++;
    }
    NSUInteger clearRows=0,covered=0,tails=0,inner=0;
    for(id owner in forwardOwners212.allObjects){
        WCDForwardView212 *s=objc_getAssociatedObject(owner,&ForwardViewKey212);
        WCGSettingsCards530 *state=objc_getAssociatedObject(owner,&ForwardCardsKey212);
        if(!s.table.window&&!s.note.window&&![owner isKindOfClass:UIView.class])continue;
        if([owner isKindOfClass:UIViewController.class]&&forwardPage212(owner)){
            record+=state.surfaces.count;
            for(UITableViewCell *cell in s.table.visibleCells){
                if(!forwardNode212(cell))continue;
                UIImageView *v=recordResting216(cell);
                if(!v)continue;
                if(v.image||settingsHasFill530(v))covered++;else clearRows++;
            }
            UIView *tail=recordTail216(s.table);
            if(tail&&!settingsHasFill530(tail))tails++;
            for(UIView *v in s.clips.keyEnumerator)
                if(v.bounds.size.width+12<v.superview.bounds.size.width)inner++;
        }
        else picker+=state.surfaces.count;
        UIView *header=s.header324;
        UIView *glass=header?[s.panels objectForKey:header].surface:nil;
        if(header.window&&glass.superview==header&&CGRectEqualToRect(glass.frame,header.bounds))following++;
        panels+=s.panels.count;notes+=s.note.window!=nil;clips+=s.clips.count;
    }
    [out appendFormat:@"sheet324 following=%lu mounts=%lu attached=%lu reply=%lu built=%lu restored=%lu\n",
        (unsigned long)following,(unsigned long)forwardMounts324,(unsigned long)forwardMoves324,
        (unsigned long)reply,(unsigned long)replyMounts324,(unsigned long)replyRestores324];
    [out appendFormat:@"record216 clearRows=%lu opaqueRows=%lu clearTails=%lu innerClips=%lu\n",
        (unsigned long)clearRows,(unsigned long)covered,(unsigned long)tails,(unsigned long)inner];
    [out appendFormat:@"forward212 record=%lu picker=%lu panels=%lu notes=%lu clips=%lu mounts=%lu restores=%lu clipMounts=%lu searches=%lu noteMounts=%lu fallbacks=%lu\n",
        (unsigned long)record,(unsigned long)picker,(unsigned long)panels,(unsigned long)notes,(unsigned long)clips,
        (unsigned long)forwardMounts212,(unsigned long)forwardRestores212,(unsigned long)forwardClips212,
        (unsigned long)forwardSearches212,(unsigned long)forwardNotes212,(unsigned long)forwardSkips212];
}
static void (*forwardRecordLayoutOriginal212)(UIViewController *,SEL),(*forwardPickerLayoutOriginal212)(UIViewController *,SEL);
static void (*forwardRecordGoneOriginal212)(UIViewController *,SEL,BOOL),(*forwardPickerGoneOriginal212)(UIViewController *,SEL,BOOL);
static void (*forwardSheetLayoutOriginal212)(UIView *,SEL),(*forwardSheetWindowOriginal212)(UIView *,SEL);
static void (*forwardPickerTableOriginal212)(UITableView *,SEL),(*forwardPreviewLayoutOriginal212)(UIView *,SEL);
static void forwardRecordLayout212(UIViewController *page,SEL cmd){
    forwardRecordLayoutOriginal212(page,cmd);forwardPageSync212(page);
}
static void forwardPickerLayout212(UIViewController *page,SEL cmd){
    forwardPickerLayoutOriginal212(page,cmd);forwardPageSync212(page);
}
static void forwardGone212(UIViewController *page){
    UINavigationController *nav=page.navigationController;
    if(page.isBeingDismissed||page.isMovingFromParentViewController||nav.isBeingDismissed||
       (nav&&![nav.viewControllers containsObject:page])||(!nav&&!page.presentedViewController&&!page.viewIfLoaded.window))
        forwardClear212(page);
}
static void forwardRecordGone212(UIViewController *page,SEL cmd,BOOL animated){
    forwardRecordGoneOriginal212(page,cmd,animated);forwardGone212(page);
}
static void forwardPickerGone212(UIViewController *page,SEL cmd,BOOL animated){
    forwardPickerGoneOriginal212(page,cmd,animated);forwardGone212(page);
}
static void forwardPickerTable212(UITableView *table,SEL cmd){
    forwardPickerTableOriginal212(table,cmd);
    UIResponder *owner=table.nextResponder;
    for(unsigned i=0;i<5&&[owner isKindOfClass:UIView.class];i++)owner=owner.nextResponder;
    if([owner isKindOfClass:NSClassFromString(@"SessionSelectController")]&&
       [table.superview isKindOfClass:NSClassFromString(@"SessionSelectView")])
        forwardList212((UIViewController *)owner,table,YES);
}
static void forwardSheetLayout212(UIView *sheet,SEL cmd){
    forwardSheetLayoutOriginal212(sheet,cmd);forwardSheet212(sheet);
}
static void forwardSheetWindow212(UIView *sheet,SEL cmd){
    forwardSheetWindowOriginal212(sheet,cmd);forwardSheet212(sheet);
}
static void forwardPreviewLayout212(UIView *preview,SEL cmd){
    forwardPreviewLayoutOriginal212(preview,cmd);
    UIView *view=preview.superview;
    for(unsigned i=0;view&&i<9;i++,view=view.superview)
        if([view isKindOfClass:NSClassFromString(@"SharePreConfirmSheetView")]){forwardSheet212(view);break;}
}
static void forwardInstall212(void){
    Class record=NSClassFromString(@"MsgRecordDetailViewController"),picker=NSClassFromString(@"SessionSelectController");
    Class table=NSClassFromString(@"SessionSelectPageSheetTableView"),sheet=NSClassFromString(@"SharePreConfirmSheetView");
    Class preview=NSClassFromString(@"SharePreConfirmContentContainerView");
    if([record isSubclassOfClass:UIViewController.class]){
        install(record,@selector(viewDidLayoutSubviews),(IMP)forwardRecordLayout212,(IMP *)&forwardRecordLayoutOriginal212);
        badgeInstallLife(record,@selector(viewDidDisappear:),(IMP)forwardRecordGone212,(IMP *)&forwardRecordGoneOriginal212);
    }
    if([picker isSubclassOfClass:UIViewController.class]){
        install(picker,@selector(viewDidLayoutSubviews),(IMP)forwardPickerLayout212,(IMP *)&forwardPickerLayoutOriginal212);
        badgeInstallLife(picker,@selector(viewDidDisappear:),(IMP)forwardPickerGone212,(IMP *)&forwardPickerGoneOriginal212);
    }
    if([table isSubclassOfClass:UITableView.class])
        install(table,@selector(layoutSubviews),(IMP)forwardPickerTable212,(IMP *)&forwardPickerTableOriginal212);
    if([sheet isSubclassOfClass:UIView.class]){
        install(sheet,@selector(layoutSubviews),(IMP)forwardSheetLayout212,(IMP *)&forwardSheetLayoutOriginal212);
        install(sheet,@selector(didMoveToWindow),(IMP)forwardSheetWindow212,(IMP *)&forwardSheetWindowOriginal212);
    }
    if([preview isSubclassOfClass:UIView.class])
        install(preview,@selector(layoutSubviews),(IMP)forwardPreviewLayout212,(IMP *)&forwardPreviewLayoutOriginal212);
}
