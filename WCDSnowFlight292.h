#ifndef WCD_SNOW_FLIGHT_292
#define WCD_SNOW_FLIGHT_292
#include "WCDSnowPhysics.h"

// CA gets a short linear spline, the solver retains the authoritative flake.
// Sampling the same recurrence keeps collision and presentation clocks aligned.
enum { WS292_STRIDE=5, WS292_KNOTS=14 };
typedef struct {
    double phase,until,tilt,speed,previousX,previousY;
    bool ready;
} WSFlight292;
typedef struct {
    double x[WS292_KNOTS], y[WS292_KNOTS], duration,angle;
    int count;
} WSPath292;
static inline bool wsReplan292(WSFlight292 *f,const WSParticle *p,const WSWorld *w,
                               bool reset,unsigned batch,bool *birth){
    *birth=reset||!f->ready||p->phase!=f->phase;
    bool jump=fabs(p->x-f->previousX)>w->width*.5||p->y<f->previousY;
    f->previousX=p->x;f->previousY=p->y;
    double delta=fabs(f->tilt-w->tilt),speed=w->config.speed;
    bool reaim=delta>(p->type==WSN_RAIN?.042:.085)/fmax(1,speed);
    bool due=batch%(speed>1.8?2:3)==0||f->until<=w->time+.07||delta*speed>.19;
    return *birth||jump||f->speed!=speed||w->time>=f->until||(reaim&&due);
}
static inline void wsPredict292(WSFlight292 *f,WSPath292 *path,const WSParticle *flake,
                                const WSWorld *w,int slot){
    WSParticle p=*flake;
    // Renew in staggered batches. Shorter horizons under tilt reduce divergence.
    int knots=7+slot%7;
    if(fabs(w->tilt)>.03||w->config.speed>1.8)knots=4+slot%4;
    if(p.type==WSN_RAIN)knots=(fabs(w->tilt)>.03||w->config.speed>1.8?3:5)+slot%3;
    path->count=knots+1;
    path->x[0]=p.x;path->y[0]=p.y;
    double time=w->time;
    for(int i=1;i<=knots;i++){
        for(int j=0;j<WS292_STRIDE;j++){
            time+=WSN_DT;
            wsMove292(&p,w->config.speed,w->tilt,time,wsBreeze292(time));
        }
        path->x[i]=p.x;path->y[i]=p.y;
    }
    path->duration=time-w->time;
    path->angle=p.type==WSN_RAIN?-atan2(path->x[1]-path->x[0],path->y[1]-path->y[0]):p.rotation;
    f->until=time-4*WSN_DT;
    f->phase=p.phase;f->tilt=w->tilt;f->speed=w->config.speed;f->ready=true;
}

// A top rim alone is eligible. A partially visible card whose top is off
// screen must not appear to have a ledge across the navigation area.
static inline bool wsRim292(double x,double y,double width,double height,double screenW,double screenH){
    return isfinite(x)&&isfinite(y)&&isfinite(width)&&isfinite(height)&&
        width>=18&&height>=18&&width<=screenW*1.35&&height<=screenH*4&&
        y>=0&&y<screenH&&x+width>=12&&x<=screenW-12&&
        !(width>=screenW*.96&&height>=screenH*.90);
}
static inline bool wsSameRim292(double x,double y,double width,double otherX,double otherY,double otherWidth){
    return fabs(y-otherY)<3.5&&fmin(x+width,otherX+otherWidth)-fmax(x,otherX)>=.85*fmin(width,otherWidth);
}
// Only inside the verified chat input bar. The host can span the whole
// screen, with a zero-bounds non-clipping group above the actual controls.
enum { WS293_NONE, WS293_INPUT, WS293_SIDE, WS293_TOOL, WS296_BOARD };
static inline int wsComposer293(double x,double y,double w,double h,double radius,
                                double barWidth,double barHeight,bool button,bool clipped){
    if(!(barWidth>0&&barHeight>0&&x>=-2&&x+w<=barWidth+2&&y>=-2&&
         y+h<=barHeight+2&&h>=27&&w>=27))return WS293_NONE;
    if(clipped&&radius>=10&&w>=barWidth*.37&&w>=1.18*h&&
       w<=barWidth+1&&fabs(x+w*.5-barWidth*.5)<barWidth*.18)return WS293_INPUT;
    if(button&&h<=76&&fabs(w-h)<.16*h&&barHeight-y-h<=10&&
       (x<=.35*w||barWidth-x-w<=.35*w))return WS293_SIDE;
    return WS293_NONE;
}

// Geometry of one sibling group in the chat bar's coordinate system. A
// transparent layout wrapper can have zero bounds and still place all the
// visible siblings. No assumption about the order or type of those hosts.
typedef struct { double x,y,w,h; } WSBox294;
typedef struct { int left,input,right,emoji; double radius; } WSRow294;
enum { WS294_CHILDREN=12 };
static inline bool wsRow294(const WSBox294 *boxes,int n,double width,double height,WSRow294 *row){
    if(n<3||n>WS294_CHILDREN||!(width>0&&height>0))return false;
    int left=-1,right=-1,input=-1;
    for(int j=0;j<n;j++){
        WSBox294 b=boxes[j];
        if(!(b.y>=-2&&b.y+b.h<=height+2&&b.y+b.h>=height-10&&
             b.x>=-2&&b.x+b.w<=width+2&&b.w>=27&&b.h>=27))continue;
        int *slot=NULL;
        if(b.h<=76&&fabs(b.w-b.h)<.16*b.h){
            if(b.x<=.35*b.w)slot=&left;
            else if(width-b.x-b.w<=.35*b.w)slot=&right;
        }else if(b.w>=.37*width&&fabs(b.x+b.w*.5-width*.5)<.14*width)slot=&input;
        if(slot){
            if(*slot>=0)return false; // two overlapping generations
            *slot=j;
        }
    }
    if(left<0||right<0||input<0)return false;
    WSBox294 a=boxes[left],b=boxes[input],c=boxes[right];
    double h=fmin(a.h,c.h),dl=b.x-a.x-a.w,dr=c.x-b.x-b.w;
    if(fabs(a.h-c.h)>.18*h||b.h<.82*h||dl<-.5||dr<-.5||dl>.55*h||
       fabs(a.y+a.h-b.y-b.h)>5||fabs(c.y+c.h-b.y-b.h)>5)return false;
    int emoji=-1;
    // In voice mode the emoji button leaves the field. Only accept a
    // separate, bottom-aligned peer occupying the gap before the plus.
    if(dr>.55*h){
        for(int j=0;j<n;j++){
            WSBox294 e=boxes[j];
            double before=e.x-b.x-b.w,after=c.x-e.x-e.w;
            if(!(fabs(e.w-e.h)<.16*e.h&&fabs(e.h-h)<=.18*h&&
                 fabs(e.y+e.h-c.y-c.h)<=5&&before>=0&&before<=.55*h&&
                 after>=0&&after<=.55*h))continue;
            if(emoji>=0)return false;
            emoji=j;
        }
        if(emoji<0)return false;
    }
    *row=(WSRow294){left,input,right,emoji,.5*fmin(h,b.h)};
    return true;
}

// Do not bridge the opening with a guessed full-width input while the
// newly separated button is being replaced or two generations overlap.
static inline bool wsShortField296(WSBox294 b,double width,double height){
    double d=width-b.x-b.w;
    return b.h>=27&&b.x>0&&b.w>=.37*width&&b.w>1.18*b.h&&
           fabs(b.y+b.h-height)<=5&&d>=1.55*b.x&&d<=2.45*b.x;
}
// A board can have a square outer layer and a rounded clipping content
// view. Missing radii mean a straight rim, never half the panel height.
static inline double wsBoardRadius296(double content,double outer){
    if(isfinite(content)&&content>0)return content;
    return isfinite(outer)&&outer>0?outer:0;
}

// Retain the three existing slot IDs when the emoji button separates.
enum { WS295_MAIN=1, WS295_LEFT, WS295_RIGHT, WS296_EMOJI };
static inline bool wsBottom295(double width,double height,WSBox294 strip,WSBox294 out[3]){
    // Full-width, bottom-aligned material strip measured in the bar. Only
    // infer the gutters when a hosting layer doesn't expose its children.
    double d=strip.h;
    if(!(isfinite(width)&&isfinite(height)&&isfinite(strip.y)&&d>=32&&d<=72&&
         width>=5*d&&fabs(strip.x)<1&&fabs(strip.w-width)<1&&strip.y>=-1&&
         fabs(strip.y+d-height)<1))return false;
    double inset=d+d/8;
    out[0]=(WSBox294){inset,strip.y,width-2*inset,d};
    out[1]=(WSBox294){0,strip.y,d,d};
    out[2]=(WSBox294){width-d,strip.y,d,d};
    WSRow294 row;
    return wsRow294(out,3,width,height,&row);
}
// Measured shortcut strip is a sibling of the verified glass input bar.
// This last resort is only for the single-line, two-tier arrangement.
static inline bool wsTier295(double w,double h,double top,double thickness,WSBox294 out[3]){
    double d=thickness*1.2, gap=h-d-top-thickness;
    if(!(top>=-1&&top<=thickness*.35&&gap>=thickness*.15&&gap<=thickness*.35))return false;
    return wsBottom295(w,h,(WSBox294){0,h-d,w,d},out);
}
static inline WSBox294 wsFit295(WSBox294 b,int part,double dw,double dh){
    if(part==WS295_MAIN){
        b.w+=dw;
        // The composing field expands upwards while the side controls stay
        // attached to the lower edge. Large layout changes are remeasured.
        double grow=fmax(-b.h+27,dh);
        b.h+=grow;b.y+=dh-grow;
    }else{
        if(part==WS295_RIGHT||part==WS296_EMOJI)b.x+=dw;
        b.y+=dh;
    }
    return b;
}
static inline bool wsMovie295(double w,double h,WSBox294 b){
    if(!(w>0&&h>0&&b.w>0&&b.h>0&&isfinite(b.x)&&isfinite(b.y)&&
         isfinite(b.w)&&isfinite(b.h)))return false;
    double x=fmin(w,b.x+b.w)-fmax(0,b.x),y=fmin(h,b.y+b.h)-fmax(0,b.y);
    return x>=.85*w&&y>=.20*h&&x*y>=.21*w*h;
}

// Snow lives above both pages. Intersect it with the departing page, then
// subtract a foreground destination. A pop has the opposite stacking order.
// Fail closed for ambiguous, detached or non-horizontal transitions.
typedef struct { double lo,hi; } WSSpan294;
static inline WSSpan294 wsExposed294(double width,WSBox294 src,WSBox294 dst,bool destinationAbove){
    WSSpan294 none={0,0};
    if(!(width>0&&isfinite(src.x)&&isfinite(dst.x)&&src.w>0&&dst.w>0&&
         isfinite(src.w)&&isfinite(dst.w)))return none;
    double lo=fmax(0,src.x),hi=fmin(width,src.x+src.w);
    if(destinationAbove&&dst.x<hi&&dst.x+dst.w>lo){
        if(dst.x<=lo)lo=dst.x+dst.w;
        else if(dst.x+dst.w>=hi)hi=dst.x;
        else return none;
    }
    return hi>lo?(WSSpan294){lo,hi}:none;
}

// The overlay commits on the next display update. Only advance a closing
// edge, and never extend into space not yet revealed during a reversal.
static inline WSSpan294 wsClosing294(WSSpan294 previous,WSSpan294 now){
    if(now.hi<=now.lo||previous.hi<=previous.lo)return now;
    double left=now.lo+fmax(0,now.lo-previous.lo);
    double right=now.hi-fmax(0,previous.hi-now.hi);
    return right>left?(WSSpan294){left,right}:(WSSpan294){0,0};
}

#endif
