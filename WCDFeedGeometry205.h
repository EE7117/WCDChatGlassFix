#ifndef WCD_FEED_GEOMETRY_205_H
#define WCD_FEED_GEOMETRY_205_H
#include <stdlib.h>

typedef struct { int x,y,w,h; } WCDFeedRect205;
typedef struct { WCDFeedRect205 back,title,actions; int actionCenter[3],bg[3]; } WCDFeedMap205;

/* The caller verifies the route and supplies one packed RGBA strip at 1 pt/px.
   Project neutral ink into columns. Blank runs separate controls, not individual
   letters. Only return actual extents, never synthetic button or touch frames. */
static int feedMeasure205(const unsigned char *rgba,int width,int height,int topY,
                          int safe,int kind,WCDFeedMap205 *out){
    if(!out)return 0;
    *out=(WCDFeedMap205){0};
    if(!rgba||width<320||width>600||height!=64||safe<16||safe>104||
       topY!=safe-10||(kind!=1&&kind!=2))return 0;
    const int base=rgba[4*(width*24+60)+1];
    if(base>85&&base<192)return 0;
    WCDFeedRect205 groups[5]={{0}};
    int count=0,limit=kind==1?5:4,last=-1,texture=0,pixels[5]={0};
    /* The final 19 rows can already contain scrolling content. Ignore the
       outermost two columns where a transition edge may be antialiased. */
    for(int x=2;x<width-2;x++){
        int low=44,high=-1,ink=0;
        for(int y=3;y<44;y++){
            const unsigned char *p=rgba+4*(y*width+x);
            if(p[3]<245||abs(p[0]-p[1])+abs(p[2]-p[1])>30)return 0;
            int value=(p[0]+2*p[1]+p[2])/4;
            int contrast=base>85?base-value:value-base;
            if(contrast < -18)return 0;
            if(contrast<26){
                if(abs(contrast)>10&&++texture>width)return 0;
                continue;
            }
            if(y<low)low=y;
            high=y;
            ink++;
        }
        if(!ink)continue;
        if(low==3||high==43)return 0;
        if(!count||x-last>8){
            if(count>=limit)return 0;
            groups[count++]=(WCDFeedRect205){x,low,1,high-low+1};
        }
        WCDFeedRect205 *r=&groups[count-1];
        int bottom=r->y+r->h;
        if(low<r->y)r->y=low;
        r->h=(bottom>high?bottom:high+1)-r->y;
        r->w=x-r->x+1;
        pixels[count-1]+=ink;
        last=x;
    }
    if(count!=limit)return 0;
    WCDFeedRect205 back=groups[0],title=groups[1],actions=groups[2];
    int mid=2*back.y+back.h;
    if(mid<40||mid>64||back.x<6||back.w<6||back.w>17||back.h<12||back.h>26||
       back.w>=back.h||abs(2*back.x+back.w-44)>16)return 0;
    if(abs(2*title.x+title.w-width)>16||title.w<29||title.w>90||
       title.h<10||title.h>28||title.w<2*title.h||title.w>4*title.h||
       title.x-back.x-back.w<22||actions.x-title.x-title.w<20)return 0;
    for(int i=0;i<count;i++){
        WCDFeedRect205 r=groups[i];
        int area=r.w*r.h;
        if(abs(2*r.y+r.h-mid)>8||pixels[i]*10<area||pixels[i]*10>8*area)return 0;
        if(i<2)continue;
        if(r.w<12||r.w>28||r.h<11||r.h>27||abs(r.h-r.w)>8)return 0;
        if(i>2){
            WCDFeedRect205 prev=groups[i-1];
            int gap=2*(r.x-prev.x)+r.w-prev.w;
            if(gap<62||gap>116)return 0;
            int bottom=actions.y+actions.h;
            if(r.y<actions.y)actions.y=r.y;
            actions.h=(bottom>r.y+r.h?bottom:r.y+r.h)-actions.y;
            actions.w=r.x+r.w-actions.x;
        }
    }
    if(width-last-1<7||width-last-1>30||actions.h>28||actions.w>124)return 0;
    back.y+=topY;
    title.y+=topY;
    actions.y+=topY;
    *out=(WCDFeedMap205){.back=back,.title=title,.actions=actions};
    for(int i=2;i<count;i++)out->actionCenter[i-2]=groups[i].x+groups[i].w/2;
    for(int i=0;i<3;i++)out->bg[i]=rgba[4*(width*24+60)+i];
    return 1;
}
#endif
