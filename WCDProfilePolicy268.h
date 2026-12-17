#ifndef WCD_PROFILE_POLICY_268
#define WCD_PROFILE_POLICY_268
#include "WCDEntryPolicy265.h"

// Bits describe UIKit properties whose value is YES. Each item owns only
// the flags it actually cleared, including a pre-existing visibility lease.
enum { WCDShares268=1u, WCDHides268=2u };
static inline int wcdProfileHost268(double w,double h,int preparing){
    // Before layout a custom view can still have its icon's intrinsic size.
    return preparing?(wcdExtent265(w,h,1)&&w<=64):(fabs(w-48)<=.5&&fabs(h-44)<=.5);
}
static inline unsigned wcdProfileFlags268(int shares,int hides){
    return (shares?WCDShares268:0u)|(hides?WCDHides268:0u);
}
static inline int wcdProfileRestore268(unsigned changed,unsigned flag,int current,int owner){
    return owner&&!current&&(changed&flag)!=0;
}
static inline unsigned wcdIndependent268(int a,int b,int joined){
    return joined?0u:(unsigned)!!a+(unsigned)!!b;
}
#endif
