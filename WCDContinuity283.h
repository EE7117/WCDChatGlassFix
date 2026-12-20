#ifndef WCD_CONTINUITY_283
#define WCD_CONTINUITY_283
// Match NSProcessInfoThermalState without importing UIKit in the policy tests.
enum { WCDOff283, WCDLight283, WCDFull283 };
static inline int wcdWork283(long thermal,int lowPower){
    if(lowPower||thermal<0||thermal>=3)return WCDOff283;
    return thermal==2?WCDLight283:WCDFull283;
}
// Detached preparation and finishing are distinct short intervals. A
// cancelled swipe must not extend protection to the visible chat.
static inline int wcdIncoming283(int held,int finishing,int landing,int attached,
                                 int atDestination,int expectedTop,int owner){
    if(!owner||!expectedTop||landing)return 0;
    if(finishing)return atDestination&&attached;
    return held&&!attached;
}
// Under thermal pressure the first verification stays on the original
// backup until the actual single plate and the icon have settled together.
static inline int wcdStable283(int covered,int ownership,int interactive,
                               int geometry,int icon,int landing,int hidden){
    return covered&&ownership&&interactive&&geometry&&icon&&(landing||hidden);
}
#endif
