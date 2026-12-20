"""Check native group chat title geometry against an optional 278 room trace."""
from pathlib import Path
from tempfile import TemporaryDirectory
import re, subprocess, sys

root=Path(__file__).resolve().parents[1]
def read(name):return (root/name).read_text()
main=read('Tweak.m')
assert 'WCDGlass117 0.5.288 diagnostic' in main
assert 'room279 mounted=' in main and 'room279 mounted=' in read('.github/workflows/build.yml')

def function(text,start):
    i=text.index(start)
    return text[i:text.index('\n}',i)+2]+'\n'

assert 'roomInfo279(page)' in function(main,'static BOOL managedTitle195(')
title=function(main,'static void settingsTitleSync529(')
for check in ('room?roomTitle279','direct||suffix||room','settings||device||record||room',
              'settingsTitleWidth596','belowSubview:foreground','visualHoldForBar(bar)'):
    assert check in title,check
assert 'kind==WCGGroupRoomSettings545&&root.window&&!visualBarLayout518' in main
assert 'if(one)return nil;' in function(main,'static UIView *roomTitle279(')
assert 'roomInfo279(page)&&roomTitle279(page,bar)==view' in main
for check in ('removeAllAnimations','dispatch_', 'setNeedsLayout','addSubview:', 'layoutIfNeeded',
              'UIUpdateLink','CADisplayLink','snapshotView','setSharesBackground:', 'emptyBackgroundSet513('):
    assert check not in title,check

# Exercise the 1pt title host with a 105pt label.
c=r'''
#include <assert.h>
#include <math.h>
typedef int BOOL;
typedef double CGFloat;
typedef struct {struct {double x,y;} origin;struct {double width,height;} size;} CGRect;
#define CGRectGetMidX(t) ((t).origin.x+(t).size.width*.5)
#define CGRectGetMidY(t) ((t).origin.y+(t).size.height*.5)
#define CGRectMake(x,y,w,h) ((CGRect){{x,y},{w,h}})
#define CGRectNull CGRectMake(NAN,NAN,0,0)
#define MIN fmin
#define MAX fmax
#define NO 0
'''
c+=function(main,'static CGRect titleCapsuleFrame195(')
c+=r'''
int main(void){
    CGRect label=CGRectMake(-52,0,105,36);
    CGRect frame=titleCapsuleFrame195(label,105,288,1);
    assert(CGRectGetMidX(frame)==.5 && frame.size.width==133 && frame.size.height==36);
    assert(isnan(titleCapsuleFrame195(label,105,100,1).origin.x));
    assert(titleCapsuleFrame195(label,105,120,1).size.width==120);
}
'''
with TemporaryDirectory() as td:
    exe=Path(td)/'room'
    subprocess.run(['cc','-std=c11','-Wall','-Werror','-x','c','-','-lm','-o',exe],input=c,text=True,check=True)
    subprocess.run([exe],check=True)

if len(sys.argv)>1:
    # Accept the room trace alone or as the first input in the original fixture set.
    assert len(sys.argv) in (2,6)
    room=Path(sys.argv[1]).read_text()
    assert room.startswith('WCDGlass117 0.5.278 diagnostic')
    assert re.search(r'groupRoomPage547=ChatRoomInfoViewController .* title=0 ',room)
    assert re.search(r'MMTitleView rect=.*bounds=\{\{0, 0\}, \{1, 36\}\}.*clips=0.*\n.*MMUILabel rect=.*\{105, 36\}',room)
    print('PASS 278 group chat title trace')
print('PASS hosted group title geometry')
