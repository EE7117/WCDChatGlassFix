#ifndef WCDHomePolicy282_h
#define WCDHomePolicy282_h
// The reference must come from the same native-only item. A navigation
// container can have full geometry and an empty, uncommitted presentation.
static inline int wcdMatch282(unsigned reference,unsigned observed,int landing,
                              int owned,int interactive,int aligned,int icon){
    return landing && owned && interactive && aligned && icon && reference && reference==observed;
}
// The source is still on screen during the push. A later unrelated chat,
// a different toolbar or a gesture must not inherit that permission.
enum { WCDPass282, WCDPush282, WCDSteady282 };
static inline int wcdGuard282(int same,int blocked,int pushing,int destination,
                              int landed,int current,int native){
    if(!same||blocked)return WCDPass282;
    if(pushing&&destination&&!landed)return WCDPush282;
    if(!pushing&&landed&&current&&native)return WCDSteady282;
    return WCDPass282;
}
#endif
