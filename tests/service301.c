#include "../WCDServiceGeometry301.h"
#include <assert.h>
#include <stdio.h>

typedef WCDServiceBox301 Box;
static void checkCard(Box row,Box plate,Box cover,Box title){
    assert(serviceBacking301(row,plate));
    assert(serviceCover301(plate,cover));
    assert(serviceTitle301(plate,cover,title));
    assert(!serviceBacking301(row,cover));
    assert(!serviceBacking301(row,row));
    assert(!serviceTitle301(plate,cover,(Box){391,cover.h-28.835,6,19})); // count on cover
    assert(!serviceCover301(plate,(Box){364,186.45,22.66,22.66}));
    assert(!serviceCover301(plate,(Box){27,0,386,plate.h}));
    assert(!serviceCover301(plate,(Box){27,36,386,cover.h}));
    assert(!serviceTitle301(plate,cover,(Box){47,plate.h-1,333,24}));
    assert(!serviceBacking301(row,(Box){NAN,0,plate.w,plate.h}));
    assert(!serviceBacking301(row,(Box){0,0,plate.w,plate.h}));
    // Convert a moving table back to the row, including partial visibility.
    for(int i=0;i<=240;i++){
        double top=300.0-448.0*sin(i*3.141592653589793/240);
        Box r=row,p=plate,c=cover,t=title;
        r.y+=top;p.y+=top;c.y+=top;t.y+=top;
        assert(serviceBacking301(r,p));
        assert(serviceTitle301(p,c,t));
        assert(fabs(p.y-r.y-plate.y)<.001);
    }
}
int main(void){
    checkCard((Box){0,0,440,319},(Box){27,0,386,306.2553},
              (Box){27,0,386,164.2553},(Box){47,181.2553,333,53});
    checkCard((Box){0,0,440,288},(Box){27,0,386,275.125},
              (Box){27,0,386,217.125},(Box){47,234.125,333,24});
    for(int width=320;width<=1024;width+=8){
        double w=width*.86,x=(width-w)/2,h=w*.4255;
        Box r={0,0,width,h+71},p={x,0,w,h+58};
        assert(serviceBacking301(r,p));
        assert(serviceTitle301(p,(Box){x,0,w,h},(Box){x+20,h+17,w-40,24}));
    }
    puts("PASS service301 article and image cards, keyboard offsets, resizing and rejected overlays");
    return 0;
}
