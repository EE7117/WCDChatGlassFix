#include "../WCDTitlePolicy303.h"
#include "../WCDGeometry299.h"
#include <assert.h>
#include <stdio.h>

int main(void){
    // Geometry only, measured in points. No title or contact data.
    double sizes[][4]={{51,38,0,0},{125,38,1,0},{124,38,1,0},{93,36,1,1}};
    unsigned checked=0,overhang=0;
    for(unsigned k=0;k<4;k++){
        double w=sizes[k][0],h=sizes[k][1];
        for(int i=-4;i<=2*w+4;i++)for(int j=-4;j<=2*h+4;j++){
            double x=i*.5,y=j*.5;
            bool inside=wcdTitleHit303(w,h,x,y);
            assert(inside==wcdInside299(x,y,w,h,h*.5));
            assert(inside==wcdTitleHit303(w,h,w-x,h-y));
            if(inside&&sizes[k][2]&&fabs(x-w*.5)>.5)overhang++;
            checked++;
        }
        assert(wcdTitleHit303(w,h,w*.5,h*.5));
        assert(!wcdTitleHit303(w,h,0,0));
    }
    assert(overhang>25000);
    assert(!wcdTitleHit303(0,36,0,18));
    assert(!wcdTitleHit303(INFINITY,36,75,18));
    assert(!wcdTitleHit303(125,36,NAN,18));
    for(unsigned mask=0;mask<32;mask++){
        bool control=mask&1,shared=mask&2,gesture=mask&4,scroll=mask&8,menu=mask&16;
        bool keep=wcdTitleKeep303(control,shared,gesture,scroll,menu);
        if(control||menu)assert(keep);
        else if(shared)assert(!keep);
        else assert(keep==(gesture||scroll));
    }
    // A 275pt body with an extra 5pt skin tail. Validate both directions.
    for(int side=-1;side<=1;side+=2){
        int left=side<0?5:0;
        assert(wcdContact299(280,89,42,10+left,10,63+left,32.67,72));
        assert(!wcdContact299(280,89,42,-40,10,63,32.67,72));
        assert(!wcdContact299(280,89,42,10+left,10,63+left,32.67,30));
    }
    printf("PASS title303 %u coordinates, %u outside 1pt, 32 ownership cases, card bounds\n",checked,overhang);
}
