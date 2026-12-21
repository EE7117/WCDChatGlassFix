"""Check input-icon lifecycle wiring. Optional local diagnostics stay out of git."""
from pathlib import Path
import re
import sys

base = Path(__file__).resolve().parents[1]
src = (base/'Tweak.m').read_text()
repair = (base/'WCDInputIcons315.inc').read_text()
for event, needle in (
    ('UIApplicationWillResignActive','inputIconPause315(nil)'),
    ('UISceneWillDeactivate','inputIconPause315(n.object)'),
    ('UIApplicationWillEnterForeground','inputIconForeground315(nil,NO)'),
    ('UISceneWillEnterForeground','inputIconForeground315(n.object,NO)'),
    ('UIApplicationDidBecomeActive','wcgCompleteForeground568(nil)'),
    ('UISceneDidActivate','wcgCompleteForeground568(n.object)'),
):
    pos = src.index('addObserverForName:'+event+'Notification')
    assert needle in src[pos:src.index('addObserverForName:',pos+1)], event
assert src.count('inputIconForeground315(onlyScene,YES);')==1
assert src.count('inputIconResume315(self);')==1
assert 'if(all||dirt176[G_chat])inputIconSettings315();' in src
assert 'inputIconReport315(out);' in src
for token in ['weakToStrongObjectsMapTable','weakObjectsHashTable','performAsCurrentTraitCollection',
              'performWithoutAnimation','traitCollectionByModifyingTraits','[glyph setImage:pair]','wcgArg(method,2,"Bc")',
              'method_getNumberOfArguments','method_getReturnType','wcgReturnsObject(getter)',
              'wcfix_reselectGlassIcons','isDynamicImage','isWithin(candidate,bar)',
              'owner.tracking||owner.highlighted','[iconReturns315 objectForKey:page]!=token',
              'iconFlag315(glyph,NO)','On176(G_chat)','supportsGlassOS661()']:
    assert token in repair, token
for forbidden in ['setupSplitGlassContainer','addObserver','dispatch_after','CADisplayLink',
                  'method_setImplementation','class_addMethod','setTintColor','sendActions',
                  'setImage:nil','setMenu:', '.overrideUserInterfaceStyle=', 'userInteractionEnabled','setNeedsLayout','layoutIfNeeded']:
    assert forbidden not in repair, forbidden
assert repair.count('dispatch_async(')==1
assert 'testInputIcons315' in (base/'tests/TitleSimulator/run.py').read_text()

# Compare only technical ancestry, visibility and depth. Logs can contain
# multiple trees and may cut off in the middle of the toolbar.
for path in map(Path,sys.argv[1:]):
    nodes={}
    slots=glyphs=0
    for line in path.read_text().splitlines():
        m=re.match(r'^(\d+) parent=(-?\d+) depth=(\d+) (\S+) .*?hidden=(\d+) alpha=([.\d]+)',line)
        if not m: continue
        ident,parent,depth,name,hidden,alpha=m.groups()
        chain=nodes.get(parent,[]) + [(name,hidden=='0' and float(alpha)>0.01)]
        nodes[ident]=chain
        classes=[c for c,_ in chain]
        if classes[-4:]==['MMInputToolView','InputToolContainerView','InputToolViewBar','WCGlassEffectTransitionView']:
            slots+=1
        if classes[-2:]!=['MMUIButton','UIImageView'] or 'WCGlassEffectTransitionView' not in classes: continue
        part=chain[classes.index('WCGlassEffectTransitionView'):]
        if all(ok for _,ok in part):
            assert len(part)-1<=18
            glyphs+=1
    print('recorded hosts',slots,'visible button image nodes',glyphs)
print('PASS input315 scope, lifecycle, signature gates, no new hooks or timers')
