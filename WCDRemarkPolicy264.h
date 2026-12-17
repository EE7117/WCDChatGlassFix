#ifndef WCD_REMARK_POLICY_264
#define WCD_REMARK_POLICY_264
// An image or rendered contents belongs to the user or the application.
// Only an empty, full-size sibling of the prompt may lose its plain fill.
static inline int wcdBlank264(int fillsTile,int children,int image,int highlighted,int animated,int contents){
    return fillsTile&&!children&&!image&&!highlighted&&!animated&&!contents;
}
static inline int wcdRefresh264(unsigned expected,unsigned held,unsigned changed,unsigned paint){
    return changed||paint||expected!=held;
}
#endif
