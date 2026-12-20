#include "../WCDSnowFlight292.h"
#include <assert.h>
#include <stdio.h>

static WSWorld w;
static void start(int mode){
    WSConfig c=wsDefaults();c.enabled=true;c.weather=mode;
    wsInit(&w,297,c);wsResize(&w,440,956);
}
static void geometry(void){
    // The voice group, quick actions and board match the independent
    // rounded surfaces from the preceding release.
    for(int i=0;i<10;i++)w.surfaces[i].interior=true;
    wsGeometry(&w,&w.surfaces[0],24,510,48,24);
    wsGeometry(&w,&w.surfaces[1],78,510,230,24);
    wsGeometry(&w,&w.surfaces[2],314,510,48,24);
    wsGeometry(&w,&w.surfaces[3],368,510,48,24);
    for(int j=0;j<5;j++)wsGeometry(&w,&w.surfaces[4+j],19+82*j,460,74,20);
    wsGeometry(&w,&w.surfaces[9],0,570,440,16);
}
static void audit(void){
    double rain=w.rainOut,snow=w.escaped;
    for(int i=0;i<WSN_SURFACES;i++){
        WSSurface *s=w.surfaces+i;
        if(w.config.weather==WS297_RAIN)assert(!s->loaded);
        if(w.config.weather==WS297_SNOW)assert(!s->water.count);
        assert(s->water.count>=0&&s->water.count<=WS297_BEADS);
        assert(isfinite(s->water.film)&&s->water.film>=0);
        rain+=s->water.film;
        for(int j=0;j<s->water.count;j++){
            WSBead297 b=s->water.beads[j];
            assert(isfinite(b.v)&&b.u>=0&&b.u<=1&&b.mass>0);
            rain+=b.mass;
        }
        for(int j=0;j<s->n;j++)snow+=s->height[j]*s->dx;
        snow+=s->pending[0]+s->pending[1];
    }
    for(int j=0;j<WSN_COUNT;j++){
        WSParticle p=w.particles[j];if(!p.active)continue;
        assert(isfinite(p.x)&&isfinite(p.y)&&isfinite(p.vx)&&isfinite(p.vy));
        if(j<WSN_FLAKES)assert((p.type==WSN_RAIN)==wsRainSlot297(w.config.weather,j));
        else if(p.type==WSN_DRIP)rain+=p.mass;
        else if(p.type==WSN_CHIP)snow+=p.mass;
        else assert(0 && "unexpected debris type");
    }
    assert(fabs(rain-w.rainIn)<1e-7*fmax(1,w.rainIn));
    assert(fabs(snow-w.landed)<1e-7*fmax(1,w.landed));
}
static WSParticle rain(double x,double y,double end){
    return (WSParticle){.active=true,.type=WSN_RAIN,.size=16,.mass=4,.source=-1,
        .x=x,.previousX=x,.previousY=y,.y=end,.vy=405,.age=1,.flight=1};
}
static void impacts(void){
    start(WS297_RAIN);geometry();
    WSParticle p=rain(311,502,560);
    assert(!wsLand(&w,&p)); // voice/emoji gap
    p=rain(200,500,508);assert(!wsLand(&w,&p)); // no early trail contact
    p=rain(200,505,608);assert(wsLand(&w,&p)&&!wsLand(&w,&p));
    assert(w.rainHits==1&&w.surfaces[1].water.count==1&&!w.surfaces[9].water.count);
    p=rain(201,505,518);assert(wsLand(&w,&p));
    assert(w.surfaces[1].water.count==1&&w.surfaces[1].water.beads[0].mass==8);
    // Two immediate impacts on the same spot retain both masses but
    // share one short, two-jet splash in the local surface path.
    assert(w.splashes==1&&w.mergedSpray==1);
    assert(w.surfaces[1].water.active==1&&w.surfaces[1].water.splashes[0].count==2);
    p=rain(311,510,620);assert(wsLand(&w,&p)&&w.surfaces[9].water.count==1);
    audit();
    WSWater297 q=w.surfaces[1].water;
    wsGeometry(&w,&w.surfaces[1],66,884,308,24);
    assert(!memcmp(&q,&w.surfaces[1].water,sizeof(q)));
    puts("PASS tip sweep, gap, first rim, coalescence, highlights, local keyboard/resize tracking");
}
static void motion(void){
    for(int sign=-1;sign<=1;sign+=2){
        start(WS297_RAIN);geometry();
        WSParticle p=rain(195,500,527);assert(wsLand(&w,&p));
        WSSurface *s=&w.surfaces[1];double initial=s->water.beads[0].u;
        wsWaterStep297(&w,1);assert(s->water.beads[0].u==initial);
        w.tilt=.85*sign;
        for(int i=0;i<18;i++)wsWaterStep297(&w,1);
        assert((s->water.beads[0].u-initial)*sign>0);
        w.tilt=0;for(int i=0;i<96;i++)wsWaterStep297(&w,1);
        assert(s->water.count==1&&s->water.beads[0].v==0);
        wsShake(&w,1);assert(fabs(s->water.beads[0].v)>60);
        w.tilt=sign;for(int i=0;i<130&&s->water.count;i++)wsWaterStep297(&w,1);
        assert(w.runoff==1&&!s->water.count);
        for(int i=WSN_FLAKES;i<WSN_COUNT;i++){
            WSParticle *drop=&w.particles[i];
            if(drop->type!=WSN_DRIP)continue;
            assert(drop->source==1&&drop->vx*sign>0);
            drop->previousY=500;drop->y=590;
            assert(wsLand(&w,drop)&&w.surfaces[9].water.count==1);
        }
        audit();
    }
    puts("PASS tilt in both directions, settle, shake, edge runoff and second rim");
}
static unsigned long simulate(int mode,int hz){
    start(mode);geometry();w.conserve=(hz==30);
    for(int frame=0;frame<hz*32;frame++){
        double g=frame<hz*10?0:frame<hz*21?.65:-.54;
        wsAdvance(&w,1./hz,g);
        if(frame%hz==0)audit();
    }
    audit();
    for(int j=0;j<10;j++)assert(w.surfaces[j].contacts>0);
    int rainCount=0;
    for(int i=0;i<w.count;i++)rainCount+=w.particles[i].type==WSN_RAIN;
    assert(w.count==64&&rainCount==(mode==WS297_RAIN?64:32));
    assert(w.rainHits&&w.runoff&&w.rainIn>0);
    if(mode==WS297_MIXED)assert(w.landed>0&&w.hits>w.rainHits);
    else assert(w.landed==0&&w.hits==w.rainHits);
    printf("PASS %dHz mode=%d rain=%d snow=%d waterHits=%lu snowHits=%lu runoff=%lu\n",
           hz,mode,rainCount,w.count-rainCount,w.rainHits,w.hits-w.rainHits,w.runoff);
    return w.hits;
}
// CA moves the streaks between solver samples. A fixed tilt should not
// change tip position at any knot, even at maximum speed.
static void trails(void){
    start(WS297_RAIN);w.config.speed=3;
    for(int sign=-1;sign<=1;sign++){
        w.tilt=.65*sign;
        wsSpawn297(&w,0,false);
        WSParticle p=w.particles[0];
        WSFlight292 flight={0};WSPath292 path={0};
        wsPredict292(&flight,&path,&p,&w,0);
        assert(path.count>1&&path.count<=WS292_KNOTS&&isfinite(path.angle));
        assert(fabs(tan(-path.angle)-(path.x[1]-p.x)/(path.y[1]-p.y))<1e-9);
        double time=w.time;
        for(int i=1;i<path.count;i++){
            for(int j=0;j<WS292_STRIDE;j++){
                time+=WSN_DT;
                wsMove292(&p,w.config.speed,w.tilt,time,wsBreeze292(time));
            }
            assert(hypot(path.x[i]-p.x,path.y[i]-p.y)<1e-8);
        }
    }
    puts("PASS rain trail angle and predicted tip at every 3x flight knot");
}
static void switches(void){
    start(WS297_SNOW);geometry();
    assert(wsDefaults().weather==WS297_SNOW);
    for(int i=0;i<90;i++){
        int mode=(i+1)%3;
        wsWeather297(&w,mode);
        assert(!w.count&&w.config.weather==mode&&!w.hits&&!w.rainHits&&!w.runoff);
        for(int j=0;j<WSN_COUNT;j++)assert(!w.particles[j].active);
        for(int j=0;j<WSN_SURFACES;j++)assert(!wsHasCap297(&w.surfaces[j]));
        geometry();w.config.density=i%2?3:.25;w.config.speed=i%2?3:.25;
        for(int j=0;j<35;j++)wsAdvance(&w,1./60,.7);
        audit();
        int n=w.count;double t=w.time;wsWeather297(&w,mode);
        assert(n==w.count&&t==w.time);
        wsLeavePage294(&w);audit();
        assert(w.time==t&&w.count==n);
        for(int j=0;j<WSN_SURFACES;j++)assert(!wsHasCap297(&w.surfaces[j]));
    }
    wsWeather297(&w,WS297_RAIN);geometry();w.config.accumulate=false;
    for(int i=0;i<120;i++)wsAdvance(&w,1./30,0);
    assert(!w.hits&&!w.rainIn&&w.count>0);
    wsWeather297(&w,99);assert(w.config.weather==WS297_SNOW);
    puts("PASS 90 mode changes and page exits, no stale beads or sprites, disabled collection");
}
static void stress(void){
    start(WS297_MIXED);w.config.density=3;w.config.speed=3;w.config.thickness=2;
    for(int k=0;k<WSN_SURFACES;k++)wsGeometry(&w,&w.surfaces[k],8,27+38*k,424,17);
    for(int i=0;i<1200;i++){
        if(i%120==0)wsShake(&w,1);
        wsAdvance(&w,1./60,sin(i*.041));
        if(i%30==0)audit();
    }
    audit();
    assert(w.count==WSN_FLAKES&&w.runoff>0);
    puts("PASS 24 rims at 3x speed and 3x density, independent water and snow budgets");
}
int main(void){
    impacts();motion();
    for(int mode=WS297_RAIN;mode<=WS297_MIXED;mode++){
        unsigned long hits=simulate(mode,60);assert(hits==simulate(mode,30));
    }
    trails();switches();stress();
    return 0;
}
