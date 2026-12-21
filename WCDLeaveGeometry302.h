#pragma once
#include <math.h>
#include <stdbool.h>

typedef struct { double x,y,w,h; } WCDLeaveRect302;
static inline bool leaveInside302(WCDLeaveRect302 box,WCDLeaveRect302 item){
    return isfinite(item.x)&&isfinite(item.y)&&isfinite(item.w)&&isfinite(item.h)&&
        item.w>0&&item.h>0&&item.x>=box.x-1&&item.y>=box.y-1&&
        item.x+item.w<=box.x+box.w+1&&item.y+item.h<=box.y+box.h+1;
}
// Keep all four native rows, including the checkbox. Never shrink a hit area
// or truncate a long group name just to make the glass fit a narrow window.
static inline bool leaveGeometry302(WCDLeaveRect302 sheet,double safeWidth,double safeHeight,
    WCDLeaveRect302 title,WCDLeaveRect302 note,WCDLeaveRect302 check,
    WCDLeaveRect302 cancel,WCDLeaveRect302 exitButton,WCDLeaveRect302 *result){
    if(!result||!isfinite(safeWidth)||!isfinite(safeHeight)||
       !leaveInside302(sheet,title)||!leaveInside302(sheet,note)||!leaveInside302(sheet,check)||
       !leaveInside302(sheet,cancel)||!leaveInside302(sheet,exitButton))return false;
    if(title.y+title.h>note.y+1||note.y+note.h>check.y+1||
       check.y+check.h>fmin(cancel.y,exitButton.y)+1||
       cancel.x+cancel.w>exitButton.x||fabs(cancel.y-exitButton.y)>3||
       fabs(cancel.h-exitButton.h)>3||cancel.h<32||exitButton.h<32||check.h<18)return false;
    double center=sheet.x+sheet.w*.5,half=137;
    WCDLeaveRect302 rows[]={title,note,check,cancel,exitButton};
    for(unsigned i=0;i<5;i++){
        double extent=fmax(center-rows[i].x,rows[i].x+rows[i].w-center);
        half=fmax(half,ceil(extent+(i<2?18:14)));
    }
    double top=title.y-22,bottom=fmax(cancel.y+cancel.h,exitButton.y+exitButton.h)+16;
    WCDLeaveRect302 box={center-half,top,half*2,bottom-top};
    if(!leaveInside302(sheet,box)||box.w+20>safeWidth||box.h+24>safeHeight)return false;
    *result=box;
    return true;
}
static inline double confirmationOffset302(double source,double center,double content,double pivot,double scale){
    return source-center-scale*(content-pivot);
}
