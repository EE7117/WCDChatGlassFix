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

// The bar can return its empty background, a 1pt title alignment slot or a
// full-size UIKit/SwiftUI layout view. None alone identifies a user action.
typedef enum {
    WCDTitleAllow304, WCDTitleMenu304, WCDTitleControl304,
    WCDTitleScroll304, WCDTitleGesture304
} WCDTitleDecision304;

typedef struct {
    bool control, shared, gesture, scroll, menu;
    bool systemLayout, alignment, appInteraction;
} WCDTitleNode304;

static inline bool wcdTitleFull304(double dx,double dy,double w,double h,double bw,double bh){
    return bw>0&&bh>0&&fabs(dx)<=1&&fabs(dy)<=1&&fabs(w-bw)<=1&&fabs(h-bh)<=1;
}

// The menu of the actual navigation item and concrete UIControls have
// priority. A gesture shared with the material stays on the responder path.
static inline WCDTitleDecision304 wcdTitleDecision304(WCDTitleNode304 node){
    bool layout=(node.systemLayout||node.alignment)&&!node.appInteraction;
    if(!wcdTitleKeep303(node.control,node.shared,node.gesture&&!layout,node.scroll,node.menu&&!layout))
        return WCDTitleAllow304;
    if(node.control)return WCDTitleControl304;
    if(node.scroll&&!node.shared)return WCDTitleScroll304;
    if(node.menu&&!layout)return WCDTitleMenu304;
    return WCDTitleGesture304;
}
