#ifndef WCD_PRESS_POLICY_246
#define WCD_PRESS_POLICY_246
// A drag outside releases the visual, but tracking is retained for re-entry.
// A real cancellation or loss of the source retires the association.
enum { WCDStop246, WCDOutside246, WCDInside246 };
static inline unsigned wcdPress246(int current,int enabled,int visible,
                                   int tracking,int inside,int highlighted){
    if(!current||!enabled||!visible)return WCDStop246;
    if(tracking)return inside?WCDInside246:WCDOutside246;
    return highlighted?WCDInside246:WCDStop246;
}
static inline int wcdSingleRow246(double rowHeight,double cardHeight,int centered){
    return centered&&cardHeight>=32&&cardHeight<=112&&rowHeight>0&&
        rowHeight+4>=cardHeight&&cardHeight+12>=rowHeight;
}
#endif
