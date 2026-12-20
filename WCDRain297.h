// Included by WCDSnowPhysics.h after the shared geometry / sweep helpers.
// Water and snow share a rim and a fixed particle pool, never a mass ledger.
#ifndef WCD_RAIN_297
#define WCD_RAIN_297
static inline bool wsHasCap297(const WSSurface *s){return s->loaded||s->water.count>0;}
static inline double wsBeadRadius297(double mass){return sqrt(.62*mass);}
static inline double wsBeadBase297(const WSSurface *s,double x){
    return s->loaded?wsTop(s,s->x+x)-s->y:wsArc(s->width,s->radius,x);
}
static inline WSParticle *wsWaterSlot297(WSWorld *w,int probes){
    for(int i=0;i<probes;i++){
        WSParticle *p=&w->particles[WSN_FLAKES+w->cursor];
        w->cursor=(w->cursor+1)%WSN_DEBRIS;
        if(!p->active)return p;
    }
    return NULL;
}
static inline void wsRelease297(WSWorld *w,int k,WSBead297 b){
    WSSurface *s=&w->surfaces[k];
    WSParticle *p=wsWaterSlot297(w,WSN_DEBRIS);
    // A saturated pool drains excess water without allocating new sprites.
    if(!p){w->rainOut+=b.mass;return;}
    double local=wsClamp(b.u,0,1)*s->width;
    double x=s->x+local,y=s->y+wsBeadBase297(s,local);
    *p=(WSParticle){.type=WSN_DRIP,.active=true,.source=k,.mass=b.mass,
        .x=x,.previousX=x,.y=y,.previousY=y,.vx=wsClamp(b.v*.54,-75,75),
        .vy=wsRange(w,32,57),.ay=510,.size=wsClamp(1.5*wsBeadRadius297(b.mass),1.3,4.6),
        .opacity=.84,.lifetime=.96};
    w->runoff++;
}
// Keep beads ordered by their local abscissa. A moving rim needs no
// relocation of individual beads even when its width changes.
static inline void wsRainContact297(WSWorld *w,int k,const WSParticle *p,double x){
    WSSurface *s=&w->surfaces[k];
    WSWater297 *q=&s->water;
    double u=wsClamp((x-s->x)/s->width,0,1);
    bool incoming=p->type==WSN_RAIN;
    double mass=p->mass,v=wsClamp(p->vx*.12,-24,24);
    w->rainHits++;
    if(incoming)w->rainIn+=mass;
    int i=0;
    while(i<q->count&&q->beads[i].u<u)i++;
    int j=i;
    if(i>0&&(i==q->count||u-q->beads[i-1].u<q->beads[i].u-u))j=i-1;
    if(j<q->count&&fabs(q->beads[j].u-u)*s->width<=
       wsBeadRadius297(q->beads[j].mass)+wsBeadRadius297(mass)){
        WSBead297 *b=&q->beads[j];
        double f=mass/(mass+b->mass);
        b->u+=(u-b->u)*f;b->v+=(v-b->v)*f;b->mass+=mass;
    }else if(q->count<WS297_BEADS){
        memmove(q->beads+i+1,q->beads+i,(q->count-i)*sizeof(WSBead297));
        q->beads[i]=(WSBead297){u,mass,v};
        q->count++;
    }else{
        wsRelease297(w,k,(WSBead297){u,mass,v});
        return;
    }
    q->dirty=true;
    // These brief highlights visualize the impact; they carry no water
    // and cannot generate another impact or repeatedly refill a surface.
    if(!incoming||mass<2.4)return;
    double y=s->y+wsBeadBase297(s,u*s->width);
    for(int side=-1;side<=1;side+=2){
        WSParticle *spray=wsWaterSlot297(w,6);
        if(!spray)break;
        *spray=(WSParticle){.type=WSN_SPRAY,.active=true,.source=k,
            .x=x,.previousX=x,.y=y,.previousY=y,.vx=v+side*wsRange(w,17,36),
            .vy=-wsRange(w,40,69),.ay=660,.size=wsRange(w,1.1,2.2),
            .opacity=.73,.lifetime=wsRange(w,.109,.17)};
    }
}
static inline void wsShakeWater297(WSWorld *w,WSSurface *s,double strength){
    for(int i=0;i<s->water.count;i++){
        WSBead297 *b=&s->water.beads[i];
        double sign=b->u+.31*w->tilt<.5?-1:1;
        b->v+=sign*wsRange(w,85,172)*wsClamp(strength,0,1);
    }
}
static inline double wsCapacity297(double thickness){return 3.8+wsClamp(thickness,2,20)*.72;}
static inline void wsWaterStep297(WSWorld *w,int k){
    WSSurface *s=&w->surfaces[k];
    WSWater297 *q=&s->water;
    double capacity=wsCapacity297(w->config.thickness);
    int count=0;
    for(int i=0;i<q->count;i++){
        WSBead297 b=q->beads[i];
        double evaporated=fmin(b.mass,WSN_DT*(.21+.085*b.mass));
        b.mass-=evaporated;w->rainOut+=evaporated;
        if(b.mass<.17){w->rainOut+=b.mass;continue;}
        double x=b.u*s->width;
        double grade=(wsArc(s->width,s->radius,fmin(s->width,x+1))-
                      wsArc(s->width,s->radius,fmax(0,x-1)))*.5;
        // Surface tension pins fine droplets. Large drops slip earlier.
        double force=w->tilt+wsClamp(grade,-1,1);
        double hold=.046+.105/(1+b.mass*.53);
        double drive=copysign(fmax(0,fabs(force)-hold),force);
        double target=wsClamp((102+4*b.mass)*drive,-182,182);
        b.v+=(target-b.v)*.105;
        if(!drive&&fabs(b.v)<.15)b.v=0;
        b.u+=b.v*WSN_DT/s->width;
        if(b.u<=0||b.u>=1){wsRelease297(w,k,b);continue;}
        if(count){
            WSBead297 *a=&q->beads[count-1];
            if((b.u-a->u)*s->width<wsBeadRadius297(b.mass)+wsBeadRadius297(a->mass)){
                double f=b.mass/(b.mass+a->mass);
                a->u+=(b.u-a->u)*f;a->v+=(b.v-a->v)*f;a->mass+=b.mass;
                continue;
            }
        }
        q->beads[count++]=b;
    }
    // A bead can detach vertically before it reaches an edge. Retain a
    // smaller wet spot. Detached drops may find a different rim below.
    for(int i=0;i<count;i++){
        WSBead297 *b=&q->beads[i];
        if(b->mass<=capacity)continue;
        WSBead297 drip=*b;
        b->mass=.36*capacity;drip.mass-=b->mass;
        wsRelease297(w,k,drip);
    }
    q->count=count;
    q->dirty=true;
}
#endif
