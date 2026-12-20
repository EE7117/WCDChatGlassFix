#include "../WCDSnowFlight292.h"
#include <stdio.h>
#include <assert.h>
static WSWorld world;
static WSFlight292 flights[WSN_FLAKES];
static WSPath292 curves[WSN_FLAKES];
static double starts[WSN_FLAKES];

static void fill(int k,double x,double y,double width,double radius){
    WSSurface *s=&world.surfaces[k];s->interior=k>1;
    wsGeometry(&world,s,x,y,width,radius);
    wsDust(&world,s,k>1?.82:1.48);
}
static void setup(void){
    wsInit(&world,292,wsDefaults());wsResize(&world,440,956);
    fill(0,48,870,344,31);
    fill(1,370,798,52,26);
    fill(2,164.33,70,111,19);
    fill(3,316,62,104,22);
    fill(4,12,381.33,416,20);
    fill(5,12,946,416,20);
}
static void planTest(int fps,double speed,bool tilted){
    setup();world.config.speed=speed;
    memset(flights,0,sizeof(flights));
    int samples=0,plans=0,types[4]={0};
    double worst=0;
    for(int frame=0;frame<fps*36;frame++){
        double now=(double)frame/fps;
        double gravity=tilted?.52*sin(now*1.34):0;
        wsAdvance(&world,1./fps,gravity);
        for(int i=0;i<world.count;i++){
            WSParticle *p=world.particles+i;
            assert(p->active&&p->type<4);
            types[p->type]++;
            WSFlight292 *f=flights+i;
            WSPath292 *path=curves+i;
            bool fresh,renew=wsReplan292(f,p,&world,false,frame+i,&fresh);
            samples++;
            if(!fresh){
                double elapsed=world.time-starts[i];
                double bin=elapsed/(WSN_DT*WS292_STRIDE);
                int j=(int)fmin(floor(bin),path->count-2);
                assert(j>=0&&elapsed<=path->duration+1e-6);
                double x=path->x[j]+(path->x[j+1]-path->x[j])*(bin-j);
                double y=path->y[j]+(path->y[j+1]-path->y[j])*(bin-j);
                if(fabs(p->x-x)<world.width*.5){
                    worst=fmax(worst,hypot(x-p->x,y-p->y));
                    assert(fabs(y-p->y)<.00001);
                }else assert(renew);
            }
            if(renew){
                starts[i]=world.time;
                wsPredict292(f,path,p,&world,i);
                assert(path->count<=WS292_KNOTS);
                assert(path->x[0]==p->x&&path->y[0]==p->y);
                plans++;
            }
        }
    }
    for(int i=0;i<4;i++)assert(types[i]>0);
    printf("%d Hz, %.2fx, tilt=%d, %d plans / %d samples (%.2f%%), peak offset %.3f pt\n",
           fps,speed,tilted,plans,samples,plans*100./samples,worst);
    assert(plans<samples*(tilted?.4:.16));
    assert(worst<(tilted?3.0:1.0));
}

static void manyRims(void){
    setup();
    // Exposed top edges from a home page; a scrolled-off edge and a full
    // background container are not ledges. A shared pair cannot count twice.
    assert(wsRim292(164,70,111,38,440,956)&&wsRim292(12,381,416,559,440,956));
    assert(!wsRim292(12,-22,416,397,440,956)&&!wsRim292(0,0,440,956,440,956));
    assert(wsSameRim292(316,62,104,372,62,48));
    assert(!wsSameRim292(316,62,48,372,62,48));
    assert(!wsSameRim292(316,62,104,316,71,104));
    for(int k=0;k<WSN_SURFACES;k++){
        fill(k,12,24+36*k,416,16);
        WSSurface *s=&world.surfaces[k];
        for(int j=0;j<s->n;j++)s->height[j]=0;
    }
    world.landed=0;
    for(int k=0;k<WSN_SURFACES;k++){
        double y=world.surfaces[k].y;
        WSParticle p={.previousX=160,.x=160,.previousY=y-16,.y=956,.mass=6,.active=true,.source=-1};
        assert(wsLand(&world,&p)&&!wsLand(&world,&p));
        assert(world.surfaces[k].height[74]>0);
    }
    assert(world.landed==6*WSN_SURFACES);
    setup();
    int high=0,low=0;
    for(int i=0;i<60*90;i++){
        wsAdvance(&world,WSN_DT,0);
        if(i>=60*30)for(int j=0;j<world.count;j++){
            WSParticle *p=world.particles+j;
            if(wsAlpha(p)<.09)continue;
            if(p->y>=0&&p->y<381)high++;
            if(p->y>=381&&p->y<870)low++;
        }
    }
    double bottom=0;
    for(int i=0;i<world.surfaces[0].n;i++)bottom+=world.surfaces[0].height[i];
    assert(bottom/world.surfaces[0].n>1.70);
    double ratio=(low/489.)/(high/381.);
    assert(ratio>.5&&ratio<2);
    printf("lower / upper density %.2f per unit height\n",ratio);
    puts("PASS many visible rims, no duplicate contacts, lower surfaces still collect");
}
int main(void){
    manyRims();
    planTest(60,1,false);planTest(30,1,false);planTest(60,3,false);
    planTest(60,1,true);planTest(30,3,true);
    return 0;
}
