"""Check the production host handoff, single clock and shared cap palette.
Optional diagnostics provide only technical tree structure, never app content.
"""
from pathlib import Path
import re
import sys

repo = Path(__file__).resolve().parents[1]
read = lambda file: (repo/file).read_text()
manager = read('WCDSnow291.inc')
scope = read('WCDSnowScope313.inc')
layout = read('WCDSnowLayout.inc')
render = read('WCDSnowRenderer.inc')
device = read('WCDDevice194.inc')
assert 'if(v->_baseWindow==base)' in manager and 'wsFront313(base,root,nav)' in manager
assert 'if(!v.window)' in manager and '[v follow316:front moving:NO]' in manager
assert manager.index('if(![view follow316:front') < manager.index('[view render:now')
assert manager.count('displayLinkWithTarget:')==manager.count('startDeviceMotionUpdates]')==1
assert 'snow316 attached=' in manager
assert 'wsDeviceRim316(glass,radius);' in device
assert 'wsOwns313(tile,page,root)' in layout and 'wsInclude292(items,tile,root,' in layout
assert 'wsDeviceRims316=[NSMapTable weakToStrongObjectsMapTable]' in layout
assert 'wsCovers313(outer,window)' in scope and 'UIView *fallback=base.window==window?base:nil;' in scope
assert '[page isKindOfClass:UIAlertController.class]' in scope and 'UIModalPresentationPopover' in scope
follow=render[render.index('- (BOOL)follow316:',render.index('@implementation WCDSnowOverlay291')):render.index('- (void)prepareAtlas')]
for key in ['if(attached&&moving)return YES','_hostPage316==front','[self transition:nil page:front]',
            '[host addSubview:self]','if(self.superview!=host)','_moving316=NO']:
    assert key in follow,key
for key in ['wsInit(', 'wsClear293(', 'wsAdvance(', 'layoutIfNeeded', 'subviews', '_resetFlights', 'removeAllAnimations']:
    assert key not in follow,key
for key in ['[window addSubview:', '[base addSubview:', 'makeKeyAndVisible', 'UIWindow alloc','dispatch_after','UIViewControllerWrapperView','UITransitionView']:
    assert key not in scope+manager+render+layout,key
assert '[self tint:cap]' in render and '[self tint:_snow[k]]' in render
assert 'testSnow316' in read('tests/TitleSimulator/TitleUI.m')
for arg in sys.argv[1:]:
    text=Path(arg).read_text()
    if 'chatClass=MultiDeviceManageViewController' in text:
        parents={}; counts=set()
        for number,parent,name in re.findall(r'^(\d+) parent=(\d+) depth=\d+ (\S+) rect=',text,re.M):
            parents[number]=(parent,name)
            if name=='MultiDeviceCardManageContentView':
                chain=[]
                while number in parents:
                    number,node=parents[number]
                    chain.append((number,node))
                assert chain[1][1]=='MultiDeviceCardView' and chain[2][1]=='WCSheetView'
                assert chain[-2][1]=='UITransitionView'
                counts.add(chain[-3][0])
        first=re.search(r'^(\d+) parent=1 depth=1 UITransitionView ',text,re.M)
        assert counts and first and first[1] not in counts
        print('device sheet in sibling stack')
    else:
        assert 'chatClass=BaseMsgContentViewController' in text
        assert 'WCDSnowOverlay291 rect=' in text and 'snow291 enabled=1 scenes=1' in text
        print('chat canvas present')
print('PASS snow316 single canvas, host changes, scoped device rims and shared cap tint')
