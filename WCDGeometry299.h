#pragma once
#include <math.h>
#include <stdbool.h>
static inline bool wcdPair299(double a,double b,double h,double k,double gap,double dy){
    return a>=64&&a<=140&&fabs(a-h)<=3&&fabs(b-k)<=3&&fabs(b-a)<=3&&gap>=0&&gap<=24&&fabs(dy)<=3;
}
static inline bool wcdPublishMenu299(unsigned items,unsigned cancel,bool media,bool duplicate){
    return items>=2&&items<=8&&cancel==1&&media&&!duplicate;
}
static inline bool wcdContact299(double width,double height,double photo,double fx,double fy,double nx,double ny,double foot){
    return width>=140&&height>=64&&height<=185&&width>height&&photo>=26&&photo<=76&&
        fx>=-1&&fx<width*.36&&fy>=-1&&fy+photo<=foot+4&&foot>=height*.52&&foot<=height&&
        nx>=fx+photo-4&&nx<width&&ny>=fy-8&&ny<=fy+photo+3&&ny<foot;
}
static inline bool wcdInside299(double x,double y,double w,double h,double radius){
    if(!(x>=0&&y>=0&&x<=w&&y<=h&&radius>0))return false;
    double dx=fmax(0,radius-fmin(x,w-x)),dy=fmax(0,radius-fmin(y,h-y));
    return dx*dx+dy*dy<=radius*radius;
}
