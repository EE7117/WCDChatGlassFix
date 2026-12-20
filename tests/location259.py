"""Keep UIKit placement and the verified accessory. Optional args: 258 parent and child traces."""
from pathlib import Path
from tempfile import TemporaryDirectory
import re, subprocess, sys

root=Path(__file__).resolve().parents[1]
loc=(root/'WCDPlusLocation259.inc').read_text()
screen=(root/'WCDPlusScreen253.inc').read_text()
native=(root/'WCDPlusNative252.inc').read_text()
assert 'WCDGlass117 0.5.276 diagnostic' in (root/'Tweak.m').read_text()
assert 'location259 arrows=' in (root/'WCDAttachment249.inc').read_text()
assert 'screen.locationName=name;' in native
assert '[UIMenu menuWithTitle:name image:icon identifier:nil options:0 children:@[send,share]]' in native
assert 'if(!disabled&&plusLocationName252(name)&&plusMayShare252(self.binding.tool))' in native
assert 'if(!location&&![self.levels containsObject:titles])return;' in screen
assert screen.index('if(!location&&') < screen.index('plusDisclosure259(content,target);')
assert 'BOOL target=[titles[i] isEqualToString:self.locationName]' in screen
assert 'self.locationHeader=plusHeader259(list,self.locationName)' in screen
assert 'self.handoff.header==self.locationHeader&&self.handoff.front==self.locationFront' in screen
assert 'base?[plusScreens253 objectForKey:base]:nil' in screen
assert 'if(!base){' in screen and '[effect finish];' in screen and 'plusDisclosure259(content,NO)' in screen
assert native.count('plusEndLocation259(self);')==2 and '[prior.handoff finish];' in screen
assert 'if(screen.binding==binding)[screen.handoff finish];' in screen
assert 'removeAnimationForKey:plusArrow259' in loc and 'forKey:plusArrow259' in loc
assert 'removeAnimationForKey:plusTitle261' in loc and 'forKey:plusTitle261' in loc
for token in ['removeAllAnimations','updateVisibleMenuWithBlock:', 'menuAttachmentPoint', 'addSubview:',
              'sendAction:', 'hitTest:', 'UITouch', 'setFrame:', 'setBounds:', 'layoutSubviews',
              'layoutIfNeeded', 'setNeedsLayout','CATransition', 'install(', 'dispatch_after','CADisplayLink']:
    assert token not in loc,token
assert not re.search(r'\.(frame|center|bounds|transform|alpha|opacity|position|anchorPoint)\s*=(?!=)',loc)
assert re.findall(r'([a-zA-Z0-9_.]+)\.hidden\s*=\s*(YES|NO)',loc)==[('view','YES'),('view','NO')]
assert 'if(arrow){arrow=nil;break;}' in loc
assert 'if(!origin||(!adopting&&front.layer.opacity<.99))return nil;' in loc
assert 'page.superview!=front.superview.superview' in loc
assert 'UIAccessibilityIsReduceMotionEnabled()' in loc and 'UIAccessibilityIsVoiceOverRunning()' in loc
assert 'out.removedOnCompletion=NO' in loc and 'out.fillMode=kCAFillModeBoth' in loc
assert '[front.layer addAnimation:' not in loc and 'layer:front.layer' not in loc
assert '[effect play:out layer:page.layer key:plusOut259 at:now]' in loc
assert all('[layer removeAnimationForKey:'+key+']' in loc for key in ('plusOut259','plusExit274'))
print('PASS native placement, unchanged inputs, scoped accessory, cleanup, no layout hook')

def func(name):
    a=loc.index('static '+name+'(')
    return loc[a:loc.index('\n}',a)+2]+'\n'
c=r'''
#include <math.h>
#include <assert.h>
#include <stdio.h>
#include <stdbool.h>
typedef double CGFloat;
typedef bool BOOL;
#define MAX(x,y) ((x)>(y)?(x):(y))
#define MIN(x,y) ((x)<(y)?(x):(y))
'''
c+=func('BOOL plusChevron259')
c+='int main(void){\n'
if len(sys.argv)>1:
    assert len(sys.argv)==3
    def parse(name):
        raw=Path(name).read_text()
        assert 'WCDGlass117 0.5.258 diagnostic' in raw
        assert 'attachment258 matched=9' in raw and 'failed=0 explicitGrid=0' in raw
        pattern=(r'(?m)^(\d+) parent=(\d+) depth=\d+ (\w+) rect=\{\{([\d.]+), ([\d.]+)\}, '
                 r'\{([\d.]+), ([\d.]+)\}\} bounds=\{\{[^}]*\}, \{([\d.]+), ([\d.]+)\}\}')
        return {int(i):(int(p),kind,*map(float,nums)) for i,p,kind,*nums in re.findall(pattern,raw)}
    one,two=map(parse,sys.argv[1:])
    assert one[199][1]==two[199][1]==two[242][1]=='_UIContextMenuListView'
    assert one[199][6:]==two[199][6:]==(250,272)
    assert two[242][0]==two[199][0] and two[242][6:]==(250,166)
    assert abs(two[242][2]-one[199][2])<.01 and abs(two[242][3]-655.86)<.01
    assert two[256][1]=='_UIContextMenuSubmenuTitleView' and two[256][0]==245
    assert two[259][0]==256 and two[259][1]=='_UIContextMenuCellContentView'
    assert two[246][5]==42 and two[251][5]==42
    for nodes,idx,arrow in [(one,205,206),(two,206,207),(two,259,261),(two,247,None),(two,252,None)]:
        _,kind,x,y,w,h,bw,bh=nodes[idx]
        assert kind=='_UIContextMenuCellContentView'
        for image,(parent,kind,ix,iy,iw,ih,ibw,ibh) in nodes.items():
            if kind!='UIImageView' or parent!=idx:continue
            cx=(ix+iw/2-x)*bw/w
            cy=(iy+ih/2-y)*bh/h
            c+=f'assert(plusChevron259({bw},{bh},{cx},{cy},{ibw},{ibh})=={int(arrow==image)});\n'
        if arrow is not None:assert nodes[arrow][:2]==(idx,'UIImageView')
    print('PASS 258 traces, primary 250x272 and secondary 250x166, original secondary top 655.86pt')
c+=r'''
    assert(plusChevron259(250,42,219,21,9.333,12.666));
    assert(!plusChevron259(250,42,91,21,32,30));
    assert(!plusChevron259(250,42,219,21,28,28));
    assert(!plusChevron259(250,42,219,5,9,12));
    assert(!plusChevron259(250,42,NAN,21,9,12));
    puts("PASS accessory geometry, icon exclusion, invalid sizes and positions.");
}
'''
with TemporaryDirectory() as d:
    binary=Path(d)/'location259'
    subprocess.run(['cc','-std=c11','-Wall','-Werror','-O2','-x','c','-','-lm','-o',binary],input=c,text=True,check=True)
    subprocess.run([str(binary)],check=True)
