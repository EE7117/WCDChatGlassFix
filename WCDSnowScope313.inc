// A controller shown over the current context can leave the old controller's
// view attached and opaque. Window membership alone is not evidence of a rim.
@interface WCDSnowSearch313 : NSObject
@property(nonatomic,weak) UISearchController *search;
@property(nonatomic,weak) UIViewController *source;
@end
@implementation WCDSnowSearch313 @end
static NSMapTable<UIWindow *,WCDSnowSearch313 *> *wsSearch313;
static unsigned long wsCovered313,wsPages313;
static void wsNoteSearch313(UISearchController *search,BOOL on){
    UIWindow *w=search.viewIfLoaded.window;
    if(!on){
        for(UIWindow *key in wsSearch313.keyEnumerator.allObjects)
            if([wsSearch313 objectForKey:key].search==search)[wsSearch313 removeObjectForKey:key];
        return;
    }
    if(!w||search.isBeingDismissed||search.viewIfLoaded.hidden)return;
    if(!wsSearch313)wsSearch313=[NSMapTable weakToStrongObjectsMapTable];
    WCDSnowSearch313 *note=[wsSearch313 objectForKey:w];
    if(note.search!=search){
        note=[WCDSnowSearch313 new];note.search=search;
        [wsSearch313 setObject:note forKey:w];
    }
    if(!note.source){
        UIViewController *owner=search.presentingViewController;
        if([owner isKindOfClass:UINavigationController.class])owner=((UINavigationController *)owner).topViewController;
        note.source=owner.navigationController?owner:[wsNavigation292 objectForKey:w].topViewController;
    }
}
static BOOL wsCovers313(UIViewController *page,UIWindow *window){
    UIView *v=page.viewIfLoaded;
    if(!v||v.window!=window||v.hidden||v.alpha<.01||[page isKindOfClass:UIAlertController.class])return NO;
    CGSize a=v.bounds.size,b=window.bounds.size;
    return a.width>=.92*b.width&&a.height>=.86*b.height;
}
static UIViewController *wsFront313(UIWindow *window,UIViewController *root,UINavigationController *nav){
    UIViewController *top=nav.topViewController;
    if(!nav.viewIfLoaded.window||nav.viewIfLoaded.window!=window)top=nil;
    UIViewController *page=top?:root;
    UIViewController *modal=page.presentedViewController?:root.presentedViewController;
    // Prefer the selected tab over a bar cached from another, still attached tab.
    if([root isKindOfClass:UITabBarController.class]){
        UIViewController *selected=((UITabBarController *)root).selectedViewController;
        if(selected&&selected!=nav&&selected!=top&&selected.viewIfLoaded.window==window&&
           ![nav.viewIfLoaded isDescendantOfView:selected.viewIfLoaded])page=selected;
        modal=page.presentedViewController?:root.presentedViewController;
    }
    WCDSnowSearch313 *note=[wsSearch313 objectForKey:window];
    // UIKit may keep the previous search presented while pushing a result.
    if(top&&note.source&&note.source!=top&&modal==note.search)modal=nil;
    // With nested full-screen presentations the intermediate presenter's
    // view may have been detached by UIKit. Do not load it to find its child.
    for(int i=0;modal&&modal.viewIfLoaded.window!=window&&i<6;i++){
        UIViewController *next=modal.presentedViewController;
        if(!next||next==modal)break;
        modal=next;
    }
    if(modal!=nav&&modal!=page&&wsCovers313(modal,window))page=modal;
    UISearchController *search=note.search;
    if(search&&(!top||!note.source||note.source==top)&&wsCovers313(search,window)&&
       (page==top||page==root||page==search))page=search;
    for(int i=0;i<6;i++){
        UIViewController *next=page.presentedViewController;
        if(!wsCovers313(next,window))next=nil;
        if(!next&&[page isKindOfClass:UINavigationController.class])
            next=((UINavigationController *)page).topViewController;
        if(!next&&[page isKindOfClass:UITabBarController.class])
            next=((UITabBarController *)page).selectedViewController;
        if(!next||next==page||next.viewIfLoaded.window!=window)break;
        page=next;
    }
    return page;
}
// Prefer the original canvas for pushes/tabs. A separately presented
// navigation stack lives outside that canvas. Its outer loaded controller
// owns both the visible page and the navigation bar. No window overlay.
static UIView *wsHost316(UIWindow *window,UIViewController *front){
    UIView *base=window.rootViewController.viewIfLoaded;
    if(!window||!base)return nil;
    UIView *fallback=base.window==window?base:nil;
    UIView *body=front.viewIfLoaded;
    if(body.window!=window||body==base||[body isDescendantOfView:base])return fallback;
    UIViewController *outer=front;
    for(int i=0;i<8;i++){
        UIViewController *parent=outer.parentViewController;
        if(!parent||parent==outer||parent.viewIfLoaded.window!=window||
           ![body isDescendantOfView:parent.viewIfLoaded])break;
        outer=parent;
    }
    UIView *host=outer.viewIfLoaded;
    if(!wsCovers313(outer,window)||[host isKindOfClass:UIScrollView.class]||
       outer.modalPresentationStyle==UIModalPresentationPopover)return fallback;
    // A non-full sheet or an alert must never acquire the canvas.
    if(host.bounds.size.height<window.bounds.size.height*.95||
       host.bounds.size.width<window.bounds.size.width*.95)return fallback;
    return host;
}
static BOOL wsOwns313(UIView *v,UIViewController *page,UIView *root){
    if(!v||v.window!=root.window)return NO;
    UIView *body=page.viewIfLoaded;
    if(body&&(body==root||[v isDescendantOfView:body]))return YES;
    // Search overlays never inherit their presenter's navigation or tab bar.
    if(body&&![page isKindOfClass:UISearchController.class]){
        UINavigationController *nav=page.navigationController;
        if(nav.isViewLoaded&&nav.topViewController==page&&!nav.isNavigationBarHidden&&
           [v isDescendantOfView:nav.navigationBar])return YES;
        UITabBarController *tabs=page.tabBarController;
        if(tabs.isViewLoaded&&!page.hidesBottomBarWhenPushed&&!tabs.tabBar.hidden&&
           [v isDescendantOfView:tabs.tabBar])return YES;
    }
    wsCovered313++;
    return NO;
}
