#pragma once
#include <stdbool.h>
#include <math.h>

// Test only the painted capsule, never the bounding rectangle of a wide
// navigation bar or the often 1pt-wide title alignment slot.
static inline bool wcdTitleHit303(double width,double height,double x,double y){
    if(!(isfinite(width)&&isfinite(height)&&width>0&&height>0&&
         x>=0&&y>=0&&x<=width&&y<=height))return false;
    double r=(width<height?width:height)*.5;
    double dx=r-(x<width-x?x:width-x),dy=r-(y<height-y?y:height-y);
    if(dx<0)dx=0;
    if(dy<0)dy=0;
    return dx*dx+dy*dy<=r*r;
}

// A gesture on a common ancestor still receives the original touch.
// Any private branch with an action or any real control owns its point.
static inline bool wcdTitleKeep303(bool control,bool shared,bool gesture,bool scroll,bool menu){
    return control||menu||(!shared&&(gesture||scroll));
}
