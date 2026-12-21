#pragma once
#include <stdbool.h>
#include <math.h>

// All rectangles are in the reader row, never screen or table coordinates.
typedef struct { double x,y,w,h; } WCDServiceBox301;
static inline bool serviceValid301(WCDServiceBox301 a){
    return isfinite(a.x)&&isfinite(a.y)&&isfinite(a.w)&&isfinite(a.h)&&a.w>0&&a.h>0;
}
static inline bool serviceBacking301(WCDServiceBox301 row,WCDServiceBox301 card){
    if(!serviceValid301(row)||!serviceValid301(card))return false;
    double left=card.x-row.x,right=row.w-left-card.w;
    double top=card.y-row.y,tail=row.h-top-card.h;
    return left>=4&&right>=4&&fabs(left-right)<=4&&card.w>=row.w*.60&&
           top>=-1&&top<=24&&tail>=-1&&tail<=36&&card.h>=88;
}
static inline bool serviceCover301(WCDServiceBox301 card,WCDServiceBox301 cover){
    return serviceValid301(card)&&serviceValid301(cover)&&
           fabs(cover.x-card.x)<=2&&fabs(cover.w-card.w)<=3&&
           fabs(cover.y-card.y)<=2&&cover.h>=44&&card.h-cover.h>=26;
}
static inline bool serviceTitle301(WCDServiceBox301 card,WCDServiceBox301 cover,WCDServiceBox301 text){
    return serviceCover301(card,cover)&&serviceValid301(text)&&text.h>=10&&
           text.x>=card.x-1&&text.x+text.w<=card.x+card.w+1&&
           text.y>=cover.y+cover.h-1&&text.y+text.h<=card.y+card.h+2;
}
