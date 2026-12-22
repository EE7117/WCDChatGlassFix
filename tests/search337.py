"""Run the actual search geometry, optionally with device UI trees (no texts)."""
import os
from pathlib import Path
import re
import subprocess
import sys
import tempfile

root = Path(__file__).resolve().parents[1]
main, base, field = ((root / name).read_text() for name in
                     ('Tweak.m', 'WCDSearchBase336.inc', 'WCDSearchFields336.inc'))

def function(src, name):
    start = re.search(r'^static \w+ '+name+r'\([^;\n]*\) *\{', src, re.M).start()
    return src[start:src.index('\n}', start)+2] + '\n'

assert 'BOOL headerOnly=category||directory;' in function(main, 'webSearchChromeApply568')
assert 'if(headerOnly)return;' in function(main, 'brandSearchBase598')
assert 'install(settingsSearch,@selector(viewDidLayoutSubviews)' in main
assert function(field, 'settingsLayout337').count('originalSettingsLayout337(page,selector);') == 1
apply = function(field, 'directApply337')
assert 'dedicated=page.class==NSClassFromString(@"SettingSearchViewController")' in apply
assert 'BOOL settings=dedicated||' in apply and 'record.cancel&&!dedicated' in apply
assert 'bar.superview!=page.viewIfLoaded' in apply and 'record.field.superview!=bar' in apply
assert 'wcgSearchStyleSurface573' in apply and 'readerSearchActionSync334(record.cancel' in apply
assert 'if(!search.window)directClear336(search)' in main
for name in ('loading', 'contentSize'):
    assert base.count('addObserver:self forKeyPath:@"'+name+'"') == 1
    assert base.count('removeObserver:self forKeyPath:@"'+name+'"') == 1
for token in ('host.layer.mask.class!=NSClassFromString(@"WKCompositingLayer")',
              'isWithin(leaf,web.scrollView)', 'leaf.subviews.count', 'suppress(leaf,state.muted)',
              'restoreSources(_muted)', 'headerFill336(state,bar,UIColor.clearColor)',
              'headerFill336(state,shell,UIColor.clearColor)', 'headerFill336(state,root,color)',
              'state.wrapper!=wrapper', 'state.web!=web', 'state.shell!=shell'):
    assert token in base, token
for token in ('underPageBackgroundColor=', 'evaluateJavaScript', 'snapshotView', 'sendActions',
              'addTarget:', 'becomeFirstResponder', 'dispatch_after', 'CADisplayLink', 'NSTimer',
              'cancel.frame=', 'editor.text', 'web.opaque=', 'suppress(host,'):
    assert token not in base + apply, token

c = r'''
#include <math.h>
#include <stdbool.h>
#include <assert.h>
typedef double CGFloat;
typedef bool BOOL;
typedef struct{struct{double x,y;} origin;struct{double width,height;} size;} CGRect;
#define CGRectMake(x,y,w,h) ((CGRect){{x,y},{w,h}})
#define CGRectNull CGRectMake(INFINITY,INFINITY,0,0)
#define CGRectGetMinX(r) ((r).origin.x)
#define CGRectGetMinY(r) ((r).origin.y)
#define CGRectGetMidX(r) ((r).origin.x + (r).size.width/2)
#define CGRectGetMidY(r) ((r).origin.y + (r).size.height/2)
#define CGRectGetMaxX(r) ((r).origin.x + (r).size.width)
#define CGRectGetMaxY(r) ((r).origin.y + (r).size.height)
#define MIN fmin
'''
for src, names in ((main, ['goodRect']), (base, ['headerFrame336', 'webJoin337', 'bandFrame337']),
                   (field, ['settingsCancel337'])):
    c += ''.join(function(src, name) for name in names)
c += r'''
int main(void){
    for(int w=320; w<=1024; ++w){
        CGRect bar=CGRectMake(0,0,w,46), field=CGRectMake(8,10,w-61,36);
        CGRect tray=CGRectMake(w-41,10,33,36), target=CGRectMake(w-53,8,57,40);
        CGRect circle=settingsCancel337(field,tray,target,bar);
        assert(goodRect(circle)&&CGRectGetMidX(circle)==CGRectGetMidX(tray));
        assert(CGRectGetMaxX(field)+2<=circle.origin.x&&CGRectGetMaxX(circle)<=w);
        assert(!goodRect(settingsCancel337(field,tray,field,bar)));
        assert(!goodRect(settingsCancel337(field,CGRectNull,target,bar)));
        field.size.width+=12;
        assert(!goodRect(settingsCancel337(field,tray,target,bar)));
        CGRect top=CGRectMake(0,54,w,58.333), body=CGRectMake(0,112.333,w,843.667);
        assert(headerFrame336(CGRectMake(0,0,w,112.333),CGRectMake(0,0,w,956),CGRectGetMaxY(top)));
        assert(webJoin337(body,top)&&!webJoin337(top,body));
        assert(!webJoin337(CGRectMake(0,110,w,846),top)&&!webJoin337(CGRectNull,top));
        assert(bandFrame337(CGRectMake(0,112.333,w,24),body));
        assert(!bandFrame337(CGRectMake(0,140,w,24),body));
        assert(!bandFrame337(CGRectMake(0,112.333,w-4,24),body));
        assert(!bandFrame337(CGRectMake(0,112.333,w,44),body));
        assert(!bandFrame337(body,body)&&!bandFrame337(CGRectNull,body));
    }
'''

def replay(path):
    part = Path(path).read_text().split('TOP TREE', 1)[1].split('BOTTOM TREE', 1)[0]
    nodes = {}
    for line in part.splitlines():
        m = re.match(r'(\d+) parent=(\d+) depth=(\d+) (\S+) rect=\{\{([^}]+)\}, \{([^}]+)\}\} .*?hidden=0 .*?mask=(\S+)', line)
        if m:
            i, p, d, cls, xy, size, mask = m.groups()
            nodes[i] = (p, int(d), cls, tuple(map(float, (xy+','+size).split(','))), mask)
    def one(cls, parent=None):
        match, = [i for i,(p,_,name,_,_) in nodes.items() if name == cls and (not parent or p==parent)]
        return match
    def rect(i):
        return 'CGRectMake(%s)' % ','.join(map(str,nodes[i][3]))
    if any(n[2]=='MMTagTextField' for n in nodes.values()):
        bar = one('WCSearchBar')
        row = one('UIStackView',bar)
        stack = one('UIStackView',row)
        one('MMUILabel',one('MMTagTextField',stack))
        tray = one('MMBarItemCustomView',row)
        target = one('MMNavigationAdaptiveButton',tray)
        return 'assert(goodRect(settingsCancel337(%s)));\n' % ','.join(map(rect,[stack,tray,target,bar]))
    bar = one('WCWebSearchBar')
    web = one('WKWebSearchView')
    wrap = nodes[web][0]
    assert nodes[wrap][0]==nodes[bar][0] and nodes[wrap][2]=='UIView' and nodes[web][3]==nodes[wrap][3]
    leaf = one('WKBackdropView')
    host = nodes[leaf][0]
    assert nodes[host][4]=='WKCompositingLayer' and nodes[host][3]==nodes[leaf][3]
    assert not any(n[0]==leaf for n in nodes.values())
    ancestor = leaf
    for name in ('WKCompositingView','WKCompositingView','WKTransformView'):
        ancestor=nodes[ancestor][0]
        assert nodes[ancestor][2]==name
    scroll=one('WKScrollView',web)
    while ancestor!=scroll:
        ancestor=nodes[ancestor][0]
    assert nodes[leaf][1]-nodes[scroll][1]<16 and int(leaf)-int(scroll)<48
    return 'assert(webJoin337(%s,%s)&&bandFrame337(%s,%s));\n' % tuple(map(rect,[web,bar,leaf,web]))

for path in sys.argv[1:]:
    c += replay(path)
c += '}\n'
with tempfile.TemporaryDirectory() as tmp:
    exe = str(Path(tmp)/'search337')
    subprocess.run([os.environ.get('CC','cc'),'-std=c11','-Wall','-Werror','-x','c','-','-lm','-o',exe],
                   input=c,text=True,check=True)
    subprocess.run([exe],check=True)
print('PASS 337 settings cancel, web seam, masked top band, optional layouts',len(sys.argv)-1)
