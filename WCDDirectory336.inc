// Observe the release before the original window handler can make a sheet
// key. No recognizer or menu is attached to either real navigation button.
static void directoryTouch336(UIWindow *window,UITouch *touch){
    if(@available(iOS 17.4,*)){}else return;
    if(!On176(G_contacts_brands)||!touch||touch.window!=window||window.hidden||
       touch.phase!=UITouchPhaseEnded||UIAccessibilityIsReduceTransparencyEnabled())return;
    CGPoint point=[touch locationInView:window];
    if(point.x<CGRectGetMidX(window.bounds)||point.y>window.safeAreaInsets.top+90)return;
    UIView *node=touch.view;
    for(unsigned i=0;node&&i<16&&![node isKindOfClass:UINavigationBar.class];i++)node=node.superview;
    if(![node isKindOfClass:UINavigationBar.class])return;
    UINavigationBar *navBar=(id)node;
    UINavigationController *nav=navForBar(navBar);
    UIViewController *page=nav.topViewController;
    UIWindowScene *scene=window.windowScene;
    if(!scene||scene.activationState!=UISceneActivationStateForegroundActive||
       !directoryPage336(page)||nav.navigationBar!=navBar||navBar.topItem!=page.navigationItem||
       nav.transitionCoordinator||directoryNavHeld639(page)||page.presentedViewController)return;
    NSArray<UIBarButtonItem *> *items=page.navigationItem.rightBarButtonItems;
    if(!directorySide285(items,YES))return;
    UIView *a=items.firstObject.customView,*b=items.lastObject.customView;
    if(a.window!=window||b.window!=window||!isWithin(a,navBar)||!isWithin(b,navBar))return;
    CGRect left=[a convertRect:a.bounds toView:window],right=[b convertRect:b.bounds toView:window];
    if(!goodRect(left)||!goodRect(right)||fabs(CGRectGetMidX(left)-CGRectGetMidX(right))<20)return;
    BOOL useA=CGRectGetMidX(left)>CGRectGetMidX(right);
    UIView *host=useA?a:b;
    UIButton *source=(id)declaredControl265(host);
    CGRect slot=useA?left:right;
    if(![source isKindOfClass:UIButton.class]||!source.enabled||source.menu||
       !CGRectContainsPoint(CGRectInset(slot,-9,-6),point)||
       fabs(point.x-CGRectGetMidX(slot))>=fabs(point.x-CGRectGetMidX(useA?right:left)))return;
    WCDForwardChoice310 *old=objc_getAssociatedObject(scene,&MultiForwardKey310);
    if(old.buttons&&old.sheet&&!old.sheet.hidden)return;
    [old restore];
    WCDForwardChoice310 *menu=[WCDForwardChoice310 new];
    menu.directory336=YES;menu.directoryPage336=page;menu.bar=navBar;
    menu.source=source;menu.scene=scene;menu.base=window;
    menu.release312=CACurrentMediaTime();menu.deadline=menu.release312+.85;
    objc_setAssociatedObject(scene,&MultiForwardKey310,menu,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    directoryTap336++;
    mfFind312(menu,0);
    __weak WCDForwardChoice310 *weak=menu;
    dispatch_after(dispatch_time(DISPATCH_TIME_NOW,850*NSEC_PER_MSEC),dispatch_get_main_queue(),^{
        if([weak owned]&&!weak.buttons)[weak restore];
    });
}
static void searchReport336(NSMutableString *out,UIViewController *page){
    UIView *bar=page.class==NSClassFromString(@"SettingSearchViewController")?remarkChild538(page.viewIfLoaded,@"WCSearchBar"):nil;
    WCDDirect336 *entry=bar?objc_getAssociatedObject(bar,&DirectBar336):nil;
    WCDHeaderBase336 *header=objc_getAssociatedObject(page,&HeaderBase336);
    UIView *leaf=header.shared?header.muted.firstObject:nil;
    [out appendFormat:@"search337 settings=%lu reuse=%lu restored=%lu field=%@ cancel=%@ canvases=%lu bands=%lu released=%lu shared=%d clear=%d muted=%d\n",
        (unsigned long)settingsMount337,(unsigned long)settingsReuse337,(unsigned long)settingsRestore337,
        entry.field.window?NSStringFromClass(entry.field.class):@"-",
        entry.cancel.surface.window?NSStringFromClass(entry.cancel.surface.class):@"-",
        (unsigned long)canvas337,(unsigned long)bandHits337,(unsigned long)canvasRestores337,header.shared,
        header.shared&&[header.bar.backgroundColor isEqual:UIColor.clearColor]&&[header.shell.backgroundColor isEqual:UIColor.clearColor],
        leaf.window&&leaf.layer.opacity==0];
    WCDAmountPad336 *pad=objc_getAssociatedObject(page,&AmountPadKey336);
    [out appendFormat:@"amount338 live=%d attached=%d owner=%@ host=%@ size=%@ slots=%04x hosted=%lu reused=%lu held=%lu reordered=%lu missing=%lu sizeMiss=%lu gridMiss=%lu errors=%lu\n",
        pad.glass.superview!=nil,pad.glass.window!=nil,NSStringFromClass(pad.pad.class)?:@"-",
        NSStringFromClass(pad.host.class)?:@"-",NSStringFromCGSize(pad.pad.bounds.size),pad.slots,
        (unsigned long)padHosted338,(unsigned long)padReused338,(unsigned long)padHeld338,
        (unsigned long)padRelayout338,(unsigned long)padMissing338,(unsigned long)padSize338,
        (unsigned long)padGrid338,(unsigned long)padErrors338];
    [out appendFormat:@"amount336 pads=%lu keys=%lu unavailable=%lu restored=%lu\n",
        (unsigned long)padViews336,(unsigned long)padKeys336,(unsigned long)padMiss336,(unsigned long)padRestores336];
    [out appendFormat:@"search336 directory=%lu taps=%lu menus=%lu selected=%lu categories=%lu settings=%lu held=%lu favorites=%lu\n",
        (unsigned long)brandTop336,(unsigned long)directoryTap336,(unsigned long)directoryPresent336,
        (unsigned long)directorySelected336,(unsigned long)categoryBase336,(unsigned long)settingFields336,
        (unsigned long)historyHolds336,(unsigned long)favoriteBase336];
}
