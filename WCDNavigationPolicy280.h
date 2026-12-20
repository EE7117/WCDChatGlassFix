#ifndef WCDNavigationPolicy280_h
#define WCDNavigationPolicy280_h

// A layout callback can run many times in the same transaction. The second
// observation must come from a later pass, on the same presentation source.
enum { WCDReset280, WCDPrime280, WCDWait280, WCDReady280 };
static inline int wcdProof280(int valid,int same,int later,double elapsed){
    if(!valid)return WCDReset280;
    if(!same||!(elapsed>=0))return WCDPrime280;
    return later&&elapsed>=1.0/120.0?WCDReady280:WCDWait280;
}
// A border, shadow, filter on an empty wrapper or a transparent child
// must not qualify the entire backing.
static inline int wcdMaterial280(double opacity,double width,double height,int pixels,int backdrop,double fill){
    return opacity>=.97&&opacity<=1&&width>=.90&&height>=.90&&(pixels||backdrop||fill>.01);
}
// Never move the expiry when UIKit drops a key during the same blackout.
static inline double wcdBridge280(double now,double end,int active){
    if(active)return 0;
    if(end<=0)return .15;
    double remaining=end-now;
    return remaining>0&&remaining<=.15?remaining:0;
}
#endif
