// Use the concrete field and cancel tray as owners. During an interactive
// dismissal UIKit can move the search root or change its presenter first.
static char SettingsField336,FocusBusy336;
static NSHashTable<UISearchBar *> *settingsBars336;
static void settingsFieldClear336(UISearchBar *bar){
    WCGSettingsCards530 *state=objc_getAssociatedObject(bar,&SettingsField336);
    if(!state)return;
    historyCancelClear313(bar);
    commonRoomSearchClear542(state);
    [settingsBars336 removeObject:bar];
    objc_setAssociatedObject(bar,&SettingsField336,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
}
static BOOL settingsHint336(NSString *hint){
    return [hint isEqualToString:@"搜索设置项名称"]||[hint isEqualToString:@"搜尋設定項目名稱"]||
        [hint isEqualToString:@"搜尋設定項名稱"];
}
static BOOL settingsField336(UISearchBar *bar,UISearchController *search,UIViewController *page){
    if(!bar||!bar.window||bar.hidden||!NSThread.isMainThread)return NO;
    if(objc_getAssociatedObject(bar,&FocusBusy336))return YES;
    WCGSettingsCards530 *state=objc_getAssociatedObject(bar,&SettingsField336);
    UITextField *field=bar.searchTextField;
    BOOL owner=page&&page.class==NSClassFromString(@"NewSettingViewController");
    BOOL hint=settingsHint336(bar.placeholder)||settingsHint336(field.placeholder);
    UIButton *cancel=(id)remarkChild538(field.superview,@"UINavigationButton");
    BOOL showing=cancel&&!cancel.hidden&&cancel.alpha>.01;
    if((!owner&&!hint&&(!state||state.page566!=page))||!On176(G_me_settings)||!groupRoomAllowed545()||
       (!showing&&!field.isFirstResponder&&!bar.showsCancelButton&&!search.active)){
        settingsFieldClear336(bar);return NO;
    }
    if(!goodRect(field.bounds)||field.bounds.size.height<26||field.bounds.size.height>52||
       !isWithin(field,bar)||bar.bounds.size.width<180)return state!=nil;
    objc_setAssociatedObject(bar,&FocusBusy336,@YES,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    [CATransaction begin];[CATransaction setDisableActions:YES];
    @try{
        if(!state){
            state=[WCGSettingsCards530 new];state.roomSearchBar=bar;
            state.page566=page;state.keepReaderFieldGlass605=YES;state.lockField336=YES;
            if(!settingsBars336)settingsBars336=[NSHashTable weakObjectsHashTable];
            [settingsBars336 addObject:bar];
            objc_setAssociatedObject(bar,&SettingsField336,state,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
        }
        UIView *previous=state.roomSearchGlass;
        roomSearchFieldSync545(state,bar,field);
        if(!state.roomSearchGlass){settingsFieldClear336(bar);return NO;}
        if(!previous)settingFields336++;
        if(showing)historyPlace313(bar,field,search,cancel);
        else if(!search.isBeingDismissed)historyCancelClear313(bar);
        return YES;
    }@finally{
        [CATransaction commit];
        objc_setAssociatedObject(bar,&FocusBusy336,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    }
}
static BOOL settingsSearchController336(UISearchController *search){
    if(!search.isViewLoaded||!search.viewIfLoaded.window)return NO;
    UISearchBar *bar=search.searchBar;
    UIViewController *owner=search.presentingViewController;
    if([owner isKindOfClass:UINavigationController.class])owner=((UINavigationController *)owner).topViewController;
    if(!settingsHint336(bar.placeholder)&&!settingsHint336(bar.searchTextField.placeholder)&&
       owner.class!=NSClassFromString(@"NewSettingViewController")&&!objc_getAssociatedObject(bar,&SettingsField336))return NO;
    return settingsField336(bar,search,owner?:search);
}
static BOOL holdHistory336(BOOL enabled,BOOL owned,BOOL sameBar,BOOL visible,BOOL leaving,BOOL active){
    return enabled&&owned&&sameBar&&visible&&(leaving||active);
}
static BOOL historyRebind336(UISearchController *search,UISearchBar *bar){
    WCGSettingsCards530 *state=objc_getAssociatedObject(search,&GroupRoomSearchKey545);
    WCDHistoryGuide193 *work=state.history193;
    if(!work||!bar||!holdHistory336(On176(G_chat_search)&&groupRoomAllowed545(),
       work.search==search&&work.state==state,state.roomSearchBar==bar&&search.searchBar==bar,
       bar.window&&(!search.viewIfLoaded.window||bar.window==search.viewIfLoaded.window),
       search.isBeingDismissed||search.transitionCoordinator!=nil,search.active||groupRoomVisibleSearch545==search))return NO;
    UITextField *field=bar.searchTextField;
    if(work.updating||bar.hidden||!goodRect(field.bounds)||!isWithin(field,bar))return YES;
    work.updating=YES;
    [CATransaction begin];[CATransaction setDisableActions:YES];
    @try{
        roomSearchFieldSync545(state,bar,field);
        historyCancelSync313(bar,field,search);
        historyHolds336++;
    }@finally{[CATransaction commit];work.updating=NO;}
    return YES;
}

// Some entrances use WCSearchBar with a stack of real fields and action
// buttons instead of a UISearchController. Never claim its idle table proxy.
static char DirectBar336;
static NSUInteger settingsMount337,settingsReuse337,settingsRestore337;
// The 33 pt trailing stack item has a larger 57 pt native hit rectangle.
// Align the visual circle with the tray, keeping the editor's original width.
static CGRect settingsCancel337(CGRect input,CGRect tray,CGRect target,CGRect bounds){
    if(!goodRect(input)||!goodRect(tray)||!goodRect(target)||!goodRect(bounds))return CGRectNull;
    CGFloat size=input.size.height;
    CGFloat x=MIN(CGRectGetMaxX(bounds)-size,CGRectGetMidX(tray)-size*.5);
    CGFloat y=CGRectGetMinY(input);
    if(size<28||size>52||tray.size.width<20||tray.size.width>80||
       x<CGRectGetMaxX(input)+2||x<CGRectGetMinX(target)-1||x+size>CGRectGetMaxX(target)+1||
       y<CGRectGetMinY(target)-1||y+size>CGRectGetMaxY(target)+1||
       fabs(CGRectGetMidY(input)-CGRectGetMidY(tray))>2)return CGRectNull;
    return CGRectMake(x,y,size,size);
}
static NSHashTable<UIView *> *directBars336;
@interface WCDDirect336 : NSObject
@property(nonatomic,weak) UIView *plate;
@property(nonatomic,strong) UIView *field;
@property(nonatomic,strong) WCGSearchAction619 *back,*cancel;
@property(nonatomic) BOOL settings,dedicated;
- (void)clear;
@end
@implementation WCDDirect336
- (void)clear {
    [_back restore];[_cancel restore];[_field removeFromSuperview];
    if(_dedicated&&_field)settingsRestore337++;
    if(_plate)unsuppress(_plate);
    _back=nil;_cancel=nil;_field=nil;_plate=nil;
}
- (void)dealloc {[self clear];}
@end
static void directClear336(UIView *bar){
    WCDDirect336 *record=objc_getAssociatedObject(bar,&DirectBar336);
    if(record){
        [record clear];[directBars336 removeObject:bar];
        objc_setAssociatedObject(bar,&DirectBar336,nil,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    }
}
static BOOL directApply337(UIViewController *page,UIView *bar){
    WCDDirect336 *record=objc_getAssociatedObject(bar,&DirectBar336);
    if(!bar.window||bar.hidden||bar.superview!=page.viewIfLoaded||page.isBeingDismissed||
       bar.frame.origin.y>bar.window.safeAreaInsets.top+56||!groupRoomAllowed545()){
        if(record&&!page.isBeingDismissed)directClear336(bar);
        return NO;
    }
    UIView *row=remarkChild538(bar,@"UIStackView");
    UIView *stack=remarkChild538(row,@"UIStackView");
    UIView *editor=remarkChild538(stack,@"MMTagTextField")?:remarkChild538(stack,@"WeChat.WCSearchTextField");
    // On the standalone page MMTagTextField draws its prompt with a child
    // label. It need not expose a UITextField placeholder, especially while typing.
    BOOL dedicated=page.class==NSClassFromString(@"SettingSearchViewController");
    if(dedicated){
        if(!editor||editor.class!=NSClassFromString(@"MMTagTextField")||bar.class!=NSClassFromString(@"WCSearchBar"))return NO;
    }else if(![editor isKindOfClass:UITextField.class])return NO;
    BOOL settings=dedicated||page.class==NSClassFromString(@"NewSettingViewController")||
        settingsHint336(((UITextField *)editor).placeholder);
    BOOL brand=!settings&&directoryPage336(webSearchSource198(page));
    if((!brand&&!settings)||!On176(settings?G_me_settings:G_contacts_search)){
        directClear336(bar);return NO;
    }
    UIView *plate=groupMemberSearchPlate557(bar);
    if(!plate)for(UIView *v in stack.subviews){
        if(v.class!=UIView.class||v.hidden||v.subviews.count||!addressBookNeutral558(v)||
           !contactCardSameFrame566(v.frame,stack.bounds)||v.bounds.size.width<bar.bounds.size.width*.5)continue;
        if(plate)return NO;
        plate=v;
    }
    if(!plate||plate.subviews.count||plate.layer.contents||plate.layer.mask||plate.gestureRecognizers.count||
       plate.isAccessibilityElement||plate.bounds.size.height<28||plate.bounds.size.height>52)return NO;
    UIButton *back=nil,*cancel=nil;
    for(UIView *v in row.subviews){
        if(v.hidden||v.class!=NSClassFromString(@"MMBarItemCustomView"))continue;
        back=(id)remarkChild538(v,@"MMBarButton")?:back;
        cancel=(id)remarkChild538(v,@"MMNavigationAdaptiveButton")?:cancel;
    }
    if((settings&&![cancel isKindOfClass:UIButton.class])||(brand&&![back isKindOfClass:UIButton.class]))return NO;
    if(record&&(record.plate!=plate||record.settings!=settings||record.dedicated!=dedicated||
       record.field.superview!=bar||fabs(record.field.bounds.size.height-plate.bounds.size.height)>.5)){
        directClear336(bar);record=nil;
    }
    CGRect input=[plate convertRect:plate.bounds toView:bar];
    if(!goodRect(input)||!CGRectContainsRect(CGRectInset(bar.bounds,-1,-1),input))return NO;
    CGRect b=readerSearchActionFrame620(input,bar.bounds,NO);
    if(dedicated){
        if(back||plate.superview!=stack||cancel.superview.superview!=row)return NO;
        UIView *tray=cancel.superview;
        b=settingsCancel337(input,inRoot(tray,bar),inRoot(cancel,bar),bar.bounds);
        if(!goodRect(b))return record!=nil;
    }
    if(!record){
        if(!groupRoomNoExistingGlass545(bar,bar,56)||objc_getAssociatedObject(plate.layer,&SuppressKey))return NO;
        UIView *glass=wcgSearchStyleSurface573(input,input.size.height*.5,NULL);
        if(!glass)return NO;
        glass.tag=CardTag;
        record=[WCDDirect336 new];record.plate=plate;record.field=glass;record.settings=settings;record.dedicated=dedicated;
        objc_setAssociatedObject(bar,&DirectBar336,record,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
        if(!directBars336)directBars336=[NSHashTable weakObjectsHashTable];
        [directBars336 addObject:bar];
        [bar insertSubview:glass atIndex:0];
        suppress(plate,[NSMutableArray arrayWithCapacity:1]);
        if(settings)settingFields336++;else brandTop336++;
        if(dedicated)settingsMount337++;
    }else if(dedicated)settingsReuse337++;
    CGRect a=readerSearchActionFrame620(input,bar.bounds,YES);
    if(!back||!sides176()||!CGRectIntersectsRect(a,[back convertRect:back.bounds toView:bar]))back=nil;
    if(!cancel||!sides176()||!CGRectIntersectsRect(b,[cancel convertRect:cancel.bounds toView:bar]))cancel=nil;
    record.back=readerSearchActionSync334(record.back,back,bar,bar,a,YES,YES);
    record.cancel=readerSearchActionSync334(record.cancel,cancel,bar,bar,b,NO,YES);
    CGFloat start=record.back?CGRectGetMaxX(a)+5:CGRectGetMinX(input);
    CGFloat end=record.cancel&&!dedicated?CGRectGetMinX(b)-5:CGRectGetMaxX(input);
    if(end-start>=90){input.origin.x=start;input.size.width=end-start;}
    if(!CGRectEqualToRect(record.field.frame,input))record.field.frame=input;
    return YES;
}

static BOOL directBar336(UIViewController *page,UIView *bar){
    static __thread BOOL syncing;
    if(!bar||!NSThread.isMainThread)return NO;
    if(syncing)return YES;
    syncing=YES;
    [CATransaction begin];[CATransaction setDisableActions:YES];
    @try{return directApply337(page,bar);}
    @finally{[CATransaction commit];syncing=NO;}
}
static void settingsPage337(UIViewController *page){
    UIView *root=page.viewIfLoaded;
    if(!root.window||page.class!=NSClassFromString(@"SettingSearchViewController"))return;
    directBar336(page,remarkChild538(root,@"WCSearchBar"));
}
static void (*originalSettingsLayout337)(UIViewController *,SEL);
static void settingsLayout337(UIViewController *page,SEL selector){
    originalSettingsLayout337(page,selector);
    settingsPage337(page);
}

// NewSettingViewController can move a plain UISearchBar out of the table.
// Observe only an editor bearing its own settings prompt in that window.
// A hardware keyboard need not emit a keyboard-show notification.
static char SettingsWatch336;
@interface WCDSettingsWatch336 : NSObject
@property(nonatomic,weak) UIViewController *owner;
@property(nonatomic,weak) UISearchBar *activeBar;
@end
@implementation WCDSettingsWatch336
- (void)dealloc {[NSNotificationCenter.defaultCenter removeObserver:self];}
- (void)editing:(NSNotification *)note {
    if(!NSThread.isMainThread)return;
    UIViewController *page=_owner;
    UISearchBar *bar=_activeBar;
    if([note.name isEqualToString:UITextFieldTextDidEndEditingNotification]){
        if(bar&&bar.searchTextField==note.object){
            _activeBar=nil;
            if(!bar.showsCancelButton||!bar.window)settingsFieldClear336(bar);
            else dispatch_async(dispatch_get_main_queue(),^{
                if(!bar.searchTextField.isFirstResponder)settingsFieldClear336(bar);
            });
        }
        return;
    }
    if(!page||!On176(G_me_settings))return;
    if([note.name isEqualToString:UITextFieldTextDidBeginEditingNotification]){
        UITextField *field=note.object;
        if(![field isKindOfClass:UITextField.class]||field.secureTextEntry||!field.window||
           field.window!=page.viewIfLoaded.window||page.navigationController.topViewController!=page)return;
        UIView *v=field;
        for(unsigned n=0;v&&n<6&&![v isKindOfClass:UISearchBar.class];n++)v=v.superview;
        if(![v isKindOfClass:UISearchBar.class])return;
        bar=(id)v;
        if(bar.searchTextField!=field||(!settingsHint336(bar.placeholder)&&!settingsHint336(field.placeholder)))return;
        _activeBar=bar;
        __weak typeof(self) weak=self;
        dispatch_async(dispatch_get_main_queue(),^{
            if(weak.activeBar==bar&&field.isFirstResponder)settingsField336(bar,nil,weak.owner);
        });
    }
    if(bar.window&&bar.searchTextField.isFirstResponder)settingsField336(bar,nil,page);
}
@end
static void settingsWatch336(UIViewController *page){
    if(objc_getAssociatedObject(page,&SettingsWatch336))return;
    WCDSettingsWatch336 *watch=[WCDSettingsWatch336 new];watch.owner=page;
    objc_setAssociatedObject(page,&SettingsWatch336,watch,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    for(NSString *name in @[UITextFieldTextDidBeginEditingNotification,UITextFieldTextDidEndEditingNotification,
                           UIKeyboardDidShowNotification,UIKeyboardDidChangeFrameNotification])
        [NSNotificationCenter.defaultCenter addObserver:watch selector:@selector(editing:) name:name object:nil];
}
