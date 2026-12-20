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
    bool reaim=delta>.085/fmax(1,speed);
    bool due=batch%(speed>1.8?2:3)==0||f->until<=w->time+.07||delta*speed>.19;
    return *birth||jump||f->speed!=speed||w->time>=f->until||(reaim&&due);
}
static inline void wsPredict292(WSFlight292 *f,WSPath292 *path,const WSParticle *flake,
                                const WSWorld *w,int slot){
    WSParticle p=*flake;
    // Renew in staggered batches. Shorter horizons under tilt reduce divergence.
    int knots=7+slot%7;
    if(fabs(w->tilt)>.03||w->config.speed>1.8)knots=4+slot%4;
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
    path->angle=p.rotation;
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
enum { WS293_NONE, WS293_INPUT, WS293_SIDE, WS293_TOOL };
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
#endif
