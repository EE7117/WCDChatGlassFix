#include "../WCDSnowFlight292.h"
#include <assert.h>
#include <stdio.h>

static WSWorld world;
static const WSBox294 voice[]={{54,54,230,48},{0,54,48,48},{344,54,48,48},{290,54,48,48}};
static const WSBox294 typing[]={{54,54,308,48},{0,54,48,48},{368,54,48,48}};

static void groups(void){
    WSRow294 row;
    int count=0;
    for(int a=0;a<4;a++)for(int b=0;b<4;b++)for(int c=0;c<4;c++){
        if(a==b||a==c||b==c)continue;
        WSBox294 boxes[]={voice[a],voice[b],voice[c],voice[6-a-b-c],{0,0,0,0}};
        assert(wsRow294(boxes,5,392,102,&row));
        assert(boxes[row.input].w==230&&boxes[row.emoji].x==290&&row.radius==24);
        assert(boxes[row.left].x==0&&boxes[row.right].x==344);
        count++;
    }
    assert(count==24);
    assert(wsShortField296(voice[0],392,102));
    assert(!wsShortField296(typing[0],416,102));
    assert(wsRow294(typing,3,416,102,&row)&&row.emoji==-1);
    WSBox294 embedded[]={typing[0],typing[1],typing[2],{308,54,48,48}};
    assert(wsRow294(embedded,4,416,102,&row)&&row.emoji==-1);
    WSBox294 bad[]={voice[0],voice[1],voice[2],voice[3],voice[3]};
    assert(!wsRow294(bad,3,392,102,&row));
    assert(!wsRow294(bad,5,392,102,&row));
    bad[3].x-=12;
    assert(!wsRow294(bad,4,392,102,&row));
    bad[3]=voice[3];bad[3].y-=8;
    assert(!wsRow294(bad,4,392,102,&row));
    for(int w=270;w<=850;w+=10){
        WSBox294 resized[4];
        for(int n=0;n<4;n++)resized[n]=wsFit295(voice[n],n+1,w-392,0);
        assert(wsRow294(resized,4,w,102,&row));
        assert(resized[row.emoji].x==w-102&&resized[row.input].w==w-162);
    }
    puts("PASS 24 voice permutations, compact and wide, embedded emoji, missing and duplicate peers");
}

static WSParticle probe(double x,double y0,double y1){
    return (WSParticle){.previousX=x,.x=x,.previousY=y0,.y=y1,.size=1,.mass=5,.source=-1,.active=true};
}
static void setup(void){
    wsInit(&world,296,wsDefaults());
    wsResize(&world,440,956);
    for(int k=0;k<4;k++){
        WSSurface *s=&world.surfaces[k];
        s->interior=true;
        wsGeometry(&world,s,24+voice[k].x,884,voice[k].w,24);
    }
}
static void gutters(void){
    setup();
    for(int j=0;j<4;j++){
        WSParticle p=probe(24+voice[j].x+.5*voice[j].w,870,940);
        assert(wsLand(&world,&p)&&!wsLand(&world,&p));
        assert(world.surfaces[j].contacts==1);
    }
    int misses=0;
    for(int k=0;k<3;k++){
        double edge=k==0?72:k==1?308:362;
        for(int i=1;i<60;i++){
            WSParticle p=probe(edge+.1*i,870,950);
            assert(!wsLand(&world,&p)&&p.active);
            misses++;
        }
    }
    assert(world.hits==4&&misses==177);
    // The earlier merged approximation would stop a flake in this gap.
    wsGeometry(&world,&world.surfaces[0],78,884,284,24);
    WSParticle old=probe(311,870,940);
    assert(wsLand(&world,&old));
    for(int n=0;n<100;n++){
        wsGeometry(&world,&world.surfaces[0],78,884,230,24);
        WSParticle p=probe(311,870,940);
        assert(!wsLand(&world,&p));
        wsGeometry(&world,&world.surfaces[0],78,884,284,24);
    }
    puts("PASS reproduced old bridge, 177 free crossings, four independent impacts, 100 field changes");
}
static void board(void){
    assert(wsBoardRadius296(16,0)==16&&wsBoardRadius296(16,12)==16);
    assert(wsBoardRadius296(0,12)==12&&wsBoardRadius296(0,0)==0);
    assert(wsBoardRadius296(NAN,NAN)==0);
    wsInit(&world,296,wsDefaults());wsResize(&world,440,956);
    WSSurface *s=&world.surfaces[0];
    s->interior=true;
    wsGeometry(&world,s,0,570,440,193);
    WSParticle p=probe(46,562,574);
    assert(wsImpact(s,&p)>1);
    wsGeometry(&world,s,0,570,440,wsBoardRadius296(16,0));
    assert(wsImpact(s,&p)<=1);
    for(int x=0;x<=440;x++){
        double d=wsArc(s->width,s->radius,x);
        assert(d>=0&&d<=16);
        if(x>=16&&x<=424)assert(d==0);
        WSParticle below=probe(x,588,930);
        assert(wsImpact(s,&below)>1);
    }
    for(int i=0;i<s->n;i++)assert(s->base[i]>=0&&s->base[i]<=16);
    assert(wsLand(&world,&p)&&s->contacts==1);
    puts("PASS reproduced old arc, 408 pt flat top, rounded ends, no collisions across sticker area");
}
static unsigned long run(int hz){
    setup();
    for(int j=0;j<5;j++){
        WSSurface *s=&world.surfaces[j+4];
        s->interior=true;
        wsGeometry(&world,s,19+82*j,834,74,20);
    }
    for(int i=0;i<90*hz;i++)wsAdvance(&world,1./hz,0);
    for(int j=0;j<9;j++)assert(world.surfaces[j].contacts>0);
    printf("PASS %d Hz nine rims: voice=%lu emoji=%lu plus=%lu left=%lu\n",hz,
           world.surfaces[0].contacts,world.surfaces[3].contacts,world.surfaces[2].contacts,world.surfaces[1].contacts);
    return world.hits;
}
int main(void){
    groups();gutters();board();
    unsigned long hits=run(30);
    assert(run(60)==hits);
    return 0;
}
