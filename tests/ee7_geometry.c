#include "../MiniGeometry.h"
#include <assert.h>
#include <stdio.h>
#include <stdint.h>

static uint32_t seed=12013;
static double rnd(void){
    seed=seed*1664525u+1013904223u;
    return seed/4294967296.;
}
static bool closeEnough(double x,double y){return fabs(x-y)<1e-6;}
static void contains(MWBox space,MWBox node){
    assert(node.x>=space.x-1e-6&&node.y>=space.y-1e-6);
    assert(node.x+node.w<=space.x+space.w+1e-6);
    assert(node.y+node.h<=space.y+space.h+1e-6);
}
static void launchAndRotation(void){
    MWLoader web=MWLoaderForName("WACircleProgressLoadingViewController");
    MWLoader game=MWLoaderForName("WAGameCircleProgressLoadingViewController");
    assert(web==MWWebLoader&&game==MWGameLoader);
    assert(MWCanRoute(true,false,web!=MWNotLoader,false,true,false));
    assert(MWCanRoute(true,false,game!=MWNotLoader,false,true,false));
    assert(MWLoaderForName(NULL)==MWNotLoader);
    assert(MWLoaderForName("OtherLoadingViewController")==MWNotLoader);
    assert(MWLoaderForName("WAGameCircleProgressLoadingViewControllerOther")==MWNotLoader);
    assert(!MWCanRoute(false,false,game!=MWNotLoader,false,true,false));
    assert(!MWCanRoute(true,false,web!=MWNotLoader,false,true,true));
    for(int cold=0;cold<2;cold++){
        MWGameViews hints={0};
        double w=cold?956:440,h=cold?440:956;
        MWRecordSurface(&hints,(MWBox){0,0,w,h},w,h);
        assert(hints.main&&hints.wide==cold&&!MWBoardPattern(hints));
        MWRecordSurface(&hints,(MWBox){62,143,102,32},w,h);
        assert(!MWBoardPattern(hints));
        MWRecordSurface(&hints,(MWBox){9999,9999,176,32},w,h);
        assert(MWBoardPattern(hints));
        MWBox logical=MWCanvas(w,h,hints.wide||MWBoardPattern(hints));
        assert(logical.w==956&&logical.h==440);
        hints.touchReceiver=true;
        assert(!MWBoardPattern(hints));
    }
    // Check both directions and a noncentered anchor. Compare the projected
    // capsule with a direct rotation and invert to exactly the same point.
    for(int turn=-1;turn<=1;turn+=2){
        for(int k=0;k<101;k++){
            MWBox area={0,0,440,956};
            double ax=k/100.,ay=1-ax,px=220,py=478;
            MWMatrix m=MWFullProjection(area,956,440,ax,ay,px,py,turn);
            double det=m.a*m.d-m.b*m.c;
            assert(closeEnough(det,1));
            double points[][2]={{0,0},{956,440},{956,0},{0,440},{889,27},{814,27},{450,210}};
            for(size_t j=0;j<sizeof(points)/sizeof(points[0]);j++){
                double x=points[j][0],y=points[j][1],u=x-ax*956,v=y-ay*440;
                double X=px+m.tx+m.a*u+m.c*v,Y=py+m.ty+m.b*u+m.d*v;
                assert(closeEnough(X,turn>0?440-y:y));
                assert(closeEnough(Y,turn>0?x:956-x));
                assert(closeEnough(x,ax*956+(m.d*(X-px-m.tx)-m.c*(Y-py-m.ty))/det));
                assert(closeEnough(y,ay*440+(m.a*(Y-py-m.ty)-m.b*(X-px-m.tx))/det));
            }
            MWMatrix back=MWFullProjection((MWBox){0,0,956,440},956,440,.5,.5,478,220,turn);
            assert(back.a==1&&back.b==0&&back.c==0&&back.d==1&&back.tx==0&&back.ty==0);
        }
    }
    puts("Both loading controllers, board evidence and 1414 full-screen point projections passed.");
}
static void pickerTouches(void){
    // Opening the picker must not leave a pass-through gap. The winner
    // can be outside the mini, over the canvas, or over its drag bar.
    for(MWMode mode=MWFloat;mode<=MWPill;mode++){
        assert(MWRouteHit(mode,MWBackdrop,false)==MWPassHit);
        assert(MWRouteHit(mode,MWTools,false)==MWNativeHit);
        for(MWHitRegion region=MWBackdrop;region<=MWCanvasHit;region++)
            assert(MWRouteHit(mode,region,true)==MWBlockHit);
        // Direct window overlay or UIKit modal, including a nested prompt.
        assert(MWRouteHit(mode,MWOverlay,false)==MWNativeHit);
        assert(MWRouteHit(mode,MWOverlay,true)==MWNativeHit);
        // Cancel, then hit the same location again with no sheet.
        assert(MWRouteHit(mode,MWBackdrop,false)==MWPassHit);
        assert(MWRouteHit(mode,MWCanvasHit,false)==(mode==MWFloat?MWNativeHit:MWPassHit));
    }
    for(MWHitRegion region=MWBackdrop;region<=MWOverlay;region++){
        assert(MWRouteHit(MWFull,region,false)==MWNativeHit);
        assert(MWRouteHit(MWFull,region,true)==MWNativeHit);
    }
    puts("Picker, transition gaps, direct overlay, cancel, full screen and pill routing passed.");
}
// Slots survive z-order changes. Closing slot 1 leaves slot 2 intact.
static void pairs(void){
    assert(MWFreeSlot(0,0,MWFull,false)==1);
    for(int slot=1;slot<=2;slot++){
        for(int mode=MWFull;mode<=MWPill;mode++){
            assert(MWFreeSlot(1,slot,mode,false)==0);
            assert(MWFreeSlot(2,slot,mode,true)==0);
            int next=MWFreeSlot(1,slot,mode,true);
            assert(next==(mode==MWFull?0:3-slot));
            assert(MWCanRoute(true,false,true,false,true,!next)==(mode!=MWFull));
            assert(!MWCanRoute(true,false,true,true,true,!next));
            assert(!MWCanRoute(true,false,true,false,false,!next));
            if(next)assert(MWFreeSlot(1,next,MWPill,true)==slot);
        }
    }
    assert(!MWFreeSlot(1,3,MWFloat,true));
    MWBox area={12,70,416,842};
    // Test both opening orders and a replacement after the first closes.
    for(int first=0;first<2;first++)for(int second=0;second<2;second++){
        MWBox a=MWPlan(area,first?956:440,first?440:956,MWFloat,0,1,.10).outer;
        MWBox b=MWPlan(area,second?956:440,second?440:956,MWFloat,0,0,.9).outer;
        MWBox placed=MWPlace(area,b,MWFloat,a,false);
        assert(MWOverlap(placed,a,8)==0);
        assert(MWOverlap(MWPlace(area,a,MWFloat,placed,false),placed,8)==0);
        assert(MWRouteHit(MWFloat,MWBackdrop,false)==MWPassHit);
        assert(MWRouteHit(MWFloat,MWCanvasHit,false)==MWNativeHit);
        assert(MWRouteHit(MWFloat,MWBackdrop,true)==MWBlockHit);
    }
    // Intentional partial overlap must survive a drag when the two handles
    // are still accessible. A completely hidden window must be recovered.
    MWBox a={12,70,182,433},b={130,150,182,433};
    MWBox partial=MWPlace(area,b,MWFloat,a,true);
    assert(partial.x==b.x&&partial.y==b.y);
    MWBox rescued=MWPlace(area,a,MWFloat,a,true);
    assert(!MWOverlap(rescued,a,8));
    // Keep two pills accessible on the same edge or opposing edges, even
    // when the keyboard leaves only one row.
    for(int side=0;side<=1;side++)for(int h=44;h<=842;h++){
        MWBox field={12,70,416,h};
        MWBox pill=MWPlan(field,440,956,MWPill,0,side,.4).outer;
        MWBox peer=MWPlace(field,pill,MWPill,pill,true);
        contains(field,peer);
        assert(MWOverlap(pill,peer,8)==0);
        assert(peer.x==field.x||peer.x+peer.w==field.x+field.w);
    }
    int available=0;
    for(int i=0;i<50000;i++){
        double w=320+round(170*rnd()),h=640+round(420*rnd());
        MWBox area={12,70,w-24,44+(h-150)*rnd()};
        if(i&1)area=(MWBox){60,8,h-120,44+(w-80)*rnd()};
        MWMode mode=i%5?MWFloat:MWPill;
        MWMode other=i%7?MWFloat:MWPill;
        double width=i%3?w:h,height=i%3?h:w;
        MWLayout initial=MWPlan(area,width,height,mode,i%3,mode==MWPill?i%2:rnd(),rnd());
        MWLayout peer=MWPlan(area,i%4?h:w,i%4?w:h,other,(i/3)%3,other==MWPill?i%2:rnd(),rnd());
        if(!MWValid(initial.outer)||!MWValid(peer.outer))continue;
        available++;
        MWBox out=MWPlace(area,initial.outer,mode,peer.outer,false);
        contains(area,out);
        if(mode==MWPill)assert(closeEnough(out.x,area.x)||closeEnough(out.x+out.w,area.x+area.w));
        double x=MWFraction(out.x,area.x,area.w-out.w),y=MWFraction(out.y,area.y,area.h-out.h);
        MWLayout applied=MWPlan(area,width,height,mode,i%3,x,y);
        assert(closeEnough(applied.outer.x,out.x)&&closeEnough(applied.outer.y,out.y));
        assert(closeEnough(applied.scale,initial.scale));
        if(peer.outer.x-area.x>=out.w+8||area.x+area.w-peer.outer.x-peer.outer.w>=out.w+8||
           peer.outer.y-area.y>=out.h+8||area.y+area.h-peer.outer.y-peer.outer.h>=out.h+8)
            assert(MWOverlap(out,peer.outer,8)==0);
    }
    assert(available>25000);
    printf("Slot reuse, launch orders, pill separation and %d valid paired layouts passed.\n",available);
}
static void identityAndCover190(void){
    const char *valid="wx0123456789abcdef", *acct="gh_d987620a@app";
    assert(MWKeyKind190(valid,strlen(valid))==MWAppID190);
    assert(MWKeyKind190(acct,strlen(acct))==MWAppAccount190);
    const char *bad[]={"","wx","wx000","wx0123456789abcdeg","wx0123456789abcdef0",
                       "gh_foo+bar@app","gh_d987620a","gh_test@app","name","WAWebViewController",
                       "wx0123456789abcdef#","https://example.invalid","gh_d987620a@other"};
    for(size_t i=0;i<sizeof(bad)/sizeof(*bad);i++)
        assert(MWKeyKind190(bad[i],strlen(bad[i]))==MWUnknown190);
    assert(MWKeyKind190(NULL,18)==MWUnknown190);
    assert(MWKeyKind190(valid,17)==MWUnknown190);
    assert(MWKeyKind190("wx0123456789abcde\0f",18)==MWUnknown190);
    // Represent two app IDs and accounts plus missing data on either side.
    for(int a=0;a<3;a++)for(int b=0;b<3;b++)
    for(int c=0;c<3;c++)for(int d=0;d<3;d++){
        bool same=(a&&a==b)||(c&&c==d);
        bool conflict=(a&&b&&a!=b)||(c&&d&&c!=d);
        assert(MWSameApp190(0,0,a&&b,a==b,c&&d,c==d)==(same&&!conflict));
        assert(!MWSameApp190(0,1,a&&b,a==b,c&&d,c==d));
        assert(MWSameApp190(1,0,a&&b,a==b,c&&d,c==d));
    }
    for(int mode=MWFull;mode<=MWPill;mode++){
        for(unsigned args=0;args<64;args++){
            bool eligible=MWReuseCandidate190(mode,args&1,args&2,args&4,args&8,args&16,args&32);
            assert(eligible==(mode!=MWFull&&args==55));
        }
        for(unsigned args=0;args<8;args++){
            bool kept=MWKeepCover190(mode,args&1,args&2,args&4);
            assert(kept==(mode!=MWFull&&args==5));
        }
    }
    // Replay a native cover/temporary detachment/dismissal cycle.
    for(int i=0;i<1000;i++){
        MWMode mode=i%2?MWPill:MWFloat;
        assert(MWKeepFloat(mode,true,false,false));
        assert(MWKeepCover190(mode,true,false,true));
        assert(MWRouteHit(mode,MWOverlay,true)==MWNativeHit);
        assert(MWRouteHit(mode,MWBackdrop,true)==MWBlockHit);
        assert(MWKeepFloat(mode,true,false,false));
        assert(!MWKeepCover190(mode,true,true,true));
        assert(!MWKeepFloat(mode,false,true,false));
        assert(MWFreeSlot(2,1,mode,true)==0);
        assert(MWReuseCandidate190(mode,true,true,true,false,true,true));
        assert(!MWReuseCandidate190(mode,true,true,true,false,true,false));
    }
    puts("EE7 reuse, conflicting identities, capacity, closure and native cover policy passed.");
}
static void appHandoff191(void){
    for(int b=0;b<1024;b++){
        MWDisposition191 result=MWDispositionFor191(b&1,b&2,b&4,b&8,b&16,b&32,b&64,b&128,b&256,b&512);
        if(!(b&1)||!(b&2)||(b&4)||(b&8)||!(b&16)||(b&128))assert(result==MWKeep191);
        else if((b&32)||(b&64))assert(result==MWAdopt191);
        else if((b&256)&&(b&512))assert(result==MWVacant191);
        else assert(result==MWKeep191);
    }
    // No app key. A second WA navigation now owns the previously attached
    // game view. Neither an old window's position nor slot implies identity.
    assert(MWDispositionFor191(1,1,0,0,1,1,0,0,0,1)==MWAdopt191);
    assert(MWDispositionFor191(1,1,0,0,1,0,0,0,1,1)==MWVacant191);
    assert(MWDispositionFor191(1,1,0,0,1,0,0,0,1,0)==MWKeep191);
    assert(MWDispositionFor191(1,1,0,1,0,0,0,0,0,0)==MWKeep191);
    assert(MWDispositionFor191(1,1,1,0,1,1,1,0,0,1)==MWKeep191);
    assert(MWDispositionFor191(1,1,0,0,1,1,0,1,0,1)==MWKeep191);
    for(int b=0;b<8;b++){
        assert(MWEntryValid191(.25,b&1,b&2,b&4)==(b==3));
        assert(!MWEntryValid191(1.501,b&1,b&2,b&4));
        assert(!MWEntryValid191(-.001,b&1,b&2,b&4));
        assert(!MWEntryValid191(NAN,b&1,b&2,b&4));
    }
    for(int m=MWFull;m<=MWPill;m++)for(int b=0;b<16;b++)
        assert(MWKeepPushed191(m,b&1,b&2,b&4,b&8)==(m==MWFloat&&b==7));
    puts("EE7 handoff: 1024 dispositions, launch affinity and pushed-page ownership passed.");
}
int main(void){
    appHandoff191();
    identityAndCover190();
    pairs();
    launchAndRotation();
    pickerTouches();
    MWBox p={12,70,416,840},l={75,8,806,400};
    MWLayout upright=MWPlan(p,440,956,MWFloat,0,1,.1);
    MWLayout wide=MWPlan(l,956,440,MWFloat,0,1,.1);
    assert(closeEnough(upright.content.w,176)&&closeEnough(upright.content.h,382.4));
    assert(closeEnough(wide.content.w,401.52)&&closeEnough(wide.content.h,184.8));
    assert(!MWValid(MWPlan(l,NAN,440,MWFloat,0,1,.1).outer));
    assert(!MWValid(MWPlan(l,956,440,MWFull,0,1,.1).outer));
    assert(!MWValid(MWPlan(p,440,956,MWFloat,0,NAN,.1).outer));
    assert(!MWProjectable(1.5,0,440,956,(MWBox){0,0,440,956}));
    assert(!MWValid(MWPlan((MWBox){10,8,800,45},956,440,MWFloat,0,1,.1).outer));
    assert(MWValid(MWPlan((MWBox){10,8,800,45},956,440,MWPill,0,1,.1).outer));
    // Device reported in the three return-to-chat diagnostics.
    MWBox sample={12,70,416,842};
    MWLayout logged=MWPlan(sample,440,956,MWFloat,0,1,.10);
    assert(MWProjectable(249,158.86,176,382.4,logged.content));
    assert(MWProjectable(246,110.86,182,44,logged.tools));
    assert(MWContains(logged.tools,300,130)&&!MWContains(logged.content,300,130));
    assert(!MWContains(logged.tools,150,400)&&!MWContains(logged.content,150,400));
    assert(MWContains(logged.content,300,400)&&!MWContains(logged.content,425,400));
    MWLayout dragged=MWPlan(sample,440,956,MWFloat,0,MWDropX(MWFloat,.36,true),.7);
    assert(closeEnough(dragged.tools.x,12+(416-182)*.36));
    assert(closeEnough(dragged.tools.y,70+(842-433.4)*.7));
    for(int k=0;k<=100;k++){
        double x=k/100.0;
        assert(MWDropX(MWFloat,x,true)==x);
        assert(MWDropX(MWPill,x,false)==x);
        assert(MWDropX(MWPill,x,true)==(k<50?0:1));
    }
    MWLayout last={0};
    for(int zoom=0;zoom<=2;zoom++){
        MWLayout horizontal=MWPlan(sample,956,440,MWFloat,zoom,.52,.43);
        assert(MWValid(horizontal.content)&&horizontal.content.w>last.content.w);
        assert(closeEnough(horizontal.content.w*440,horizontal.content.h*956));
        assert(horizontal.outer.w<sample.w&&horizontal.tools.y+44<horizontal.content.y);
        assert(closeEnough(MWFraction(horizontal.outer.x,sample.x,sample.w-horizontal.outer.w),.52));
        contains(sample,horizontal.outer);
        if(zoom==0)assert(closeEnough(horizontal.content.w,262.4));
        last=horizontal;
    }
    // Rotating the containing scene with a visible keyboard must not
    // distort a pinned 956x440 logical board or place tools off screen.
    for(int step=0;step<=100;step++){
        double f=step/100.;
        double sw=956-(956-440)*f,sh=440+(956-440)*f;
        MWBox area={12,66,sw-24,sh-110-sh*.35};
        for(int z=0;z<=2;z++){
            MWLayout live=MWPlan(area,956,440,MWFloat,z,.7,.75);
            if(!MWValid(live.outer))live=MWPlan(area,956,440,MWPill,z,1,.75);
            assert(MWValid(live.outer));contains(area,live.outer);
            if(MWValid(live.content)){
                assert(closeEnough(live.content.w*440,live.content.h*956));
                MWOffset shift=MWTranslation(live.content,.5,.5,sw/2,sh/2);
                assert(closeEnough(sw/2+shift.tx-478*live.scale,live.content.x));
                assert(closeEnough(sh/2+shift.ty-220*live.scale,live.content.y));
            }
        }
    }
    // Accept a WA game even before its root and orientation arrive. No
    // duplicate presentation or unrelated modal should enter this path.
    assert(MWCanRoute(true,true,false,false,true,false));
    assert(MWCanRoute(true,false,true,false,true,false));
    assert(!MWCanRoute(false,true,false,false,true,false));
    assert(!MWCanRoute(true,false,false,false,true,false));
    assert(!MWCanRoute(true,false,true,true,true,false));
    assert(!MWCanRoute(true,false,true,false,false,false));
    assert(!MWCanRoute(true,true,false,false,true,true));
    assert(!MWValid(MWCanvas(NAN,440,true)));
    assert(!MWValid(MWCanvas(176,32,true)));
    // Same game through minimize -> chat push -> keyboard -> return -> pill.
    for(int kind=0;kind<3;kind++){
        bool wideGame=kind!=0;
        // Third case is a landscape game incorrectly started in portrait.
        MWBox stage=MWCanvas(kind==1?956:440,kind==1?440:956,kind==2);
        assert(stage.w==(wideGame?956:440)&&stage.h==(wideGame?440:956));
        MWBox views[]={sample,sample,{12,70,416,413},sample,sample};
        for(int step=0;step<5;step++){
            MWMode mode=step==4?MWPill:MWFloat;
            assert(MWKeepFloat(mode,true,false,false));
            MWLayout placement=MWPlan(views[step],stage.w,stage.h,mode,1,.4,.15);
            assert(MWValid(placement.outer));
            contains(views[step],placement.outer);
            assert(!MWContains(placement.tools,5,130));
            assert(!MWContains(placement.content,5,130));
            if(mode==MWPill){assert(!MWValid(placement.content));continue;}
            assert(closeEnough(placement.content.w*stage.h,placement.content.h*stage.w));
            for(int k=0;k<9;k++){
                double x=stage.w*(.1+.4*(k%3)),y=stage.h*(.1+.4*(k/3));
                double wx=placement.content.x+x*placement.scale;
                double wy=placement.content.y+y*placement.scale;
                assert(MWContains(placement.content,wx,wy));
                assert(closeEnough((wx-placement.content.x)/placement.scale,x));
                assert(closeEnough((wy-placement.content.y)/placement.scale,y));
            }
        }
    }
    assert(!MWKeepFloat(MWFull,true,false,false));
    assert(!MWKeepFloat(MWFloat,false,false,false));
    assert(!MWKeepFloat(MWPill,true,true,false));
    assert(!MWKeepFloat(MWFloat,true,false,true));
    puts("Startup, both canvases, keyboard, chat return, pill and close policy passed.");
    assert(!MWValid(MWAspectFit(p,NAN,440)));
    MWBox portraitFit=MWAspectFit((MWBox){0,0,440,956},956,440);
    assert(closeEnough(portraitFit.w,440)&&closeEnough(portraitFit.h,440.*440/956));
    assert(closeEnough(portraitFit.y*2+portraitFit.h,956));
    for(int i=0;i<=1000;i++){
        double t=i/1000.;
        MWBox viewport={0,0,440+516*t,956-516*t};
        MWBox fit=MWAspectFit(viewport,956,440);
        contains(viewport,fit);
        assert(closeEnough(fit.w*440,fit.h*956));
        assert(closeEnough(fit.x*2+fit.w,viewport.w));
        assert(closeEnough(fit.y*2+fit.h,viewport.h));
        if(i==1000)assert(MWProjectable(0,0,956,440,fit));
    }
    int previews=0,pills=0,declined=0;
    for(int i=0;i<200000;i++){
        double w=320+round(160*rnd()),h=640+round(440*rnd());
        if(i%2){double t=w;w=h;h=t;}
        double margin=i%2?74:12;
        MWBox usable={margin,i%2?8:67,w-2*margin,h-(i%2?42:110)-rnd()*h*.86};
        double rx=rnd()*2-.5,ry=rnd()*2-.5;
        MWMode mode=i%3?MWFloat:MWPill;
        MWLayout a=MWPlan(usable,w,h,mode,i%4,rx,ry);
        if(!MWValid(a.outer)){declined++;continue;}
        contains(usable,a.outer);contains(a.outer,a.tools);
        assert(a.tools.h==44);
        if(rx>=1)assert(closeEnough(a.outer.x+a.outer.w,usable.x+usable.w));
        if(ry<=0)assert(closeEnough(a.outer.y,usable.y));
        double room=usable.w-a.outer.w;
        assert(closeEnough(MWFraction(a.outer.x,usable.x,room),room<=1e-6?0:MWClamp(rx,0,1)));
        assert(!MWContains(a.tools,usable.x-1,usable.y+usable.h*.5));
        assert(!MWContains(a.content,usable.x-1,usable.y+usable.h*.5));
        assert(MWContains(a.tools,a.tools.x+a.tools.w*.5,a.tools.y+22));
        if(mode==MWPill){pills++;assert(!MWValid(a.content));continue;}
        previews++;
        contains(a.outer,a.content);
        assert(a.content.y>a.tools.y+a.tools.h);
        assert(closeEnough(a.content.w*h,a.content.h*w));
        assert(a.scale>0&&a.scale<=1);
        double ax=rnd(),ay=rnd(),px=ax*w,py=ay*h;
        MWOffset t=MWTranslation(a.content,ax,ay,px,py);
        assert(MWProjectable(px+t.tx-a.scale*px,py+t.ty-a.scale*py,w*a.scale,h*a.scale,a.content));
        double x=rnd()*w,y=rnd()*h;
        double tx=(x-px)*a.scale+px+t.tx,ty=(y-py)*a.scale+py+t.ty;
        assert(closeEnough((tx-a.content.x)/a.scale,x));
        assert(closeEnough((ty-a.content.y)/a.scale,y));
    }
    assert(previews>0&&pills>0&&declined>0);
    printf("200000 layouts: %d windows, %d pills, %d invalid/too small. Coordinates round-trip.\n",previews,pills,declined);
}
