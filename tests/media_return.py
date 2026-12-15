"""Replay the wide chat return using geometry only, without recording message content."""
from pathlib import Path
import subprocess
import tempfile

src = (Path(__file__).resolve().parents[1] / "Tweak.m").read_text()


def function(signature):
    start = src.index("static " + signature)
    return src[start:src.index("\n}", start) + 2]


geometry = "\n".join(function(name) for name in (
    "BOOL goodRect(", "BOOL messageMediaReturnMatch613(", "BOOL messageMediaApproaches615(",
    "CGFloat chatLandingRadius631(", "CGFloat chatWideRadius674(",
    "CGRect chatMapRect675(", "CGFloat chatApertureRadius675("))
cpp = r"""
#include <algorithm>
#include <cassert>
#include <cmath>
using namespace std;
using CGFloat=double;
using BOOL=bool;
#define NO false
#define MIN std::min<double>
#define MAX std::max<double>
struct CGRect {struct {double x,y;} origin; struct {double width,height;} size;};
const CGRect CGRectNull={{INFINITY,INFINITY},{0,0}};
CGRect CGRectMake(double x,double y,double w,double h){return {{x,y},{w,h}};}
double CGRectGetMidX(CGRect a){return a.origin.x+a.size.width*.5;}
double CGRectGetMidY(CGRect a){return a.origin.y+a.size.height*.5;}
""" + geometry + r"""
int main(){
    // Frames 82-95 of the 3x recording. Frame 96 reveals the source tile.
    const double pixels[][4]={
        {66,1452,1175,1825},{105,1604,1085,1942},{134,1726,1014,2037},
        {156,1818,962,2108},{170,1885,925,2160},{181,1934,899,2198},
        {188,1968,880,2224},{193,1992,867,2243},{196,2006,860,2253},
        {197,2014,856,2259},{197,2015,855,2260},{197,2015,855,2260},
        {197,2015,855,2260},{197,2015,855,2260}};
    CGRect target={{66,2014./3},{220,82}};
    for (double scale: {.5,1.,2.,3.}) {
        double last=0;
        for (int i=0;i<28;++i){
            int j=i<14?i:27-i;
            auto &p=pixels[j];
            CGRect f={{p[0]/3,p[1]/3},{(p[2]-p[0])/3,(p[3]-p[1])/3}};
            CGRect local={{0,0},{scale*f.size.width,scale*f.size.height}};
            double before=chatLandingRadius631(local,f,target,18)/scale;
            double after=chatApertureRadius675(local,f,target,18)/scale;
            // The image overhangs the crop on both sides. Exercise nonzero
            // bounds origins and coordinates in a second layer's local space.
            CGRect poster={{-20,0},{local.size.width+40,local.size.height}};
            CGRect bounds={{4,7},{poster.size.width*2,poster.size.height*2}};
            CGRect inset=chatMapRect675(local,poster,bounds);
            assert(abs(inset.origin.x-44)<1e-6 && abs(inset.origin.y-7)<1e-6);
            assert(abs(inset.size.width-2*local.size.width)<1e-6);
            assert(abs(chatApertureRadius675(inset,f,target,18)/(scale*2)-after)<1e-6);
            if(j==4)assert(before==0 && after>16);
            if(j>=6)assert(abs(after-18)<1e-6);
            if(!j)assert(after==0);
            assert((i<14?after>=last-1e-6:after<=last+1e-6) && abs(after-last)<7);
            last=after;
        }
    }
    // Native path inside a larger mask and a letterboxed video poster.
    CGRect crop={{20,12},{220,82}}, plane={{0,0},{260,106}}, inner={{0,0},{780,318}};
    CGRect area=chatMapRect675(crop,plane,inner);
    assert(area.origin.x==60 && area.origin.y==36 && area.size.width==660 && area.size.height==246);
    assert(abs(chatApertureRadius675(area,target,target,18)-54)<1e-6);
    assert(chatApertureRadius675(area,{{0,0},{440,140}},target,18)==0);
    assert(!goodRect(chatMapRect675(crop,{},inner)));
    assert(!goodRect(chatMapRect675({},plane,inner)));
    assert(!goodRect(chatMapRect675(crop,plane,{})));
    // Same relative trajectory for a wide video poster, both message sides
    // and both directions. Reject neighbours and unrelated aspect ratios.
    for(double h: {55.,82.,100.,110.})for(double x: {66.,154.})for(int sign: {-1,1}){
        CGRect dest={{x,400},{220,h}};
        double last=0;
        for(int i=0;i<=300;++i){
            double zoom=1.-i/300.;
            CGRect f={{x-110*zoom,400+sign*170*zoom-h*zoom/2},{220*(1+zoom),h*(1+zoom)}};
            double r=chatWideRadius674(f,f,dest,18);
            assert(r>=last-1e-6 && r<=18 && r-last<.3);
            last=r;
        }
        assert(abs(last-18)<1e-6);
        CGRect adjacent={{x,400+h+10},{220,h}};
        assert(!chatWideRadius674(adjacent,adjacent,dest,18));
    }
    for(CGRect other: {CGRect{},CGRect{{66,400},{101,220}},CGRect{{66,400},{220,220}},
        CGRect{{66,400},{220,124}},CGRect{{66,400},{NAN,82}}}){
        assert(!chatWideRadius674(other,other,other,18));
        assert(!chatWideRadius674(other,other,target,18));
    }
}
"""
with tempfile.TemporaryDirectory() as temp:
    exe = Path(temp) / "return"
    subprocess.run(["c++", "-std=c++17", "-Wall", "-Werror", "-x", "c++", "-", "-o", exe],
                   text=True, input=cpp, check=True)
    subprocess.run([exe], check=True)

mask = function("void chatRoundMask674(")
for forbidden in ("mask.path=", "mask.frame=", "plane.mask=", "addAnimation:", "removeAnimation"):
    assert forbidden not in mask
assert "mask==[state.copies objectForKey:plane].mediaMask" in mask
install = function("BOOL chatInstallAperture675(")
assert "CGPathGetPathBoundingBox" in mask and "CGRectIntersection(picture,shown.frame)" in mask
assert "chatInstallAperture675(state,child,part,box,YES)" in mask
assert "chatInstallAperture675(state,mask,part,box,NO)" in mask
assert "clip.lastFrame=chatReturnFrames631" in install
assert "if(owner.mask&&owner.mask!=clip.mediaMask)return NO;" in install
assert "clip.apertureOnly631=YES" in install and "[clip apply]" in install
assert "if(self.apertureOnly631){[self applyAperture631:layer];return;}" in src
assert "if(self.mediaMask&&layer.mask==self.mediaMask)layer.mask=nil;" in src
retire = function("void chatRetireMasks674(")
assert "if(!finish&&clip.lastFrame==chatReturnFrames631)continue;" in retire
assert retire.index("[clip restore]") < retire.index("removeObjectForKey:mask")
update = function("void chatUpdatePlanes631(")
assert "table==messageTappedMediaTable615" in update and "source==messageTappedMediaWindow615" in update
assert "[table isKindOfClass:UITableView.class]" in update and "chatRetireMasks674(state,NO)" in update
assert "chatRetireMasks674(state,YES)" in function("void messageFinishMediaReturn613(")
print("Wide thumbnail geometry, reverse drags, neighbours, scope and mask cleanup checks passed.")
