#pragma once
#include <math.h>
#include <stdbool.h>
#include <string.h>

// Points in the existing window's coordinate space. No display-scale or
// orientation assumptions. The same math is exercised by tests/geometry.c.
typedef struct {double x,y,w,h;} MWBox;
typedef struct {MWBox outer,content,tools;double scale;} MWLayout;
typedef struct {double tx,ty;} MWOffset;
typedef enum { MWFull, MWFloat, MWPill } MWMode;


// Only stable app-scoped values count. A display name, title, webpage,
// loader type or orientation cannot establish that two sessions are equal.
typedef enum { MWUnknown190, MWAppID190, MWAppAccount190 } MWKeyType190;
static inline MWKeyType190 MWKeyKind190(const char *s,size_t n){
    if(!s||n<3||n>64||strlen(s)!=n)return MWUnknown190;
    if(n==18&&s[0]=='w'&&s[1]=='x'){
        for(size_t i=2;i<n;i++)
            if(!((s[i]>='0'&&s[i]<='9')||(s[i]>='a'&&s[i]<='f')))return MWUnknown190;
        return MWAppID190;
    }
    if(n>=12&&!strncmp(s,"gh_",3)&&!strcmp(s+n-4,"@app")){
        for(size_t i=3;i<n-4;i++)
            if(!((s[i]>='0'&&s[i]<='9')||(s[i]>='a'&&s[i]<='z')||s[i]=='_'))return MWUnknown190;
        return MWAppAccount190;
    }
    return MWUnknown190;
}
static inline bool MWSameApp190(bool sameNav,bool ambiguous,bool bothID,bool sameID,
                                bool bothAccount,bool sameAccount){
    if(sameNav)return true;
    if(ambiguous||(bothID&&!sameID)||(bothAccount&&!sameAccount))return false;
    return (bothID&&sameID)||(bothAccount&&sameAccount);
}
static inline bool MWReuseCandidate190(MWMode mode,bool sameScene,bool owned,bool attached,
                                       bool ending,bool enabled,bool matched){
    return enabled&&sameScene&&owned&&attached&&!ending&&matched&&(mode==MWFloat||mode==MWPill);
}
static inline bool MWKeepCover190(MWMode mode,bool owned,bool dismissing,bool sheet){
    return mode!=MWFull&&owned&&!dismissing&&sheet;
}

// A source tap is single-use, scene-local and valid only for a short
// launch. Never use a grid index, an app label or a shared loading screen.
static inline bool MWEntryValid191(double elapsed,bool sameBase,bool initial,bool attached){
    return elapsed>=0&&elapsed<=1.5&&sameBase&&initial&&!attached;
}
// Guard against treating a blank transition container as a live mini.
// A shell can be released only after a new projection has succeeded.
typedef enum { MWKeep191, MWAdopt191, MWVacant191 } MWDisposition191;
static inline MWDisposition191 MWDispositionFor191(bool ownedPair,bool newLive,bool busy,
        bool oldLive,bool emptyHost,bool moved,bool equal,bool conflict,
        bool emptyStack,bool stableLoss){
    if(!ownedPair||!newLive||busy||oldLive||!emptyHost||conflict)return MWKeep191;
    if(moved||equal)return MWAdopt191;
    // Even without an identifier an empty navigation stack has no page
    // left to restore. It must have been seen empty at two separate checks.
    return emptyStack&&stableLoss?MWVacant191:MWKeep191;
}
static inline bool MWKeepPushed191(MWMode mode,bool attached,bool ownsStart,
                                    bool otherPage,bool closing){
    return mode==MWFloat&&attached&&ownsStart&&otherPage&&!closing;
}

// Classify the winner of one UIKit hit test, never the touch location
// alone. A window-level picker can cover both tools and game at once.
typedef enum { MWBackdrop, MWTools, MWCanvasHit, MWOverlay } MWHitRegion;
typedef enum { MWPassHit, MWNativeHit, MWBlockHit } MWHitRoute;
static inline MWHitRoute MWRouteHit(MWMode mode,MWHitRegion region,bool modal){
    if(mode==MWFull||region==MWOverlay)return MWNativeHit;
    if(modal)return MWBlockHit;
    if(region==MWTools||(mode==MWFloat&&region==MWCanvasHit))return MWNativeHit;
    return MWPassHit;
}

static inline double MWClamp(double v,double a,double b){
    return fmax(a,fmin(v,b));
}
static inline bool MWValid(MWBox b){
    return isfinite(b.x)&&isfinite(b.y)&&isfinite(b.w)&&isfinite(b.h)&&b.w>0&&b.h>0;
}
// The first controller is often removed before the game appears, so this
// decision must be made at presentation time, independently of the canvas.
typedef enum { MWNotLoader, MWWebLoader, MWGameLoader } MWLoader;
static inline MWLoader MWLoaderForName(const char *name){
    if(!name)return MWNotLoader;
    if(strcmp(name,"WACircleProgressLoadingViewController")==0)return MWWebLoader;
    if(strcmp(name,"WAGameCircleProgressLoadingViewController")==0)return MWGameLoader;
    return MWNotLoader;
}
// Recognize the specific layout in the supplied board traces when a
// portrait window has already resized the main game surface. Neither
// auxiliary surface is large enough to be used as the actual canvas.
typedef struct {bool main,wide,toolbar,parked,touchReceiver;} MWGameViews;
static inline void MWRecordSurface(MWGameViews *views,MWBox frame,double width,double height){
    if(!MWValid(frame)||width<180||height<180)return;
    bool same=fabs(frame.w-width)<2&&fabs(frame.h-height)<2;
    bool swapped=fabs(frame.w-height)<2&&fabs(frame.h-width)<2;
    if((same||swapped)&&fabs(frame.x)<2&&fabs(frame.y)<2){
        views->main=true;
        if(frame.w>frame.h*1.1)views->wide=true;
    }
    if(fabs(frame.h-32)>.5)return;
    if(fabs(frame.w-102)<.5&&fabs(frame.y-143)<1&&frame.x>=0&&frame.x<=80)views->toolbar=true;
    if(fabs(frame.w-176)<.5&&frame.x>=9900&&frame.y>=9900)views->parked=true;
}
static inline bool MWBoardPattern(MWGameViews views){
    return views.main&&views.toolbar&&views.parked&&!views.touchReceiver;
}
// A WA navigation can be presented with an empty stack. Its initial
// orientation is not a routing criterion. Only accept a fresh presentation.
static inline bool MWCanRoute(bool miniNavigation,bool emptyStack,bool initialPage,bool attached,
                              bool activeSource,bool occupied){
    return miniNavigation&&(emptyStack||initialPage)&&!attached&&activeSource&&!occupied;
}
// Slot numbers identify live windows, independently of their stacking order.
// Never evict a session to admit a new presentation.
static inline int MWFreeSlot(unsigned long count,int slot,MWMode mode,bool ready){
    if(count==0)return 1;
    if(count!=1||!ready||(mode!=MWFloat&&mode!=MWPill))return 0;
    return slot==1?2:slot==2?1:0;
}
// A page change in WeChat is not a dismissal of a separate mini. Native
// presentations from the mini itself, e.g. an authorization sheet, still win.
static inline bool MWKeepFloat(MWMode mode,bool linked,bool dismissed,bool covered){
    return mode!=MWFull&&linked&&!dismissed&&!covered;
}
// A landscape-only game can already be in portrait when its scene denies
// rotation. Preserve the long axis even then. Never infer orientation from
// an unrelated game or from the chat window alone.
static inline MWBox MWCanvas(double w,double h,bool needsWide){
    if(!isfinite(w)||!isfinite(h)||w<180||h<180)return (MWBox){0};
    if(needsWide&&h>w)return (MWBox){0,0,h,w};
    return (MWBox){0,0,w,h};
}
static inline MWLayout MWPlan(MWBox area,double width,double height,MWMode mode,
                              int zoom,double xFraction,double yFraction){
    const double bar=44,gap=4,edge=3;
    MWLayout out={0};
    if(!MWValid(area)||!isfinite(width)||!isfinite(height)||width<180||height<180||
       area.w<150||area.h<bar||!isfinite(xFraction)||!isfinite(yFraction))return out;
    double w=134,h=bar;
    if(mode==MWFloat){
        double fit=fmin((area.w-2*edge)/width,(area.h-bar-gap-edge)/height);
        // A landscape canvas in portrait chat needs horizontal drag room.
        double wanted=width>height?(zoom==0?.42:zoom==1?.56:.72):
                                     (zoom==0?.40:zoom==1?.52:.67);
        if(width>height&&area.w<width*.75)
            wanted=(area.w-2*edge)*(zoom==0?.64:zoom==1?.79:.94)/width;
        out.scale=fmin(fit,fmax(160/width,wanted));
        if(out.scale<.22||width*out.scale<132||height*out.scale<75)return (MWLayout){0};
        w=width*out.scale+2*edge;
        h=height*out.scale+bar+gap+edge;
    }else if(mode!=MWPill)return out;
    double x=area.x+(area.w-w)*MWClamp(xFraction,0,1);
    double y=area.y+(area.h-h)*MWClamp(yFraction,0,1);
    out.outer=(MWBox){x,y,w,h};
    out.tools=(MWBox){x,y,w,bar};
    if(mode==MWFloat)out.content=(MWBox){x+edge,y+bar+gap,width*out.scale,height*out.scale};
    return out;
}
// During a landscape game's return to full screen, the phone may still
// be in portrait for several frames, or iOS may decline the request.
static inline MWBox MWAspectFit(MWBox viewport,double width,double height){
    if(!MWValid(viewport)||!isfinite(width)||!isfinite(height)||width<=0||height<=0)return (MWBox){0};
    double scale=fmin(viewport.w/width,viewport.h/height);
    return (MWBox){viewport.x+(viewport.w-width*scale)/2,viewport.y+(viewport.h-height*scale)/2,
                   width*scale,height*scale};
}
static inline double MWFraction(double value,double origin,double room){
    return room>0?MWClamp((value-origin)/room,0,1):0;
}
// Drag in window coordinates. Keep a free horizontal position for the
// live window, and dock the pill only on a completed drag.
static inline double MWDropX(MWMode mode,double fraction,bool released){
    double x=MWClamp(fraction,0,1);
    return (mode==MWPill&&released)?(x<.5?0:1):x;
}
static inline double MWOverlap(MWBox a,MWBox b,double margin){
    double x=fmin(a.x+a.w,b.x+b.w)-fmax(a.x,b.x)+margin;
    double y=fmin(a.y+a.h,b.y+b.h)-fmax(a.y,b.y)+margin;
    return x>.0001&&y>.0001?x*y:0;
}
// Place only the changed window. Never change either renderer's scale or
// project touches into the peer. For large zoom levels leave room to grab
// both toolbars even when the complete rectangles cannot fit side by side.
static inline bool MWHandleCovered(MWBox box,MWBox by){
    box.h=fmin(44,box.h);
    return MWOverlap(box,by,0)>0&&by.x-box.x<43.9999&&
           box.x+box.w-by.x-by.w<43.9999;
}
static inline MWBox MWPlace(MWBox space,MWBox box,MWMode mode,MWBox peer,bool manual){
    if(!MWValid(space)||!MWValid(box)||!MWValid(peer)||mode==MWFull)return box;
    const double gap=8;
    if(!MWOverlap(box,peer,gap))return box;
    if(manual&&mode==MWFloat&&peer.h>44&&!MWHandleCovered(peer,box)&&
       !MWHandleCovered(box,peer))return box;
    double right=space.x+space.w-box.w,bottom=space.y+space.h-box.h;
    double xs[]={space.x,right,box.x,peer.x-box.w-gap,peer.x+peer.w+gap,
                 peer.x+44,peer.x+peer.w-44-box.w};
    double ys[]={box.y,space.y,bottom,peer.y-box.h-gap,peer.y+peer.h+gap,peer.y+44+gap};
    MWBox best=box;
    double bestLoss=INFINITY,bestCost=INFINITY,bestTravel=INFINITY;
    size_t nx=mode==MWPill?2:sizeof(xs)/sizeof(*xs);
    for(size_t i=0;i<nx;i++)for(size_t j=0;j<sizeof(ys)/sizeof(*ys);j++){
        MWBox c={MWClamp(xs[i],space.x,right),MWClamp(ys[j],space.y,bottom),box.w,box.h};
        double loss=MWHandleCovered(peer,c)+MWHandleCovered(c,peer);
        double cost=MWOverlap(c,peer,gap);
        double dx=c.x-box.x,dy=c.y-box.y,travel=dx*dx+dy*dy;
        if(loss<bestLoss||(loss==bestLoss&&(cost<bestCost||
           (cost==bestCost&&travel<bestTravel)))){
            best=c;bestLoss=loss;bestCost=cost;bestTravel=travel;
        }
    }
    return best;
}
static inline bool MWContains(MWBox box,double x,double y){
    return MWValid(box)&&x>=box.x&&y>=box.y&&x<box.x+box.w&&y<box.y+box.h;
}
static inline MWOffset MWTranslation(MWBox content,double anchorX,double anchorY,
                                     double pivotX,double pivotY){
    return (MWOffset){content.x+anchorX*content.w-pivotX,content.y+anchorY*content.h-pivotY};
}
static inline bool MWProjectable(double x,double y,double w,double h,MWBox window){
    return MWValid(window)&&fabs(x-window.x)<1&&fabs(y-window.y)<1&&
           fabs(w-window.w)<1&&fabs(h-window.h)<1;
}


// Full-screen only. If the scene is still portrait, rotate the complete
// landscape stage about its anchor, including its touch and capsule views.
// A floating stage always uses the upright scaled layout from MWPlan.
typedef struct { double a,b,c,d,tx,ty; } MWMatrix;
static inline MWMatrix MWFullProjection(MWBox viewport,double width,double height,
                                        double ax,double ay,double px,double py,int turn){
    bool rotate=turn&&width>height&&viewport.h>viewport.w;
    MWBox box=MWAspectFit(viewport,rotate?height:width,rotate?width:height);
    if(!MWValid(box))return (MWMatrix){0};
    if(!rotate){
        MWOffset shift=MWTranslation(box,ax,ay,px,py);
        return (MWMatrix){box.w/width,0,0,box.h/height,shift.tx,shift.ty};
    }
    double scale=box.w/height;
    double signedScale=turn>0?scale:-scale;
    return (MWMatrix){0,signedScale,-signedScale,0,
        box.x+box.w*(turn>0?1-ay:ay)-px,
        box.y+box.h*(turn>0?ax:1-ax)-py};
}
