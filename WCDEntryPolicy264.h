#ifndef WCD_ENTRY_POLICY_264
#define WCD_ENTRY_POLICY_264
#include <math.h>

// Measured in the platter's own coordinates, independent of the push
// translation. A merged pair still has two separate controls and actions.
static inline int wcdJoined264(double pw,double ph,double ax,double ay,double aw,double ah,
                               double bx,double by,double bw,double bh){
    if(!(ph>=28&&ph<=60&&aw>=28&&aw<=136&&bw>=28&&bw<=136&&
         ah>=28&&ah<=60&&bh>=28&&bh<=60&&pw>=56&&pw<=292))return 0;
    double gap=ax<bx?bx-ax-aw:ax-bx-bw;
    return gap>=-.5&&gap<=16&&fabs(ay)<=2&&fabs(by)<=2&&fabs(ah-ph)<=2&&fabs(bh-ph)<=2&&
        fabs(ax<bx?ax:bx)<=2&&fabs((ax<bx?bx+bw:ax+aw)-pw)<=2;
}

// Prepare only a hidden, unclaimed item on a verified side. A detached
// item may be ready before UIKit asks for the bar's first layout. A live
// item is never modified while UIKit is arranging its descendants.
static inline int wcdEarly264(int hidden,int claimed,int fresh,int live,int arranging,int conflict){
    return hidden&&!claimed&&!conflict&&((fresh!=0)!=(live!=0))&& (!live||!arranging);
}
#endif
