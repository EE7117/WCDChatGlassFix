"""Production ramp math and optional 339 keyboard-dismissal captures."""
from pathlib import Path
import os
import re
import subprocess
import sys
import tempfile

root = Path(__file__).resolve().parents[1]
impl = (root/'WCDSticker340.inc').read_text()
src = (root/'Tweak.m').read_text()
assert 'if(stickerField&&!flat)surface=[WCDStickerCapsule340 capsule:frame]' in src
assert 'protectPlate:plate duplicate:duplicate' in src
assert '[_fade340 bind:nil];_fade340=nil;' in src
assert '[_fade340 bind:fade?web:nil]' in src and 'UIAccessibilityIsReduceMotionEnabled()&&On176(G_media_recent)' in src
for check in ('wcgUIKitMaterial247(bounds,radius,wcgGlassStyle548(NO),nil,NO)',
              'clip.clipsToBounds=YES', 'clip.layer.cornerRadius=radius', 'clip.userInteractionEnabled=NO',
              'clip.accessibilityElementsHidden=YES', 'if(!glass)return nil', 'if(!layer||layer.mask)continue',
              'if(layer.mask==mask)layer.mask=nil', 'protectPlate:nil duplicate:nil',
              'layer.mask&&layer.mask!=_gradient', 'if(_gradient&&layer.mask==_gradient){', 'layer.mask=nil;',
              'scroll.adjustedContentInset.top','[CATransaction setDisableActions:YES]', 'object==_scroll'):
    assert check in impl, check
for action in ('addObserver:', 'removeObserver:'):
    assert impl.count(action+'self forKeyPath:@"contentOffset"') == 1
for avoid in ('CADisplayLink','dispatch_after','setContentOffset:', '.delegate=', 'settingsGlassSync592(',
              'evaluateJavaScript:', 'addAnimation:', 'method_setImplementation', 'setHidden:', 'removeAllAnimations'):
    assert avoid not in impl, avoid
code = '''
#include <assert.h>
#include <math.h>
#define MIN fmin
typedef double CGFloat;
'''
code += re.search(r'static CGFloat stickerBand340\(.*?\n}',impl,re.S)[0]
code += '''
int main(void) {
    assert(stickerBand340(.333333,0,660.66666)==0);
    assert(stickerBand340(50.333333,0,660.66666)==30);
    assert(stickerBand340(-67,67,661)==0);
    assert(stickerBand340(1,NAN,661)==0 && stickerBand340(INFINITY,0,661)==0);
    assert(stickerBand340(18,0,63)==0 && stickerBand340(18,0,NAN)==0);
    for(int h=64;h<=1024;h+=8) {
        double prev=0;
        for(int i=-100;i<=1600;i++) {
            double y=i/16.0, b=stickerBand340(y,0,h);
            assert(isfinite(b)&&b>=prev&&b<=30&&b<=h*.15+1e-8);
            assert(b-prev<.09);
            assert(b==stickerBand340(y-67,67,h));
            prev=b;
        }
        for(int i=1600;i>=-100;i--) {
            double b=stickerBand340(i/16.0,0,h);
            assert(b<=prev && prev-b<.09);
            prev=b;
        }
        assert(prev==0);
    }
'''
for arg in sys.argv[1:]:
    log=Path(arg).read_text()
    assert 'chatClass=NewEmoticonSearchViewController' in log
    offset=float(re.search(r'sticker339 field=1 muted=1 strip=1 pinned=1 inset=67.0 offset=([0-9.]+)',log)[1])
    tree=log.split('TOP TREE',1)[1].split('BOTTOM TREE',1)[0]
    def nodes(name):
        return re.findall(r'^(\d+) parent=(\d+) depth=\d+ '+re.escape(name)+
                          r' rect=\{\{(.*?)\}, \{(.*?)\}\} bounds=\{\{(.*?)\}, (.*)$',tree,re.M)
    web,=nodes('WKWebSearchView')
    scroll,=[r for r in nodes('WKScrollView') if r[1]==web[0]]
    assert 'mask=-' in web[-1] and web[4]=='0, 0'
    y=float(scroll[4].split(',')[1])
    height=float(web[3].split(',')[1])
    assert abs(y-offset)<.05
    plate,=[r for r in nodes('UIView') if r[1]==web[1] and 'corner=4.0 ' in r[-1]]
    siblings=[r[-1] for r in nodes('WCGlassEffectView') if r[1:4]==plate[1:4]]
    assert len(siblings)==2 and all('mask=-' in r for r in siblings)
    assert any('layerOpacity=0.00' in r and 'tagOwned=0' in r for r in siblings)
    assert any('clips=0 corner=0.0' in r and 'tagOwned=1' in r for r in siblings)
    assert 'sticker645 body=562.7 footer=1 gap=12.0' in log
    code+=f'assert(stickerBand340({y},0,{height})=={0 if y<.5 else 30});\n'
    print('339 capture: field height',float(plate[3].split(',')[1]),'offset',y,'viewport',height)
code+='}\n'
with tempfile.TemporaryDirectory() as tmp:
    exe=str(Path(tmp)/'sticker340')
    subprocess.run([os.environ.get('CC','cc'),'-std=c11','-Wall','-Werror','-x','c','-','-lm','-o',exe],
                   input=code,text=True,check=True)
    subprocess.run([exe],check=True)
print('PASS 340 sticker clipping, mask ownership, offset/inset, retreat, keyboard sizes and captures',len(sys.argv)-1)
