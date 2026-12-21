#include "../WCDLeaveGeometry302.h"
#include <assert.h>
#include <stdio.h>
typedef WCDLeaveRect302 Box;
int main(void){
    const Box sheet={0,0,440,364},title={76.667,40,287,22},note={127,78,186,18.333};
    const Box toggle={125,160.333,190.333,33},cancel={92,217.333,120,48},exitButton={228,217.333,120,48};
    Box card={0};
    assert(leaveGeometry302(sheet,440,860,title,note,toggle,cancel,exitButton,&card));
    assert(card.w==324&&card.y==18&&fabs(card.h-263.333)<.001);
    for(int i=0;i<=500;i++){
        double safeTop=44+i*.05,safeHeight=760+i*.1;
        double y=safeTop+safeHeight/2-card.y-card.h/2;
        assert(y+card.y>safeTop&&y+card.y+card.h<safeTop+safeHeight);
        double center=y+sheet.h/2,content=card.y+card.h/2;
        double target=safeTop+i*safeHeight/500;
        double dy=confirmationOffset302(target,center,content,sheet.h/2,.26);
        assert(fabs(center+dy+.26*(content-sheet.h/2)-target)<.0001);
        // The existing history confirmation has a centred pivot.
        assert(confirmationOffset302(target,center,100,100,.44)==target-center);
        Box rows[]={title,note,toggle,cancel,exitButton};
        for(int j=0;j<5;j++)assert(leaveInside302(card,rows[j]));
    }
    assert(!leaveGeometry302(sheet,440,260,title,note,toggle,cancel,exitButton,&card));
    assert(!leaveGeometry302(sheet,320,860,title,note,toggle,cancel,exitButton,&card));
    assert(!leaveGeometry302(sheet,440,860,title,note,toggle,exitButton,cancel,&card));
    assert(!leaveGeometry302(sheet,440,860,title,note,cancel,cancel,exitButton,&card));
    assert(!leaveGeometry302(sheet,440,860,title,note,toggle,cancel,cancel,&card));
    assert(!leaveGeometry302(sheet,440,860,(Box){0,40,440,22},note,toggle,cancel,exitButton,&card));
    assert(!leaveGeometry302(sheet,NAN,860,title,note,toggle,cancel,exitButton,&card));
    assert(!leaveGeometry302(sheet,440,860,title,note,(Box){0},cancel,exitButton,&card));
    assert(!leaveGeometry302(sheet,440,860,title,note,toggle,cancel,(Box){228,235,120,48},&card));
    puts("PASS leave302 measured stack, live checkbox and buttons, 501 anchor positions, unsafe layouts");
    return 0;
}
