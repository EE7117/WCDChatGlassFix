"""207 cold layout, measured reuse and scope. Optionally read both recordings via ffmpeg."""
from pathlib import Path
import os, subprocess, sys, tempfile

root = Path(__file__).resolve().parents[1]
src = (root/'WCDFeedHeader205.inc').read_text()
nav = src.split('static BOOL feedRead205(')[1].split('static UIView *feedChrome205')[0]
first = src.split('- (void)prime207 {')[1].split('- (BOOL)measure {')[0]
phase = src.split('- (void)phase:(WCDFeedPhase205)phase {')[1].split('@end')[0]
assert 'band=64' in nav and 'CGContextRetain(' not in nav and 'feedBodyAllowed206()' not in nav
assert 'chrome.hidden=' not in src and 'dispatch_after' not in first and 'feedRead205' not in first
assert '[self prime207]' in phase and '[self checkAfter:0 retry:YES]' in phase
assert 'removeFromSuperview' not in phase and '[_owner.navigationController.viewControllers containsObject:_owner]' in phase
assert '[slot addSubview:foreground]' in src and 'glyph.preferredSymbolConfiguration=config' in src
assert 'UIViewContentModeCenter' in src and 'CGRectGetMidY(bounds)-12,24,24' in src
assert 'CGAffineTransformMakeScale' not in src and 'performWithoutAnimation:' in src
assert 'feedAligned207(_map,map)' in src and 'feedContinuity207 early=' not in src
assert 'if(inspect&&watchFeed205)' in (root/'Tweak.m').read_text()
assert 'if(!tap&&!back)continue;' in src
runtime=''.join(p.read_text() for p in root.iterdir() if p.suffix in ('.m','.inc','.h'))
for marker in ('WCDReader209','WCDFeedCards','WCDFeedItem200','feed.cards.206','feedBodyChoice206',
               'FeedBodyRow206','Preview200',
               'FlutterSemanticsUpdate','阅读本屏','原生阅读列表','feedLocal210','trackFeed206'):
    assert marker not in runtime,marker
# Only the two navigation owners may remain, including in dormant sources.
assert sorted(p.name for p in root.glob('WCDFeed*')) == [
    'WCDFeedContinuity207.h','WCDFeedGeometry205.h','WCDFeedHeader205.inc']
for token in ('VNRecognizeTextRequest','ensureSemanticsEnabled','previewFrame228',
              'anchor218','trialTick213','trialMenu213','trialEnd213','trialAppeared213',
              'feedBottom203','feedUIReport203','feedHeaderReport205','previewWaiting228',
              'WCDShelfController221','WCDLiveTrim236','WCDStory229','WCDHeadline234',
              'openUrlArticleInfo:error:','FlutterBrandTLApiImplementation','onAddBrandTimelineMsg:',
              '预览当前屏幕','同屏预览','复制预览统计','试用原生文章卡','独立卡片预览'):
    assert token not in runtime,token
assert '-framework Vision' not in (root/'.github/workflows/build.yml').read_text()
assert 's.band208' not in src and 's.bodyTicket' not in src
assert 'feedCanvas205(_owner,_arriving)' in first and 'if(_blocked)return;' in first
assert 'feedIdle205(s.owner)' in src and 's.failures' in src
assert '_probePending&&feedIdle205(_owner)&&feedCanvas205(_owner,NO)' in phase
assert 's.blocked=YES;[s drop:@"await-idle"]' in src
assert 's.misses!=before' in src and 's.failures<4' in src
assert 'CGContextClearRect(ctx,CGRectMake(0,origin,w,band))' in src
code = r"""
#include <assert.h>
#include <stdio.h>
#include "WCDFeedContinuity207.h"
""" + src.split('// BEGIN feed placement 205')[1].split('// END feed placement 205')[0] + r"""
int main(int argc,char **argv) {
    WCDFeedMap205 m={0},t={0};
    WCDFeedRect205 frame[3];
    assert(!feedSeed207(NULL,0,440,956,62,0,&m));
    assert(!feedSeed207(NULL,1,440,956,59,0,&m));
    assert(!feedSeed207(NULL,1,956,440,62,0,&m));
    assert(!feedSeed207(NULL,2,390,844,47,0,&m));
    for(int k=1;k<=2;k++)for(int d=0;d<2;d++){
        assert(feedSeed207(NULL,k,440,956,62,d,&m)==1);
        assert(feedFrames205(m,440,62,frame));
        assert(frame[0].x==2&&frame[0].y==56&&frame[0].w==40);
        assert(frame[1].x==180&&frame[1].y==58&&frame[1].w==80);
        assert(frame[2].x==(k==1?311:343)&&frame[2].w==(k==1?123:91));
        t=m;t.bg[1]+=3;t.actions.x++;t.actionCenter[0]++;t.back.y++;t.back.h--;
        assert(feedAligned207(m,t));
        t.actionCenter[0]+=2;assert(!feedAligned207(m,t));
        t=m;t.bg[1]=255-m.bg[1];assert(!feedAligned207(m,t));
        t=m;t.title.w+=6;assert(!feedAligned207(m,t));
        WCDFeedLayout207 cache={k,390,844,47,d,m};
        assert(feedSeed207(&cache,k,390,844,47,d,&t)==2);
        assert(!feedSeed207(&cache,3-k,390,844,47,d,&t));
        assert(!feedSeed207(&cache,k,390,844,47,!d,&t));
        assert(!feedSeed207(&cache,k,390,844,48,d,&t));
        assert(!feedSeed207(&cache,k,390,842,47,d,&t));
    }
    if(argc==2){
        int kind=atoi(argv[1]),n=0;
        unsigned char raw[440*64*4];
        assert(feedSeed207(NULL,kind,440,956,62,0,&m));
        while(fread(raw,1,sizeof raw,stdin)==sizeof raw){
            if(!feedMeasure205(raw,440,64,52,62,kind,&t))continue;
            assert(feedAligned207(m,t));n++;
        }
        assert(n);printf("kind %d, %d measured rows reuse the prepared icons\n",kind,n);
    }
    puts("PASS cold geometry, appearance & host separation, fixed symbols, cover tolerance");
}
"""
with tempfile.TemporaryDirectory() as tmp:
    exe=Path(tmp)/'continuity'
    options=['-fsanitize=address,undefined','-no-pie'] if os.getenv('WCD_SAN') else []
    subprocess.run(['cc','-std=c11','-O2','-Wall','-Wextra','-Werror',*options,'-I',root,'-x','c','-','-o',exe],input=code,text=True,check=True)
    subprocess.run([exe],check=True)
    for k,file in enumerate(sys.argv[1:],1):
        with subprocess.Popen(['ffmpeg','-v','error','-i',file,'-an','-vf','fps=4,crop=1320:192:0:156,scale=440:64:flags=area',
                               '-pix_fmt','rgba','-f','rawvideo','pipe:1'],stdout=subprocess.PIPE) as proc:
            subprocess.run([exe,str(k)],stdin=proc.stdout,check=True)
            assert proc.wait()==0
