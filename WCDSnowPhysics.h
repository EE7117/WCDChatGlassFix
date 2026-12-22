// Independent fixed-step snow simulation. Screen points, y down, mass in pt².
// No UIKit, allocations, random global state or wall-clock reads.
#ifndef WCD_SNOW_PHYSICS_H
#define WCD_SNOW_PHYSICS_H
#include <math.h>
#include <stdbool.h>
#include <stdint.h>
#include <string.h>

enum { WSN_FLAKES=192, WSN_DEBRIS=128, WSN_COUNT=WSN_FLAKES+WSN_DEBRIS,
       WSN_SURFACES=24, WSN_BINS=1024 };
enum { WSN_GRAIN, WSN_PUFF, WSN_CRYSTAL, WSN_SOFT, WSN_CHIP, WSN_RAIN, WSN_DRIP };
enum { WS297_SNOW, WS297_RAIN, WS297_MIXED };
enum { WS297_BEADS=24, WS298_SPLASHES=3, WS298_JETS=3 };
// Brief surface-local highlights never occupy a physics/debris slot. Coordinates
// of the impact move with the glass, while the jets follow ballistic arcs.
typedef struct { double vx,vy,r; } WSJet298;
typedef struct {
    WSJet298 jets[WS298_JETS];
    double u,born,duration,energy,bias;
    int count;
} WSSplash298;
typedef struct { double u,mass,v; } WSBead297; // normalized position along the local rim
typedef struct {
    WSBead297 beads[WS297_BEADS];
    WSSplash298 splashes[WS298_SPLASHES];
    double film,nextOverflow;
    int count,active;
    unsigned tick;
    bool dirty;
} WSWater297;
#define WSN_DT (1.0/60.0)
typedef struct {
    bool enabled, accumulate, gravity, shake;
    double speed, density, thickness, sensitivity;
    int weather;
} WSConfig;

static inline WSConfig wsDefaults(void) {
    return (WSConfig){false,true,true,true,1,1,13,1,WS297_SNOW};
}
typedef struct {
    double x,y, previousX,previousY, vx,vy, ax,ay, size,opacity, rotation,spin;
    double drift,phase, age,lifetime, depth,mass,flight,terminal;
    int type,source;
    bool active;
} WSParticle;
typedef struct {
    int n;
    double x,y,width,radius,dx,limit,visibleMin,visibleMax;
    double base[WSN_BINS],height[WSN_BINS],speed[WSN_BINS+1];
    double pending[2],edgeSpeed[2],delay[2];
    bool visible,dirty,sleeping,interior,loaded;
    unsigned long contacts;
    WSWater297 water;
} WSSurface;
typedef struct {
    WSConfig config;
    double width,height,time,carry,filtered,tilt,shakeCooldown;
    uint32_t seed;
    int count,cursor;
    WSParticle particles[WSN_COUNT];
    WSSurface surfaces[WSN_SURFACES];
    // Scratch arrays shared across the independently stepped surfaces.
    double flux[WSN_BINS+1],tmp[WSN_BINS];
    unsigned long hits,rainHits,runoff;
    unsigned long splashes,mergedSpray;
    int splashBudget;
    bool conserve;
    double rainIn,rainOut; // Incl. evaporation and runoff leaving the screen
    double landed,escaped; // external input and particles that left the scene
} WSWorld;

static inline double wsClamp(double a,double lo,double hi){return fmin(hi,fmax(lo,a));}
static inline double wsRandomSeed298(uint32_t *state){
    uint32_t x=*state;
    x^=x<<13; x^=x>>17; x^=x<<5;
    *state=x;
    return x*(1.0/4294967296.0);
}
static inline double wsRandom(WSWorld *w){return wsRandomSeed298(&w->seed);}
static inline double wsRange(WSWorld *w,double a,double b){return a+(b-a)*wsRandom(w);}
// Clockwise quarter turns relative to portrait, in screen coordinates.
static inline double wsLateral(double x,double y,double z,int turns){
    double lateral=turns==1?y:turns==2?-x:turns==3?-y:x;
    double flat=wsClamp((1-fabs(z))/.03,0,1);
    return lateral*(.6+.4*flat);
}
static inline void wsInit(WSWorld *w,uint32_t seed,WSConfig config){
    memset(w,0,sizeof(*w));
    w->seed=seed?seed:291;
    w->config=config;w->splashBudget=2;
}
static inline void wsResize(WSWorld *w,double width,double height){
    if(!(width>0 && height>0) || (w->width==width && w->height==height))return;
    for(int i=0;i<WSN_COUNT;i++){
        WSParticle *p=&w->particles[i];
        if(!p->active)continue;
        p->previousX=p->x=p->x*width/w->width;
        p->previousY=p->y=p->y*height/w->height;
    }
    w->width=width; w->height=height;
}
static inline void wsFlake(WSWorld *w,WSParticle *p,bool warm){
    double landingY=warm?0:p->y;
    double kind=wsRandom(w),depth=wsRandom(w);
    *p=(WSParticle){.active=true,.source=-1,.depth=depth};
    // Fine, dim grains behind sharper, slowly turning branched crystals.
    // Speed and size share a depth component but the layers overlap.
    if(kind<.55){
        p->type=WSN_GRAIN; p->size=wsRange(w,1.15,2.65); p->opacity=.31+.43*depth;
    }else if(kind<.75){
        p->type=WSN_PUFF; p->size=wsRange(w,3.2,5.3); p->opacity=.39+.36*depth;
    }else if(kind<.93){
        p->type=WSN_CRYSTAL; p->size=wsRange(w,7.1,11.5); p->opacity=.51+.33*depth;
    }else{
        p->type=WSN_SOFT; p->size=wsRange(w,5.6,8.8); p->opacity=.28+.30*depth;
    }
    p->previousX=p->x=wsRandom(w)*w->width;
    // Renew the *air* underneath a ledge. Reset age, x, type and phase;
    // the snow already deposited remains in the upper field. A random
    // fraction still enters from above or fades in at an unrelated depth.
    double seed=wsRandom(w);
    double y=-p->size;
    if(warm)y=seed*w->height;
    else if(landingY<w->height-48&&seed<.88)y=landingY+wsRange(w,5,16);
    else if(seed>.90)y=wsRange(w,.12,.88)*w->height;
    p->previousY=p->y=y;
    p->vy=22+depth*29+wsRandom(w)*6;
    p->drift=wsRange(w,3,12); p->phase=wsRandom(w)*6.283185;
    p->vx=p->drift*sin(p->phase);
    p->spin=wsRange(w,-.74,.74); p->rotation=wsRandom(w)*6.283185;
    p->mass=1.35+1.65*p->size;
    p->lifetime=(w->height+30)/p->vy;
    if(warm)p->age=wsRandom(w)*.6;
}
// Assign by pool slot, not at random on respawn. Otherwise long-lived
// snowflakes would crowd the faster rainfall out of mixed mode.
static inline bool wsRainSlot297(int mode,int slot){
    return mode==WS297_RAIN||(mode==WS297_MIXED&&(slot&1));
}
static inline void wsSpawn297(WSWorld *w,int slot,bool warm){
    WSParticle *p=&w->particles[slot];
    if(!wsRainSlot297(w->config.weather,slot)){wsFlake(w,p,warm);return;}
    // Fine distant drops outnumber the heavier, brighter near-field drops.
    // Most of their fall has already happened above the glass.
    double sample=wsRandom(w),depth=sample*(.68+.32*sample);
    double terminal=233+182*depth+wsRange(w,-12,18);
    double speed=terminal*wsRange(w,.82,.96);
    double length=terminal*(.022+.014*depth)*wsRange(w,.91,1.11);
    double x=wsRandom(w)*w->width,y=-length;
    if(warm)y=wsRandom(w)*w->height;
    else if(p->y>=0&&p->y<w->height-60&&wsRandom(w)<.87){
        // Supply the air behind wide ledges without spawning a new streak
        // at the splash or lining up all replacement tips on a horizontal row.
        y=p->y+wsRange(w,10,41);
        if(fabs(x-p->x)<18)x=fmod(x+.43*w->width,w->width);
    }
    double drift=wsRange(w,-8,8),vx=drift+speed*(.043+.34*w->tilt);
    *p=(WSParticle){.x=x,.previousX=x,.y=y,.previousY=y,.vx=vx,.vy=speed,
        .terminal=terminal,.depth=depth,.size=length,.mass=1.45+3.75*depth,
        .opacity=.37+.43*depth,.phase=wsRange(w,0,6.283185),.drift=drift,
        .rotation=-atan2(vx,speed),.lifetime=(w->height+30)/speed,
        .type=WSN_RAIN,.active=true,.source=-1};
}
static inline void wsPopulation(WSWorld *w){
    int n=(int)wsClamp(round(64*w->config.density),1,WSN_FLAKES);
    for(int i=w->count;i<n;i++)wsSpawn297(w,i,true);
    for(int i=n;i<w->count;i++)w->particles[i].active=false;
    w->count=n;
}
static inline double wsBreeze292(double t){return 3.3*sin(.38*t)+2.2*cos(.91*t);}
static inline void wsMove292(WSParticle *p,double speed,double tilt,double time,double breeze){
    p->previousX=p->x; p->previousY=p->y;
    bool chip=p->type==WSN_CHIP||p->type==WSN_DRIP;
    double dt=WSN_DT*(chip?1:speed);
    if(p->type==WSN_RAIN){
        // Quadratic drag approaches terminal speed without overshoot at
        // the largest 3x time step. Light rain entrains more of the gust.
        double ratio=p->terminal>0?p->vy/p->terminal:1;
        p->ay=535*(1-ratio*ratio);
        double wind=p->vy*(.043+.34*tilt)+p->drift+(3.12-1.45*p->depth)*breeze;
        p->ax=(6.3-2.2*p->depth)*(wind-p->vx);
    }else if(chip){
        p->ax=34*tilt-.85*p->vx;
    }else{
        double sway=sin(p->phase+time*(.64+.54*p->depth));
        p->ax=(breeze+p->drift*sway+46*tilt-p->vx)*3.2;
    }
    p->vx+=p->ax*dt; p->vy+=p->ay*dt;
    p->x+=p->vx*dt; p->y+=p->vy*dt;
    p->rotation+=p->spin*dt; p->age+=dt; p->flight+=WSN_DT;
}
static inline double wsFade297(const WSParticle *p){return p->type==WSN_RAIN?.093:.52;}
static inline double wsAlpha(const WSParticle *p){
    bool fragment=p->type==WSN_CHIP||p->type==WSN_DRIP;
    double t=fragment?(p->lifetime-p->age)/(.45*p->lifetime):p->age/wsFade297(p);
    t=wsClamp(t,0,1);
    return p->opacity*t*t*(3-2*t);
}

// Cell averages are conservative under resampling, even on a split-screen resize.
static inline double wsArc(double width,double radius,double x){
    double d=fmax(0,radius-fmin(x,width-x));
    return radius-sqrt(fmax(0,radius*radius-d*d));
}
static inline void wsQueue(WSSurface *s,int side,double mass,double speed){
    s->pending[side]+=mass;
    s->edgeSpeed[side]=fmax(s->edgeSpeed[side],fabs(speed));
}
static inline void wsCap(WSSurface *s){
    for(int i=0;i<s->n;i++){
        double excess=s->height[i]-s->limit;
        if(excess<=0)continue;
        s->height[i]=s->limit;
        // Fill nearby valleys first. Split equally where possible.
        for(int j=1;j<=5 && excess>0;j++){
            double l=i>=j?fmax(0,s->limit-s->height[i-j]):0;
            double r=i+j<s->n?fmax(0,s->limit-s->height[i+j]):0;
            if(l+r<=0)continue;
            double give=fmin(excess,l+r);
            if(l>0)s->height[i-j]+=give*l/(l+r);
            if(r>0)s->height[i+j]+=give*r/(l+r);
            excess-=give;
        }
        if(excess>0)wsQueue(s,2*i>=s->n,excess*s->dx,22);
    }
}
static inline void wsGeometry(WSWorld *w,WSSurface *s,double x,double y,double width,double radius){
    if(!isfinite(x)||!isfinite(y)||!isfinite(width)||!isfinite(radius)||width<2||width>32768){
        s->visible=false; return;
    }
    radius=wsClamp(radius,0,width*.5);
    s->x=x; s->y=y; s->visible=true;
    s->visibleMin=fmax(0,x); s->visibleMax=fmin(w->width,x+width);
    double limit=wsClamp(w->config.thickness,2,20);
    if(s->interior)limit=fmin(limit,wsClamp(width*.06,3.4,6));
    if(s->width==width&&s->radius==radius&&s->limit==limit)return;
    if(s->width!=width){
        int n=(int)wsClamp(ceil(width/2),2,WSN_BINS);
        double dx=width/n;
        memset(w->tmp,0,n*sizeof(double));
        for(int j=0;j<s->n;j++){
            double a=(double)j*n/s->n,b=(double)(j+1)*n/s->n;
            for(int i=(int)a;i<b && i<n;i++)
                w->tmp[i]+=s->height[j]*(s->width/width)*(fmin(b,i+1)-fmax(a,i));
        }
        memcpy(s->height,w->tmp,n*sizeof(double));
        memset(s->speed,0,(n+1)*sizeof(double));
        s->n=n; s->width=width; s->dx=dx;
    }
    s->radius=radius; s->limit=limit;
    for(int i=0;i<s->n;i++)s->base[i]=wsArc(width,radius,(i+.5)*s->dx);
    wsCap(s); s->dirty=s->loaded; s->sleeping=false;
}
static inline void wsDeposit(WSWorld *w,WSSurface *s,double x,double area,double radius){
    if(!s->n||!(area>0))return;
    s->loaded=true;
    double center=wsClamp((x-s->x)/s->dx-.5,0,s->n-1);
    double spread=wsClamp(radius,2,8)/s->dx;
    int a=(int)fmax(0,floor(center-spread)), b=(int)fmin(s->n-1,ceil(center+spread));
    double sum=0;
    for(int j=a;j<=b;j++){
        double d=(j-center)/spread;
        sum+=(w->tmp[j]=exp(-3*d*d));
    }
    for(int j=a;j<=b;j++)s->height[j]+=area*w->tmp[j]/(sum*s->dx);
    // A long idle snowfall should not eventually turn into a full-width slab.
    // Once the loose mantle is saturated, a new impact dislodges at most its
    // own mass from the high spots on that side. No time-based melting.
    if(fabs(w->tilt)<.08){
        double load=0;
        for(int j=0;j<s->n;j++)load+=s->height[j];
        double reserve=s->limit*(s->radius*2>=s->width?.21:.34);
        double shed=fmin(area,(load-s->n*reserve)*s->dx);
        if(shed>0){
            int side=center>=s->n*.5;
            double left=shed;
            for(int n=0;n<s->n&&left>0;n++){
                int j=side?s->n-1-n:n;
                double top=reserve*(1+.17*sin(.13*j)+.12*cos(.29*j));
                double part=fmin(left,fmax(0,s->height[j]-top)*s->dx);
                s->height[j]-=part/s->dx; left-=part;
            }
            if(shed>left)wsQueue(s,side,shed-left,25);
        }
    }
    wsCap(s); s->dirty=true; s->sleeping=false;
}
static inline void wsDust(WSWorld *w,WSSurface *s,double amount){
    // Explicit DEBUG fill and physics fixtures only. Never seed a new rim.
    s->loaded=true;
    double a=wsRandom(w)*6.28,b=wsRandom(w)*6.28;
    for(int j=0;j<s->n;j++){
        double x=(j+.5)*s->dx;
        double taper=fmax(0,1-s->base[j]/fmax(1,.34*s->radius));
        double h=amount*(1+.31*sin(.055*x+a)+.19*cos(.14*x+b)+.09*sin(.37*x+a));
        double change=fmin(s->limit-s->height[j],taper*h);
        s->height[j]+=change; w->landed+=change*s->dx;
    }
    s->dirty=true; s->sleeping=false;
}
static inline double wsTop(const WSSurface *s,double x){
    double u=wsClamp((x-s->x)/s->dx-.5,0,s->n-1);
    int i=(int)fmin(s->n-2,floor(u));
    return s->y+(s->base[i]-s->height[i])*(i+1-u)+(s->base[i+1]-s->height[i+1])*(u-i);
}
// Rain positions describe the leading tip. A long trail above that tip
// must not deposit a bead before contact or bridge an input-bar gutter.
static inline double wsTip297(const WSParticle *p){return p->type==WSN_RAIN?0:.41*p->size;}
// Sweep the bottom of a particle over every crossed linear segment. Test in
// time order, including horizontal motion across a narrow peak between frames.
static inline double wsImpact(const WSSurface *s,const WSParticle *p){
    double r=wsTip297(p), x=p->previousX, y=p->previousY+r;
    double dx=p->x-x,dy=p->y-p->previousY;
    if(!s->visible||s->n<2||s->visibleMax<=s->visibleMin||dy<0||
       y+dy<s->y-s->limit||y>s->y+s->radius)return 2;
    double a=0,b=1;
    if(fabs(dx)<1e-9){
        if(x<s->visibleMin||x>s->visibleMax)return 2;
    }else{
        double l=(s->visibleMin-x)/dx,h=(s->visibleMax-x)/dx;
        a=fmax(0,fmin(l,h)); b=fmin(1,fmax(l,h));
        if(a>b)return 2;
    }
    double u=(x+dx*a-s->x)/s->dx-.5;
    int sign=dx>0?1:-1;
    int i=sign>0?(int)floor(u)+1:(int)ceil(u)-1;
    double d0=y+dy*a-wsTop(s,x+a*dx);
    for(int k=0;k<=s->n+1;k++,i+=sign){
        double t=(i>=0&&i<s->n&&fabs(dx)>1e-9)?fmin(b,(s->x+(i+.5)*s->dx-x)/dx):b;
        double d1=y+dy*t-wsTop(s,x+t*dx);
        if(d0<=0&&d1>=0&&d1>d0)return a+(t-a)*(-d0)/(d1-d0);
        if(t>=b)break;
        a=t; d0=d1;
    }
    return 2;
}
// Rebuild a conservative vertical index once per fixed step. Rounded ends,
// the whole snow height range and every crossed band are included. The exact
// segment sweep still decides the first collision (including overlapping rims).
enum { WS293_BANDS=32 };
_Static_assert(WSN_SURFACES<=32,"rim mask capacity");
typedef struct { double scale; uint32_t bands[WS293_BANDS]; } WSIndex293;
static inline int wsBand293(double y,double scale){
    return (int)wsClamp(y*scale,0,WS293_BANDS-1);
}
static inline void wsIndex293(WSIndex293 *index,const WSWorld *w){
    index->scale=WS293_BANDS/fmax(w->height,1);
    memset(index->bands,0,sizeof(index->bands));
    for(int k=0;k<WSN_SURFACES;k++){
        const WSSurface *s=w->surfaces+k;
        if(!s->visible||!s->n)continue;
        int end=wsBand293(s->y+s->radius,index->scale);
        for(int b=wsBand293(s->y-s->limit,index->scale);b<=end;b++)index->bands[b]|=1u<<k;
    }
}
static inline uint32_t wsCandidates293(const WSIndex293 *index,const WSParticle *p){
    int a=wsBand293(p->previousY+wsTip297(p),index->scale);
    int b=wsBand293(p->y+wsTip297(p),index->scale);
    uint32_t mask=index->bands[a];
    for(int i=a+1;i<=b;i++)mask|=index->bands[i];
    return mask;
}
#include "WCDRain297.h"
static inline bool wsContact293(WSWorld *w,WSParticle *p,bool collect,uint32_t mask){
    if(!p->active||!w->config.accumulate)return false;
    double best=2; int hit=-1;
    while(mask){
        int k=__builtin_ctz(mask);
        mask&=mask-1;
        const WSSurface *s=&w->surfaces[k];
        if(!s->visible||k==p->source||p->y+wsTip297(p)<s->y-s->limit||
           p->previousY>s->y+s->radius)continue;
        double t=wsImpact(&w->surfaces[k],p);
        if(t<best){best=t;hit=k;}
    }
    if(hit<0)return false;
    // A fresh flake can start almost touching glass, or still be fading
    // in below a previous ledge. Recycle on crossing without painting snow
    // that the user never saw fall. Real shed mass always remains physical.
    p->active=false;
    if(!collect)return true;
    w->hits++;
    w->surfaces[hit].contacts++;
    double x=p->previousX+(p->x-p->previousX)*best;
    if(p->type==WSN_RAIN||p->type==WSN_DRIP){
        wsRainContact297(w,hit,p,x,best);
        return true;
    }
    wsDeposit(w,&w->surfaces[hit],x,p->mass,2.6+.69*p->size);
    if(p->type!=WSN_CHIP)w->landed+=p->mass;
    return true;
}
static inline bool wsLand(WSWorld *w,WSParticle *p){
    return wsContact293(w,p,true,UINT32_MAX>>(32-WSN_SURFACES));
}

// Release the shared workspace after the renderer has parked the page's
// settled snow. Fragments, pending runoff and water never cross page owners.
// Keep the airborne flakes, simulation clock, tilt and RNG.
// Reset only the used height fields, without a debris scan per slot.
static inline void wsLeavePage294(WSWorld *w){
    for(int i=WSN_FLAKES;i<WSN_COUNT;i++)w->particles[i].active=false;
    for(int k=0;k<WSN_SURFACES;k++){
        WSSurface *s=w->surfaces+k;
        if(s->n||s->visible||s->loaded)memset(s,0,sizeof(*s));
    }
    w->landed=w->escaped=0;
    w->rainIn=w->rainOut=0;
}
// Import only settled snow into a fresh slot. Zero limit forces wsGeometry
// to rebuild the arc and cap even if the control width hasn't changed.
static inline bool wsReadRest327(WSSurface *s,double width,const void *heights,size_t bytes){
    if(s->loaded||!heights||!isfinite(width)||width<2||width>32768||
       bytes<2*sizeof(double)||bytes>sizeof(s->height)||bytes%sizeof(double))return false;
    s->n=(int)(bytes/sizeof(double));
    s->width=width;s->dx=width/s->n;s->limit=0;
    memcpy(s->height,heights,bytes);
    s->loaded=s->dirty=true;
    return true;
}
static inline bool wsResume325(WSWorld *w,WSSurface *s,double width,const void *heights,size_t bytes){
    if(!wsReadRest327(s,width,heights,bytes))return false;
    for(int j=0;j<s->n;j++)w->landed+=s->height[j]*s->dx;
    return true;
}
static inline void wsClear293(WSWorld *w){
    wsLeavePage294(w);
    w->hits=w->rainHits=w->runoff=0;
    w->splashes=w->mergedSpray=0;w->splashBudget=2;
}

// Only the explicit weather selector resets an entire particle population.
// Slider edits and ordinary appearance/layout updates keep the flight clock.
static inline void wsWeather297(WSWorld *w,int mode){
    if(mode<WS297_SNOW||mode>WS297_MIXED)mode=WS297_SNOW;
    if(mode==w->config.weather)return;
    wsClear293(w);
    memset(w->particles,0,sizeof(w->particles));
    w->count=w->cursor=0;w->shakeCooldown=0;
    w->config.weather=mode;
}
// Velocity at each face is persistent. Compute all donor-limited fluxes from
// old heights before changing ANY bin. Two outward faces cannot overdraw it.
static inline void wsFlow(WSWorld *w,WSSurface *s){
    double tilt=w->tilt, force=fabs(tilt);
    if(!s->visible||!s->loaded||!s->n||(s->sleeping&&force==0))return;
    double *f=w->flux;
    double maxChange=0, maxSpeed=0;
    double drift=tilt*(80+143*force);
    double pressure=s->width<=2.2*s->radius ? 1.7 : 1;
    for(int i=0;i<=s->n;i++){
        int l=i?i-1:0,r=i<s->n?i:s->n-1;
        double hL=s->height[l],hR=s->height[r];
        double grade=(s->base[r]-s->base[l])/s->dx;
        double slope=(hL-hR)/s->dx;
        // Granular repose keeps small irregularities still. At moderate tilt
        // adhesion at a curved shoulder slows the flow to build a moving crest.
        double repose=.16+.12*(1-force);
        double downhill=copysign(fmax(0,fabs(slope)-repose),slope);
        double curved=copysign(fmax(0,fabs(grade)-.53),grade);
        double target=drift+wsClamp(83*pressure*downhill+78*curved,-125,125);
        // Below the release angle, compression on the shoulder resists
        // outward motion. Above it, the slope feeds a continuous spill.
        double slip=wsClamp((force-.46)/.17,0,1);
        double shoulder=wsClamp((fabs(grade)-.09)/.23,0,1);
        double fill=wsClamp(fmax(hL,hR)/s->limit,0,1);
        if(target*grade>0 && fabs(grade)<.72){
            double hold=shoulder*(1-slip)*(1-wsClamp((fill-.85)*7,0,1));
            target*=1-hold;
        }
        if(force==0&&fabs(target)<.9)target=0;
        if(i==0||i==s->n){
            int out=i?1:-1;
            target=out*(fmax(0,out*drift-6)+((s->radius>0)?62:0));
        }
        double v=s->speed[i];
        double damping=(target==0?.27:.15);
        v+=damping*(target-v);
        if(fabs(v)<.025&&target==0)v=0;
        s->speed[i]=v;
        double donor=v>0?(i?hL:0):(i<s->n?hR:0);
        double outgoing=wsClamp(v*WSN_DT/s->dx,-.76,.76);
        f[i]=outgoing*donor;
        if(donor>1e-7)maxSpeed=fmax(maxSpeed,fabs(v));
    }
    // A directed run can cross almost a cell per step. Limit each donor as
    // a whole, maintaining symmetry where adjacent velocities diverge.
    for(int j=0;j<s->n;j++){
        double out=fmax(0,-f[j])+fmax(0,f[j+1]);
        double scale=out>0?fmin(1,.82*s->height[j]/out):1;
        if(f[j]<0)f[j]*=scale;
        if(f[j+1]>0)f[j+1]*=scale;
    }
    for(int i=0;i<s->n;i++){
        double change=f[i]-f[i+1];
        s->height[i]=fmax(0,s->height[i]+change);
        maxChange=fmax(maxChange,fabs(change));
    }
    if(f[0]<0)wsQueue(s,0,-f[0]*s->dx,s->speed[0]);
    if(f[s->n]>0)wsQueue(s,1,f[s->n]*s->dx,s->speed[s->n]);
    // During a slide, loose snow fans out in both directions. A conservative
    // diffusion pass takes the point off the advancing front on round caps.
    if(force>.02){
        double mix=wsClamp(force*2,0,1)*(s->radius*2>=s->width?.29:.135);
        f[0]=f[s->n]=0;
        for(int j=1;j<s->n;j++){
            double incline=fabs(s->base[j]-s->base[j-1])/s->dx;
            double adhesion=wsClamp((incline-.34)*4,0,1)*wsClamp((.60-force)/.12,0,1);
            f[j]=(s->height[j-1]-s->height[j])*mix*(1-adhesion);
        }
        for(int j=0;j<s->n;j++){
            double change=f[j]-f[j+1];
            s->height[j]+=change;
            maxChange=fmax(maxChange,fabs(change));
        }
    }
    if(maxChange>0)wsCap(s);
    if(maxChange>1e-7)s->dirty=true;
    s->sleeping=force==0&&maxSpeed<.025&&maxChange<1e-7;
}
static inline void wsShake(WSWorld *w,double intensity){
    if(!w->config.accumulate||w->shakeCooldown>0)return;
    w->shakeCooldown=.48;
    for(int i=0;i<WSN_SURFACES;i++){
        WSSurface *s=&w->surfaces[i];
        if(!s->visible)continue;
        if(s->water.count)wsShakeWater297(w,s,intensity);
        if(!s->loaded)continue;
        for(int j=0;j<s->n;j++){
            double part=s->height[j]*wsClamp(intensity,.05,1)*wsRange(w,.08,.33);
            s->height[j]-=part;
            wsQueue(s,(j+.5)/s->n+.22*w->tilt>=.5,part*s->dx,45);
        }
        s->sleeping=false; s->dirty=true;
    }
}
static inline void wsShed(WSWorld *w,int k,int side){
    WSSurface *s=&w->surfaces[k];
    // Keep sub-grain residue in the mass ledger until enough joins it.
    // Never promote floating point tails to visible one-point sprites.
    if(!s->visible||s->pending[side]<.16)return;
    s->delay[side]-=WSN_DT;
    if(s->delay[side]>0)return;
    double pile=s->pending[side];
    // Combine small trickles, with a shorter wait at rest.
    if(pile<1 && !s->sleeping && s->delay[side]>-.25)return;
    int index=0;
    for(int i=0;i<WSN_DEBRIS;i++){
        int j=WSN_FLAKES+w->cursor;
        w->cursor=(w->cursor+1)%WSN_DEBRIS;
        if(!w->particles[j].active){ index=j; break; }
    }
    if(!index)return; // Back pressure: keep unissued mass in the edge queue.
    double amount=fmin(pile,wsRange(w,5,12)+pile*.013);
    double v=wsClamp(s->edgeSpeed[side]*wsRange(w,.31,.68),10,65);
    double x=s->x+(side?s->width:0),y=s->y+wsArc(s->width,s->radius,s->dx*.5);
    w->particles[index]=(WSParticle){
        .x=x,.previousX=x,.y=y,.previousY=y,.vx=side?v:-v,.vy=wsRange(w,9,42),
        .ay=wsRange(w,235,385),.type=WSN_CHIP,.size=wsClamp(sqrt(amount)*wsRange(w,.65,1.23),1,4),
        .opacity=wsRange(w,.52,.84),.lifetime=wsRange(w,.52,1.12),
        .active=true,.source=k,.mass=amount
    };
    s->pending[side]-=amount;
    s->delay[side]=wsRange(w,.046,.084)/(1+pile/175);
    if(s->pending[side]<=0)s->edgeSpeed[side]=0;
}
static inline void wsStep(WSWorld *w,double gravity){
    w->time+=WSN_DT;
    int available=w->conserve?4:8;
    w->shakeCooldown=fmax(0,w->shakeCooldown-WSN_DT);
    double g=w->config.gravity&&isfinite(gravity)?wsClamp(gravity,-1,1):0;
    w->filtered+=(g-w->filtered)*(1-exp(-WSN_DT/.115));
    w->tilt=copysign(wsClamp((fabs(w->filtered)-.04)*w->config.sensitivity,0,1),w->filtered);
    if(w->config.accumulate)for(int k=0;k<WSN_SURFACES;k++){
        WSSurface *s=&w->surfaces[k];
        if(!s->visible)continue;
        if(s->loaded){wsFlow(w,s); wsShed(w,k,0); wsShed(w,k,1);}
        if(s->water.count||s->water.active||s->water.film>0)wsWaterStep297(w,k);
        available-=s->water.active;
    }
    // Limit simultaneous splash paths across the entire scene. Never gate
    // real water, trail animation or snow on the decorative budget.
    w->splashBudget=available<=0?0:((available==1||w->conserve)?1:2);
    WSIndex293 index;
    if(w->config.accumulate)wsIndex293(&index,w);
    double breeze=wsBreeze292(w->time);
    for(int i=0;i<WSN_COUNT;i++){
        WSParticle *p=&w->particles[i];
        if(!p->active)continue;
        bool chip=i>=WSN_FLAKES;
        wsMove292(p,w->config.speed,w->tilt,w->time,breeze);
        // Longer than the five-step catch-up ceiling, even at 3x speed.
        bool collect=chip||(p->flight>=.15 && p->age>=.24 && p->previousY>=0);
        if(p->type==WSN_RAIN)collect=p->flight>=2*WSN_DT&&p->age>=.039;
        uint32_t mask=w->config.accumulate?wsCandidates293(&index,p):0;
        if(!mask||!wsContact293(w,p,collect,mask)){
            if(!chip && (p->x< -p->size||p->x>w->width+p->size))
                p->x=p->x<0?w->width+p->size:-p->size;
            if(p->y>w->height+p->size||(chip&&p->age>=p->lifetime)){
                if(p->type==WSN_DRIP)w->rainOut+=p->mass;
                else if(chip)w->escaped+=p->mass;
                p->active=false;
            }
        }
        if(!chip&&!p->active)wsSpawn297(w,i,false);
    }
}
static inline int wsAdvance(WSWorld *w,double dt,double gravity){
    if(!isfinite(dt)||dt<=0||!w->width||!w->height)return 0;
    wsPopulation(w);
    w->carry=fmin(w->carry+dt,5*WSN_DT);
    int steps=0;
    while(w->carry+1e-10>=WSN_DT && steps<5){
        wsStep(w,gravity); w->carry=fmax(0,w->carry-WSN_DT); steps++;
    }
    return steps;
}
#endif
