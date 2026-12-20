#include "../WCDSnowFlight292.h"
#include <assert.h>
#include <stdio.h>

static WSWorld w;
static double load(const WSSurface *s){
    double mass=0;
    for(int j=0;j<s->n;j++)mass+=s->height[j]*s->dx;
    return mass;
}
static void chat(void){
    wsInit(&w,293,wsDefaults());
    wsResize(&w,440,956);
    // Measured input row and five distinct shortcuts, with real gutters.
    double rims[][4]={{78,884,284,24},{24,884,48,24},{368,884,48,24}};
    for(int k=0;k<8;k++){
        WSSurface *s=w.surfaces+k;s->interior=true;
        if(k<3)wsGeometry(&w,s,rims[k][0],rims[k][1],rims[k][2],rims[k][3]);
        else wsGeometry(&w,s,19+82*(k-3),834,74,20);
        assert(s->visible&&!s->dirty&&!s->loaded&&load(s)==0);
    }
}
static void cold(void){
    chat();
    for(int i=0;i<100;i++){
        wsShake(&w,1);wsStep(&w,sin(i*.17));
        for(int k=0;k<8;k++){
            WSSurface *s=w.surfaces+k;
            assert(!s->loaded&&!s->dirty&&load(s)==0);
            for(int j=0;j<=s->n;j++)assert(s->speed[j]==0);
        }
    }
    assert(!w.hits&&w.landed==0);
    w.config.speed=3;w.config.density=3;
    assert(wsAdvance(&w,.4,0)==5);
    assert(w.landed==0&&w.hits==0);
    for(int pass=0;pass<3;pass++){
        chat();
        WSParticle *p=w.particles;
        *p=(WSParticle){.active=true,.size=2,.x=220,.y=832.9,.vy=44,.source=-1,
                        .mass=4,.flight=pass==0?0:.5,.age=pass==1?.01:.5};
        wsStep(&w,0);
        assert(w.hits==(unsigned long)(pass==2));
        assert(fabs(load(w.surfaces+5)-(pass==2?4:0))<1e-8);
    }
    WSSurface *ledge=w.surfaces+5;
    wsQueue(ledge,0,.005,54);
    for(int i=0;i<90;i++)wsShed(&w,5,0);
    assert(!w.particles[WSN_FLAKES].active&&ledge->pending[0]==.005);
    wsQueue(ledge,0,2,54);wsShed(&w,5,0);
    assert(fabs(w.particles[WSN_FLAKES].mass+ledge->pending[0]-2.005)<1e-8);
    WSParticle air=w.particles[0];
    w.particles[WSN_FLAKES].active=true;
    wsClear293(&w);
    assert(w.hits==0&&!w.surfaces[5].loaded&&!w.particles[WSN_FLAKES].active);
    assert(w.particles[0].active&&w.particles[0].y==air.y&&w.particles[0].phase==air.phase);
    wsGeometry(&w,w.surfaces+5,78,545,284,24);
    assert(load(w.surfaces+5)==0);
    puts("PASS cold, invisible respawn, first visible hit, stall, toggle and reuse");
}
static int classify(double x,double y,double width,double h,double r,bool control){
    return wsComposer293(x,y,width,h,r,392,102,control,r>0);
}
static void geometry(void){
    assert(classify(54,54,284,48,24,false)==WS293_INPUT);
    assert(classify(0,54,48,48,0,true)==WS293_SIDE);
    assert(classify(344,54,48,48,0,true)==WS293_SIDE);
    assert(classify(290,54,48,48,0,true)==WS293_NONE); // nested emoji
    assert(classify(54,54,230,48,0,true)==WS293_NONE);
    assert(classify(0,-854,392,956,0,false)==WS293_NONE);
    assert(classify(0,0,0,0,0,false)==WS293_NONE);
    assert(wsComposer293(54,5,284,144,24,392,150,false,true)==WS293_INPUT);
    chat();
    for(int i=0;i<8;i++){
        WSSurface *s=w.surfaces+i;
        double x=i==0?179:s->x+s->width*.5;
        WSParticle p={.previousX=x,.x=x,.previousY=i==0?800:s->y-10,.y=940,
            .size=2,.mass=6,.active=true,.source=-1};
        assert(wsLand(&w,&p)&&!wsLand(&w,&p));
        assert(fabs(load(s)-6)<1e-8);
    }
    WSParticle chip={.type=WSN_CHIP,.source=5,.x=220,.previousX=220,
        .previousY=845,.y=920,.active=true,.size=3,.mass=2};
    assert(wsLand(&w,&chip)&&fabs(load(w.surfaces)-8)<1e-8);
    for(int i=0;i<120;i++){
        wsGeometry(&w,w.surfaces,78+120*sin(.1*i),884-i*2,284,24);
        assert(fabs(load(w.surfaces)-8)<1e-8);
    }
    puts("PASS real chat geometry, two buttons, five shortcuts, gutters, moving input and secondary landing");
}
static void indexCheck(void){
    chat();
    for(int k=8;k<WSN_SURFACES;k++){
        WSSurface *s=w.surfaces+k;
        wsGeometry(&w,s,wsRange(&w,-60,200),wsRange(&w,-8,970),wsRange(&w,60,350),25);
        wsDeposit(&w,s,s->x+45,54,5);
    }
    WSIndex293 index;wsIndex293(&index,&w);
    long candidates=0;
    for(int j=0;j<50000;j++){
        WSParticle p={.size=wsRange(&w,1,12),.previousX=wsRange(&w,-10,450),.previousY=wsRange(&w,-20,976)};
        p.x=p.previousX+wsRange(&w,-8,8);
        p.y=p.previousY+wsRange(&w,0,j%11?4:900);
        uint32_t mask=wsCandidates293(&index,&p);
        for(int k=0;k<WSN_SURFACES;k++){
            if(wsImpact(w.surfaces+k,&p)<=1)assert(mask&(1u<<k));
            candidates+=!!(mask&(1u<<k));
        }
    }
    assert(candidates<50000*WSN_SURFACES/4);
    printf("PASS 50000 swept segments, %ld / %d potential pairs, no missed crossings\n",candidates,50000*WSN_SURFACES);
    chat();
    for(int i=0;i<5400;i++)wsAdvance(&w,WSN_DT,0);
    for(int k=0;k<8;k++)assert(w.surfaces[k].loaded&&load(w.surfaces+k)>0);
    printf("PASS all 8 initially clear chat surfaces collected natural snow, %lu impacts\n",w.hits);
}
int main(void){
    cold();geometry();indexCheck();
    return 0;
}
