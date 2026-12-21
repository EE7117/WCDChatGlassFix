"""Regression for the failed save result and bottom favourite action.
Optionally check the original diagnostic counters without copying logs.
"""
from pathlib import Path
import re, sys
root=Path(__file__).resolve().parents[1]
read=lambda name:(root/name).read_text()
center=read('WCDToast318.inc')
bar=read('WCDSnack319.inc')
for marker in ('@"已保存到系统相册"','@"已收藏"','toastActive319','@selector(isAnimating)',
               'toastProperty319(v,@"attributedString")','toastSingle319(custom','toastFrameIMP319',
               'toastState318(host)!=current','s.queued319=YES','CGRectIntersection(room,v.bounds)',
               'toastRetry319++','toastRecovered319++','snackInstall319();','snackRefresh319(window);'):
    assert marker in center,marker
for marker in ('NSClassFromString(@"MMSnackBarView")','wcgReturnsObject(title)','toastActive319',
               'toastPart318(v,@"actionView")','toastPart318(v,@"titleLabel")','@"actionLabel"',
               'WCDToast318','wcgSearchStyleSurface573','snackRestore319','toastWeather318(pill,YES)',
               'toastWeather318(s.pill,NO)','[v insertSubview:pill atIndex:0]','if(s.busy)return',
               'snackRevert319','toast319 frame=','snack319 hooks=','NSMapTable weakToStrongObjectsMapTable'):
    assert marker in bar,marker
for forbidden in ('addTarget:', 'sendActionsForControlEvents:', 'addGestureRecognizer:', 'onOperation',
                  'actionHandlerBlock', 'hitTest:', 'UIWindow alloc','layer.mask=', 'NSLog(', 'NSTimer',
                  'dispatch_after', 'UIPasteboard', 'install(UIView.class', 'op.frame=', 'op.hidden='):
    assert forbidden not in bar,forbidden
assert 'testSnack319' in read('tests/TitleSimulator/run.py')
assert '[tag tap]' in read('tests/TitleSimulator/TitleUI.m')
for path in sys.argv[1:]:
    src=Path(path).read_text()
    assert src.startswith('WCDGlass117 0.5.318 diagnostic')
    line=next(l for l in src.splitlines() if l.startswith('toast318 '))
    data=dict(re.findall(r'(\w+)=(\d+)',line))
    assert all(data[k]==n for k,n in dict(hooks='5',enabled='1',mount='0',skip='8',errors='0').items())
    assert not re.search(r'depth=\d+ (?:MMToastView|MMSnackBarView) rect=',src)
print('PASS scoped toast readiness, bar action ownership and',len(sys.argv)-1,'device counters')
