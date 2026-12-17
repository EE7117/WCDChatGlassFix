"""Verify panel routing, event ordering, independent scopes and remapped selection."""
import subprocess
from pathlib import Path
import tempfile
root=Path(__file__).resolve().parents[1]
src=(root/'Tweak.m').read_text()
menu=(root/'WCDAttachment249.inc').read_text()
ui=(root/'WCDPlusLayout250.inc').read_text()
menu+=(root/'WCDPlusNative252.inc').read_text()
assert 'attachment252 layout=' in menu
assert 'plusAfterRelease250(' not in src+menu and 'plusRelease250(' not in src+menu
a=src.index('plusTouch252(window,touch);')
b=src.index('if(observe184&&',a)
assert src[a:b].count('prior)(window,sel,event);')==1
assert 'touch.phase==UITouchPhaseBegan' in src[a-80:a]
for item in ['touch.window!=base','InputToolViewBar','MMInputToolView','isDescendantOfView:bar',
             'plusPanel252(tool)!=panel','self.base==tool.window','old.button==button',
             'slot.unsignedIntegerValue','liveCommand249:index','plusRows250(titles)',
             'plusAllowed249(self.chat,tool)','elementWithUncachedProvider:']:
    assert item in menu,item
for token in ('dispatch_async(', 'dispatch_after(', 'hideToolView:', 'plusSchedule250(', 'plusRun250('):
    assert token not in menu
assert 'groupEnd176(G_actions)-G_actions-1)return -250' in src
for item in ['plusGroup250','plusPrivate250','from.section!=to.section','plusLayoutKey250(s)',
             'group!=direct','hidden.count+1<order.count','forKey:prefKey176','[known containsObject:key]']:
    assert item in ui,item
for token in ['getContact','m_nsUsrName','currentSessionId','WXChat','wkkAttach','onRedEnvelopesClicked:','onTransferButtonClicked:']:
    assert token not in menu+ui
def body(name):
    start=ui.index('static NSUInteger '+name+'(')
    return ui[start:ui.index('\n}',start)+2]
test="""
#include <assert.h>
#include <stdint.h>
typedef unsigned long NSUInteger;
typedef long NSInteger;
""" + body('plusMap250') + """
int main(void) {
    NSInteger rank[32];NSUInteger out[32];
    for(int i=0;i<32;i++)rank[i]=i%5;
    assert(!plusMap250(33,rank,0,out));
    for(uint32_t mask=0;mask<65536;mask++){
        NSUInteger n=plusMap250(16,rank,mask,out);
        uint32_t seen=mask;
        for(NSUInteger i=0;i<n;i++){
            assert(out[i]<16 && !(seen&(1u<<out[i])));
            if(i)assert(rank[out[i-1]]<rank[out[i]] ||
                (rank[out[i-1]]==rank[out[i]] && out[i-1]<out[i]));
            seen|=1u<<out[i];
        }
        assert(seen==65535);
    }
    for(int i=0;i<32;i++)rank[i]=32;
    assert(plusMap250(32,rank,0,out)==32);
    for(int i=0;i<32;i++)assert(out[i]==(NSUInteger)i);
    assert(plusMap250(32,rank,UINT32_MAX,out)==0);
}
"""
with tempfile.TemporaryDirectory() as d:
    exe=Path(d)/'order'
    subprocess.run(['cc','-std=c11','-O2','-Wall','-Werror','-x','c','-','-o',exe],input=test,text=True,check=True)
    subprocess.run([str(exe)],check=True)
print('PASS native menu before event dispatch, order and identity for all 65536 visibility masks')
