#include "../WCDSnowPhysics.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

static WSWorld world,other;
static double mass(const WSSurface *s){
    double m=0;
    for(int j=0;j<s->n;j++){
        double h=s->height[j];
        assert(isfinite(h)&&h>=0&&h<=s->limit+1e-9);
        m+=h*s->dx;
    }
    return m;
}
static void audit(WSWorld *w){
    double total=w->escaped;
    for(int i=0;i<WSN_SURFACES;i++){
        WSSurface *s=&w->surfaces[i];
        assert(s->pending[0]>=0&&s->pending[1]>=0);
        total+=mass(s)+s->pending[0]+s->pending[1];
    }
    for(int j=WSN_FLAKES;j<WSN_COUNT;j++){
        WSParticle *p=&w->particles[j];
        if(p->active){
            assert(p->mass>0&&p->size>=1&&p->size<=4);
            total+=p->mass;
        }
    }
    assert(fabs(total-w->landed)<(1+w->landed)*1e-9);
}
static void prepare(WSWorld *w){
    wsInit(w,175,wsDefaults());wsResize(w,440,956);
    wsGeometry(w,&w->surfaces[0],18,850,320,31);
    wsGeometry(w,&w->surfaces[1],352,850,62,31);
}
static void collision(void){
    prepare(&world);
    WSSurface *main=world.surfaces,*circle=main+1;
    assert(main->n==160&&circle->n==31);
    assert(wsArc(62,31,31)==0&&wsArc(62,31,0)==31);
    assert(wsImpact(main,&(WSParticle){.previousX=160,.x=170,.previousY=780,.y=930})<1);
    wsGeometry(&world,&world.surfaces[2],18,800,320,24);
    WSParticle p={.previousX=200,.x=100,.previousY=760,.y=940,.active=true,.mass=20,.source=-1};
    assert(wsLand(&world,&p)&&!wsLand(&world,&p));
    assert(mass(main)==0&&fabs(mass(main+2)-20)<1e-8);
    audit(&world);
    // An oblique segment with both ends above the snow crosses an inner peak.
    wsDeposit(&world,main,140,55,6);
    p=(WSParticle){.previousX=90,.x=190,.previousY=846,.y=847,.mass=7,.active=true,.source=-1};
    assert(wsImpact(main,&p)<.55&&wsLand(&world,&p));
    p=(WSParticle){.previousX=100,.x=120,.previousY=790,.y=920,.mass=3,.active=true,.source=2,.type=WSN_CHIP};
    double before=mass(main);
    assert(wsLand(&world,&p)&&fabs(mass(main)-before-3)<1e-8);
    assert(!wsLand(&world,&p));
    main->visibleMin=180;
    assert(wsImpact(main,&p)>1);
    p=(WSParticle){.previousX=383,.x=383,.previousY=820,.y=856,.mass=8,.active=true,.source=-1};
    assert(wsLand(&world,&p)&&fabs(mass(circle)-8)<1e-8);
    puts("PASS swept collisions, earliest contact, clipped region, secondary landing, no double count");
}
static void symmetric(void){
    prepare(&world);prepare(&other);
    WSSurface *l=world.surfaces,*r=other.surfaces;
    wsDeposit(&world,l,178,95,8);wsDeposit(&other,r,178,95,8);
    world.landed=other.landed=95;
    bool left=false,right=false;
    for(int i=0;i<260;i++){
        wsStep(&world,-.85);wsStep(&other,.85);
        if(i==45){
            double a=0,b=0;
            for(int j=0;j<l->n/2;j++){a+=l->height[j];b+=r->height[j];}
            assert(a>40&&b<.01);
        }
        for(int j=0;j<l->n;j++)assert(fabs(l->height[j]-r->height[r->n-1-j])<1e-7);
        for(int j=WSN_FLAKES;j<WSN_COUNT;j++){
            if(world.particles[j].active&&world.particles[j].vx<0)left=true;
            if(other.particles[j].active&&other.particles[j].vx>0)right=true;
        }
        audit(&world);audit(&other);
    }
    assert(left&&right&&world.escaped>90&&other.escaped>90);
    puts("PASS mirrored flow and shedding from both ends");
}
static void still(void){
    prepare(&world);
    WSSurface *s=world.surfaces;
    wsDust(&world,s,2.4);
    for(int i=0;i<48;i++)wsStep(&world,.47);
    double v=s->speed[80];
    wsStep(&world,-.7);assert(v>0&&s->speed[80]>0);
    for(int i=0;i<900;i++)wsStep(&world,i%2?.025:-.025);
    double h[WSN_BINS];
    memcpy(h,s->height,sizeof(h));
    for(int i=0;i<180;i++)wsStep(&world,0);
    double drift=0;
    for(int j=0;j<s->n;j++)drift=fmax(drift,fabs(s->height[j]-h[j]));
    printf("settled drift %.8f pt\n",drift);
    assert(drift<.0001&&world.tilt==0);
    double before=mass(s);
    wsShake(&world,1);assert(mass(s)<before);
    before=mass(s);wsShake(&world,1);assert(mass(s)==before);
    audit(&world);
    puts("PASS rest, noise dead zone, inertia, shake and cooldown");
}
static void cadence(WSWorld *w,int fps){
    prepare(w);
    wsDust(w,w->surfaces,2.2);
    for(int i=0;i<24*fps;i++){
        int second=i/fps;
        wsAdvance(w,1./fps,second<5?0:second<10?.43:second<18?-.68:0);
    }
    audit(w);
}
static void stress(void){
    prepare(&world);
    WSWorld *w=&world;
    w->config.speed=3; w->config.density=3;
    for(int i=0;i<10000;i++){
        if(i%29==0){
            w->config.thickness=wsRange(w,2,20);
            wsGeometry(w,w->surfaces,0,850,i%2?wsRange(w,2,2800):160,35);
            wsDeposit(w,w->surfaces,75,130,5);w->landed+=130;
        }
        if(i%80==0)wsShake(w,.7);
        wsAdvance(w,1./60,.93*sin(i*.035));
        audit(w);
    }
    assert(w->count==192);
    assert(wsAdvance(w,4,1)==5);
    assert(wsAdvance(w,NAN,NAN)==0);
    wsGeometry(w,w->surfaces,0,0,NAN,0);assert(!w->surfaces->visible);
    wsGeometry(w,w->surfaces,0,0,1,0);assert(!w->surfaces->visible);
    audit(w);
    puts("PASS 10000 steps, mass balance, finite bounds, saturation, resizing and frame stalls");
}
static void winter(void){
    prepare(&world);
    WSSurface *s=world.surfaces;
    wsDust(&world,s,1.48);wsDust(&world,s+1,3.25);
    for(int i=0;i<36000;i++){
        wsAdvance(&world,WSN_DT,0);
        if(i%60==0)audit(&world);
    }
    double avg=mass(s)/s->width;
    double low=100,high=0;
    for(int i=20;i<s->n-20;i++){
        low=fmin(low,s->height[i]);high=fmax(high,s->height[i]);
    }
    printf("600s stationary mean %.2f, interior %.2f..%.2f pt\n",avg,low,high);
    assert(avg>2&&avg<6&&high-low>1);
    // A moderate lean builds a shoulder before a stronger lean releases it.
    prepare(&world);
    wsDust(&world,s,2.1);wsDust(&world,s+1,3.25);
    double first=mass(s),second=mass(s+1);
    for(int i=0;i<110;i++)wsStep(&world,-.37);
    assert(mass(s)>.78*first&&mass(s+1)>.5*second);
    for(int i=0;i<320;i++)wsStep(&world,-.83);
    assert(mass(s)<first*.05&&mass(s+1)<.05*second);
    audit(&world);
    puts("PASS independent capsule and circle, loose snow load and release");
}
static void orientation(void){
    assert(wsLateral(.2,.6,0,0)==.2&&wsLateral(.2,.6,0,2)==-.2);
    assert(wsLateral(.2,.6,0,1)==.6&&wsLateral(.2,.6,0,3)==-.6);
    prepare(&world);world.config.gravity=false;world.config.accumulate=false;
    world.config.density=.25;world.config.speed=.25;
    for(int i=0;i<500;i++)wsAdvance(&world,1./30,1);
    assert(world.count==16&&world.tilt==0&&world.landed==0);
    puts("PASS orientation and disabled gravity / accumulation");
}
static void compareCadences(void){
    // Compare live state, excluding padding and disposable scratch buffers.
    assert(world.seed==other.seed&&world.count==other.count);
    assert(fabs(world.time-other.time)<1e-9);
    for(int i=0;i<WSN_COUNT;i++){
        WSParticle p=world.particles[i],q=other.particles[i];
        assert(p.active==q.active&&p.type==q.type);
        if(p.active)assert(hypot(p.x-q.x,p.y-q.y)<1e-7&&fabs(p.mass-q.mass)<1e-7);
    }
    for(int i=0;i<WSN_SURFACES;i++){
        WSSurface *a=world.surfaces+i,*b=other.surfaces+i;
        assert(a->n==b->n);
        for(int j=0;j<a->n;j++)assert(fabs(a->height[j]-b->height[j])<1e-7);
    }
}
int main(void){
    collision();symmetric();still();
    cadence(&world,30);cadence(&other,60);
    compareCadences();
    cadence(&other,120);compareCadences();
    puts("PASS seeded 30/60/120 Hz equivalence");
    stress();winter();orientation();
    return 0;
}
