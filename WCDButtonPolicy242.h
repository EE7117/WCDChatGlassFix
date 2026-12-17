// A control is eligible only after the existing navigation adapter has
// ruled out native materials, unread badges, foreign owners and group items.
#ifndef WCD_BUTTON_POLICY_242
#define WCD_BUTTON_POLICY_242
enum { WCDSkip242, WCDKeep242, WCDReveal242, WCDRelease242 };
static inline unsigned wcdBarPlan242(int page,int exact,int single,int supported,
                                     int occupied,int owned,int hidden){
    if(!page||!exact||!single||!supported||occupied)
        return owned?WCDRelease242:WCDSkip242;
    return hidden?WCDReveal242:WCDKeep242;
}
// The flag is a request. Use the existing compatible background until
// the real button is inside UIKit glass or already has its own material.
static inline int wcdNeedsBacking242(int owned,int allowed,int inGlass,int hasMaterial){
    return owned && allowed && !inGlass && !hasMaterial;
}
#endif
