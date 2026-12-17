#ifndef WCD_FORWARD_RULES_212
#define WCD_FORWARD_RULES_212
// A visible head starts a native sender run. A missing head is a boundary,
// never a reason to stitch two unidentified messages together.
enum { WCDRecordLimit212=7 };
static inline long forwardStart212(long row,int continuation,long previousStart) {
    if(!continuation||previousStart<0||previousStart>=row||row-previousStart>=WCDRecordLimit212)return row;
    return previousStart;
}
static inline int forwardPreviewSize212(double w,double h,double parentWidth,double parentHeight){
    return w>=40&&h>=40&&w<=parentWidth+2&&h<=parentHeight+2;
}
static inline int recordInner216(double w,double h,double width,double height){
    return w>=104 && w>=width*.42 && w<=width+10 && h>=height-6 && h<=height+4;
}
static inline int recordTailMatches216(double x,double y,double w,double h,double width,double end,double viewport){
    return x>=-1&&x<=1&&y>=end-1&&y<=end+1&&w>=width-1&&w<=width+1&&
           viewport>0&&h>=viewport*.5&&h<=viewport*1.5;
}
#endif
