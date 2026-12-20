// Called only for the first visible impact of a falling drop. Local +y is
// down. For slope m, the outward normal is (m,-1) / sqrt(1 + m*m).
#ifndef WCD_RAIN_SPLASH_298
#define WCD_RAIN_SPLASH_298
static inline void wsSplash298(WSWorld *w,WSSurface *s,const WSParticle *p,double u,double fraction){
    if(p->type!=WSN_RAIN||p->vy<=0)return;
    WSWater297 *q=&s->water;
    double x=u*s->width;
    double left=fmax(0,x-1.4),right=fmin(s->width,x+1.4);
    double slope=(wsBeadBase297(s,right)-wsBeadBase297(s,left))/(right-left);
    double norm=1/sqrt(1+slope*slope);
    double normal=(p->vy-p->vx*slope)*norm;
    double tangent=(p->vx+p->vy*slope)*norm;
    // Use physical velocities, not the playback speed slider. Glancing
    // impacts and powder-covered ledges absorb most of the visible impulse.
    double energy=wsClamp((normal*normal*p->mass-95000)/635000,0,1);
    if(s->loaded){
        double snow=wsArc(s->width,s->radius,x)-wsBeadBase297(s,x);
        energy*=1-.72*wsClamp(snow/3,0,1);
    }
    if(normal<=0||energy<.06)return;
    if(!w->splashBudget||q->active>=(w->conserve?1:WS298_SPLASHES)){
        w->mergedSpray++;return;
    }
    double born=w->time-(1-wsClamp(fraction,0,1))*WSN_DT;
    for(int i=0;i<q->active;i++){
        WSSplash298 *existing=q->splashes+i;
        if(born-existing->born<.075&&fabs(existing->u-u)*s->width<12){
            w->mergedSpray++;return;
        }
    }
    w->splashBudget--;w->splashes++;
    WSSplash298 *v=q->splashes+q->active++;
    double bias=wsClamp(tangent/230,-1,1);
    *v=(WSSplash298){.u=u,.born=born,.duration=.111+.062*energy,
                     .energy=energy,.bias=bias,.count=energy<.30?1:energy>.93?3:2};
    // The first jet is carried downwind; the counter-jet is smaller.
    // Never let a curved shoulder launch a jet into the glass.
    double side=bias>=0?1:-1;
    // Cosmetic throttling must not perturb the main rain or snow sequence.
    uint32_t seed=w->seed^0x9e3779b9u;
    double airborne=0;
    for(int i=0;i<v->count;i++){
        double lift=(36+48*energy)*(.87+.22*wsRandomSeed298(&seed));
        double lateral=(22+25*energy)*(.68+.40*wsRandomSeed298(&seed));
        if(i==1){lift*=.79;lateral*=-.84;}
        if(i==2){lift*=1.12;lateral*=.13;}
        double along=side*lateral+19*bias;
        v->jets[i]=(WSJet298){wsClamp((slope*lift+along)*norm,-80,80),
            fmin(-14,(slope*along-lift)*norm),
            (.58+.54*energy)*(.80+.28*wsRandomSeed298(&seed))*(i==0?1:.82)};
        airborne=fmax(airborne,-v->jets[i].vy/525);
    }
    v->duration=fmin(v->duration,fmax(.081,airborne));
}
static inline void wsExpire298(WSWater297 *q,double time){
    int kept=0;
    for(int i=0;i<q->active;i++){
        if(time-q->splashes[i].born>=q->splashes[i].duration)continue;
        if(i!=kept)q->splashes[kept]=q->splashes[i];
        kept++;
    }
    q->active=kept;
}
// Bounded ballistic highlights. The crest opens first and collapses
// quickly; the detached beads shrink as they fall back to the rim.
typedef struct { double x,y,r; } WSPoint298;
static inline bool wsJetPoint298(const WSSplash298 *v,int index,double dt,WSPoint298 *out){
    if(dt<0||dt>=v->duration||index<0||index>=v->count)return false;
    const WSJet298 *j=v->jets+index;
    double t=dt/v->duration;
    double y=(j->vy+525*dt)*dt;
    if(y>=0)return false;
    double radius=j->r*(1-t*t);
    if(radius<.23)return false;
    *out=(WSPoint298){j->vx*dt*(1-.48*dt),y,radius};
    return true;
}
#endif
