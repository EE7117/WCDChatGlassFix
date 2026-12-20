#include "../WCDSnowFlight292.h"
#include <assert.h>
#include <stdio.h>

static WSWorld world;
static void rowSources(void){
    WSBox294 row[3],tier[3];
    assert(wsBottom295(392,102,(WSBox294){0,54,392,48},row));
    assert(wsTier295(392,102,4,40,tier));
    for(int i=0;i<3;i++){
        assert(row[i].x==tier[i].x&&row[i].y==tier[i].y);
        assert(row[i].w==tier[i].w&&row[i].h==tier[i].h);
    }
    assert(row[0].x==54&&row[0].w==284&&row[1].x==0&&row[2].x==344);
    assert(!wsBottom295(392,102,(WSBox294){0,-854,392,956},tier));
    assert(!wsBottom295(392,102,(WSBox294){0,0,392,54},tier));
    assert(!wsBottom295(392,102,(WSBox294){54,54,284,48},tier));
    assert(!wsTier295(392,156,4,40,tier));
    assert(!wsTier295(392,102,0,0,tier));
    assert(!wsTier295(392,102,NAN,40,tier));
    assert(!wsTier295(392,102,4,INFINITY,tier));
    for(int width=268;width<1100;width+=5)for(int height=102;height<=192;height+=10){
        WSBox294 b[3];
        for(int k=0;k<3;k++){
            b[k]=wsFit295(row[k],k+1,width-392,height-102);
            assert(b[k].y+b[k].h==height);
        }
        WSRow294 fit;
        assert(wsRow294(b,3,width,height,&fit));
        assert(b[0].x==54&&b[0].w==width-108&&b[0].y==54);
        assert(b[1].x==0&&b[2].x==width-48&&b[2].h==48);
    }
    puts("PASS bar-relative geometry, hidden wrappers, tier fallback, width and multiline");
}

static void place(double y){
    WSBox294 b[3];
    assert(wsTier295(392,102,4,40,b));
    for(int i=0;i<8;i++){
        WSSurface *s=&world.surfaces[i];
        s->interior=true;
        if(i<3)wsGeometry(&world,s,24+b[i].x,y+b[i].y,b[i].w,24);
        else wsGeometry(&world,s,19+82*(i-3),y+4,74,20);
    }
}
static void keyboard(void){
    // Sampled vertical travel of the shortcut row, in half-size recording pixels.
    const int track[]={1251,1221,1073,936,838,777,744,725,716,710,708,706,705,
                       705,736,884,1023,1120,1178,1212,1231,1240,1246,1248,1250,1251};
    for(int hz=30;hz<=60;hz+=30){
        wsInit(&world,295,wsDefaults());wsResize(&world,440,956);
        place(830);
        for(int k=0;k<8;k++)assert(!world.surfaces[k].loaded&&!world.surfaces[k].contacts);
        for(int i=0;i<hz*90;i++)wsAdvance(&world,1./hz,0);
        unsigned long sum=0;
        for(int k=0;k<8;k++){
            assert(world.surfaces[k].loaded&&world.surfaces[k].contacts);
            sum+=world.surfaces[k].contacts;
        }
        assert(sum==world.hits);
        WSSurface before[8];
        memcpy(before,world.surfaces,sizeof(before));
        for(int round=0;round<100;round++)for(size_t j=0;j<sizeof(track)/sizeof(track[0]);j++){
            double toolbar=track[j]/1.5;
            place(toolbar-4);
            for(int k=0;k<8;k++){
                WSSurface *s=&world.surfaces[k];
                assert(fabs(s->y-toolbar-(k<3?50:0))<1e-6);
                assert(s->contacts==before[k].contacts&&s->loaded);
                assert(!memcmp(s->height,before[k].height,sizeof(s->height)));
            }
        }
        printf("PASS %dHz, 100 raises/returns, hits input=%lu left=%lu right=%lu total=%lu\n",
               hz,before[0].contacts,before[1].contacts,before[2].contacts,sum);
        wsLeavePage294(&world);
        place(830);
        for(int k=0;k<8;k++)assert(!world.surfaces[k].contacts&&!world.surfaces[k].loaded);
    }
}
int main(void){
    rowSources();
    keyboard();
    assert(wsMovie295(440,956,(WSBox294){0,0,440,956}));
    assert(wsMovie295(440,956,(WSBox294){0,354,440,248}));
    assert(!wsMovie295(440,956,(WSBox294){0,460,200,356}));
    assert(!wsMovie295(440,956,(WSBox294){440,0,440,956}));
    assert(!wsMovie295(440,956,(WSBox294){0,354,440,112}));
    assert(!wsMovie295(440,956,(WSBox294){0,0,NAN,956}));
    puts("PASS movie output scope, portrait, landscape, thumbnail and off-page exclusions");
    return 0;
}
