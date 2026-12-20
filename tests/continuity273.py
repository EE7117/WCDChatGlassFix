"""Test the actual animation gates, ownership boundaries and binary version check."""
from pathlib import Path
from tempfile import TemporaryDirectory
import re
import subprocess

root=Path(__file__).resolve().parents[1]
glyph=(root/'WCDProfileGlyph273.inc').read_text()
main=(root/'Tweak.m').read_text()
flow=(root/'.github/workflows/build.yml').read_text()
assert 'if(!transition&&profilePage525(page))' in main
for k in ('profilePage525(page)', 'ProfileFirstLayoutKey268) isEqual:@2', 'visualGestureActive',
          'state.transitioning', 'control.highlighted||control.tracking', 'layer!=plate.layer',
          'profileOwner268(', 'entry.host!=item.customView', 'profileNativeSlot262(',
          'if(!next||next==plate)return;', 'if(!profilePaired273(fades[0].duration',
          'layer.opacity<.99', 'anim.autoreverses','anim.repeatCount>0','depth<8'):
    assert k in glyph,k
for k in ('removeAllAnimations','dispatch_', 'addSubview:', 'setNeedsLayout','setSharesBackground:',
          'emptyBackgroundSet513','layoutIfNeeded','CADisplayLink','plate.layer removeAnimation'):
    assert k not in glyph,k
assert glyph.index('if(!profilePaired273(fades[0]')<glyph.index('[fades[i].layer removeAnimationForKey:')
def function(name):
    start=glyph.index('static BOOL '+name+'(')
    return glyph[start:glyph.index('\n}',start)+2]
c='#include <math.h>\n#include <assert.h>\n#define BOOL int\n#define NO 0\n'
c+=function('profileRange273')+'\n'+function('profilePaired273')+r'''
int main(void){
    for(int k=0;k<2;k++){
        assert(profileRange273(0,1,.23,0,0));
        assert(profileRange273(-1,0,.23,0,1));
        assert(profileRange273(10,0,.23,1,k));
        assert(!profileRange273(.4,1,.23,0,k));
        assert(!profileRange273(1,0,.23,0,k));
        assert(!profileRange273(0,1,.7,0,k));
        assert(!profileRange273(0,1,NAN,0,k));
        assert(!profileRange273(0,10,.23,1,k));
        assert(!profileRange273(NAN,0,.23,1,k));
    }
    assert(profilePaired273(.2,.2,1,1.008));
    assert(!profilePaired273(.2,.3,1,1.008));
    assert(!profilePaired273(.2,.2,1,1.125));
}
'''
with TemporaryDirectory() as td:
    exe=Path(td)/'motion'
    subprocess.run(['cc','-std=c11','-Wall','-Werror','-x','c','-','-lm','-o',exe],input=c,text=True,check=True)
    subprocess.run([exe],check=True)
    version=re.findall(r'WCDGlass117 (\d+\.\d+\.\d+) diagnostic',main)
    assert version==['0.5.283'] and set(re.findall(r'0\.5\.\d+',flow))==set(version)
    assert 'github.run_id' in flow and 'github.run_attempt' in flow
    gate=flow[flow.index('          grep -F'):flow.index('          rm dist/strings.txt')]
    dest=Path(td)/'dist/strings.txt'
    dest.parent.mkdir()
    for versions,ok in [(['283'],True),(['282'],False),([],False),(['283','282'],False),(['2830'],False)]:
        dest.write_text('profileGlyph269\nprofileGlyph273\nprofileGlyph274\nlocation274 direct=\nprofileGlyph275 armed=\nlocation275 taps=\nprofileGlyph276 queued=\nlocation277 shared=\nlocation278 roots=\nnav279 homeEarly=\nprofileGlyph279 paired=\nhome280 primed=\nprofileGlyph280 early=\nhome283 staged=\nprofile283 boundary=\nhome282 trips=\nhome281 armed=\nprofileGlyph281 live=\nprofileSplit268 current=\nprofileNative262 left=\n'+''.join('WCDGlass117 0.5.'+v+' diagnostic\n' for v in versions))
        run=subprocess.run(['bash','-euo','pipefail','-c',gate],cwd=td,capture_output=True)
        assert (run.returncode==0)==ok,versions
        if ok:
            valid=dest.read_text()
            forbidden=('WCD.location275.firstFrame','provisional275','direct276','glyphLink275','UIUpdateLink','setRequiresContinuousUpdates:','beforeCATransactionCommit')
            invalid=[valid.replace('profile283','old'),valid.replace('home283','old'),valid.replace('home282','old'),valid.replace('home281','old'),valid.replace('profileGlyph281','old'),valid.replace('profileSplit268','old'),valid.replace('profileNative262','old'),valid.replace('home280','old'),valid.replace('profileGlyph280','old'),valid.replace('nav279','old'),valid.replace('profileGlyph279','old'),valid.replace('profileGlyph276','old'),valid.replace('location277','old'),valid.replace('location278','old')]
            for corrupt in invalid+[valid+k+'\n' for k in forbidden]:
                dest.write_text(corrupt)
                assert subprocess.run(['bash','-euo','pipefail','-c',gate],cwd=td,capture_output=True).returncode
print('PASS profile paired foreground policy, press/transition guards and workflow rejection fixtures')
