"""Regression for title hit areas and the row-mask rejection that evicted a group.

Optional inputs: three 289 exports (two open and one closed, any order).
No diagnostic contents are copied to disk or printed.
"""
from pathlib import Path
import re
import subprocess
import sys
from tempfile import TemporaryDirectory

root = Path(__file__).resolve().parents[1]
main = (root/'Tweak.m').read_text()
title = (root/'WCDTitle288.inc').read_text()


def body(source, signature):
    i = source.index(signature)
    return source[i:source.index('\n}', i)+2] + '\n'


paint = body(main, 'static NSArray<UIView *> *addressBookRowPaint558(')
grouped = body(main, 'static UIView *contactGroupedPlate672(')
assert grouped.index('foreignRowMask290(cell)') < grouped.index('content.origin.x=cell.bounds.origin.x')
assert 'fabs(content.size.width-cell.bounds.size.width)<=.75' in grouped
assert paint.index('foreignRowMask290(cell)') < paint.index('remarkFillsRow538(wrapper,content)')
assert 'wrapper.superview==content' in paint and 'addressBookNeutral558(wrapper)' in paint
assert 'addressBookRowPaint558(cell,WCGAddressBookNone558)' in body(main, 'static NSArray<UIView *> *homeSessionPaint561(')
groups = body(main, 'static NSArray<WCGSettingsGroup530 *> *homeSessionGroups561(')
assert 'if(!fills){[rejected addObject:path];continue;}' in groups and 'for(NSIndexPath *other in rejected)' in groups
assert 'titleBarPoint290(self.superview,self.titleAnchor288,self,point)' in main
assert 'titleCaption290(glass,foreground,title)' in main and 'titleCaption290(record.surface,anchor,anchor)' in main
bar = body(title, 'static BOOL titleBarPoint290(')
for token in ['UINavigationBar.class', 'anchor.window!=host.window', '!isWithin(anchor,host)',
              'titleMenu303((UINavigationBar *)host)', 'titleHasAction290(v)', 'titleOccupied290(host,shell,', 'budget=64']:
    assert token in bar
assert 'titleMenuProvider' in body(title, 'static BOOL titleMenu303(')
for token in ['control.allControlEvents', 'control.allTargets.count', 'if(g.enabled)return YES',
              'label.superview!=host', 'v.bias290=0', 'CGRectOffset(b,-box.origin.x,-box.origin.y)']:
    assert token in title
assert 'title290 bar=' in main and 'swipe290 accepted=' in main

# Adapt property access and the two association reads to C fixtures. The
# decisions, identity comparisons and counters come from the shipped code.
code = r"""
#include <assert.h>
#include <math.h>
""" + (root/'WCDTitlePolicy303.h').read_text().replace('#pragma once', '') + r"""
typedef int BOOL;
typedef unsigned NSUInteger;
typedef double CGFloat;
#define YES 1
#define NO 0
#define MIN fmin
#define MAX fmax
typedef struct {double x,y;} CGPoint;
typedef struct {CGPoint origin;struct {double width,height;} size;} CGRect;
static CGRect CGRectInset(CGRect r,double x,double y){
    r.origin.x+=x; r.origin.y+=y; r.size.width-=2*x; r.size.height-=2*y; return r;
}
static CGRect CGRectOffset(CGRect r,double x,double y){r.origin.x+=x; r.origin.y+=y; return r;}
typedef struct CALayer {struct CALayer *mask;} CALayer;
typedef struct UITableViewCell {CALayer *layer;} UITableViewCell;
typedef struct {
    UITableViewCell *cell;
    BOOL retired606;
    struct {CALayer *owner,*mask;} viewport289;
} WCGSwipeMenu605;
static WCGSwipeMenu605 active,tail;
static unsigned swipeAccepted290,swipeTailAccepted290,swipeForeign290;
"""
code += body(title, 'static BOOL titleInside288(')
code += body(title, 'static CGRect titleMaterialFrame289(')
code += body(title, 'static CGRect titlePressedFrame290(')
owner = body(main, 'static BOOL ownsRowMask290(')
check = body(main, 'static BOOL foreignRowMask290(UITableViewCell *cell){')
code += owner.replace('record.', 'record->')
code += (check.replace('cell.layer', 'cell->layer').replace('layer.mask','layer->mask')
         .replace('objc_getAssociatedObject(cell,&SwipeCellKey605)', '&active')
         .replace('objc_getAssociatedObject(cell,&SwipeTail287)', '&tail'))
code += r"""
int main(void){
    CALayer layers[7]={0}, masks[7]={0}, external={0};
    UITableViewCell cells[7]={0};
    WCGSwipeMenu605 none={0};
    for(int i=0;i<7;i++)cells[i].layer=&layers[i];
    for(int n=0;n<700;n++){
        int i=n%7;
        active=(WCGSwipeMenu605){&cells[i],0,{&layers[i],&masks[i]}};
        layers[i].mask=&masks[i];
        for(int j=0;j<7;j++)assert(!foreignRowMask290(&cells[j]));
        tail=active;active=none;
        for(int j=0;j<7;j++)assert(!foreignRowMask290(&cells[j]));
        active=tail;tail=none;
        assert(!foreignRowMask290(&cells[i]));
        for(int flags=1;flags<16;flags++){
            int k=(i+1)%7;
            active.cell=&cells[flags&1?k:i];
            active.retired606=!!(flags&2);
            active.viewport289.owner=&layers[flags&4?k:i];
            layers[i].mask=flags&8?&external:&masks[i];
            CALayer *actual=layers[i].mask;
            assert(foreignRowMask290(&cells[i]) && layers[i].mask==actual);
        }
        active=none;
        layers[i].mask=&masks[i];assert(foreignRowMask290(&cells[i]));
        layers[i].mask=0;assert(!foreignRowMask290(&cells[i]));
    }
    assert(swipeAccepted290==1400 && swipeTailAccepted290==700 && swipeForeign290==11200);

    // A 125pt capsule centered on a 1pt host, plus short and two-line titles.
    int widths[]={38,83,111,125,133,200,305};
    for(int w=0;w<7;w++)for(int h=36;h<=52;h+=2){
        CGRect b={{0,0},{widths[w],h}};
        for(int x=0;x<=widths[w];x++){
            assert(titleInside288(widths[w],h,x,h*.5));
            double bias=2.*x/widths[w]-1;
            CGRect box=titlePressedFrame290(b,YES,NO,bias);
            assert(box.origin.x<0 && box.origin.x+box.size.width>widths[w]);
            assert(box.origin.y<0 && box.origin.y+box.size.height>h);
            assert(fabs(box.origin.x+(box.size.width-widths[w])*.5)<=3.301);
            assert(!titleInside288(widths[w],h,box.origin.x,h*.5));
            for(int reduced=0;reduced<2;reduced++){
                CGRect rest=titlePressedFrame290(b,reduced,reduced,bias);
                assert(rest.origin.x==0 && rest.origin.y==0 && rest.size.width==widths[w] && rest.size.height==h);
            }
        }
        assert(!titleInside288(widths[w],h,0,0));
    }
}
"""
with TemporaryDirectory() as td:
    binary = Path(td)/'test'
    subprocess.run(['cc', '-std=c11', '-Wall', '-Werror', '-x', 'c', '-', '-lm', '-o', binary],
                   input=code, text=True, check=True)
    subprocess.run([binary], check=True)
print('290: 700 row cycles, 11200 stale/foreign cases and 63 capsule geometries passed')

if len(sys.argv)>1:
    snapshots=[]
    for path in sys.argv[1:]:
        log=Path(path).read_text()
        assert log.startswith('WCDGlass117 0.5.289 diagnostic')
        menu='swipeMenu606 row=NewMainFrameCell actions=3' in log
        cards=int(re.search(r'homeSessions561 sections=3 cards=(\d+)',log)[1])
        managed=int(re.search(r'homeRows562 managed=(\d+)',log)[1])
        assert ('UITableViewCellContentView rect={{-249, 631.' in log)==menu
        assert ('WCGlassEffectView rect={{12, 634.333' in log)!=menu
        assert 'title289 direct=' in log
        snapshots.append((menu,cards,managed))
    assert sorted(snapshots)==[(False,3,10),(True,2,5),(True,2,5)]
    print('289 input only: both open snapshots lack the ordinary card, closed snapshot has it')
