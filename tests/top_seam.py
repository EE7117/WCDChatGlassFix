"""Flag narrow, full-width navigation seams in WCD diagnostic trees.

Run with optional trace paths. Report geometry only, never message contents.
A candidate needs visual review before changing any new page's scrolling.
"""
from pathlib import Path
import re
import sys

RECT = r'\{\{([-.\d]+), ([-.\d]+)\}, \{([-.\d]+), ([-.\d]+)\}\}'
NAV = re.compile(' nav=' + RECT)
ROW = re.compile(r'^(\d+) parent=(\d+) depth=\d+ (\S+) rect=' + RECT +
                 r' .*?hidden=(\d+) alpha=([.\d]+) layerOpacity=([.\d]+) bg=([.\d]+)')


def candidates(trace):
    """Find visible full-width edge decorations and plain strips at the bar."""
    found = set()
    nav = None
    visible = {}
    for line in trace.splitlines():
        if line.startswith('WINDOW '):
            match = NAV.search(line)
            nav = tuple(map(float, match.groups())) if match else None
        elif line in ('TOP TREE', 'BOTTOM TREE'):
            visible = {0: True}
        elif nav:
            match = ROW.match(line)
            if not match:
                continue
            index, parent, name, *values = match.groups()
            x, y, width, height, hidden, alpha, opacity, bg = map(float, values)
            shown = visible.get(int(parent), True) and not hidden and min(alpha, opacity) > .01
            visible[int(index)] = shown
            left, top, span, bar_height = nav
            delta = top + bar_height - y
            if (not shown or span < 1 or abs(x-left) > 1 or abs(width-span) > 1
                    or not -1 <= delta <= 24 or not 0 < height <= 96):
                continue
            if 'ScrollEdgeEffectView' in name:
                found.add(('scroll edge', y, delta))
            elif name == 'UIView' and height <= 24 and bg > .01:
                found.add(('plain strip', y, delta))
    return sorted(found)


def test():
    header = "WINDOW 1 Test nav={{0, 62}, {440, 54}} key=1\nTOP TREE\n"
    edge = ("1 parent=0 depth=0 UIKit.ScrollEdgeEffectView rect={{0, 108}, {440, 48}} "
            "bounds={{0, 0}, {440, 48}} hidden=0 alpha=1.00 layerOpacity=1.00 bg=0.00")
    assert candidates(header+edge) == [('scroll edge', 108, 8)]
    for change in [('hidden=0','hidden=1'), ('layerOpacity=1.00','layerOpacity=0.00'),
                   (', 108}',', 804}'), ('440, 48', '180, 48'), ('ScrollEdgeEffectView','Title')]:
        assert not candidates(header+edge.replace(*change))
    strip = edge.replace('UIKit.ScrollEdgeEffectView', 'UIView').replace('440, 48','440, 8').replace('bg=0','bg=1')
    assert candidates(header+strip) == [('plain strip', 108, 8)]
    hidden = strip.replace('hidden=0','hidden=1')
    assert not candidates(header + hidden + '\n' + edge.replace('1 parent=0', '2 parent=1'))
    print('PASS navigation seam detection and hidden, inset and off-edge exclusions.')


if __name__ == '__main__':
    test()
    for index, source in enumerate(sys.argv[1:], start=1):
        hits = candidates(Path(source).read_text())
        print(f'Trace {index} has {len(hits)} candidate(s).')
        for name, y, delta in hits:
            print(f'  Review {name} at y={y:g} pt, overlap={delta:g} pt.')
