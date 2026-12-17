"""Host-side checks of real placement code, global switches and noninteractive surfaces.

Optional arguments: the original public and service portrait recordings, in order.
Only an in-memory strip is decoded. No frames or user data are written.
"""
from pathlib import Path
import subprocess
import sys
import tempfile

root=Path(__file__).resolve().parents[1]
main=(root/'Tweak.m').read_text()
src=(root/'WCDFeedHeader205.inc').read_text()
for token in ('FeedHeaderRow205','feed.header.205','feedChoice205','feedUIReport203',
              'feedHeaderReport205','feedOrigin205','FeedOpt205','原生玻璃导航（实验）',
              '单独的实验开关','feedHeader205 enabled=','feedContinuity207 early='):
    assert token not in main+src,token
assert 'if(all){[prefs176 removeAllObjects];' in main
assert '(sides176()?5u:0u)|(title176()?2u:0u)' in src
assert 'class_replaceMethod(cls,sel,hook,method_getTypeEncoding(methods[i]))' in src
assert src.count('class_replaceMethod(')==1 and 'method_setImplementation' not in src
for forbidden in ('addGestureRecognizer', 'sendActionsForControlEvents:', 'hitTest:', 'setNavigationBarHidden',
                  'barHostActivateNativeNavigationBar', 'objc_msgSend','pushViewController:', 'openURL:',
                  'addSubview:found','NSTimer','CADisplayLink','snapshotView','renderInContext:', 'afterScreenUpdates:YES',
                  'UIControl ', 'UIButton ', 'UIWindow alloc', 'writeToFile:', 'NSURL', 'UIPasteboard',
                  'NSSelectorFromString(@"handle', 'setContentOffset:'):
    assert forbidden not in src,forbidden
for needle in ('!On176(G_global_top)||!listCardsAllowed592()||flatListMaterials592()',
               'strip.userInteractionEnabled=NO','strip.accessibilityElementsHidden=YES',
               'surface.userInteractionEnabled=NO','surface.accessibilityElementsHidden=YES',
               'insertSubview:_chrome aboveSubview:view','[slot addSubview:foreground];', 'label.text=kind==1?', '[foreground addSubview:glyph];',
               'UIApplicationStateActive','UISceneActivationStateForegroundActive',
               'UISceneWillDeactivateNotification','UIKeyboardWillShowNotification','feedVisible204(nav.navigationBar,window)',
               'FeedGone205||phase==FeedDepart205','[self cancel];_arriving=NO;_leaving=YES;',
               'if(!s||token!=s.generation)return;', 's.queued=NO;', 'if(_busy||_queued||!_visible',
               '[s checkAfter:.14 retry:NO]','_generation++;_queued=NO;', 'if(token!=_generation)return NO;',
               'if(phase==FeedGone205)', '[_chrome removeFromSuperview]', '_canvas==view',
               'CGBitmapContextCreate(NULL,w,band,8,w*4', 'UIGraphicsPopContext();','CGContextRelease(ctx);',
               'wcgSearchStyleSurface573(', 'wcgUIKitSurface548('):
    assert needle in src,needle
assert main.count('feedRefresh205(NO);')==3 and main.count('feedRefresh205(YES);')==1
code=r"""
#include <stdio.h>
#include <assert.h>
#include <limits.h>
#include "WCDFeedGeometry205.h"
""" + src.split('// BEGIN feed placement 205')[1].split('// END feed placement 205')[0] + r"""
int main(int argc,char **argv){
    WCDFeedRect205 r[3];
    if(argc==2){
        unsigned char raw[440*64*4];
        int kind=atoi(argv[1]),seen=0,frames=0;
        while(fread(raw,1,sizeof raw,stdin)==sizeof raw){
            WCDFeedMap205 m;
            frames++;
            assert(!feedMeasure205(raw,440,64,52,62,3-kind,&m));
            if(!feedMeasure205(raw,440,64,52,62,kind,&m))continue;
            assert(feedFrames205(m,440,62,r));
            assert(m.actionCenter[0]>r[2].x+11);
            assert(m.actionCenter[kind==1?2:1]<r[2].x+r[2].w-11);
            assert((m.actionCenter[2]!=0)==(kind==1));
            for(int i=0;i<3;i++)assert(r[i].y>=55&&r[i].y+r[i].h<=96);
            seen++;
        }
        assert(seen>0);
        printf("recording %d, %d/%d matched and placed. No cross-route match.\n",kind,seen,frames);
        return 0;
    }
    WCDFeedMap205 m={.back={17,67,9,18},.title={200,69,41,14},.actions={324,67,98,18}};
    assert(feedFrames205(m,440,62,r));
    assert(r[0].x==2&&r[0].y==56&&r[0].w==40&&r[0].h==40);
    assert(r[1].x==181&&r[1].w==79&&r[1].y==58&&r[1].h==36);
    assert(r[2].x==312&&r[2].w==122);
    m.actions=(WCDFeedRect205){355,67,67,18};
    assert(feedFrames205(m,440,62,r));
    assert(r[2].x==343&&r[2].w==91);
    int passed=0,refused=0;
    for(int dy=-10;dy<=10;++dy)for(int pad=-6;pad<=12;++pad){
        WCDFeedMap205 n=m;
        n.back.y+=dy;n.title.y+=dy;n.actions.y+=dy;
        n.title.h+=pad;n.title.y-=pad/2;
        if(!feedFrames205(n,440,62,r)){refused++;continue;}
        WCDFeedRect205 ink[]={n.back,n.title,n.actions};
        for(int i=0;i<3;i++){
            assert(r[i].y>=55&&r[i].y+r[i].h<=96);
            assert(r[i].y+5<=ink[i].y&&ink[i].y+ink[i].h+5<=r[i].y+r[i].h);
            assert(r[i].x+7<=ink[i].x&&ink[i].x+ink[i].w+7<=r[i].x+r[i].w);
            if(i)assert(r[i-1].x+r[i-1].w+5<=r[i].x);
        }
        passed++;
    }
    assert(passed&&refused);
    m.actions.x=259;assert(!feedFrames205(m,440,62,r));
    m.back.y=INT_MAX;assert(!feedFrames205(m,440,62,r));
    assert(!feedFrames205(m,440,INT_MIN,r));
    printf("PASS both measured navigation rows, %d placement cases, settings and event wiring.\n",passed+refused);
}
"""
with tempfile.TemporaryDirectory() as work:
    exe=Path(work)/'placements'
    subprocess.run(['cc','-std=c11','-Wall','-Wextra','-Werror','-I',root,'-x','c','-','-o',exe],
                   input=code,text=True,check=True)
    subprocess.run([exe],check=True)
    if len(sys.argv)>1:
        assert len(sys.argv)==3
        for kind,path in enumerate(sys.argv[1:],1):
            filters='fps=4,crop=1320:192:0:156,scale=440:64:flags=area'
            with subprocess.Popen(['ffmpeg','-v','error','-i',path,'-an','-vf',filters,'-pix_fmt','rgba',
                                   '-f','rawvideo','pipe:1'],stdout=subprocess.PIPE) as proc:
                subprocess.run([exe,str(kind)],stdin=proc.stdout,check=True)
                assert proc.wait()==0
