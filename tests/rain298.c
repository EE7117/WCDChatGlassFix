#include "../WCDSnowFlight292.h"
#include <assert.h>
#include <stdio.h>

static WSWorld w;
static WSSurface *setup(void){
    WSConfig c=wsDefaults();
    c.enabled=true;c.weather=WS297_RAIN;
    wsInit(&w,298,c);wsResize(&w,440,956);
    wsGeometry(&w,w.surfaces,20,120,400,24);
    return w.surfaces;
}
static WSParticle drop(double x,double speed,double mass){
    return (WSParticle){.active=true,.type=WSN_RAIN,.source=-1,.size=14,
        .previousX=x,.previousY=116,.x=x,.y=124,.vy=speed,.mass=mass};
}
static void drag(void){
    setup();
    double near=0,far=0;
    int foreground=0,background=0;
    for(int i=0;i<1024;i++){
        w.particles[0].y=w.height+20; // recycled below screen
        wsSpawn297(&w,0,false);
        WSParticle p=w.particles[0];
        assert(p.vy>0&&p.vy<p.terminal&&p.y<0&&p.size>4&&p.size<18);
        if(p.depth>.75){near+=p.size;foreground++;}
        if(p.depth<.25){far+=p.size;background++;}
        for(int j=0;j<100;j++){
            double before=p.vy;
            wsMove292(&p,3,.41,j*WSN_DT,wsBreeze292(j*WSN_DT));
            assert(p.vy>=before&&p.vy<=p.terminal+1e-8&&p.y>p.previousY);
        }
        assert(p.vx>0&&p.terminal-p.vy<.001);
    }
    assert(foreground&&background&&near/foreground>1.7*far/background);
    puts("PASS depth-dependent exposure and quadratic drag at 3x speed");
}
static void splash(void){
    WSSurface *s=setup();
    WSParticle p=drop(109,228,1.6);
    assert(wsLand(&w,&p)&&w.rainIn==1.6&&!s->water.active);
    p=drop(215,423,5);
    uint32_t seed=w.seed;
    assert(wsLand(&w,&p)&&w.seed==seed&&s->water.active==1);
    WSSplash298 v=s->water.splashes[0];
    assert(fabs(v.u*400-195)<1e-9&&fabs(v.born+WSN_DT*.5)<1e-9);
    assert(v.count==3&&v.jets[0].vx*v.jets[1].vx<0);
    for(int j=0;j<v.count;j++){
        double high=0;
        WSPoint298 out;
        assert(!wsJetPoint298(&v,j,-.01,&out));
        for(int k=1;k<=24;k++){
            if(!wsJetPoint298(&v,j,k*.008,&out))continue;
            assert(fabs(out.x)<13&&out.r>0&&out.r<1.4&&out.y<0);
            high=fmax(high,-out.y);
        }
        assert(high>1.2&&high<6);
        assert(!wsJetPoint298(&v,j,.18,&out));
    }
    p=drop(217,403,4.2);assert(wsLand(&w,&p));
    assert(s->water.active==1&&w.mergedSpray==1&&fabs(w.rainIn-10.8)<1e-8);
    for(int j=WSN_FLAKES;j<WSN_COUNT;j++)assert(!w.particles[j].active);
    for(int k=0;k<12;k++)wsStep(&w,0);
    assert(!s->water.active&&s->water.count==2);
    p=drop(218,406,4);p.type=WSN_DRIP;p.size=3;
    assert(wsLand(&w,&p)&&!s->water.active);
    puts("PASS impact timing, quiet mist, micro-jets, spatial suppression, expiry and no recursive splash");
}
static void slope(void){
    for(int sign=-1;sign<=1;sign+=2){
        WSSurface *s=setup();
        double x=220+sign*191;
        WSParticle p=drop(x,417,5);
        p.y=150;assert(wsLand(&w,&p));
        WSSplash298 a=s->water.splashes[0];
        assert(s->water.active==1&&a.bias*sign>0&&a.jets[0].vx*sign>0);
        assert(a.energy<.95&&a.energy>.10);
        wsGeometry(&w,s,60,710,280,20);
        assert(s->water.splashes[0].u==a.u&&s->water.splashes[0].born==a.born);
        wsLeavePage294(&w);assert(!wsHasCap297(s));
    }
    WSSurface *s=setup();
    for(int j=0;j<s->n;j++)s->height[j]=4;
    s->loaded=true;
    WSParticle p=drop(220,420,5);p.previousY=110;
    assert(wsLand(&w,&p)&&s->water.active==1);
    assert(s->water.splashes[0].energy<.30);
    puts("PASS outward shoulder deflection, snow damping, moving glass and page retirement");
}
static void saturated(void){
    WSSurface *s=setup();
    for(int j=0;j<WS297_BEADS;j++){
        WSParticle p=drop(49+14*j,250,1.9);
        assert(wsLand(&w,&p));
    }
    assert(s->water.count==WS297_BEADS);
    for(int j=0;j<50;j++){
        WSParticle p=drop(56,400,5);
        assert(wsLand(&w,&p));
    }
    assert(w.runoff==1&&s->water.film==wsCapacity297(w.config.thickness));
    double mass=w.rainOut+s->water.film;
    for(int i=0;i<s->water.count;i++)mass+=s->water.beads[i].mass;
    for(int j=WSN_FLAKES;j<WSN_COUNT;j++){
        WSParticle *p=w.particles+j;
        if(p->active)mass+=p->mass;
    }
    assert(fabs(mass-w.rainIn)<1e-8);
    for(int j=0;j<12;j++)wsStep(&w,0);
    WSParticle p=drop(56,410,5);
    assert(wsLand(&w,&p)&&w.runoff==2);
    wsLeavePage294(&w);
    assert(!s->water.film&&!s->water.active&&!s->water.count);
    puts("PASS saturated film absorbs 50 simultaneous impacts, releases later and balances mass");
}
static void loadTest(bool low){
    setup();w.conserve=low;
    w.config.density=w.config.speed=3;
    for(int k=0;k<WSN_SURFACES;k++)wsGeometry(&w,w.surfaces+k,5,30+k*38,430,18);
    int peak=0;
    for(int j=0;j<600;j++){
        wsAdvance(&w,WSN_DT,sin(.021*j));
        int n=0;
        for(int k=0;k<WSN_SURFACES;k++){
            WSWater297 *q=&w.surfaces[k].water;
            assert(q->active>=0&&q->active<=(low?1:WS298_SPLASHES));
            n+=q->active;
        }
        if(n>peak)peak=n;
        assert(n<=(low?4:8));
    }
    assert(peak&&w.splashes&&w.mergedSpray&&w.count==192);
    printf("PASS 24 surfaces 3x/3x conserve=%d peak=%d water=%lu drips=%lu bursts=%lu limited=%lu\n",
        low,peak,w.rainHits,w.runoff,w.splashes,w.mergedSpray);
}
int main(void){
    drag();splash();slope();saturated();
    loadTest(false);
    unsigned long hits=w.rainHits,drips=w.runoff;
    double mass=w.rainIn;
    uint32_t seed=w.seed;
    loadTest(true);
    assert(hits==w.rainHits&&drips==w.runoff&&mass==w.rainIn&&seed==w.seed);
    puts("PASS identical water budget and primary RNG under visual throttling");
    return 0;
}
