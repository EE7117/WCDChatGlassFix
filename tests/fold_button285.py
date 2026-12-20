"""Folded list only. Check the UIKit button path and run its action guard on the host."""
from pathlib import Path
import re
import subprocess
import sys
import tempfile

root = Path(__file__).resolve().parents[1]
src = (root / "Tweak.m").read_text()
fold = src[src.index("static UIButton *foldButton285("):src.index("static void foldBack(UINavigationBar")]
factory, sync = fold.split("static void foldBackWithNodes(")
action = factory.split("- (void)activate:(UIButton *)sender {")[1].split("\n}")[0]
for key in ("nativeStyle246()", "UIButtonConfigurationCornerStyleCapsule",
            "[UIButton buttonWithConfiguration:style primaryAction:nil]",
            "button.frame=frame", "button.isAccessibilityElement=YES", "button.tag=BadgeTag"):
    assert key in factory, key
for key in ("WCGFoldTap", "nativeAfterEvent246(", "sideButtonSurface246(", "highlighted=",
            "transform=", "hitTest:", "addGestureRecognizer:", "animateWithDuration:"):
    assert key not in fold, key
assert sync.count("[bar addSubview:")==1 and sync.count("addTarget:")==1
order = ("!foldController(vc)", "nativeVisible246(", "if(!f){", "foldButton285(fr)",
         "if(!button)", "[button addSubview:f.arrow]", "[button addSubview:f.badge]",
         "addTarget:f action:@selector(activate:) forControlEvents:UIControlEventTouchUpInside",
         "[bar addSubview:button]", "if(button.superview!=bar)", "sideGate(root,YES)")
assert [sync.index(s) for s in order] == sorted(sync.index(s) for s in order)
for k in ("f.steadyGlass.superview!=bar", "removeTarget:f", "restoreSources(f.sources)",
          "sideUngate(f.sharedRoot)", "badgeOriginalArtwork(", "hideExactNumber(",
          "if(button&&!button.enabled)return;", "f.nativeButton=source"):
    assert k in fold, k
assert "sideCopyImage(proxy,f.badge,source)" in src
assert action.index("sendActionsForControlEvents:UIControlEventTouchUpInside];return;") < action.index(
    "sendAction:item.action") < action.index("if(foldController(vc)&&nav.viewControllers.count>1)")
# Replace UIKit lookups with independent host flags. Every stale owner,
# inactive button, disappearing page or in-flight gesture must block dispatch.
expr = action.split("if(",1)[1].split(")return;",1)[0]
guards = ("!vc", "nav.topViewController!=vc", "bar.topItem!=self.owner",
          "self.owner!=vc.navigationItem", "sender!=self.steadyGlass", "sender.superview!=bar",
          "objc_getAssociatedObject(bar,&FoldStateKey)!=self", "nav.transitionCoordinator.isInteractive",
          "vc.transitionCoordinator.isInteractive", "objc_getAssociatedObject(vc,&FoldLeavingKey)",
          "objc_getAssociatedObject(bar,&ChatVisualHoldBarKey)")
for i,guard in enumerate(guards):
    assert guard in expr
    expr=expr.replace(guard, f"(bits & {1<<i})")
program=f"""
#include <assert.h>
int main(void){{
    for(unsigned bits=0;bits<{1<<len(guards)};bits++){{
        int blocked=!!({expr});
        assert(blocked==(bits!=0));
    }}
}}
"""
with tempfile.TemporaryDirectory() as tmp:
    binary=Path(tmp)/"guard"
    subprocess.run(["cc","-std=c11","-Wall","-Werror","-x","c","-","-o",str(binary)],
                   input=program,text=True,check=True)
    subprocess.run([str(binary)],check=True)
for path in sys.argv[1:]:
    trace = Path(path).read_text()
    assert "chatClass=ChatBoxSessionListViewController" in trace
    assert "left item=MMBarButtonItem host=MMBarItemCustomView control=MMBarButton" in trace
    for kind in ("WCGFoldTap","WCDNativeSurface246","UIButton"):
        assert re.search(r"\b"+kind+r" rect=\{\{20, 62\}, \{48, 44\}\}",trace)
print("PASS folded list UIKit button, one return target, badge cache, cleanup, 2048 activation cases")
