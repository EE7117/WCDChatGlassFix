#include "../WCDTitlePolicy303.h"
#include <assert.h>
#include <stdio.h>

// Synthetic gesture flags. The 303 reports contain geometry, not delegates.
int main(void){
    assert(wcdTitleFull304(0,0,440,54,440,54));
    assert(wcdTitleFull304(.3,-.3,439.7,54.3,440,54));
    assert(!wcdTitleFull304(0,0,440,116,440,54));
    assert(!wcdTitleFull304(0,0,48,44,440,54));
    assert(!wcdTitleFull304(4,0,440,54,440,54));
    assert(!wcdTitleFull304(0,0,NAN,54,440,54));
    unsigned allowed=0,changed=0;
    for(unsigned bits=0;bits<256;bits++){
        WCDTitleNode304 n={bits&1,bits&2,bits&4,bits&8,bits&16,bits&32,bits&64,bits&128};
        WCDTitleDecision304 result=wcdTitleDecision304(n);
        bool old=wcdTitleKeep303(n.control,n.shared,n.gesture,n.scroll,n.menu);
        if(!old)assert(result==WCDTitleAllow304);
        if(n.control)assert(result==WCDTitleControl304);
        else if(n.scroll&&!n.shared)assert(result==WCDTitleScroll304);
        else if(n.appInteraction&&n.menu)assert(result==WCDTitleMenu304);
        else if(n.appInteraction&&n.gesture&&!n.shared)assert(result==WCDTitleGesture304);
        if(result==WCDTitleAllow304){
            allowed++;
            if(old){
                changed++;
                assert(!n.control&&!n.appInteraction);
                assert(n.systemLayout||n.alignment);
            }
        }
    }
    assert(changed>0);
    WCDTitleNode304 host={.systemLayout=true,.gesture=true};
    assert(wcdTitleKeep303(false,false,true,false,false));
    assert(wcdTitleDecision304(host)==WCDTitleAllow304);
    host.appInteraction=true;
    assert(wcdTitleDecision304(host)==WCDTitleGesture304);
    host.menu=true;
    assert(wcdTitleDecision304(host)==WCDTitleMenu304);
    host=(WCDTitleNode304){.alignment=true,.gesture=true};
    assert(wcdTitleDecision304(host)==WCDTitleAllow304);
    host.control=true;
    assert(wcdTitleDecision304(host)==WCDTitleControl304);

    const double size[][3]={{93,36,1},{111,38,83},{51,38,1},{125,38,1}};
    unsigned cycles=0;
    for(int i=0;i<4;i++){
        double w=size[i][0],h=size[i][1],parent=size[i][2];
        for(int side=-1;side<=1;side+=2){
            double center=w*.5;
            for(int j=0;j<1000;j++){
                double y=h*.5+(j%5-2)*.5;
                double edge=center+side*(w*.5-1);
                assert(fabs(edge-center)>parent*.5);
                assert(wcdTitleHit303(w,h,center,y));
                assert(wcdTitleHit303(w,h,edge,y));
                assert(!wcdTitleHit303(w,h,center+side*(w*.5+1),y));
                assert(wcdTitleHit303(w,h,edge,y));
                assert(!wcdTitleHit303(w,h,0,0));
                cycles++;
            }
        }
    }
    printf("PASS title304 256 ownership cases (%u allowed, %u layout exceptions), %u exit/re-entry paths\n",
           allowed,changed,cycles);
}
