#pragma once
#include <stdbool.h>
#include <string.h>
#include <math.h>

// Only exact visible actions can be forwarded. Geometry alone can at most
// decorate a live WeChat control; it must never pick an action for the user.
enum {
    WCDCamera300=1, WCDLibrary300=2, WCDCancel300=4, WCDPrivate300=8,
    WCDDetail300=16, WCDUnknown300=32
};
enum { WCDOriginal300, WCDSystem300, WCDInPlace300 };
typedef struct {
    unsigned words;
    double x,y,width,height;
    bool event;
} WCDPublishRow300;
static inline unsigned wcdPublishText300(const char *s){
    if(!s||!*s)return 0;
    if(!strcmp(s,"拍摄")||!strcmp(s,"拍攝")||!strcmp(s,"拍照")||
       !strcmp(s,"拍一张")||!strcmp(s,"拍一張")||!strcmp(s,"TakePhoto"))return WCDCamera300;
    if(!strcmp(s,"照片或视频")||!strcmp(s,"照片或影片")||!strcmp(s,"相片或影片")||
       !strcmp(s,"照片或視頻"))return WCDDetail300;
    if(!strcmp(s,"拍摄照片或视频")||!strcmp(s,"拍摄（照片或视频）")||
       !strcmp(s,"拍攝照片或影片")||!strcmp(s,"拍攝相片或影片")||
       !strcmp(s,"拍攝照片或視頻"))return WCDCamera300|WCDDetail300;
    if(!strcmp(s,"从手机相册选择")||!strcmp(s,"从相册选择")||!strcmp(s,"從相簿選擇")||
       !strcmp(s,"從手機相簿選擇")||!strcmp(s,"從手機相冊選擇")||
       !strcmp(s,"ChoosefromAlbum"))return WCDLibrary300;
    if(!strcmp(s,"取消")||!strcmp(s,"Cancel"))return WCDCancel300;
    if(!strcmp(s,"发表私密朋友圈")||!strcmp(s,"發表私密朋友圈")||
       !strcmp(s,"私密发表")||!strcmp(s,"私密發表"))return WCDPrivate300;
    return WCDUnknown300;
}
static inline int wcdPublishRoute300(const WCDPublishRow300 *rows,unsigned count,
                                    double width,double height,double bottom,
                                    bool tapped,bool secret,unsigned header){
    if(!rows||count!=3||!(width>=240&&height>=128&&bottom>=0&&bottom<height)||
       (header&&header!=WCDPrivate300)||(tapped&&!secret&&header))return WCDOriginal300;
    const unsigned expected[]={WCDCamera300,WCDLibrary300,WCDCancel300};
    bool complete=true,events=true;
    for(unsigned i=0;i<3;i++){
        const WCDPublishRow300 *r=&rows[i];
        if(!(r->width>=width*.68&&r->width<=width+4&&fabs(r->x+r->width/2-width/2)<width*.1&&
             r->height>=32&&r->height<=height&&r->y>=-2&&r->y+r->height<=height+3))return WCDOriginal300;
        if(i&&r->y<rows[i-1].y+rows[i-1].height-2)return WCDOriginal300;
        unsigned allowed=expected[i]|(i==0?WCDDetail300:0);
        if(r->words&~allowed)return WCDOriginal300;
        if(!(r->words&expected[i]))complete=false;
        if(!r->event)events=false;
    }
    if(complete&&events)return WCDSystem300;
    if(complete)return WCDInPlace300;
    // The 231pt sheet has a taller camera row (caption), a library row,
    // a gap and Cancel. The private variant has one additional header.
    // Normalize by the real library-row height and respect bottom safe area.
    double h=rows[1].height,top=rows[0].y;
    double gap=rows[2].y-(rows[1].y+h),tail=height-rows[2].y-bottom;
    bool layout=rows[0].height>=1.12*h&&rows[0].height<=1.65*h&&
        fabs(rows[1].y-top-rows[0].height)<=3&&gap>=3&&gap<=h*.42&&
        fabs(tail-h)<=h*.33&&(secret?(top>=h*.48&&top<=h*1.45):top<=6);
    return tapped&&layout&&(rows[2].words&WCDCancel300)?WCDInPlace300:WCDOriginal300;
}
