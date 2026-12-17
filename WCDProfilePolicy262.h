#ifndef WCD_PROFILE_POLICY_262
#define WCD_PROFILE_POLICY_262
// The right pair is two independent UIKit platters, never a group to split.
static inline int wcdProfileSide262(unsigned count,int right,int matches,int separate,int grouped){
    return matches&&!grouped&&(count==1||(count==2&&right&&separate));
}
static inline int wcdProfileGeometry262(double width,double height,double pw,double ph){
    return width>=28&&width<=136&&height>=28&&height<=60&&
        pw>=width-4&&pw<=width+10&&ph>=height-4&&ph<=height+10;
}
// Keep a watch even when the tag row starts transparent. Only restore
// our clear paint if neither the view nor the layer has since been repainted.
enum { WCDWatch262, WCDClear262, WCDRestore262, WCDLeave262 };
static inline unsigned wcdTagPaint262(int active,int painted,int saved){
    if(active)return painted?WCDClear262:WCDWatch262;
    return saved&&!painted?WCDRestore262:WCDLeave262;
}
#endif
