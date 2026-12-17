// Only own deviations from the UIKit defaults. No gesture or animation state.
// Hidden and separate mean hidesSharedBackground and !sharesBackground.
#ifndef WCD_NATIVE_GLASS_239
#define WCD_NATIVE_GLASS_239
enum { WCDHidden239=1u, WCDSeparate239=2u };
typedef struct { unsigned show,restore,held; } WCDChanges239;
static inline WCDChanges239 wcdChanges239(unsigned held,unsigned current,unsigned requested){
    unsigned acquire=current&requested;
    unsigned release=held&~requested;
    return (WCDChanges239){acquire,release&~current,(held&requested)|acquire};
}
// A custom view on a multi-item group cannot set its own shared background.
static inline unsigned wcdRequest239(int recognized,int multi,int hidesAPI,int sharesAPI,int paired){
    if(!recognized||multi||!hidesAPI)return 0;
    return WCDHidden239|((paired&&sharesAPI)?WCDSeparate239:0u);
}
// Only the two confirmed button arrangements formerly covered by this
// plugin. A lone camera, an unrelated bar or a different pair stays native.
enum { WCDOther241, WCDMM241, WCDButton241 };
static inline int wcdPair241(int album,unsigned first,unsigned last){
    if(album)return first==WCDMM241&&last==WCDMM241;
    return (first==WCDMM241&&last==WCDButton241)||(first==WCDButton241&&last==WCDMM241);
}
#endif
