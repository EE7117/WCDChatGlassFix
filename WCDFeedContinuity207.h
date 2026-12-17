#ifndef WCD_FEED_CONTINUITY_207
#define WCD_FEED_CONTINUITY_207
#include "WCDFeedGeometry205.h"

// One verified layout per kind and appearance. No view, text or raster is cached.
typedef struct {
    int kind,width,height,safe,dark;
    WCDFeedMap205 map;
} WCDFeedLayout207;

static int feedSeed207(const WCDFeedLayout207 *last,int kind,int w,int h,int safe,int dark,WCDFeedMap205 *m){
    if(!m||(kind!=1&&kind!=2)||w<320||w>600||h<=w||h>1366||safe<16||safe>104)return 0;
    if(last&&last->kind==kind&&last->width==w&&last->height==h&&last->safe==safe&&last->dark==dark){
        *m=last->map;return 2;
    }
    // Only this portrait layout has been measured on both lists before launch.
    if(w!=440||h!=956||safe!=62)return 0;
    *m=(WCDFeedMap205){.back={17,67,9,18},.title={199,69,42,14},
        .actions={323,67,99,19},.actionCenter={331,372,412}};
    if(kind==2){
        m->actions=(WCDFeedRect205){355,67,67,19};
        m->actionCenter[0]=364;m->actionCenter[1]=412;m->actionCenter[2]=0;
    }
    for(int i=0;i<3;i++)m->bg[i]=dark?16:237;
    return 1;
}

// The cover has 3pt clearance. Keep the exact same icon surfaces for ink
// antialiasing, background changes, and the last 1-2pt of a transition.
static int feedAligned207(WCDFeedMap205 a,WCDFeedMap205 b){
    if((a.bg[1]<90)!=(b.bg[1]<90))return 0;
    const WCDFeedRect205 r[]={a.back,a.title,a.actions},s[]={b.back,b.title,b.actions};
    for(int i=0;i<3;i++){
        if(abs(a.actionCenter[i]-b.actionCenter[i])>2||
           abs(r[i].x-s[i].x)>2||abs(r[i].y-s[i].y)>2||
           abs(r[i].x+r[i].w-s[i].x-s[i].w)>2||
           abs(r[i].y+r[i].h-s[i].y-s[i].h)>2)return 0;
    }
    return 1;
}
#endif
