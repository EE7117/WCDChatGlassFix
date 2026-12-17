#ifndef WCD_PROFILE_POLICY_266
#define WCD_PROFILE_POLICY_266
#include "WCDEntryPolicy264.h"
#include "WCDEntryPolicy265.h"

static inline int wcdProfileHost266(double w,double h,int detached){
    return (detached&&w==0&&h==0)||(fabs(w-48)<=.5&&fabs(h-44)<=.5);
}
static inline int wcdProfileJoined266(double pw,double ph,double ax,double ay,double aw,double ah,
                                     double bx,double by,double bw,double bh){
    return fabs(pw-104)<=.5&&fabs(ph-44)<=.5&&wcdProfileHost266(aw,ah,0)&&wcdProfileHost266(bw,bh,0)&&
        wcdJoined264(pw,ph,ax,ay,aw,ah,bx,by,bw,bh);
}

// A fresh claim owns a restoration. A repair only owns the change made
// this pass. Never write through an old repair after a token or host swap.
enum { WCDIgnore266, WCDStage266, WCDReused266, WCDDiscard266, WCDUndoRepair266 };
static inline unsigned wcdProfileFinish266(unsigned plan,int complete,int retained){
    if(plan==WCDPrepare265)return complete?WCDStage266:WCDDiscard266;
    if(plan!=WCDRepair265||!retained)return WCDIgnore266;
    return complete?WCDReused266:WCDUndoRepair266;
}
#endif
