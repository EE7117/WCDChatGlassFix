"""Exercise the actual sheet geometry. Optional arguments are 338 sticker diagnostics."""
from pathlib import Path
import os
import re
import subprocess
import sys
import tempfile

root = Path(__file__).resolve().parents[1]
main = (root/'Tweak.m').read_text()
base = (root/'WCDSearchBase336.inc').read_text()

def function(source, name):
    start = re.search(r'^static \w+ '+name+r'\([^;\n]*\) *\{',source,re.M).start()
    return source[start:source.index('\n}',start)+2]+'\n'

chrome = function(main, 'stickerChrome339') + function(main, 'stickerBackdrop339')
for token in ('plate.superview==host', 'cardOwned(view)', 'contactCardSameFrame566(view.frame,plate.frame)',
              'WCGlassEffectView', 'UIGlassEffect', 'glass.contentView.subviews', 'child.gestureRecognizers.count',
              'headerFrame336', 'addressBookNeutral558', 'G_global_background', 'reconcileSources'):
    assert token in chrome,token
for token in ('view.hidden', 'setHidden:', 'setFrame:', 'addObserver:', 'dispatch_after', 'CADisplayLink'):
    assert token not in chrome,token
assert 'restoreSources(_stickerDecor339)' in main
assert 'return web&&[kept containsObject:plate]?plate:nil' in main
assert 'stickerChrome339(state,web,plate)' in function(main,'libraryPanels641').split('if(sheet){',1)[1]
bridge = main[main.index('static NSString *const StickerSections645='):main.index('// The wallet resets')]
for token in ('if(!pinned)window.addEventListener', 'footer&&!pinned&&!move', 'window.removeEventListener',
              'position===\'fixed\'', 'lastPinned', 'changes.disconnect();sizes.disconnect();clear()',
              'message.webView!=current.web', 'message.frameInfo.isMainFrame', 'message.body count]!=4',
              'removeScriptMessageHandlerForName', 'stickerFrames339(web.frame,_geometry,&frame)'):
    assert token in bridge,token
assert bridge.count('postMessage(')==1 and 'sink.postMessage(box)' in bridge
assert 'contentOffset' not in bridge and 'scrollView.delegate' not in bridge

c = r'''
#include <math.h>
#include <stdbool.h>
#include <assert.h>
typedef double CGFloat;
typedef bool BOOL;
typedef struct{struct{double x,y;} origin;struct{double width,height;} size;} CGRect;
#define CGRectMake(x,y,w,h) ((CGRect){{x,y},{w,h}})
#define CGRectZero CGRectMake(0,0,0,0)
#define CGRectInset(r,x0,y0) CGRectMake((r).origin.x+(x0),(r).origin.y+(y0),(r).size.width-2*(x0),(r).size.height-2*(y0))
#define CGRectGetMinX(r) ((r).origin.x)
#define CGRectGetMinY(r) ((r).origin.y)
#define CGRectGetMidX(r) ((r).origin.x + (r).size.width/2)
#define CGRectGetMidY(r) ((r).origin.y + (r).size.height/2)
#define CGRectGetMaxY(r) ((r).origin.y + (r).size.height)
#define MAX fmax
'''
for name in ('goodRect','contactCardSameFrame566','stickerBody339'):
    c += function(main,name)
c += function(base,'headerFrame336')
c += r'''
int main(void) {
    CGRect f,view=CGRectMake(0,295.333333,440,660.666667);
    CGRect body=stickerBody339(view,440,594,56,661,&f);
    assert(contactCardSameFrame566(body,CGRectMake(8,295.333333,424,563)));
    assert(contactCardSameFrame566(f,CGRectMake(170,870.333333,100,38)));
    assert(headerFrame336(CGRectMake(0,0,440,56.333333),CGRectMake(0,0,440,717),56.333333));
    assert(!headerFrame336(CGRectMake(12,0,416,40),CGRectMake(0,0,440,717),56.333333));
    for(int width=320;width<=1024;width+=8)for(int h=180;h<990;h+=3){
        CGRect v=CGRectMake(23,91,width,h);
        body=stickerBody339(v,width,594,56,661,&f);
        assert(goodRect(body)&&goodRect(f));
        assert(fabs(CGRectGetMidX(f)-CGRectGetMidX(v))<.01);
        assert(fabs(CGRectGetMaxY(v)-CGRectGetMidY(f)-67)<.01);
        assert(fabs(CGRectGetMinY(f)-CGRectGetMaxY(body)-12)<.01);
    }
    stickerBody339(view,220,297,35,330.5,&f);
    assert(f.size.width==106 && CGRectGetMidY(f)==889);
    stickerBody339(view,440,250,56,0,&f);
    assert(fabs(CGRectGetMidY(f)-545.333333)<.01);
    double bad[][4]={{0,0,0,0},{440,NAN,56,661},{440,674,56,661},{440,20,56,661},
                     {440,594,INFINITY,661},{440,400,360,661},{440,400,42,-1}};
    for(unsigned i=0;i<sizeof bad/sizeof bad[0];i++){
        double *a=bad[i];
        body=stickerBody339(view,a[0],a[1],a[2],a[3],&f);
        assert(!goodRect(f)&&body.size.height==view.size.height-8);
    }
'''
for path in sys.argv[1:]:
    log=Path(path).read_text()
    tree=log.split('TOP TREE',1)[1].split('BOTTOM TREE',1)[0]
    nodes={}
    for match in re.finditer(r'^(\d+) parent=(\d+) depth=\d+ (\S+) rect=\{\{(.*?)\}, \{(.*?)\}\} bounds=\{\{(.*?)\}.*?hidden=(\d).*?tagOwned=(\d)',tree,re.M):
        i,parent,name,xy,wh,offset,hidden,owned=match.groups()
        nodes[i]=(parent,name,tuple(map(float,(xy+','+wh).split(','))),float(offset.split(',')[1]),int(hidden),int(owned))
    web,=[i for i,n in nodes.items() if n[1]=='WKWebSearchView']
    host,_,viewport,*_=nodes[web]
    scroll,=[n for n in nodes.values() if n[:2]==(web,'WKScrollView')]
    siblings=[n for n in nodes.values() if n[0]==host]
    plate,=[n for n in siblings if n[1]=='UIView' and 34<=n[2][3]<=54 and n[2][0]>0]
    copies=[n for n in siblings if n[1]=='WCGlassEffectView' and n[2]==plate[2]]
    assert sorted(n[-1] for n in copies)==[0,1]
    strip,=[n[2] for n in siblings if n[1]=='UIView' and n[2][2]==viewport[2] and n[2][3]<76]
    old,=[n[2] for n in siblings if n[1]=='WCGlassEffectView' and n[2][3]==38]
    def rect(a):
        return 'CGRectMake(%s)'%','.join(map(str,a))
    resting=old[1]+old[3]/2+scroll[3]
    c+='assert(headerFrame336(%s,%s,%.8f));\n'%(rect(strip),rect(nodes[host][2]),viewport[1])
    c+='body=stickerBody339(%s,440,594,56,661,&f);\n'%rect(viewport)
    c+='assert(fabs(CGRectGetMidY(f)-%.8f)<.8&&fabs(body.size.height-563)<.8);\n'%resting
    print('338 sample, second glass hidden',next(n[4] for n in copies if not n[-1]),'scroll',round(scroll[3],2),'old center',round(old[1]+19,2))
c+='}\n'
with tempfile.TemporaryDirectory() as tmp:
    exe = str(Path(tmp)/'sticker339')
    subprocess.run([os.environ.get('CC','cc'),'-std=c11','-Wall','-Werror','-x','c','-','-lm','-o',exe],
                   input=c,text=True,check=True)
    subprocess.run([exe],check=True)
print('PASS 339 sticker sheet field, strip, viewport, fixed and flowing footers, optional traces',len(sys.argv)-1)
