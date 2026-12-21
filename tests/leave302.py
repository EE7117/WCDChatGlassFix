"""Source guards and optional private local diagnostic replay for the two UI changes."""
from pathlib import Path
import ctypes as ct
import re, subprocess, sys, tempfile
root=Path(__file__).resolve().parents[1]
main=(root/'Tweak.m').read_text()
leave=(root/'WCDLeave302.inc').read_text()
for token in ('DeleteContactConfirmActionSheet','MMPageSheetProviderView','MMPageSheetContainerViewController',
              '即将退出群聊','退出群聊','聊天记录','@"取消"','@"退出"','On176(G_actions_clear)',
              'leaveCheckbox302(rows[2])','[self.glass removeFromSuperview]','UIAccessibilityIsReduceMotionEnabled()',
              'contactCardsNewGlass531(box,32)','leaveGeometry302(', 'leaveSourceValid302('):
    assert token in leave,token
for token in ('sendActions', 'sendAction:', 'dismissViewController', 'presentViewController', 'selected=',
              'setSelected:', 'setEnabled:', 'hitTest:', 'addGestureRecognizer', 'removeAllAnimations',
              'dispatch_after','CADisplayLink','UIWindow.class,@selector','[buttons[1] addTarget:'):
    assert token not in leave,token
assert leave.count(' addTarget:')==leave.count(' removeTarget:')==2
assert 'if(sender==_cancel||sender==_shade)' in leave
assert 'groupRoomKind545(self.owner)==WCGGroupRoomSettings545' in main
for shared in ('confirmationSpring302(', 'confirmationFold302(', 'confirmationReturn302(', 'clearSheetCenteredFrame554('):
    assert shared in leave and main.count(shared)>=2
assert 'usingSpringWithDamping:.84' in main and 'UIViewAnimationCurveEaseInOut' in main
assert 'leave302 opens=' in leave and 'service302 clipped=' in main
clips=main.split('static void messageCardClips610(')[1].split('static WCGMessageSurface608 *messageNewSurface608')[0]
assert clips.index('[views addObjectsFromArray:candidate.artwork') < clips.index('if(candidate.service301)[views addObject:candidate.anchor]')
for token in ('serviceBody=candidate.service301&&view==candidate.anchor','clip.serviceTop301=!serviceBody',
              'contact||serviceBody','WCDAllCorners216','clip.recordCorners216','[clip restore]'):
    assert token in clips
assert 'self.nativeShadow' in main and 'layer.maskedCorners==applied' in main
assert 'if(!layer.masksToBounds)layer.masksToBounds=YES' in main
with tempfile.TemporaryDirectory() as d:
    exe=Path(d)/'leave'
    subprocess.run(['cc','-std=c11','-Wall','-Wextra','-Werror',str(root/'tests/leave302.c'),'-lm','-o',str(exe)],check=True)
    subprocess.run([exe],check=True)
    if len(sys.argv)==3:
        # Use only class names and rectangles; never embed the device log.
        log,service=[Path(p).read_text() for p in sys.argv[1:]]
        assert 'service301 rows=4 cards=4 aligned=4' in service
        assert 'chatClass=MMPageSheetContainerViewController' in log
        nodes={}
        for num,parent,cls,coords in re.findall(r'^(\d+) parent=(\d+) depth=\d+ (\S+) rect=(.*?) bounds=',log,re.M):
            nodes[int(num)]=(int(parent),cls,tuple(map(float,re.findall(r'-?\d+(?:\.\d+)?',coords))))
        def child(parent,cls):
            return sorted(i for i,n in nodes.items() if n[0]==parent and n[1]==cls)
        sheet=next(i for i,n in nodes.items() if n[1]=='DeleteContactConfirmActionSheet')
        board=nodes[sheet][0];outer=nodes[board][0];provider=nodes[outer][0]
        assert nodes[provider][1]=='MMPageSheetProviderView' and child(provider,'UIButton')
        stack,=child(sheet,'UIStackView')
        title,note=child(stack,'MMUILabel')
        toggle,=child(stack,'MMUIButton')
        sub,=child(toggle,'UIStackView')
        assert child(sub,'UILabel') and child(sub,'UIImageView')
        actions,=child(stack,'UIStackView')
        cancel,exitButton=child(actions,'FixTitleColorButton')
        class Box(ct.Structure):
            _fields_=[(f,ct.c_double) for f in 'xywh']
        so=Path(d)/'geometry.so'
        code='#include "WCDLeaveGeometry302.h"\nint measured(WCDLeaveRect302 *v,WCDLeaveRect302 *out){return leaveGeometry302(v[0],v[0].w,860,v[1],v[2],v[3],v[4],v[5],out);}'
        subprocess.run(['cc','-std=c11','-shared','-fPIC','-I',str(root),'-x','c','-','-lm','-o',str(so)],input=code,text=True,check=True)
        measured=ct.CDLL(str(so)).measured
        rects=(Box*6)(*[Box(*nodes[i][2]) for i in [sheet,title,note,toggle,cancel,exitButton]])
        out=Box()
        assert measured(rects,ct.byref(out))
        print('PASS measured confirmation %.2f x %.2f pt and verified previous service counters'%(out.w,out.h))
print('PASS live actions, matching springs and reversible service clipping')
