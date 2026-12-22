"""Verify the settings-only presentation, route map and Core Text fit math."""
from pathlib import Path
import re
import subprocess
import tempfile

root = Path(__file__).resolve().parents[1]
main = (root / 'Tweak.m').read_text()
fonts = (root / 'WCDFonts.inc').read_text()
views = (root / 'WCDPreferences.inc').read_text()
settings = main.split('@implementation WCDGlassSettings176\n', 1)[1].split('@end', 1)[0]
groups = re.findall(r'G_\w+', main.split('NS_ENUM(NSUInteger,WCGOption176){', 1)[1].split('};', 1)[0])
bounds = [int(n) for n in re.search(r'groups176\[\]=\{([\d,]+)\}', main).group(1).split(',')]
order = main.split('sections=@[', 1)[1].split('];', 1)[0]
sections = [re.findall(r'@\(([^()]+)\)', row) for row in re.findall(r'@\[(.*?)\]', order)]
assert len(sections) == 5
assert 'FeedHeaderRow205' not in main
assert '@"微信页面",@"字体与管理"' in main
assert sections[0] == ['G_master', 'G_global_top', 'EE7SwitchRow179']
assert sections[-1] == ['FontRow180', '-1', '-2']
assert sorted(sum(sections[1:-1], [])) == sorted([groups[i] for i in bounds[:-1]] + ['SnowRow291'])
assert bounds[-1] == 103 and sum(e-s-1 for s,e in zip(bounds,bounds[1:])) == 92
assert 'return sections181()[path.section][path.row].integerValue;' in settings
assert 'if(self.matches)return self.matches[path.row].integerValue;' in settings
assert 'if(!path.section)return self.groupIndex;' in settings
assert 'if(self.groupIndex==G_bubble&&s==1)return clearBubble322?1:6;' in settings
assert 'if(self.groupIndex==G_bubble&&path.section==1)return path.row?-10-(path.row-1):ClearBubbleRow322;' in settings
assert 'static const NSInteger ClearBubbleRow322=-6;' in main
assert 'if(i==ClearBubbleRow322)' in settings and 'toggle.on=clearBubble322;' in settings
assert 'i<=-10&&i>=-13' in settings and 'i==-2||i==-14' in settings
assert 'return self.groupIndex+1+path.row;' in settings
assert '常用开关' in settings and settings.index('微信页面') < settings.index('字体与管理')
for controller in [settings, fonts]:
    assert 'stylePreferences181(self.tableView)' in controller
    assert '[cell bind:' in controller and 'WCDPreferenceCell181' in controller
    assert 'cell.accessoryView=' not in controller
assert 'UITableViewCellSeparatorStyleNone' in views
assert views.count('wcgSearchStyleSurface573(') == 2
assert '_attempted!=allowed' in views and 'UIAccessibilityIsReduceTransparencyEnabled' in views
assert '[_trailing removeFromSuperview]' in views
assert 'addGestureRecognizer' not in views and 'method_setImplementation' not in views
assert 'refreshEntry181();' in fonts and 'refreshEntry181();' in settings
assert 'control.glassItem242=entry.button;' in main
assert '_capsule.hidden=!active||native;' in views
assert 'nativeManager242(self.glassItem242,active)' in views
assert 'WCDGlass117-owned-entry' in main
for token in ('_capsule.frame=frame;', '_ink.frame=frame;', 'kCTLineBoundsUseGlyphPathBounds',
              'CTLineGetTypographicBounds', 'CGRectGetMidX(box),CGRectGetMidY(box)',
              '-CGRectGetMidX(ink),-CGRectGetMidY(ink)', 'CGContextScaleCTM(ctx,scale,-scale)'):
    assert token in views
a = views.index('static CGFloat inkScale181')
scale = views[a:views.index('\n}', a)+2]
with tempfile.TemporaryDirectory() as temp:
    binary = Path(temp)/'geometry'
    test = """
#include <math.h>
#include <assert.h>
#define MAX fmax
#define MIN fmin
typedef double CGFloat;
""" + scale + """
int main(void){
    assert(inkScale181(126,40,0,10)==0);
    assert(inkScale181(126,40,92,13)==1);
    for(int w=56;w<=144;w+=2)for(int h=28;h<=44;h+=4)
    for(int x=-23;x<=23;x+=3)for(int y=-30;y<=4;y+=4)
    for(int iw=50;iw<290;iw+=11)for(int ih=6;ih<=70;ih+=7){
        double s=inkScale181(w,h,iw,ih);
        assert(s>0 && s<=1);
        double cx=x+iw*.5, cy=y+ih*.5;
        double left=w*.5+(x-cx)*s, right=w*.5+(x+iw-cx)*s;
        double bottom=h*.5-(y-cy)*s, top=h*.5-(y+ih-cy)*s;
        assert(left>=0 && top>=0 && right<=w && bottom<=h);
        assert(fabs(left+right-w)<1e-7 && fabs(top+bottom-h)<1e-7);
    }
}
"""
    subprocess.run(['cc','-std=c11','-O2','-x','c','-','-lm','-o',str(binary)],input=test,text=True,check=True)
    subprocess.run([str(binary)],check=True)
print('Settings groups, switches, font page and label geometry verified.')
