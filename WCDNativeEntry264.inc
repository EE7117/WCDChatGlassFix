// A direct foreground is required even before the bar's layout pass.
// Never infer a button from a glyph, a translated frame or the back item.
static UIControl *declaredControl265(UIView *host){
    UIControl *one=nil;
    if(host.subviews.count>16)return nil;
    for(UIView *child in host.subviews){
        if(![child isKindOfClass:UIControl.class]||child.hidden)continue;
        if(one)return nil;
        one=(UIControl *)child;
    }
    return one;
}
static UIControl *tabControl265(UIViewController *page,UIBarButtonItem *button,UIView *host){
    if(!host||button.customView!=host||page.navigationItem.rightBarButtonItem!=button||
       page.navigationItem.rightBarButtonItems.count>1||button.buttonGroup.barButtonItems.count>1||
       ![NSStringFromClass(button.class) isEqualToString:@"MMBarButtonItem"])return nil;
    BOOL home=page.class==NSClassFromString(@"NewMainFrameViewController")&&cardKind(page)&&On176(G_home_plus);
    BOOL contacts=page.class==NSClassFromString(@"NewContactsViewController")&&contactsPage511(page)&&On176(G_contacts);
    if((!home&&!contacts)||host.class!=NSClassFromString(home?@"NewMainFrameRightTopMenuBtn":@"MMBarItemCustomView"))return nil;
    UIControl *control=declaredControl265(host);
    CGSize size=host.bounds.size,z=control.bounds.size;
    if(![NSStringFromClass(control.class) isEqualToString:@"MMBarButton"]||
       !wcdTab265(home,size.width,size.height,z.width,z.height))return nil;
    return control;
}
static BOOL ownsNative265(WCDGlobalGlassItem544 *entry,UIBarButtonItem *button,UINavigationItem *owner){
    return entry&&entry.owner==owner&&entry.button==button&&entry.host==button.customView&&
        [entry.backgroundClaim isKindOfClass:WCDVisibleClaim242.class]&&
        objc_getAssociatedObject(button,&GlobalNavBackgroundClaim546)==entry.backgroundClaim;
}
static BOOL tabOwned265(UIViewController *page,UIBarButtonItem *item){
    if(!item||item!=page.navigationItem.rightBarButtonItem)return NO;
    WCDGlobalGlassBar544 *state=objc_getAssociatedObject(page.navigationController.navigationBar,&GlobalNavBarStateKey544);
    return ownsNative265(globalItem544(state,item),item,page.navigationItem);
}
// Keep the legacy hide lease as a fallback. Never let a queued request
// hide a foreground already assigned to UIKit, including a pop handoff.
static BOOL tabReserved265(UIViewController *page,UIBarButtonItem *item,UIView *host){
    if(tabOwned265(page,item))return YES;
    UINavigationController *nav=page.navigationController;
    UINavigationBar *bar=nav.navigationBar;
    if(!item||!sides176()||!groupRoomAllowed545()||!topPage176(page)||!globalBarSupported544(bar)||
       nav.topViewController!=page||bar.topItem!=page.navigationItem||!host.window||host.window!=bar.window||
       !isWithin(host,bar)||!tabControl265(page,item,host)||!emptyBackgroundAPI513(item)||
       objc_getAssociatedObject(host,&ProfileRejectedKey262)||objc_getAssociatedObject(item,&PlusCompactLease522Key))return NO;
    UIView *plate=tracePlate(host,bar);
    return named(plate,@"UIPlatformGlassInteractionView")&&plate.userInteractionEnabled&&
        !steadyMerged512(host,bar)&&globalSideItems544(bar,YES).count==1;
}
static BOOL stackClaim265(WCDGlobalGlassItem544 *entry,UINavigationBar *bar){
    UINavigationItem *owner=entry.owner;
    UIBarButtonItem *item=entry.button;
    if(!owner||!item||!ownsNative265(entry,item,owner)||!entry.host||
       !([owner.leftBarButtonItems containsObject:item]||[owner.rightBarButtonItems containsObject:item]))return NO;
    for(unsigned side=0;side<2;side++)
        for(UIBarButtonItem *visible in globalSideItems544(bar,side))
            if(visible==item||visible.customView==entry.host)return NO;
    return YES;
}
static BOOL pendingButtonSide265(NSArray<UIBarButtonItem *> *items){
    @try{
        for(UIBarButtonItem *button in items){
            if(!button.customView||objc_getAssociatedObject(button.customView,&ProfileRejectedKey262))continue;
            if(button.class!=NSClassFromString(@"MMBarButtonItem")&&
               !(button.class==UIBarButtonItem.class&&button.customView.class==UIButton.class))continue;
            if(emptyBackgroundAPI513(button)&&emptyBackgroundGet513(button))return YES;
        }
    }@catch(__unused NSException *exception){}
    return NO;
}
static BOOL pendingButton265(UINavigationItem *item){
    for(unsigned side=0;side<2;side++){
        NSArray<UIBarButtonItem *> *items=side?item.rightBarButtonItems:item.leftBarButtonItems;
        if(items.count<=2&&pendingButtonSide265(items))return YES;
    }
    return NO;
}
// The directory has two real 48pt items in one trailing platter. Prepare
// visibility on their declarations, never split the platter or size by it.
static BOOL directoryHost285(CGSize size,BOOL detached){
    return (detached&&size.width==0&&size.height==0)||
           (size.width>=36&&size.width<=60&&size.height>=28&&size.height<=60);
}
static BOOL directorySide285(NSArray<UIBarButtonItem *> *items,BOOL right){
    if(items.count!=(right?2U:1U))return NO;
    for(UIBarButtonItem *item in items){
        UIView *host=item.customView;
        UIControl *control=declaredControl265(host);
        if(control.class!=NSClassFromString(@"MMBarButton")||!nativeShape264(item,control))return NO;
        if(!directoryHost285(host.bounds.size,!host.window))return NO;
    }
    return YES;
}
static BOOL timelineShape265(NSArray<UIBarButtonItem *> *items,BOOL right){
    if(!right)return items.count==1&&nativeShape264(items.firstObject,declaredControl265(items.firstObject.customView));
    if(items.count<1||items.count>2)return NO;
    unsigned mm=0,plain=0;
    for(UIBarButtonItem *item in items){
        if(item.class==UIBarButtonItem.class&&item.customView.class==UIButton.class)plain++;
        else if(nativeShape264(item,declaredControl265(item.customView)))mm++;
        else return NO;
    }
    return mm==1&&plain==items.count-1;
}
static UIView *tabBackup265(UIViewController *page,UIView *host){
    if(contactsPage511(page))return objc_getAssociatedObject(host,&SteadyGlassKey);
    WCGCardState *state=objc_getAssociatedObject(page,&CardStateKey);
    WCGCardRecord *record=state?cardFind(state,host):nil;
    return record.homeRole==2&&!record.plusScroll?record.glass:nil;
}
static BOOL blocked265(WCDGlobalBacking544 proof,UIViewController *page,UIView *host,BOOL tab){
    if(proof.foreign||proof.other||proof.owned||proof.exhausted)return YES;
    if(!proof.legacy)return NO;
    UIView *backup=tab?tabBackup265(page,host):nil;
    return proof.legacy!=1||!backup||backup.superview!=host||backup.hidden;
}
#import "WCDProfileSplit268.inc"
// Check the whole side before any write. A peer already in its target
// state is valid and does not need a restoration token.
static BOOL entryCandidate264(WCDGlobalGlassBar544 *state,UIViewController *page,
    UIBarButtonItem *button,BOOL right,BOOL current,BOOL staged,BOOL timeline,BOOL tab,BOOL split,BOOL directory,unsigned *plan){
    UINavigationBar *bar=state.bar;
    UIView *host=button.customView;
    if(!host||host.hidden||host.layer.hidden||button.buttonGroup.barButtonItems.count>1||
       !emptyBackgroundAPI513(button)||objc_getAssociatedObject(host,&ProfileRejectedKey262)||
       (!tab&&objc_getAssociatedObject(host,&SteadyGlassKey))||
       objc_getAssociatedObject(button,&ProfileCapsuleItemKey528)||objc_getAssociatedObject(button,&PlusCompactLease522Key)||
       objc_getAssociatedObject(host.layer,&SideGateOpacityKey))return NO;
    NSString *legacy=globalLegacyOwner544(page,bar,button,right);
    if(legacy&&!timeline&&!tab&&![legacy isEqualToString:@"legacy-contact"])return NO;
    WCDNativeBar239 *prior=timeline?objc_getAssociatedObject(page,&NativeBarKey239):nil;
    if([[prior.changes objectForKey:button] unsignedIntValue]&WCDHidden239)return NO;
    BOOL plain=timeline&&host.class==UIButton.class;
    UIControl *control=tab?tabControl265(page,button,host):plain?(UIControl *)host:declaredControl265(host);
    if(!control||(!tab&&!plain&&!nativeShape264(button,control)))return NO;
    if(split&&(!sharingAPI239(button)||control.class!=NSClassFromString(@"MMBarButton")))return NO;
    BOOL attached=host.window!=nil;
    UINavigationBar *parent=(!attached&&host.superview)?badgeItemBar(host):nil;
    if(control.window!=host.window||(parent&&parent!=bar))return NO;
    BOOL live=attached&&current&&host.window==bar.window&&isWithin(host,bar)&&
        (tab||plain||nativeControl246(button,control,bar));
    if(attached&&!live)return NO;
    CGSize size=host.bounds.size;
    if(split){
        if(!wcdProfileHost268(size.width,size.height,!attached||visualBarLayout518))return NO;
    }else if(plain){
        if(!(size.width>=24&&size.width<=60&&size.height>=16&&size.height<=60))return NO;
    }else if(!wcdExtent265(size.width,size.height,!attached))return NO;
    UIView *plate=live?tracePlate(host,bar):nil;
    if(live){
        if(plate&&(!named(plate,@"UIPlatformGlassInteractionView")||!plate.userInteractionEnabled||
           objc_getAssociatedObject(sideRootFor(plate,bar).layer,&SideGateOpacityKey)))return NO;
        if(tab&&(!plate||steadyMerged512(host,bar)))return NO;
        // The directory's incoming back button can still be on the right.
        // directorySide285 already verified the exact declarations on this bar.
        BOOL arriving=directory&&objc_getAssociatedObject(page,&AddressBookEntryKey558);
        if(!split&&!arriving){
            CGRect r=inBar(host,bar);
            if(!goodRect(r)||(right?CGRectGetMidX(r)<=CGRectGetMidX(bar.bounds):CGRectGetMidX(r)>=CGRectGetMidX(bar.bounds)))return NO;
        }
    }
    WCDGlobalGlassItem544 *entry=globalItem544(state,button);
    BOOL owned=ownsNative265(entry,button,page.navigationItem)||(split&&profileOwner268(entry,button,page.navigationItem));
    if(!owned&&(entry||objc_getAssociatedObject(button,&GlobalNavBackgroundClaim546)))return NO;
    for(WCDGlobalGlassItem544 *other in state.items)if(other!=entry&&other.host==host)return NO;
    BOOL inside=NO;
    if(globalExternalBadge544(bar,host,right,&inside))return NO;
    WCDGlobalBacking544 proof=globalBacking544(host,bar,plate);
    BOOL hidden=emptyBackgroundGet513(button);
    BOOL pending=hidden||(split&&profileShares268(button));
    BOOL conflict=blocked265(proof,page,host,tab)||(!owned&&hidden&&(proof.native||proof.container));
    BOOL tracking=control.tracking||control.highlighted;
    *plan=wcdFirst265(current,staged,attached,live,owned,pending,conflict,tracking);
    return !conflict&&!tracking&&(!pending||*plan==WCDPrepare265||*plan==WCDRepair265);
}
static void undoStage265(UINavigationBar *bar,NSArray<WCDGlobalGlassItem544 *> *prepared){
    WCDGlobalGlassBar544 *state=objc_getAssociatedObject(bar,&GlobalNavBarStateKey544);
    BOOL was=state.priming666;state.priming666=YES;
    @try{
        for(WCDGlobalGlassItem544 *entry in prepared)
            if([state.items containsObject:entry])globalDiscard544(state,entry);
        state.measured=NO;
    }@finally{state.priming666=was;}
}
// Only the guarded outer boundaries may prepare live items. A child
// arriving inside UIKit layout sets a marker, never a background flag.
static NSArray<WCDGlobalGlassItem544 *> *prepareDeclared265(UINavigationBar *bar,UINavigationController *nav,
    UIViewController *page,BOOL pushing,BOOL boundary,unsigned firstSide){
    if(!NSThread.isMainThread||visualFinishing||(visualBarLayout518&&!boundary)||!page||!nav||
       !sides176()||!bar.window||bar.hidden||nav.navigationBar!=bar||nav.navigationBarHidden||
       visualHoldForBar(bar)||!groupRoomAllowed545()||!topPage176(page)||pluginPage176(page)||
       !globalBarSupported544(bar)||isChat(page)||foldController(page)||
       UIApplication.sharedApplication.applicationState!=UIApplicationStateActive)return nil;
    BOOL top=nav.topViewController==page&&page.navigationController==nav;
    if(!pushing&&!top)return nil;
    UINavigationItem *item=page.navigationItem;
    BOOL current=top&&bar.topItem==item;
    if(!current&&!pushing&&![nav.viewControllers containsObject:page])return nil;
    BOOL profile=item.rightBarButtonItems.count==2&&profilePage525(page);
    BOOL pendingSplit=profile&&On176(G_contacts_profile)&&profileFlags268(item.rightBarButtonItems)>0;
    if(!pendingSplit&&(firstSide||!pendingButton265(item)))return nil;
    BOOL plusPage=cardKind(page)||contactsPage511(page);
    BOOL timeline=addressBookKind558(page)==WCGAddressBookMoments587&&On176(G_moments_cover);
    if(!timeline&&!nativeButtonPage242(page))return nil;
    BOOL directory=addressBookKind558(page)==WCGAddressBookBrandsContainer560;
    if(directory&&(!On176(G_contacts_brands)||directoryNavHeld639(page)||item.searchController.active||
       page.isMovingFromParentViewController||page.isBeingDismissed||visualGestureActive(nav)))return nil;
    if(bar.class==UINavigationBar.class&&[NSBundle bundleForClass:page.class]!=NSBundle.mainBundle&&
       ![page isKindOfClass:NSClassFromString(@"MMUIViewController")])return nil;
    WCDGlobalGlassBar544 *state=globalEnsureBar666(bar,nav,objc_getAssociatedObject(bar,&GlobalNavBarStateKey544));
    if(!state||state.reconciling596||state.priming666)return nil;
    NSMutableArray<WCDGlobalGlassItem544 *> *prepared=pushing?[NSMutableArray array]:nil;
    state.priming666=YES;
    [CATransaction begin];[CATransaction setDisableActions:YES];
    @try{
        for(unsigned side=firstSide;side<2;side++){
            if(!pushing&&(nav.topViewController!=page||(current&&bar.topItem!=item)))break;
            BOOL right=side!=0,tab=right&&plusPage;
            NSArray<UIBarButtonItem *> *items=right?item.rightBarButtonItems:item.leftBarButtonItems;
            if(!items.count||items.count>2||(tab&&(!current||!returnPlusPage511(page)||items.count!=1))||
               (timeline&&!timelineShape265(items,right))||(directory&&!directorySide285(items,right)))continue;
            if(current&&![items isEqualToArray:globalSideItems544(bar,right)])continue;
            if(items.count==2&&((contactNavigationPage529(page)&&!right)||items.firstObject==items.lastObject||
               items.firstObject.customView==items.lastObject.customView||
               (current&&!nativeDeclaredPair264(items,items.firstObject,bar,right))))continue;
            if(!current&&(!right&&item.leftItemsSupplementBackButton))continue;
            BOOL split=right&&items.count==2&&profilePage525(page);
            if(split){
                if(!pendingSplit)continue;
            }else if(!pendingButtonSide265(items))continue;
            unsigned plans[2]={0,0};
            UIView *hosts[2]={nil,nil};
            BOOL ready=YES;
            for(NSUInteger i=0;i<items.count;i++){
                UIBarButtonItem *button=items[i];
                hosts[i]=button.customView;
                if(split&&([item.leftBarButtonItems containsObject:button]||
                   (hosts[i]&&item.leftBarButtonItem.customView==hosts[i]))){ready=NO;break;}
                if(!current&&([bar.topItem.leftBarButtonItems containsObject:button]||
                   [bar.topItem.rightBarButtonItems containsObject:button])){ready=NO;break;}
                if(!entryCandidate264(state,page,button,right,current,!current,timeline,tab,split,directory,&plans[i])){ready=NO;break;}
            }
            if(!ready)continue;
            if(state.items.count+items.count>16){
                NSUInteger additions=0;
                for(NSUInteger i=0;i<items.count;i++)additions+=plans[i]==WCDPrepare265;
                if(state.items.count+additions>16)continue;
            }
            for(NSUInteger i=0;i<items.count;i++){
                UIBarButtonItem *button=items[i];
                if(plans[i]!=WCDPrepare265&&plans[i]!=WCDRepair265)continue;
                if(page.navigationItem!=item||(!pushing&&nav.topViewController!=page)||
                   (current&&bar.topItem!=item)||button.customView!=hosts[i]||
                   ![items isEqualToArray:(right?item.rightBarButtonItems:item.leftBarButtonItems)]||
                   (i&&!entryCandidate264(state,page,button,right,current,!current,timeline,tab,split,directory,&plans[i])))break;
                if(!split&&!emptyBackgroundGet513(button))continue;
                if(plans[i]!=WCDPrepare265&&plans[i]!=WCDRepair265)break;
                BOOL repair=plans[i]==WCDRepair265,detached=!hosts[i].window;
                WCDGlobalGlassItem544 *entry=nativeReveal264(state,page,button,hosts[i],globalItem544(state,button),repair,split);
                if(!entry){
                    if(button.customView==hosts[i])
                        objc_setAssociatedObject(hosts[i],split?&ProfileRejectedKey268:&ProfileRejectedKey262,@YES,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
                    break;
                }
                if(!repair)[prepared addObject:entry];
                if(repair)state.repairs265++;
                if(detached)state.fresh264++;else state.live264++;
                if(!current)state.early265++;
                if(boundary)state.first265++;
                state.measured=NO;
            }
        }
    }@catch(__unused NSException *exception){state.measured=NO;}
    @finally{[CATransaction commit];state.priming666=NO;}
    return prepared;
}
static NSArray<WCDGlobalGlassItem544 *> *nativeStage265(UINavigationBar *bar,UINavigationController *nav,
    UIViewController *page,BOOL pushing,BOOL boundary){
    if(coldWaiting326(page))return nil;
    @try{return prepareDeclared265(bar,nav,page,pushing,boundary,0);}
    @catch(__unused NSException *exception){return nil;}
}
static void profilePreflight268(UIViewController *page){
    @try{
        UINavigationController *nav=page.navigationController;
        if(nav.isViewLoaded&&nav.topViewController==page&&page.navigationItem.rightBarButtonItems.count==2)
            prepareDeclared265(nav.navigationBar,nav,page,NO,NO,1);
    }@catch(__unused NSException *exception){}
}
static void nativeEntry264(UINavigationBar *bar,UINavigationController *nav,UIViewController *page){
    if(coldWaiting326(page))return;
    if(!bar||!page||bar.topItem!=page.navigationItem)return;
    nativeStage265(bar,nav,page,NO,NO);
}
static void nativeArrival265(UIViewController *page){
    UINavigationController *nav=page.navigationController;
    if(nav.isViewLoaded)nativeStage265(nav.navigationBar,nav,page,NO,NO);
}

// Keep the token through a UIKit host exchange. Normal fully mounted MM
// buttons still use the 242/262 paths and their existing material checks.
static NSString *retainedRoute265(WCDGlobalGlassBar544 *state,UIViewController *page,
    UIBarButtonItem *button,BOOL right,WCDGlobalGlassItem544 *entry,WCDGlobalBacking544 proof,BOOL external){
    UINavigationBar *bar=state.bar;
    UIView *host=button.customView;
    BOOL owned=ownsNative265(entry,button,page.navigationItem);
    if(!host||external||bar.topItem!=page.navigationItem||page.navigationController.topViewController!=page||
       button.buttonGroup.barButtonItems.count>1||!emptyBackgroundAPI513(button))return nil;
    BOOL tab=right&&returnPlusPage511(page)&&tabControl265(page,button,host);
    BOOL timeline=addressBookKind558(page)==WCGAddressBookMoments587&&On176(G_moments_cover);
    if(!owned&&!tab&&!timeline)return nil;
    if(host.window&&(host.window!=bar.window||!isWithin(host,bar)))return nil;
    if(blocked265(proof,page,host,tab))return nil;
    NSArray<UIBarButtonItem *> *side=right?bar.topItem.rightBarButtonItems:bar.topItem.leftBarButtonItems;
    if(![side containsObject:button]||![side isEqualToArray:globalSideItems544(bar,right)])return nil;
    if(timeline&&!timelineShape265(side,right))return nil;
    if(tab||timeline){
        if(!owned&&(entry||emptyBackgroundGet513(button)||
           objc_getAssociatedObject(button,&GlobalNavBackgroundClaim546)))return nil;
        if(!owned&&(!host.window||host.window!=bar.window||!isWithin(host,bar)||
           !named(tracePlate(host,bar),@"UIPlatformGlassInteractionView")))return nil;
        return timeline?@"timeline-system-265":@"tab-system-265";
    }
    if(!nativeButtonPage242(page)||isChat(page)||foldController(page)||
       (right&&(cardKind(page)||contactsPage511(page))))return nil;
    if(side.count!=1&&!nativeDeclaredPair264(side,button,bar,right))return nil;
    if(!host.window||(host.window==bar.window&&isWithin(host,bar)&&
       (!globalForeground544(host)||!tracePlate(host,bar))))return @"native-host-pending-265";
    if(side.count==2&&nativeShape264(button,globalForeground544(host))){
        UIBarButtonItem *peer=side.firstObject==button?side.lastObject:side.firstObject;
        if(peer.customView&&(!peer.customView.window||!globalForeground544(peer.customView)))return @"native-peer-pending-265";
    }
    return nil;
}
static void nativeReport265(WCDGlobalGlassBar544 *state,UIViewController *page,UINavigationBar *bar,NSMutableString *out){
    // Diagnostics can be requested by a child list. Only the container owns the items.
    if(directoryKind633(addressBookKind558(page))){
        UIViewController *owner=addressBookNavOwner564(page);
        if(owner&&state.nav.topViewController==owner&&bar.topItem==owner.navigationItem)page=owner;
    }
    NSUInteger owned=0,visibleCount=0,interactive=0,painted=0,backup=0;
    if(page&&bar.window&&bar.topItem==page.navigationItem)for(unsigned side=0;side<2;side++){
        for(UIBarButtonItem *item in globalSideItems544(bar,side)){
            UIView *host=item.customView;
            if(!host||host.window!=bar.window||!isWithin(host,bar))continue;
            if(ownsNative265(globalItem544(state,item),item,bar.topItem))owned++;
            UIView *local=side&&returnPlusPage511(page)?tabBackup265(page,host):nil;
            if(local&&local.superview==host&&!local.hidden)backup++;
            if(!emptyBackgroundAPI513(item)||emptyBackgroundGet513(item)||!visible(host,bar))continue;
            visibleCount++;
            UIView *plate=tracePlate(host,bar);
            UIControl *control=globalForeground544(host)?:tabControl265(page,item,host);
            if(named(plate,@"UIPlatformGlassInteractionView")&&plate.userInteractionEnabled&&
               host.userInteractionEnabled&&control.userInteractionEnabled&&control.enabled)interactive++;
            if(homePlusNativeDraws(plate,host)||steadyBacking511(host,bar)==1)painted++;
        }
    }
    [out appendFormat:@"nativeFirst265 staged=%lu layoutBoundary=%lu repairs=%lu releases=%lu current=%lu visible=%lu interactive=%lu backing=%lu backup=%lu\n",
        (unsigned long)state.early265,(unsigned long)state.first265,(unsigned long)state.repairs265,
        (unsigned long)state.releases265,(unsigned long)owned,(unsigned long)visibleCount,
        (unsigned long)interactive,(unsigned long)painted,(unsigned long)backup];
}
