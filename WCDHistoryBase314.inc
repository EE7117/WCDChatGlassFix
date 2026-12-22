// The results scroll view is a sibling of the search header. Its own opaque
// backing views can be created or repainted long after the field is mounted.
// A sticky media date strip uses a stretched image rather than a background
// colour. Keep its label, its scroll behaviour and its opaque occlusion.
@interface WCDDatePlate323 : NSObject
@property(nonatomic,weak) UIView *host;
@property(nonatomic,strong) UIColor *original,*applied;
@property(nonatomic,strong) NSMutableArray<UIView *> *images;
@property(nonatomic) BOOL seen;
- (void)restore323;
@end
@implementation WCDDatePlate323
- (void)restore323 {
    if(!_images.count)return;
    restoreSources(_images);
    [_images removeAllObjects];
    UIView *host=_host;
    if([host.backgroundColor isEqual:_applied])host.backgroundColor=_original;
    baseRestored323++;
}
- (void)dealloc { [self restore323]; }
@end
@interface WCDHistoryBase314 : NSObject
@property(nonatomic,weak) UISearchBar *bar;
@property(nonatomic,weak) UIView *root,*body;
@property(nonatomic,strong) NSMapTable<UIView *,NSArray<UIColor *> *> *saved;
@property(nonatomic,strong) UIColor *base;
@property(nonatomic,strong) NSMutableArray<WCDDatePlate323 *> *dates;
@property(nonatomic) BOOL busy;
@end
@implementation WCDHistoryBase314 @end
static char HistoryBaseKey314;
static NSMapTable<UIView *,WCDHistoryBase314 *> *historyBodies314;
static NSUInteger historyWrites314,historyRows314,historyHeaders314,historyEmpty314,historyRestored314;

static void historyBaseClear314(UISearchBar *bar){
    WCDHistoryBase314 *s=objc_getAssociatedObject(bar,&HistoryBaseKey314);
    if(!s)return;
    objc_setAssociatedObject(bar,&HistoryBaseKey314,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    if(s.body&&[historyBodies314 objectForKey:s.body]==s)[historyBodies314 removeObjectForKey:s.body];
    [UIView performWithoutAnimation:^{
        for(WCDDatePlate323 *date in s.dates)[date restore323];
        [s.dates removeAllObjects];
        for(UIView *v in s.saved.keyEnumerator.allObjects){
            NSArray *pair=[s.saved objectForKey:v];
            if(pair.count==2&&[v.backgroundColor isEqual:pair[1]]){
                v.backgroundColor=pair[0];historyRestored314++;
            }
        }
    }];
}
// Resolve once in the page's appearance, including its UI level. Resolving
// the dynamic grouped colour independently inside a raised header can differ.
static BOOL historyPaint314(WCDHistoryBase314 *s,UIView *v){
    if(!v||v.hidden||v.layer.contents||v.layer.mask||v.tag==CardTag||
       [v isKindOfClass:UIControl.class]||[v isKindOfClass:UIImageView.class]||
       [v isKindOfClass:UIVisualEffectView.class])return NO;
    UIColor *current=v.backgroundColor;
    if(!current||[current isEqual:s.base])return NO;
    CGFloat r,g,b,a;
    UIColor *resolved=[current resolvedColorWithTraitCollection:v.traitCollection];
    if(![resolved getRed:&r green:&g blue:&b alpha:&a]||a<.99||MAX(r,MAX(g,b))-MIN(r,MIN(g,b))>.09)return NO;
    NSArray *pair=[s.saved objectForKey:v];
    // Preserve the first native colour across a theme change, but respect a
    // newer application-supplied paint on reuse. Never retain the view.
    UIColor *before=(pair&&[current isEqual:pair[1]])?pair[0]:current;
    [s.saved setObject:@[before,s.base] forKey:v];
    [UIView performWithoutAnimation:^{v.backgroundColor=s.base;}];
    historyWrites314++;return YES;
}
static BOOL historyPanel314(UIView *v,UIView *parent,CGFloat minHeight){
    return v.class==UIView.class&&!v.hidden&&v.alpha>.98&&
        fabs(v.frame.size.width-parent.bounds.size.width)<1.5&&
        v.frame.size.height>=minHeight&&fabs(v.frame.origin.x)<1.5;
}
static void historyRow314(WCDHistoryBase314 *s,UITableViewCell *cell,BOOL grid){
    if(cell.selected||cell.highlighted||cell.hidden)return;
    UIView *content=cell.contentView;
    if(grid&&!remarkChild538(content,@"IntelligenGridImageView"))return;
    BOOL wrote=historyPaint314(s,cell);
    CGFloat h=MAX(12,cell.bounds.size.height-1);
    // The media grid has a full-cell plate behind contentView. The hover
    // effect inside it is separate and must keep its own colour and alpha.
    for(UIView *plate in cell.subviews){
        if(plate==content||plate==cell.selectedBackgroundView||!historyPanel314(plate,cell,h))continue;
        if(plate.subviews.count&&!remarkChild538(plate,@"WCHoverBackgroundView"))continue;
        wrote|=historyPaint314(s,plate);
    }
    wrote|=historyPaint314(s,content);
    if(!grid){
        for(UIView *wrapper in content.subviews){
            if(!historyPanel314(wrapper,content,h))continue;
            wrote|=historyPaint314(s,wrapper);
            for(UIView *plate in wrapper.subviews)
                if(historyPanel314(plate,wrapper,h)&&!plate.subviews.count&&!plate.gestureRecognizers.count)
                    wrote|=historyPaint314(s,plate);
        }
    }
    if(wrote)historyRows314++;
}
static void historyDate323(WCDHistoryBase314 *s,UIView *item){
    if(item.bounds.size.height>56||item.subviews.count!=2||item.layer.mask||item.layer.contents||
       item.gestureRecognizers.count||item.tag==CardTag)return;
    UIView *image=item.subviews.firstObject,*caption=item.subviews.lastObject;
    if(image.class!=UIImageView.class||image.hidden||image.userInteractionEnabled||image.isAccessibilityElement||
       image.subviews.count||image.gestureRecognizers.count||image.layer.mask||
       !([caption isKindOfClass:UILabel.class]||caption.class==NSClassFromString(@"MMUILabel"))||
       caption.hidden||CGRectGetMinX(caption.frame)<4||CGRectGetMaxX(caption.frame)>item.bounds.size.width-4||
       fabs(image.frame.origin.x)>.75||fabs(image.frame.origin.y)>.75||
       fabs(image.frame.size.width-item.bounds.size.width)>.75||
       fabs(image.frame.size.height-item.bounds.size.height)>.75)return;
    WCDDatePlate323 *date=nil;
    for(WCDDatePlate323 *entry in s.dates){
        if(entry.host==item&&entry.images.firstObject==image){date=entry;break;}
        if(entry.host==item||entry.images.firstObject==image)[entry restore323];
    }
    UIColor *current=item.backgroundColor;
    if(current&&![current isEqual:date.applied]){
        CGFloat r,g,b,a;
        if(![[current resolvedColorWithTraitCollection:item.traitCollection] getRed:&r green:&g blue:&b alpha:&a]||
           (a>.01&&(a<.99||MAX(r,MAX(g,b))-MIN(r,MIN(g,b))>.09)))return;
    }
    if(!date){
        if(objc_getAssociatedObject(image.layer,&SuppressKey)||image.layer.opacity<.98)return;
        date=[WCDDatePlate323 new];date.host=item;date.original=current;
        date.images=[NSMutableArray arrayWithCapacity:1];
        if(!s.dates)s.dates=[NSMutableArray arrayWithCapacity:2];
        [s.dates addObject:date];baseDates323++;
    }else if(current!=date.applied&&![current isEqual:date.applied])date.original=current;
    date.seen=YES;
    if(![current isEqual:s.base]||image.layer.opacity!=0||!date.images.count){
        [UIView performWithoutAnimation:^{
            item.backgroundColor=s.base;
            suppress(image,date.images);
        }];
    }
    date.applied=s.base;
}
static void historyResults314(WCDHistoryBase314 *s,UIScrollView *list,BOOL grid,BOOL emoji){
    if(!list||list.hidden||![list isKindOfClass:UIScrollView.class])return;
    historyPaint314(s,list);
    UIView *bg=nil;
    if([list isKindOfClass:UITableView.class])bg=((UITableView *)list).backgroundView;
    else if([list isKindOfClass:UICollectionView.class])bg=((UICollectionView *)list).backgroundView;
    if(bg.class==UIView.class)historyPaint314(s,bg);
    // Inspect only direct, currently attached rows. No visibleCells call
    // during layout, no recursion into the thumbnail or label hierarchy.
    unsigned budget=96;
    for(UIView *item in list.subviews){
        if(!budget--)break;
        if(item.hidden||item.alpha<.02||item.bounds.size.width<.9*list.bounds.size.width||
           !CGRectIntersectsRect(item.frame,list.bounds))continue;
        if([item isKindOfClass:UITableViewCell.class]){
            if([NSStringFromClass(item.class) isEqualToString:grid?@"MMTableViewCell":@"MsgBrowserCell"])
                historyRow314(s,(UITableViewCell *)item,grid);
            continue;
        }
        if([item isKindOfClass:UICollectionViewCell.class])continue;
        if(grid&&historyPanel314(item,list,18)&&item.bounds.size.height<=56){
            historyDate323(s,item);continue;
        }
        if((emoji&&item.class==UICollectionReusableView.class)||
           [NSStringFromClass(item.class) isEqualToString:@"MMTableSectionHeaderView"]){
            BOOL wrote=historyPaint314(s,item);
            for(UIView *plate in item.subviews)
                if(historyPanel314(plate,item,8)&&!plate.subviews.count)wrote|=historyPaint314(s,plate);
            if(wrote)historyHeaders314++;
        }else if(historyPanel314(item,list,list.bounds.size.height*.8)&&
                 (!item.subviews.count||remarkChild538(item,@"UILabel"))){
            if(historyPaint314(s,item))historyEmpty314++;
        }else if([NSStringFromClass(item.class) isEqualToString:@"IntelligentRefreshTableFooterView"]){
            historyPaint314(s,item);
            for(UIView *plate in item.subviews)
                if(historyPanel314(plate,item,8)&&!plate.subviews.count)historyPaint314(s,plate);
        }
    }
}
static void historySyncBase314(WCDHistoryBase314 *s){
    if(!s||s.busy||!On176(G_global_background)||!On176(G_chat_search))return;
    UISearchBar *bar=s.bar;
    UIView *root=s.root,*body=s.body,*header=bar.superview;
    if(!root||!body||!bar.window||bar.window!=root.window||!isWithin(header,body)||!isWithin(body,root))return;
    s.busy=YES;
    @try{
        UITraitCollection *traits=root.traitCollection;
        s.base=[sharedPageBase586(traits) resolvedColorWithTraitCollection:traits];
        baseBrowser323(root);
        for(WCDDatePlate323 *date in s.dates)date.seen=NO;
        // Include the narrow area between the 64 pt bar and the first row.
        for(UIView *v=bar;v;v=v.superview){
            historyPaint314(s,v);
            if(v==root)break;
        }
        historyPaint314(s,remarkChild538(bar,@"UIView"));
        historyPaint314(s,remarkChild538(header,@"IntelligentMsgImgLabelListView"));
        UIView *browse=remarkChild538(body,@"IntelligentMsgBrowseView");
        UIView *stickers=remarkChild538(body,@"EmojiBrowseView");
        if(browse){
            historyPaint314(s,browse);
            historyResults314(s,(id)remarkChild538(browse,@"MMTableView"),YES,NO);
        }else if(stickers){
            historyPaint314(s,stickers);
            historyResults314(s,(id)remarkChild538(stickers,@"UICollectionView"),NO,YES);
        }else if(![header.superview isKindOfClass:UITableView.class]){
            historyResults314(s,(id)remarkChild538(body,@"MMTableView"),NO,NO);
        }
        for(NSUInteger i=s.dates.count;i>0;i--){
            WCDDatePlate323 *date=s.dates[i-1];
            if(!date.seen){
                [date restore323];
                [s.dates removeObjectAtIndex:i-1];
            }
        }
    }@catch(__unused NSException *e){historyErrors313++;}
    @finally{s.busy=NO;}
}
static void historyMountBase314(UISearchBar *bar,UIView *root){
    UIView *body=bar.superview.superview;
    if([body isKindOfClass:UITableView.class])body=body.superview;
    WCDHistoryBase314 *s=objc_getAssociatedObject(bar,&HistoryBaseKey314);
    if(s&&(s.root!=root||s.body!=body||!On176(G_global_background))){
        historyBaseClear314(bar);s=nil;
    }
    if(!body||!isWithin(body,root)||!On176(G_global_background)){
        paintSearchShell598(bar);paintPageBase586(root);return;
    }
    if(!s){
        s=[WCDHistoryBase314 new];s.bar=bar;s.root=root;s.body=body;
        s.saved=[NSMapTable weakToStrongObjectsMapTable];
        if(!historyBodies314)historyBodies314=[NSMapTable weakToWeakObjectsMapTable];
        [historyBodies314 setObject:s forKey:body];
        objc_setAssociatedObject(bar,&HistoryBaseKey314,s,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    }
    historySyncBase314(s);
}
// No new hooks on UIKit tables. Reuse the existing MMTableView callback.
// The direct parent handles ordinary results, its parent handles media.
static void historyListLayout314(UIView *list){
    if(!historyBodies314.count||!list.window)return;
    UIView *parent=list.superview;
    WCDHistoryBase314 *s=[historyBodies314 objectForKey:parent];
    if(!s&&[NSStringFromClass(parent.class) isEqualToString:@"IntelligentMsgBrowseView"])
        s=[historyBodies314 objectForKey:parent.superview];
    if(s)historySyncBase314(s);
}
static void historyForeground314(UIWindowScene *scene){
    for(WCDHistoryBase314 *s in historyBodies314.objectEnumerator.allObjects)
        if(!scene||s.bar.window.windowScene==scene)historySyncBase314(s);
}
static void historyBaseReport314(NSMutableString *out){
    NSUInteger checked=0,drift=0,dates=0,miss=0,owned=0;
    for(UIView *v in pageBases176.keyEnumerator){
        if(!v.window||v.hidden||v.alpha<.02)continue;
        NSArray *pair=[pageBases176 objectForKey:v];
        if(pair.count<2)continue;
        UITraitCollection *traits=v.traitCollection;
        UIColor *base=pair.count==3?UIColor.clearColor:[sharedPageBase586(traits) resolvedColorWithTraitCollection:traits];
        if([v isKindOfClass:UITableView.class]&&baseCanvas324((id)v))continue;
        owned++;
        if(![[v.backgroundColor resolvedColorWithTraitCollection:traits] isEqual:base])miss++;
    }
    for(WCDHistoryBase314 *s in historyBodies314.objectEnumerator.allObjects){
        if(!s.bar.window)continue;
        for(WCDDatePlate323 *d in s.dates){
            dates++;
            if(![d.host.backgroundColor isEqual:s.base]||d.images.firstObject.layer.opacity!=0)miss++;
        }
        for(UIView *v in s.saved.keyEnumerator){
            if(v.window!=s.bar.window||v.hidden||!isWithin(v,s.root))continue;
            UIColor *color=[v.backgroundColor resolvedColorWithTraitCollection:v.traitCollection];
            checked++;
            if(![color isEqual:s.base])drift++;
        }
    }
    [out appendFormat:@"base324 hot=%lu clear=%lu nested=%lu scope=%lu misses=%lu\n",
        (unsigned long)baseHot324,(unsigned long)baseClear324,(unsigned long)baseNested324,
        (unsigned long)scopeMounted324,(unsigned long)scopeMiss324];
    [out appendFormat:@"base323 outer=%lu edges=%lu bands=%lu rows=%lu dates=%lu restored=%lu attached=%lu liveDates=%lu drift=%lu\n",
        (unsigned long)baseOuter323,(unsigned long)baseEdges323,(unsigned long)baseBands323,
        (unsigned long)baseRows323,(unsigned long)baseDates323,(unsigned long)baseRestored323,
        (unsigned long)owned,(unsigned long)dates,(unsigned long)miss];
    [out appendFormat:@"historyBase314 writes=%lu rows=%lu headers=%lu empty=%lu restored=%lu checked=%lu drift=%lu\n",
        (unsigned long)historyWrites314,(unsigned long)historyRows314,(unsigned long)historyHeaders314,
        (unsigned long)historyEmpty314,(unsigned long)historyRestored314,(unsigned long)checked,(unsigned long)drift];
}
