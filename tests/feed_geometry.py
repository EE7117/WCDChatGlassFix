"""Exercise the real RGBA strip detector using only generated monochrome marks."""
from pathlib import Path
import subprocess
import tempfile

root = Path(__file__).resolve().parents[1]
program = r"""
#include "WCDFeedGeometry205.h"
#include <assert.h>
#include <limits.h>
#include <string.h>
#include <stdio.h>

static unsigned char strip[600*64*4];
static int width,fg,bg;
static WCDFeedMap205 m;
static void pixel(int x,int y,int v){
    assert(x>=0 && x<width && y>=0 && y<64);
    unsigned char *p=strip+4*(y*width+x);
    p[0]=p[1]=p[2]=(unsigned char)v;
    p[3]=255;
}
static void box(int x,int y,int w,int h,int v){
    for(int j=0;j<h;j++)for(int i=0;i<w;i++)pixel(x+i,y+j,v);
}
static void ring(int x,int y,int w,int h){
    box(x,y,w,h,fg);
    box(x+2,y+2,w-4,h-4,bg);
}
static void build(int w,int kind,int dark,int size){
    width=w; fg=dark?225:25; bg=dark?23:235;
    box(0,0,w,64,bg);
    for(int i=0;i<18;i++)box(17+abs(8-i)*7/9,15+i,2,1,fg);
    int x=(width-3*size+1)/2;
    for(int j=0;j<3;j++)ring(x+size*j,24-size/2,size-1,size);
    if(kind==1)ring(w-116,16,16,16);
    ring(kind==1?w-77:w-85,15,18,18);
    ring(w-38,15,20,18);
}
static void rect(WCDFeedRect205 r,int x,int y,int w,int h){
    assert(r.x==x && r.y==y && r.w==w && r.h==h);
}
static void reject(int kind){
    assert(!feedMeasure205(strip,width,64,52,62,kind,&m));
    rect(m.back,0,0,0,0); rect(m.title,0,0,0,0); rect(m.actions,0,0,0,0);
}
int main(void){
    int widths[]={320,375,390,440,600},safes[]={20,47,59,62,104};
    int accepted=0;
    for(int kind=1;kind<=2;kind++)for(int dark=0;dark<=1;dark++)
    for(int n=0;n<5;n++)for(int size=12;size<=22;size+=2){
        build(widths[n],kind,dark,size);
        int top=safes[n]-10;
        int left=kind==1?116:85;
        if((width-left)-((width-3*size+1)/2+3*size-1)<20){
            reject(kind); continue; // no clear space for two separate lenses
        }
        assert(feedMeasure205(strip,width,64,top,safes[n],kind,&m));
        rect(m.back,17,top+15,9,18);
        rect(m.title,(width-3*size+1)/2,top+24-size/2,3*size-1,size);
        rect(m.actions,width-left,top+15,left-18,18);
        accepted++;
        reject(3-kind);
    }
    build(440,1,0,14);
    assert(!feedMeasure205(NULL,440,64,52,62,1,&m));
    assert(!feedMeasure205(strip,440,64,52,62,1,NULL));
    assert(!feedMeasure205(strip,319,64,52,62,1,&m));
    assert(!feedMeasure205(strip,INT_MAX,64,52,62,1,&m));
    assert(!feedMeasure205(strip,440,63,52,62,1,&m));
    assert(!feedMeasure205(strip,440,64,51,62,1,&m));
    assert(!feedMeasure205(strip,440,64,52,INT_MIN,1,&m));
    reject(0); reject(3);
    box(0,0,width,64,bg); reject(1);
    build(440,1,0,14); box(17,15,9,18,bg); reject(1);
    build(440,1,0,14); box(198,15,45,20,bg); reject(1);
    build(440,1,0,14); box(370,3,3,20,fg); reject(1);
    build(440,2,0,14); box(359,23,3,21,fg); reject(2);
    build(440,1,0,14); ring(100,14,21,21); reject(1);
    build(440,2,1,14); strip[4*(440*24+100)+3]=0; reject(2);
    build(440,2,1,14); strip[4*(440*24+110)]=200; reject(2);
    build(440,1,0,14);
    for(int y=4;y<43;y++)for(int x=64;x<128;x+=2)pixel(x,y,bg-15);
    reject(1);
    printf("PASS %d measured layouts, %d narrow conflicts, wrong routes, bad strips and cutoffs.\n",
           accepted,120-accepted);
}
"""
with tempfile.TemporaryDirectory(dir="/tmp") as temp:
    exe = Path(temp) / "feed_geometry"
    subprocess.run(["cc", "-std=c11", "-Wall", "-Wextra", "-Werror", "-I", root, "-x", "c",
                    "-", "-o", exe], input=program, text=True, check=True)
    subprocess.run([exe], check=True)
