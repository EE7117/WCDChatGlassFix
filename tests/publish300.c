#include "../WCDPublishRules300.h"
#include <assert.h>
#include <stdio.h>

static unsigned checked;
static void fixture(bool secret,double scale,double bottom){
    // 440 x 231pt public sheet and its 48pt private heading. Repeat with
    // different row scales, insets, missing events and split labels.
    double top=secret?48*scale:0, height=top+188*scale+bottom;
    WCDPublishRow300 rows[]={
        {wcdPublishText300("拍摄")|wcdPublishText300("照片或视频"),0,top,440,72*scale,true},
        {wcdPublishText300("从手机相册选择"),0,top+72*scale,440,54*scale,true},
        {wcdPublishText300("取消"),0,top+134*scale,440,54*scale+bottom,true}
    };
    unsigned header=secret?wcdPublishText300("发表私密朋友圈"):0;
#define ROUTE wcdPublishRoute300(rows,3,440,height,bottom,true,secret,header)
    assert(ROUTE==WCDSystem300);
    assert(wcdPublishRoute300(rows,3,440,height,bottom,false,false,header)==WCDSystem300);
    assert(wcdPublishRoute300(rows,3,440,height,bottom,true,false,WCDPrivate300)==WCDOriginal300);
    assert(wcdPublishRoute300(rows,3,440,height,bottom,true,secret,WCDUnknown300)==WCDOriginal300);
    assert(wcdPublishRoute300(rows,4,440,height,bottom,true,secret,header)==WCDOriginal300);
    assert(wcdPublishRoute300(rows,2,440,height,bottom,true,secret,header)==WCDOriginal300);
    for(unsigned mask=0;mask<8;mask++){
        for(unsigned i=0;i<3;i++)rows[i].event=(mask>>i)&1;
        assert(ROUTE==(mask==7?WCDSystem300:WCDInPlace300));
        checked++;
    }
    rows[0].words=wcdPublishText300("照片或视频");
    assert(ROUTE==WCDInPlace300);
    assert(wcdPublishRoute300(rows,3,440,height,bottom,false,false,header)==WCDOriginal300);
    rows[0].words=wcdPublishText300("拍摄照片或视频");
    assert(ROUTE==WCDSystem300);
    rows[0].words=wcdPublishText300("删除");
    assert(ROUTE==WCDOriginal300);
    rows[0].words=WCDCamera300;
    rows[1].words=WCDCamera300;
    assert(ROUTE==WCDOriginal300);
    rows[1].words=WCDLibrary300;
    rows[2].words=0;
    assert(ROUTE==WCDOriginal300);
    rows[2].words=WCDCancel300;
    rows[1].y=top;
    assert(ROUTE==WCDOriginal300);
    rows[1].y=NAN;
    assert(ROUTE==WCDOriginal300);
#undef ROUTE
}
int main(void){
    assert(wcdPublishText300("从相册选择")==WCDLibrary300);
    assert(wcdPublishText300("拍摄并发表")==WCDUnknown300);
    assert(wcdPublishText300("取消关注")==WCDUnknown300);
    assert(wcdPublishText300("消息列表")==WCDUnknown300);
    assert(wcdPublishText300("发送位置")==WCDUnknown300);
    assert(wcdPublishText300("發表私密朋友圈")==WCDPrivate300);
    for(int s=0;s<2;s++)for(int i=8;i<=16;i++){
        fixture(s,i*.1,0);
        fixture(s,i*.1,34);
        fixture(s,i*.1,42.6667);
    }
    printf("PASS public/private publish, %u target combinations and unrelated actions\n",checked);
}
