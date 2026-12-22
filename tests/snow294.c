#include "../WCDSnowFlight292.h"
#include <assert.h>
#include <stdio.h>

static WSWorld world;
static const WSBox294 input={54,54,284,48}, left={0,54,48,48}, right={344,54,48,48};

static void siblings(void){
    // Child frames in the bar, after converting through a zero-sized group.
    const WSBox294 frames[]={input,left,right};
    for(int i=0;i<3;i++)for(int j=0;j<3;j++){
        if(i==j)continue;
        WSBox294 boxes[]={frames[i],frames[j],frames[3-i-j],{0,0,0,0},{0,-854,392,956}};
        WSRow294 row;
        assert(wsRow294(boxes,5,392,102,&row));
        assert(boxes[row.input].w==284&&boxes[row.left].x==0&&boxes[row.right].x==344);
        assert(row.radius==24);
    }
    WSRow294 row;
    WSBox294 boxes[]={left,input,right,left};
    assert(!wsRow294(boxes,4,392,102,&row)); // double generation
    assert(!wsRow294(boxes,2,392,102,&row));
    assert(!wsRow294(boxes,WS294_CHILDREN+1,392,102,&row));
    boxes[2].x=290; // nested emoji, not the right control
    assert(!wsRow294(boxes,3,392,102,&row));
    boxes[2]=right;boxes[1].w=230; // inner record control
    assert(!wsRow294(boxes,3,392,102,&row));
    boxes[1]=input;boxes[1].y=-5;boxes[1].h=107;
    assert(!wsRow294(boxes,3,392,102,&row));
    boxes[1].y=0;boxes[1].h=102;
    assert(wsRow294(boxes,3,392,102,&row)&&row.radius==24);
    boxes[2].y=44;
    assert(!wsRow294(boxes,3,392,102,&row));
    WSBox294 compact[]={{0,0,40,40},{46,0,202,40},{254,0,40,40}};
    assert(wsRow294(compact,3,294,40,&row)&&row.radius==20);
    puts("PASS grouped input, all permutations, compact and multi-line, ambiguity and false targets");
}

static void slides(void){
    // Destination in front on push, behind on pop. Reverse halfway
    // through the gesture and repeat in the opposite layout direction.
    for(int i=0;i<=880;i++){
        double x=i>440?880-i:i;
        WSBox294 out={-.33*x,0,440,956},in={440-x,0,440,956};
        WSSpan294 s=wsExposed294(440,out,in,true);
        assert(s.lo==0&&s.hi==440-x);
        s=wsExposed294(440,in,out,false);
        assert(s.hi-s.lo==x&&(x==0||s.lo==440-x));
        out.x=.33*x;in.x=x-440;
        s=wsExposed294(440,out,in,true);
        assert(s.hi-s.lo==440-x&&(x==440||s.lo==x));
        s=wsExposed294(440,in,out,false);
        assert(s.lo==0&&s.hi==x);
    }
    WSSpan294 wide={0,440},close={0,352},back={56,440};
    assert(wsClosing294(wide,close).hi==264);
    assert(wsClosing294(wide,back).lo==112);
    assert(wsClosing294(close,wide).hi==440&&wsClosing294(back,wide).lo==0);
    assert(wsClosing294(close,close).hi==352);
    assert(wsClosing294(wide,(WSSpan294){0,68}).hi==0);
    WSBox294 a={0,0,440,956},b={20,0,380,956};
    assert(wsExposed294(440,a,b,true).hi==0);
    b.x=NAN;
    assert(wsExposed294(440,a,b,true).hi==0);
    puts("PASS push/pop occlusion, complete cover, gesture reversal, RTL and invalid geometry");
}

static void impacts(void){
    const WSBox294 boxes[]={input,left,right};
    WSRow294 row;
    assert(wsRow294(boxes,3,392,102,&row));
    int order[]={row.left,row.input,row.right};
    for(int hz=30;hz<=60;hz+=30){
        wsInit(&world,294,wsDefaults());
        wsResize(&world,440,956);
        for(int j=0;j<8;j++){
            WSSurface *s=world.surfaces+j;
            s->interior=true;
            if(j<3){
                WSBox294 f=boxes[order[j]];
                wsGeometry(&world,s,24+f.x,830+f.y,f.w,row.radius);
            }else wsGeometry(&world,s,19+82*(j-3),834,74,20);
            assert(s->visible&&!s->loaded);
        }
        for(int frame=0;frame<90*hz;frame++)wsAdvance(&world,1./hz,0);
        for(int j=0;j<8;j++)assert(world.surfaces[j].loaded);
        printf("PASS %d Hz: all five shortcuts, left, input and right collected from air (%lu hits)\n",hz,world.hits);
        // Freeze in-flight navigation. No old rim may collect the snow
        // passing over the newly visible page, including an unloaded rim.
        WSParticle p={.previousX=220,.x=220,.previousY=800,.y=935,.size=2,.mass=6,.active=true,.source=-1};
        double before[WSN_BINS];
        memcpy(before,world.surfaces[1].height,sizeof(before));
        for(int k=0;k<WSN_SURFACES;k++)world.surfaces[k].visible=false;
        assert(!wsLand(&world,&p)&&p.active);
        for(int i=0;i<hz;i++)wsAdvance(&world,1./hz,.81);
        for(int j=0;j<8;j++)world.surfaces[j].visible=true;
        assert(!memcmp(before,world.surfaces[1].height,sizeof(before)));
        assert(wsLand(&world,&p)&&!wsLand(&world,&p));
    }
    puts("PASS frozen page, no contacts behind new page, same heights on cancellation");
}
// Enter chat, go back and re-enter repeatedly. Same slot, same dimensions
// and even a shared native view must never resurrect an old height field.
static void roundTrips(void){
    wsInit(&world,294,wsDefaults());
    wsResize(&world,440,956);
    wsAdvance(&world,1./60,.4);
    for(int hop=0;hop<200;hop++){
        WSSurface *s=world.surfaces+3;
        s->interior=true;
        wsGeometry(&world,s,78,884,284,24);
        assert(!s->loaded&&!s->dirty&&!s->pending[0]&&!s->pending[1]);
        for(int i=0;i<s->n;i++)assert(s->height[i]==0&&s->speed[i]==0);
        WSParticle p={.previousX=220,.x=220,.previousY=831,.y=924,.size=3,.mass=8,.active=true,.source=-1};
        assert(wsLand(&world,&p)&&s->loaded);
        wsQueue(s,hop%2,8,44);
        wsShed(&world,3,hop%2);
        int debris=0;
        for(int j=WSN_FLAKES;j<WSN_COUNT;j++)debris+=world.particles[j].active;
        assert(debris>0);
        wsQueue(s,1-hop%2,4,36);
        WSParticle air[WSN_FLAKES];
        memcpy(air,world.particles,sizeof(air));
        double time=world.time,tilt=world.tilt,carry=world.carry;
        uint32_t seed=world.seed;
        wsLeavePage294(&world);
        assert(world.time==time&&world.tilt==tilt&&world.carry==carry&&world.seed==seed);
        assert(!memcmp(air,world.particles,sizeof(air)));
        assert(!s->visible&&!s->loaded&&!s->n&&!s->pending[0]&&!s->pending[1]);
        for(int j=WSN_FLAKES;j<WSN_COUNT;j++)assert(!world.particles[j].active);
        assert(world.hits==(unsigned long)hop+1);
        wsAdvance(&world,1./30,.4);
    }
    puts("PASS 100 workspace changes: no cross-page snow, shedding or chips, continuous flake state");
}
static void resumes325(void){
    wsInit(&world,325,wsDefaults());
    wsResize(&world,440,956);
    WSSurface *s=&world.surfaces[3];
    wsGeometry(&world,s,40,211,320,20);
    wsDeposit(&world,s,110,16,6);
    double sample[WSN_BINS];
    const size_t bytes=s->n*sizeof(double);
    memcpy(sample,s->height,bytes);
    for(int i=0;i<100;i++){
        wsLeavePage294(&world);
        assert(!wsResume325(&world,s,320,sample,sizeof(sample)+1));
        assert(!wsResume325(&world,s,320,sample,0));
        assert(wsResume325(&world,s,320,sample,bytes));
        assert(!s->visible&&s->dirty&&s->loaded&&!s->water.count);
        assert(!wsResume325(&world,s,320,sample,bytes));
        double width=i%3==0?320:i%3==1?220:500;
        wsGeometry(&world,s,20,143,width,24);
        assert(s->visible&&s->x==20&&s->y==143&&s->radius==24&&s->base[0]>0);
        if(width==320)assert(!memcmp(s->height,sample,bytes));
        double total=s->pending[0]+s->pending[1];
        for(int j=0;j<s->n;j++){
            assert(s->height[j]>=0&&s->height[j]<=s->limit);
            total+=s->height[j]*s->dx;
        }
        assert(fabs(total-16)<1e-7&&fabs(world.landed-total)<1e-7);
    }
    puts("PASS 100 snow restores: same contour, resize, mass, duplicate and invalid payloads");
}
int main(void){
    siblings();
    slides();
    impacts();
    roundTrips();
    resumes325();
    return 0;
}
