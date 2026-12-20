#ifndef WCDNavigationPolicy281_h
#define WCDNavigationPolicy281_h

// The navigation transition and the material renderer have different lifetimes.
// Once landing starts, keep the proof valid only for the last matching return.
static inline int wcdReturn281(int same,int held,int landing,int newTransition,
                               int wide,int pressing) {
    return same && !wide && !pressing &&
        (landing ? !newTransition : held);
}
// A visible backup needs two committed samples. A hidden one must not
// flash on just to validate a fully painted native button a second time.
static inline int wcdYield281(int covered,int material,int aligned,int ready,int hidden){
    return covered && material && (hidden || (aligned && ready));
}
// Only a request that would undo a property actually leased by this
// plugin may be normalized. Do not claim a previously untouched property.
static inline int wcdRetain281(int pair,int share,int leased,int unchanged,
                               int foreground,int conflict,int tracking){
    return (!share||pair)&&leased&&unchanged&&foreground&&!conflict&&!tracking;
}
// A committed frame can still be dark after the model has already been
// restored. Match the same near-black event on both independent carriers.
static inline int wcdCarrier281(double model,double live){
    if(!(model>=0 && model<=1))return 0;
    if(model<=.10)return 1;
    return model>=.99 && live>=0 && live<=.10 ? 2 : 0;
}
static inline int wcdArtwork281(double w,double h,double cw,double ch,double iw,double ih,int fitted){
    double target=fitted?25:27;
    return w==48&&h==44&&cw==27&&ch==27&&iw==target&&ih==target;
}
#endif
