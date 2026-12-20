#include "../WCDGeometry299.h"
#include <stdio.h>
#include <assert.h>
int main(void){
    assert(wcdPair299(96.8,96.8,96.8,96.8,4,0));
    assert(!wcdPair299(96,98,96,96,-1,0));
    assert(!wcdPair299(96,98,96,96,2,44));
    assert(!wcdPair299(96,98,64,96,4,0));
    for(unsigned n=0;n<12;n++)for(unsigned c=0;c<4;c++)
        for(int media=0;media<2;media++)for(int dup=0;dup<2;dup++)
            assert(wcdPublishMenu299(n,c,media,dup)==(n>=2&&n<=8&&c==1&&media&&!dup));
    assert(wcdContact299(232,98,44,14,12,73,31,82));
    assert(!wcdContact299(232,98,44,-42,12,73,31,82));
    assert(!wcdContact299(232,98,44,14,12,23,31,82));
    assert(!wcdContact299(232,98,44,14,12,73,31,40));
    for(int x=-6;x<240;x++)for(int y=-4;y<105;y++){
        bool hit=wcdInside299(x,y,232,98,22);
        assert(hit==wcdInside299(232-x,98-y,232,98,22));
        if(x<0||x>232||y<0||y>98)assert(!hit);
        if(x>=22&&x<=210&&y>=0&&y<=98)assert(hit);
    }
    assert(!wcdInside299(5,5,232,98,22));
    assert(wcdInside299(22,0,232,98,22));
    puts("PASS album pair, action sheet guard, card shape and press containment");
}
