#ifndef WCD_ENTRY_POLICY_265
#define WCD_ENTRY_POLICY_265
#include <math.h>
// A declared control can be wrapped before the navigation bar gets a
// window. A live control always needs both the current item and that bar.
enum { WCDWait265, WCDPrepare265, WCDRepair265, WCDKeep265 };
static inline unsigned wcdFirst265(int current,int staged,int attached,int inBar,
    int claimed,int hidden,int conflict,int tracking){
    if(conflict||(!current&&!staged)||(attached&&(!current||!inBar)))return WCDWait265;
    if(!hidden||tracking)return claimed?WCDKeep265:WCDWait265;
    return claimed?WCDRepair265:WCDPrepare265;
}
static inline int wcdExtent265(double w,double h,int detached){
    return (detached&&w==0&&h==0)||(w>=28&&w<=136&&h>=28&&h<=60);
}
// Match the single right-hand tab item. Do not claim the expanded search
// platter, the separate pull-down header, or a neighbour in a real group.
static inline int wcdTab265(int home,double w,double h,double cw,double ch){
    return w>=36&&w<=64&&h>=32&&h<=60&&cw>=(home?23:27)&&cw<=(home?32:36)&&
        ch>=(home?23:27)&&ch<=(home?32:36)&&fabs(cw-ch)<=2;
}
#endif
