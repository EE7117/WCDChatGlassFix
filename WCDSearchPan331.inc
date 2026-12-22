// 聊天记录搜索在聊天信息页之上，本身并非导航栈中的一页。
// 只读取当前页面的 UI 归属，不寻找别的窗口或缓存上次搜索的代理。
static SEL searchPanAction331(void){return NSSelectorFromString(@"handlePanGesture:");}
static id objectGetter331(id receiver,NSString *key){
    SEL sel=NSSelectorFromString(key);
    Method m=class_getInstanceMethod(object_getClass(receiver),sel);
    if(!wcgReturnsObject(m)||method_getNumberOfArguments(m)!=2)return nil;
    return ((id(*)(id,SEL))objc_msgSend)(receiver,sel);
}
static id searchTarget331(UISearchController *search,UIViewController *owner,UIWindow *window){
    Class helper=NSClassFromString(@"MsgSearchHelper");
    if(!helper||!window||!owner||![search isKindOfClass:NSClassFromString(@"WCSearchController")]||
       search.viewIfLoaded.window!=window||!search.active||owner.viewIfLoaded.window!=window||
       search.isBeingDismissed||search.isBeingPresented||search.transitionCoordinator||
       owner.isMovingFromParentViewController||owner.transitionCoordinator||search.presentedViewController||
       search.viewIfLoaded.effectiveUserInterfaceLayoutDirection!=UIUserInterfaceLayoutDirectionLeftToRight)return nil;
    @try{
        id delegate=objectGetter331(search,@"wcSearchControllDelegate");
        id target=[delegate isKindOfClass:helper]?delegate:nil;
        if(!target&&[search.delegate isKindOfClass:helper])target=search.delegate;
        Ivar slot=class_getInstanceVariable(owner.class,"m_oMsgSearchHelper");
        if(slot&&ivar_getTypeEncoding(slot)&&ivar_getTypeEncoding(slot)[0]=='@'){
            id current=[owner valueForKey:@"m_oMsgSearchHelper"];
            if([current isKindOfClass:helper]){
                if(target&&current!=target)return nil;
                target=current;
            }
        }
        if(!target)return nil;
        Method m=class_getInstanceMethod(object_getClass(target),searchPanAction331());
        if(!m||method_getNumberOfArguments(m)!=3||!wcgArg(m,0,"@")||!wcgArg(m,1,":")||!wcgArg(m,2,"@"))return nil;
        char ret[8]={0};method_getReturnType(m,ret,sizeof(ret));if(strcmp(ret,"v"))return nil;
        id bar=objectGetter331(target,@"searchBar");
        if(bar&&bar!=search.searchBar&&bar!=objectGetter331(search,@"wcSearchBar"))return nil;
        if(target!=delegate&&target!=search.delegate&&!bar&&objectGetter331(target,@"m_delegate")!=owner)return nil;
        return target;
    }@catch(__unused NSException *exception){return nil;}
}
static CGPoint mirrorPoint331(CGPoint p,UIWindow *window,UIView *view){
    p.x=CGRectGetMinX(window.bounds)+CGRectGetMaxX(window.bounds)-p.x;
    return view?[view convertPoint:p fromView:window]:[window convertPoint:p toWindow:nil];
}
