#include "../WCDMultiGeometry307.h"
#include <assert.h>
#include <stdio.h>

static void check(double width,double height,double left,double right,double bottom,unsigned count) {
    WCDMultiLayout307 p;
    assert(multiPlan307(width,height,left,right,bottom,count,&p));
    assert(p.group.x>=left && p.trash.x+p.trash.width<=width-right);
    assert(p.group.y>=0 && p.group.y+p.group.height<=height-bottom);
    assert(p.trash.width==p.trash.height && p.trash.width>=44);
    double edge=p.group.x;
    for(unsigned i=0;i<count-1;i++){
        WCDMultiRect307 r=p.hit[i];
        assert(r.x==edge && r.y==p.group.y && r.width>=(count==5?44:54) && r.height>=44);
        assert(fabs(r.width-p.group.width/(count-1))<1);
        edge+=r.width;
    }
    assert(edge==p.group.x+p.group.width && p.trash.x-edge>=8);
    assert(p.hit[count-1].x==p.trash.x && p.hit[count-1].width==p.trash.width);
}
int main(void){
    WCDMultiLayout307 p;
    check(440,96.6666667,0,0,34,4);
    check(402,87,0,0,34,4);
    check(320,49,0,0,0,3);
    check(956,72,60,48,21,4);
    for(unsigned i=280;i<=1366;i++) for(unsigned n=3;n<=5;n++)
        for(unsigned h=44;h<=96;h++) check(i,h+34,0,0,34,n);
    assert(!multiPlan307(NAN,95,0,0,34,4,&p));
    assert(!multiPlan307(320,60,0,0,34,4,&p));
    // iOS 27.0.1, 440 pt host. Four non-destructive actions and one isolated key.
    assert(multiPlan307(440,96+2./3.,0,0,34,5,&p));
    assert(p.group.x==16 && p.group.width==338 && p.trash.x==366 && p.trash.width==58);
    assert(p.hit[3].x+p.hit[3].width+12==p.hit[4].x);
    check(956,72,60,48,21,5);
    assert(!multiPlan307(440,90,0,0,34,6,&p));
    assert(!multiPlan307(440,90,0,0,34,2,&p));
    assert(!multiPlan307(265,90,33,37,34,4,&p));
    puts("PASS multi307 split toolbar, safe areas, hit regions and size changes");
}
