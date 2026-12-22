"""Actual read-only projection vs final restore. Optional arguments are local UI diagnostics."""
from pathlib import Path
import re
import subprocess
import sys
import tempfile

root=Path(__file__).resolve().parents[1]
read=lambda f:(root/f).read_text()
renderer=read('WCDSnowRenderer.inc')
arrival=read('WCDSnowArrival327.inc')
manager=read('WCDSnow291.inc')
assert 'snow.resume' not in renderer and '_softStart325' not in renderer
assert renderer.index('[self arrive327:to from:from]')<renderer.index('if(!hasSnow)return;')
assert '[self finishArrival327]' in renderer and 'removeFromSuperlayer' in arrival
assert 'wsReadRest327(' in arrival and 'wsResume325(' not in arrival
assert 'wsMatchRest327(' in arrival and 'shelf327:page' in arrival
assert 'isDescendantOfView:body' in arrival and 'page==from' in arrival
assert 'coldWaiting326(page)' in arrival and 'wsIncoming327' in arrival
assert 'wsSearchRim327(host)' in read('Tweak.m') and 'wsCanvas327' in read('WCDSnowLayout.inc')
assert '_pending327&&_attempt327==3' in arrival
assert 'snow327 early=' in manager and 'arrival327' in read('tests/TitleSimulator/TitleUI.m')
assert all(x not in arrival for x in ('dispatch_after','setNeedsLayout','layoutIfNeeded','_shelves325 remove','wsAdvance(','wsDeposit('))
program=r"""
#include "WCDSnowPhysics.h"
#include <assert.h>
#include <stdio.h>
static WSWorld w;
static WSSurface sample;
static double data[WSN_BINS];
int main(void){
    wsInit(&w,327,wsDefaults()); wsResize(&w,440,956);
    for(int i=0;i<WSN_BINS;i++)data[i]=.5+.3*sin(.2*i);
    double input=0;
    for(int i=0;i<202;i++)input+=data[i]*2;
    w.landed=17;
    for(int i=0;i<4096;i++){
        int n=2+i%1023;
        memset(&sample,0,sizeof(sample));
        assert(wsReadRest327(&sample,2*n,data,n*sizeof(double)));
        wsGeometry(&w,&sample,0,0,100+i%800,22);
        assert(sample.visible&&w.landed==17&&!w.surfaces[0].loaded);
        assert(!wsReadRest327(&sample,404,data,202*sizeof(double)));
        for(int j=0;j<sample.n;j++)assert(isfinite(sample.height[j])&&sample.height[j]>=0);
    }
    assert(!wsReadRest327(w.surfaces,404,data,sizeof(data)+8));
    assert(wsResume325(&w,w.surfaces,404,data,202*sizeof(double)));
    assert(!wsResume325(&w,w.surfaces,404,data,202*sizeof(double)));
    assert(fabs(w.landed-input-17)<1e-8);
    wsGeometry(&w,w.surfaces,4,50,365,22);
    double output=0;
    for(int i=0;i<w.surfaces->n;i++)output+=w.surfaces->height[i]*w.surfaces->dx;
    assert(fabs(input-output)<1e-8);
    puts("PASS 4096 read-only snow projections, one active restore, conserved mass");
}
"""
with tempfile.TemporaryDirectory() as d:
    exe=Path(d)/'snow'
    subprocess.run(['cc','-std=c11','-O2','-I',str(root),'-x','c','-','-lm','-o',str(exe)],input=program,text=True,check=True)
    subprocess.run([exe],check=True)
for file in sys.argv[1:]:
    log=Path(file).read_text()
    if 'chatClass=NewMainFrameViewController' not in log:continue
    assert re.search(r'homeSearchReuses=\d+',log) and 'backend=WCDHomeSearchSurface247 parent=WCSearchBar' in log
    assert 'WCGListGlassViewport582 rect=' in log and 'return325 saved=' in log
    print('Verified real search host and moving list viewport')
