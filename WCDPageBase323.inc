// Only reached from the existing page/list/search callbacks. Backings share
// pageBases176's reversible colour ownership. Never traverse content subtrees.
static NSUInteger baseOuter323,baseEdges323,baseBands323,baseRows323,baseDates323,baseRestored323;
static char BaseListRoot323;
static char BaseClearRows324;
static NSUInteger baseHot324,baseClear324,baseNested324,scopeMounted324,scopeMiss324;
// Only release paint still owned by this table. A later native selection,
// theme, or another plugin's colour always wins.
static void baseReleaseList324(UITableView *table){
    NSHashTable *views=objc_getAssociatedObject(table,&BaseClearRows324);
    if(!views)return;
    for(UIView *v in views){
        NSArray *pair=[pageBases176 objectForKey:v];
        if(pair.count!=3)continue;
        if([v.backgroundColor isEqual:pair[1]]){
            v.backgroundColor=pair[0];
            if(!v.opaque)v.opaque=[pair[2] boolValue];
        }
        [pageBases176 removeObjectForKey:v];
    }
    objc_setAssociatedObject(table,&BaseClearRows324,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
}
static BOOL baseCanvas324(UITableView *table){
    UIView *canvas=objc_getAssociatedObject(table,&ProfileBackdropKey532);
    if(!canvas||canvas.hidden||canvas.alpha<.99||table.backgroundView||settingsHasFill530(table)||
       !profileBackdropBehind532(canvas,table))return NO;
    UIColor *paint=canvas.backgroundColor;
    return paint&&CGColorGetAlpha(paint.CGColor)>=.99;
}
// Solid paint of exactly the same RGB still cuts off native glass shadows.
// Let a verified, opaque, plugin-owned backing show through these strips.
static void baseStrip324(UIView *v,UITableView *table){
    UIColor *current=v.backgroundColor;
    if(!current||v.layer.contents||v.layer.mask||v.layer.cornerRadius>.5)return;
    CGFloat r,g,b,a;
    if(![[current resolvedColorWithTraitCollection:v.traitCollection] getRed:&r green:&g blue:&b alpha:&a]||
       a<.99||MAX(r,MAX(g,b))-MIN(r,MIN(g,b))>.09)return;
    NSHashTable *views=objc_getAssociatedObject(table,&BaseClearRows324);
    if(!views){
        views=[NSHashTable weakObjectsHashTable];
        objc_setAssociatedObject(table,&BaseClearRows324,views,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    }
    if(!pageBases176)pageBases176=[NSMapTable weakToStrongObjectsMapTable];
    NSArray *old=[pageBases176 objectForKey:v];
    UIColor *source=old.count==2&&[current isEqual:old[1]]?old[0]:current;
    NSNumber *opaque=old.count==3?old[2]:@(v.opaque);
    [pageBases176 setObject:@[source,UIColor.clearColor,opaque] forKey:v];
    [views addObject:v];
    [UIView performWithoutAnimation:^{v.backgroundColor=UIColor.clearColor;v.opaque=NO;}];
    baseClear324++;
}
static BOOL baseWide323(UIView *v,UIView *parent){
    return v&&parent&&v.superview==parent&&!v.hidden&&v.alpha>.98&&v.tag!=CardTag&&
        !v.layer.mask&&!v.layer.contents&&v.layer.cornerRadius<.5&&
        parent.bounds.size.width>0&&fabs(CGRectGetMinX(v.frame)-CGRectGetMinX(parent.bounds))<1.5&&
        fabs(v.frame.size.width-parent.bounds.size.width)<1.5;
}
static BOOL baseEmpty323(UIView *v,UIView *parent){
    return v.class==UIView.class&&baseWide323(v,parent)&&!v.subviews.count&&
           !v.isAccessibilityElement&&!v.gestureRecognizers.count&&!v.layer.sublayers.count;
}
static void basePaint323(UIView *v,NSUInteger *counter){
    if(!v)return;
    UIColor *before=v.backgroundColor;
    paintPageBase586(v);
    if(before!=v.backgroundColor&&[pageBases176 objectForKey:v])(*counter)++;
}
// Empty backing immediately above a list or behind a search field. Allow
// padding below the field, but never match a control, an inset or an overlay.
static void baseHeader323(UIView *root,CGFloat bottom,CGFloat padding){
    if(!root||bottom<24||bottom>root.bounds.size.height*.48||root.subviews.count>32)return;
    for(UIView *v in root.subviews){
        CGFloat gap=CGRectGetMaxY(v.frame)-bottom;
        if(fabs(CGRectGetMinY(v.frame))<1.5&&gap>=-1.5&&gap<=padding+1.5&&baseEmpty323(v,root))
            basePaint323(v,&baseBands323);
    }
}
static void baseList323(UITableView *table){
    if(!On176(G_global_background)||!table.window||table.hidden)return;
    UIView *root=table.superview;
    if(root.class!=UIView.class||!baseWide323(table,root)||table.bounds.size.height<root.bounds.size.height*.55||
       root.layer.mask||root.layer.contents||root.tag==CardTag)return;
    // Only plain containers on established list paths. Skip custom backgrounds.
    UIView *bg=table.backgroundView;
    if(bg&&(bg.class!=UIView.class||bg.subviews.count||bg.layer.contents||bg.layer.mask))return;
    UIViewController *owner=[root.nextResponder isKindOfClass:UIViewController.class]?(id)root.nextResponder:nil;
    UIView *outer=root.superview;
    UIViewController *outerPage=nil;
    if(!owner&&outer.class==UIView.class&&baseWide323(root,outer)&&
       root.bounds.size.height>=outer.bounds.size.height*.55&&
       [outer.nextResponder isKindOfClass:UIViewController.class]&&!outer.layer.mask&&!outer.layer.contents&&
       outer.tag!=CardTag&&root.layer.cornerRadius<.5){
        outerPage=(id)outer.nextResponder;
        if(outerPage.viewIfLoaded!=outer||isChat(outerPage))return;
        basePaint323(outer,&baseNested324);
        baseHeader323(outer,CGRectGetMinY(root.frame),0);
    }
    if(owner&&isChat(owner))return;
    if(owner||outerPage||[pageBases176 objectForKey:root]){
        basePaint323(root,&baseOuter323);
        if(!objc_getAssociatedObject(root,&BaseListRoot323)&&
           [root.backgroundColor isEqual:sharedPageBase586(root.traitCollection)])
            objc_setAssociatedObject(root,&BaseListRoot323,@YES,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    }
    baseHeader323(root,CGRectGetMinY(table.frame),0);
    UIView *head=table.tableHeaderView,*foot=table.tableFooterView;
    if(baseEmpty323(head,table))basePaint323(head,&baseBands323);
    if(baseEmpty323(foot,table))basePaint323(foot,&baseBands323);
    // Direct section plates only, never cells or their selected backgrounds.
    Class headerClass=NSClassFromString(@"MMTableSectionHeaderView");
    NSArray *attached=table.subviews;
    if(attached.count>96)return;
    BOOL canvas=baseCanvas324(table);
    for(UIView *item in attached){
        if(canvas&&item.class==UIView.class&&item.bounds.size.height>=2&&item.bounds.size.height<=16&&
           CGRectIntersectsRect(item.frame,table.bounds)&&baseEmpty323(item,table)){
            baseStrip324(item,table);continue;
        }
        if(item.class!=headerClass||item.hidden||item.bounds.size.height>96||
           !CGRectIntersectsRect(item.frame,table.bounds)||!baseWide323(item,table))continue;
        basePaint323(item,&baseBands323);
        for(UIView *v in item.subviews)
            if(v.bounds.size.height>=2&&baseEmpty323(v,item))basePaint323(v,&baseBands323);
    }
}
static void baseMounted324(UITableView *table){
    if(!On176(G_global_background)||!table.window||table.hidden||table.backgroundView)return;
    UIView *root=table.superview;
    if(root.class!=UIView.class)return;
    // Do not repaint a table the card renderer has just made transparent.
    baseList323(table);
}
static void baseSearchShell323(UISearchBar *bar){
    if(!On176(G_global_background)||!bar.window||bar.hidden)return;
    UIView *host=bar.superview;
    if((host.class!=UIView.class&&host.class!=NSClassFromString(@"MMUIView"))||
       !baseWide323(bar,host)||host.layer.mask||host.layer.contents||host.tag==CardTag)return;
    if(host.bounds.size.height<=bar.bounds.size.height+36&&baseWide323(host,host.superview))
        basePaint323(host,&baseBands323);
    else baseHeader323(host,CGRectGetMaxY(bar.frame),32);
}

static void baseSearch323(UIViewController *page,UITableView *table){
    if(!page||!On176(G_global_background))return;
    BOOL scope=page.class==NSClassFromString(@"FTSMsgScopeViewController");
    if(!scope&&page.class!=NSClassFromString(@"FTSHomeViewController")&&
       page.class!=NSClassFromString(@"FTSDetailResultViewController"))return;
    UIView *root=page.viewIfLoaded;
    if(!root.window||root.hidden||root.subviews.count>32)return;
    UIView *bar=remarkChild538(root,@"WCWebSearchBar")?:remarkChild538(root,@"WCSearchBar");
    basePaint323(root,&baseOuter323);
    if(baseWide323(bar,root)){
        basePaint323(bar,&baseBands323);
        baseHeader323(root,CGRectGetMaxY(bar.frame),32);
    }
    // Initial history and a cleared query do not use the MMTableView. Both
    // states have a full-width shell below WCWebSearchBar, sometimes mounted
    // simultaneously with the hidden results table.
    if(!scope&&page.class==NSClassFromString(@"FTSHomeViewController")){
        for(UIView *shell in root.subviews){
            if(shell.class!=UIView.class||!baseWide323(shell,root)||shell.subviews.count>24||
               shell.bounds.size.height<root.bounds.size.height*.5)continue;
            UIView *hot=remarkChild538(shell,@"WeChat.WSNativeHotListContainerView");
            if(!baseWide323(hot,shell))continue;
            UIView *list=remarkChild538(hot,@"WeChat.WSNativeHotListTableView");
            if(!baseWide323(list,hot))continue;
            basePaint323(shell,&baseHot324);
            basePaint323(hot,&baseHot324);
            basePaint323(list,&baseHot324);
            baseHeader323(root,CGRectGetMinY(shell.frame),0);
        }
    }
    if(scope&&!table){
        for(UIView *v in root.subviews){
            if(v.class!=UIView.class||!baseWide323(v,root))continue;
            UIView *candidate=remarkChild538(remarkChild538(v,@"FTSMsgScopeView"),@"MMTableView");
            if([candidate isKindOfClass:UITableView.class]){table=(id)candidate;break;}
        }
    }
    UIView *parent=table.superview,*body=scope?parent.superview:parent;
    if(!table||table.window!=root.window||body.class!=UIView.class||!baseWide323(body,root)||
       !baseWide323(table,parent)||body.bounds.size.height<root.bounds.size.height*.5||
       (scope&&(parent.class!=NSClassFromString(@"FTSMsgScopeView")||!baseWide323(parent,body))))return;
    basePaint323(body,&baseOuter323);
    if(scope)basePaint323(parent,&baseOuter323);
    BOOL canvas=baseCanvas324(table);
    if(canvas){
        UIView *backdrop=objc_getAssociatedObject(table,&ProfileBackdropKey532);
        UIColor *base=sharedPageBase586(table.traitCollection);
        if(![backdrop.backgroundColor isEqual:base])backdrop.backgroundColor=base;
    }else{
        baseReleaseList324(table);
        basePaint323(table,&baseOuter323);
    }
    if(!bar)baseHeader323(root,CGRectGetMinY(body.frame),0);
    // Do not ask a table that is in layout to materialize visibleCells.
    unsigned budget=96;
    for(UIView *v in table.subviews){
        if(!budget--)break;
        if(v.hidden||!CGRectIntersectsRect(v.frame,table.bounds)||!baseWide323(v,table))continue;
        if(v.class==UIView.class&&v.bounds.size.height>=2&&v.bounds.size.height<=16&&baseEmpty323(v,table)){
            if(canvas)baseStrip324(v,table);else basePaint323(v,&baseBands323);
            continue;
        }
        if(![v isKindOfClass:UITableViewCell.class])continue;
        UITableViewCell *cell=(id)v;
        if(cell.selected||cell.highlighted)continue;
        NSString *kind=NSStringFromClass(v.class);
        if([kind isEqualToString:@"FTSSearchCell"]||[kind isEqualToString:@"FTSFirstTitleCell"]||
           [kind isEqualToString:@"WeChat.FTSWebSearchTitleCell"]){
            if(canvas){
                baseStrip324(cell,table);
                if(baseWide323(cell.contentView,cell))baseStrip324(cell.contentView,table);
                UIView *bg=cell.backgroundView;
                if(baseEmpty323(bg,cell))baseStrip324(bg,table);
            }else{
                basePaint323(cell,&baseRows323);
                if(baseWide323(cell.contentView,cell))basePaint323(cell.contentView,&baseRows323);
            }
        }
    }
}

static char BaseEdgeOwner323;
static void baseNavigation323(UIViewController *page,UINavigationBar *bar){
    if(!On176(G_global_background)||!page||!bar.window||bar.topItem!=page.navigationItem)return;
    UIView *root=page.viewIfLoaded;
    BOOL browser=page.class==NSClassFromString(@"MsgBrowserTabController");
    BOOL managed=root.window==bar.window&&(browser||
        (objc_getAssociatedObject(root,&BaseListRoot323)&&
         [root.backgroundColor isEqual:sharedPageBase586(root.traitCollection)])||
        page.class==NSClassFromString(@"FTSHomeViewController")||
        page.class==NSClassFromString(@"FTSMsgScopeViewController")||
        page.class==NSClassFromString(@"FTSDetailResultViewController"));
    UIView *old=[objc_getAssociatedObject(bar,&BaseEdgeOwner323) anyObject];
    if(!managed&&!old)return;
    if(managed&&browser)basePaint323(root,&baseOuter323);
    UIView *edge=remarkChild538(bar,@"MMNavigationBarEdgeEffectView");
    UIView *soft=remarkChild538(edge,@"MMNavigationBarSoftEdgeEffectView");
    UIView *plate=managed?remarkChild538(soft,@"UIView"):nil;
    if(plate.subviews.count||plate.layer.contents||![plate.layer.mask isKindOfClass:CAGradientLayer.class]||
       fabs(plate.bounds.size.width-bar.bounds.size.width)>1.5)plate=nil;
    if(old&&old!=plate){
        NSArray *pair=[pageBases176 objectForKey:old];
        if(pair.count==2&&[old.backgroundColor isEqual:pair[1]])
            [UIView performWithoutAnimation:^{old.backgroundColor=pair[0];}];
        [pageBases176 removeObjectForKey:old];
        objc_setAssociatedObject(bar,&BaseEdgeOwner323,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    }
    if(plate){
        basePaint323(plate,&baseEdges323);
        if(plate!=old&&[pageBases176 objectForKey:plate]){
            NSHashTable *refs=[NSHashTable weakObjectsHashTable];[refs addObject:plate];
            objc_setAssociatedObject(bar,&BaseEdgeOwner323,refs,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
        }
    }
}
// Browser categories start below the bar. Match their actual containing page
// even when the child is mounted without UIViewController containment.
static void baseBrowser323(UIView *root){
    UIView *v=root;
    for(unsigned i=0;v&&i<4;i++,v=v.superview){
        if(v.class!=UIView.class||v.window!=root.window||v.hidden||v.layer.mask)break;
        if(v.nextResponder.class!=NSClassFromString(@"MsgBrowserTabController"))continue;
        UIViewController *owner=(id)v.nextResponder;
        if(!owner||owner.viewIfLoaded!=v||!isWithin(root,v))return;
        for(UIView *p=root.superview;p&&p!=v&&v!=root;p=p.superview)
            if(baseWide323(p,p.superview))basePaint323(p,&baseOuter323);
        if(v!=root)basePaint323(v,&baseOuter323);
        baseNavigation323(owner,owner.navigationController.navigationBar);
        return;
    }
}
