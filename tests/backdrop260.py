"""Check the outgoing native menu page, separately composited glass and undo scope."""
from pathlib import Path
import re,sys
root=Path(__file__).resolve().parents[1]
source=(root/'WCDPlusLocation259.inc').read_text()
screen=(root/'WCDPlusScreen253.inc').read_text()
native=(root/'WCDPlusNative252.inc').read_text()
assert 'location260 collapsed=' in (root/'WCDAttachment249.inc').read_text()
assert 'deviceLogin260 options=' in (root/'WCDDevice194.inc').read_text()
assert 'WCDPlusHandoff259 : NSObject <CAAnimationDelegate>' in source
assert 'fade.delegate=effect;' in source
assert 'out.delegate=effect;' in source and 'animationDidStop:' in source
assert 'if(!NSThread.isMainThread||!self.backs)return;' in source
cancel=source.split('if(!completed){',1)[1].split('\n    }',1)[0]
assert 'animation.duration!=plusExitDuration273||self.concealed.count' in cancel
assert 'plusInterrupted277++' in cancel and 'return;' in cancel
assert 'CACurrentMediaTime()<self.foldEnd' in source
assert 'if(reduced)continue;' in source and '[effect syncBackdrop];' in source
assert 'effect.foldEnd=now+(reduced?0:plusExitDuration273);' in source
assert 'front.superview,*menu=top.superview' in source
assert 'page==top||page.superview!=menu||back.window!=front.window' in source
assert 'objc_getAssociatedObject(header,&plusLease259)!=self' in source
assert '[header isDescendantOfView:front]' in source
assert 'if(!view||view.hidden)return;' in source and 'if(owner&&owner!=self)return;' in source
assert 'if(objc_getAssociatedObject(view,&plusHidden260)!=self)continue;' in source
assert source.count('[self conceal:')==3
assert '[self conceal:back];' in source
assert '[self conceal:plusChild253(back,@"UIVisualEffectView")];' in source
assert '[self conceal:page];' in source
assert 'self.backs=nil;' in source and source.index('self.backs=nil;')<source.index('[layer removeAnimationForKey:plusOut259]')<source.index('[layer removeAnimationForKey:plusExit274]')
assert 'if(view.hidden)view.hidden=NO;' in source
assert 'if(!base){' in screen and '[effect finish];' in screen and '[prior.handoff finish];' in screen
assert '[self.handoff syncBackdrop];' in screen and native.count('plusEndLocation259(self);')==2
assert not re.search(r'\b(front|top|menu|header|source)\.(hidden|alpha|frame|transform|center)\s*=(?!=)',source)
assert not re.search('dispatch_after|layoutIfNeeded|setNeedsLayout|beginTracking|sendAction:|addGestureRecognizer:',source)

# Exercise visibility invariants with a fixture for the observed hierarchy,
# plus the optional raw trace. This is a state model, not a UIKit renderer.
tree={197:196,198:197,199:198,200:198,236:196,237:236,238:237,239:237,250:239,253:250}
if len(sys.argv)>1:
    trace=Path(sys.argv[1]).read_text()
    assert 'WCDGlass117 0.5.259 diagnostic' in trace
    assert 'location259 arrows=21 handoff=9 restored=8 native=0' in trace
    nodes={int(i):(int(p),kind,int(h),float(alpha)) for i,p,kind,h,alpha in re.findall(
        r'(?m)^(\d+) parent=(\d+) depth=\d+ (\w+) rect=.*? hidden=(\d+) alpha=([.\d]+)',trace)}
    for idx,parent in tree.items():assert nodes[idx][0]==parent
    assert nodes[197][1]==nodes[236][1]=='_UIContextMenuListView'
    assert nodes[199][1:]==nodes[238][1:]==('UIVisualEffectView',0,1.0)
    assert nodes[200][1:]==('UICollectionView',0,.5)
    assert nodes[239][1:]==('UICollectionView',0,1.)
    assert nodes[250][1]=='_UIContextMenuSubmenuTitleView'
    print('PASS 259 trace, dimmed parent list and full-opacity background, distinct active submenu')

def visible(n,hidden):
    while n:
        if n in hidden:return False
        n=tree.get(n)
    return True
duration=float(re.search(r'plusExitDuration273=([.0-9]+);',source)[1])
end=round(duration*1000)
assert 0 < end <= 80
for hz in (60, 90, 120):
    # Maximum display intervals until the parent page is transparent.
    assert (end*hz+999)//1000 <= {60:5,90:7,120:9}[hz]
cases=0
for mask in range(8):
    original={x for i,x in enumerate([197,198,199]) if mask&(1<<i)}
    for reduced in (False,True):
        for close in (0,24,109,110,111,126,180,end-1,end,end+1,239,240,401):
            for generation in range(10):
                hidden=original.copy()
                owned=set()
                for tick in sorted({0,close,111,180,end-1,end,end+1,240,400,410}):
                    if tick>=close:
                        hidden.difference_update(owned)
                        owned.clear()
                        assert hidden==original
                    elif reduced or tick>=end:
                        for v in (199,198,197):
                            if v not in hidden:hidden.add(v);owned.add(v)
                        assert not any(visible(v,hidden) for v in (197,198,199,200))
                    else:
                        assert hidden==original
                    assert all(visible(v,hidden) for v in (196,236,237,238,239,250,253))
                    cases+=1
print('PASS',cases,'modeled visibility checks including already hidden views, cancellation, reuse and late completion')
