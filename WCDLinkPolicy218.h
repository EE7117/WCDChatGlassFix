// The original sheet, not a recent-tap timer, owns a suspended chooser.
#ifndef WCD_LINK_POLICY_218
#define WCD_LINK_POLICY_218
enum { LinkLeave218, LinkWait218, LinkKeep218, LinkShow218, LinkRelease218 };
// Presentation continuity and permission to dispatch an action are separate.
// A popover may occupy a UIKit presentation window in the same scene.
static int linkAttached219(int originalScene,int originalOwner,int presented,int liveView,
                           int differentPresenter,int differentScene,int dismissing){
    return originalScene&&originalOwner&&presented&&!differentPresenter&&!differentScene&&
           !dismissing&&liveView;
}
static int linkDecision218(int owned,int closing,int delivered,int active,int valid,
                           int attached,int detached,int retry){
    if(!owned||closing||delivered)return LinkLeave218;
    if(!active)return LinkWait218;
    if(attached&&!detached)return LinkKeep218;
    if(valid&&detached&&!attached)return LinkShow218;
    return retry?LinkWait218:LinkRelease218;
}
// A confirmed outside dismissal can close only its own native chooser.
// No chat visibility, message position or browser action participates here.
enum { LinkCancelStop220, LinkCancelWait220, LinkCancelOriginal220,
       LinkCancelRebound220, LinkCancelLayout220, LinkCancelReturn220 };
static int linkCancelDecision220(int sameOwner,int active,int original,int replacement,int retried){
    if(!sameOwner)return LinkCancelStop220;
    if(!active)return LinkCancelWait220;
    if(original)return LinkCancelOriginal220;
    if(replacement)return LinkCancelRebound220;
    return retried?LinkCancelReturn220:LinkCancelLayout220;
}
#endif
