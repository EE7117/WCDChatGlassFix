#ifndef WCD_PROFILE_POLICY_267
#define WCD_PROFILE_POLICY_267
#include <math.h>

// A set bit identifies a verified, originally separate button. Unknown
// getters and visible buttons belonging to someone else are left alone.
static inline unsigned wcdProfileShare267(int first,int second,int ownFirst,int ownSecond){
    if(first<0||second<0||!ownFirst||!ownSecond)return 0;
    return (!first?1u:0u)|(!second?2u:0u);
}

// A bar pass can attach the hosts. Only their common native subtree may
// be laid out from the outer post-layout boundary. Each pass is one-shot.
enum { WCDWait267, WCDBar267, WCDPlatter267 };
static inline unsigned wcdProfileLayout267(int current,int busy,int ready,int common,
        int inLayout,int barTried,int platterTried){
    if(!current||busy||ready)return WCDWait267;
    if(common&&!platterTried)return WCDPlatter267;
    if(!inLayout&&!barTried&&!platterTried)return WCDBar267;
    return WCDWait267;
}

// Only flat, substantial neutral paint on the two confirmed wrappers.
static inline int wcdProfileVeil267(double r,double g,double b,double a){
    return isfinite(r)&&isfinite(g)&&isfinite(b)&&a>=.50&&a<.95&&
        fmax(r,fmax(g,b))-fmin(r,fmin(g,b))<.035;
}
#endif
