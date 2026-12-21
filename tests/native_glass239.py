"""Run ownership transitions and guard the native-only interaction path."""
from pathlib import Path
import subprocess
import tempfile
root = Path(__file__).resolve().parents[1]
src = (root / "Tweak.m").read_text()
native = (root / "WCDNativeGlass239.inc").read_text()
# EE7 has its own real UIControls and explicit opt-ins, checked separately.
ee7=(root / "EE7Window.inc").read_text()
assert ee7.count('setInteractive:') == ee7.count('glassButtonConfiguration') == 1
plugin = src + ''.join(p.read_text() for p in root.glob('*.inc'))
for item in ['WCDMomentsPress238.inc', 'WCDMomentsPulse238.h']:
    assert not (root / item).exists()
for token in ['WCDGlass117.moments.press238','inside238:', 'stop238', 'motion238(',
              'wcgUIKitBuild238(', 'setInteractive:', 'WCDEvent238', 'WCDPress238']:
    if token in ("glassButtonConfiguration","setInteractive:"):
        assert plugin.count(token)==ee7.count(token)==1, token
    else:
        assert token not in plugin, token
for token in ['addGestureRecognizer:', 'sendActions', 'addTarget:', 'setHighlighted:',
              'UIControlEvent', 'layer.mask', 'transform', 'UIImageView', 'UIViewPropertyAnimator',
              'CAAnimation', 'animateWith', 'CADisplayLink', 'dispatch_', 'impactOccurred',
              'hitTest:', 'setCustomView:', 'setAction:', 'addSubview:', 'insertSubview:',
              'userInteractionEnabled', '.alpha=', 'performSelector', 'setHidden:', 'UIImpactFeedbackGenerator']:
    assert token not in native, token
for token in ['sharesBackground', 'setSharesBackground:', 'method_getNumberOfArguments(get)!=2',
              'method_getNumberOfArguments(set)!=3','wcgArg(set,2,"Bc")','emptyBackgroundAPI513(item)',
              'emptyBackgroundSet513(item', 'item.buttonGroup.barButtonItems.count>1',
              'NSPointerFunctionsWeakMemory','NSPointerFunctionsObjectPointerPersonality',
              'nativeApply239(state,old,0)', 'nativeApply239(state,item,0)', 'left.count==1',
              'right.count==2', 'MMBarItemCustomView', 'host.window==bar.window', 'isWithin(host,bar)']:
    assert token in native, token
sync = src.split("static void momentsNavSync587(UIViewController *page,UINavigationBar *bar){")[1].split("\n}")[0]
assert sync.index('if(!momentsBarKind628(addressBookKind558(page)))return;') < sync.index('nativeTimeline239(page,bar);')
assert sync.index('bar.topItem!=page.navigationItem') < sync.index('nativeTimeline239(page,bar);')
assert 'return kind==WCGAddressBookMoments587||kind==WCGMomentsFriend628;' in src
for removed in ('momentsSlot622(', 'momentsFront625(', 'WCGMomentsGlyph625', 'WCGMomentsNavBackdrop588',
                'momentsNavGlass588(', 'press625:', 'reset625:', 'MomentsNav588Key'):
    assert removed not in plugin, removed
# Title diagnostics and the isolated selection bar may observe exit. No global listener.
observer = '[button addTarget:events action:@selector(exit:) forControlEvents:UIControlEventTouchDragExit];'
assert observer in (root/'WCDTitleButton305.inc').read_text()
multi=(root/'WCDMultiSelect307.inc').read_text()
assert multi.count('UIControlEventTouchDragExit') == 1
assert 'removeTarget:self action:@selector(end307:) forControlEvents:multiEndEvents307' in multi
assert plugin.count('UIControlEventTouchDragExit') == 2
for required in ('addressBookKind558(page)==WCGMomentsFriend628', 'wcdPair241(album,', 'isEqualToString:@"MMBarButton"',
                 'globalBacking544(host,state.bar,tracePlate(host,state.bar))', 'proof.native||proof.foreign||proof.legacy||proof.other||proof.exhausted',
                 'host.window!=bar.window', 'right.firstObject.customView!=right.lastObject.customView'):
    assert required in native, required
assert 'native.page!=page' in sync and 'nativeClear239(native)' in sync
assert 'if(!bar.window)nativeClear239(' in src
assert 'if(momentsBarKind628(kind))momentsNavClear587(page);' in src
assert 'nativeClear239(objc_getAssociatedObject(page,&NativeBarKey239))' in src
assert 'album?48:44' not in src
# The chat recording illustrates the interaction only. Protect the entire
# last known-good menu implementation, including layout and scene handling.
import hashlib
a=src.index('// 0.5.162 ')
b=src.index('// 0.5.152 ',a)
assert hashlib.sha256(src[a:b].encode()).hexdigest() == "6c3e2aba684b829dd784f474a1fd2609e9f565241915a1eb1a01598312d0b56a"
assert all(s not in plugin for s in ('anchorRect239', 'attachmentGlassSlot239', 'attachmentGlassAnchor239'))
print('PASS native timeline dispatch and unchanged 0.5.238 chat attachment code')
c = r'''
#include "WCDNativeGlass239.h"
#include <assert.h>
#include <stdio.h>
static unsigned apply(unsigned *held, unsigned current, unsigned want){
    WCDChanges239 diff=wcdChanges239(*held,current,want);
    assert(!(diff.show & diff.restore));
    assert(!(diff.show & ~want));
    assert(!(diff.restore & ~*held));
    *held=diff.held;
    return (current & ~diff.show) | diff.restore;
}
int main(void){
    unsigned tests=0;
    for(int album=0;album<=1;album++){
        unsigned match=0;
        for(unsigned first=0;first<=3;first++)for(unsigned second=0;second<=3;second++){
            int allowed=wcdPair241(album,first,second);
            int expected=album?(first==1&&second==1):
                ((first==1&&second==2)||(first==2&&second==1));
            assert(expected==allowed);
            match+=allowed;
        }
        assert(match==(album?1u:2u));
    }
    puts("PASS 32 timeline/album pair and unknown-control cases");
    for(unsigned start=0;start<4;start++)for(unsigned bits=0;bits<32;bits++){
        int local=bits&1,multi=bits&2,hide=bits&4,share=bits&8,right=bits&16;
        unsigned wanted=wcdRequest239(local,multi,hide,share,right);
        unsigned policy=local&&!multi&&hide ? (right&&share?3:1) : 0;
        assert(wanted==policy);
        unsigned held=0;
        unsigned cur=apply(&held,start,wanted);
        assert(cur==(start & ~policy) && held==(start & policy));
        for(unsigned i=0;i<200;i++){
            WCDChanges239 same=wcdChanges239(held,cur,wanted);
            assert(same.show==0 && same.restore==0 && same.held==held);
            tests++;
        }
        // Replace the real item, leave the window, or disable the feature.
        assert(apply(&held,cur,0)==start && held==0);
        assert(apply(&held,start,0)==start && held==0);
        for(unsigned next=0;next<4;next++){
            cur=apply(&held,start,wanted);
            cur=apply(&held,cur,next);
            assert(cur==(start & ~next));
            assert(apply(&held,cur,0)==start && held==0);
            tests++;
        }
    }
    // If WeChat changes an unowned option, cleanup must not overwrite it.
    unsigned held=0;
    unsigned cur=apply(&held,2,3);
    assert(cur==0 && held==2);
    assert(apply(&held,cur|1u,0)==3 && held==0);
    printf("PASS %u policy, repeat-layout and restore transitions\n",tests);
}
'''
with tempfile.TemporaryDirectory() as td:
    exe=Path(td)/'ownership'
    subprocess.run(['cc','-std=c11','-Wall','-Wextra','-Werror','-O2','-I',str(root),'-x','c','-','-o',str(exe)],input=c,text=True,check=True)
    subprocess.run([str(exe)],check=True)
