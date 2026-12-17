"""Replay the four WCWebSearchBar headers. Optional arguments are UI-only exports."""
from pathlib import Path
import re
import subprocess
import sys
import tempfile

source = (Path(__file__).resolve().parents[1] / 'Tweak.m').read_text()


def function(name):
    start = re.search(r'^static [^\n]*[ *]' + name + r'\([^;\n]*\) *\{', source, re.M).start()
    return source[start:source.index('\n}', start)+2]


route = function('homeCategorySearch198')
apply = function('webSearchChromeApply568')
assert 'source.class==NSClassFromString(@"FTSHomeViewController")' in route
assert 'state.categoryBar198==bar' in route and 'input.text' not in route
assert 'stack[index-1]' in function('webSearchSource198')
assert 'BOOL category=!home&&!feed&&homeCategorySearch198' in apply
assert '(home||category)?G_home_search:feed?G_moments_feedsearch:G_contacts_search' in apply
assert 'brandActions633(page,bar,plate,fieldFrame,feed||category)' in apply
assert 'if(headerOnly)return;' in function('brandSearchBase598')
assert 'state.categoryBar198=nil' in function('commonRoomSearchClear542')
assert 'webSearchClear567(page)' in function('brandSearchDisappear598')
assert 'brandActionsClear633(page)' in function('webSearchClear567')
for op in ('addTarget:', 'sendActionsForControlEvents:', 'becomeFirstResponder', 'button.frame=', 'submit.frame=', 'dispatch_after('):
    assert op not in route + apply + function('brandActions633')

# Production button selection with C++ stand-ins, and the unmodified geometry function.
select = function('webSearchSubmit198').replace(' in stack.subviews', ' : stack->subviews')
select = select.replace('[child isKindOfClass:UIButton.class]', 'child->button')
select = select.replace('[NSStringFromClass(child.class) isEqualToString:@"MMUIButton"]', 'child->native')
select = select.replace('child.bounds.size.width', 'child->width').replace('child.hidden', 'child->hidden')
cpp = r"""
#include <cassert>
#include <cmath>
#include <vector>
using namespace std;
using CGFloat=double;
using BOOL=bool;
#define nil nullptr
struct UIView { bool button,native,hidden; double width; vector<UIView*> subviews; };
using UIButton=UIView;
struct CGRect { struct {double x,y;} origin; struct {double width,height;} size; };
constexpr CGRect CGRectNull{};
#define MIN fmin
#define MAX fmax
#define CGRectGetMinX(r) ((r).origin.x)
#define CGRectGetMaxX(r) ((r).origin.x+(r).size.width)
#define CGRectGetMidY(r) ((r).origin.y+(r).size.height*.5)
#define CGRectGetHeight(r) ((r).size.height)
static CGRect CGRectMake(double x,double y,double w,double h){return {{x,y},{w,h}};}
""" + select + function('goodRect') + function('brandField633') + r"""
static void check(CGRect bar, CGRect plate, CGRect submit){
    CGRect back{}, cancel{};
    auto field=brandField633(plate,submit,bar,&back,nullptr);
    assert(goodRect(field)&&back.size.width==36&&back.size.height==field.size.height);
    assert(back.origin.x==3&&field.origin.x==43&&abs(CGRectGetMaxX(field)-424)<.01);
    assert(abs(CGRectGetMidY(field)-85.3333)<.01&&CGRectGetMidY(back)==CGRectGetMidY(field));
    assert(abs(CGRectGetMidY(submit)-CGRectGetMidY(field))<.01);
    assert(!goodRect(brandField633(plate,submit,bar,&back,&cancel)));
}
int main(){
    UIView row{}, clear{true,true,false,22}, submit{true,true,false,52.67}, other{true,true,true,52.67};
    UIView mic{true,false,false,45};
    row.subviews={&clear,&mic,&other};
    assert(!webSearchSubmit198(&row));
    row.subviews.push_back(&submit);
    for(int i=0;i<128;i++){
        clear.hidden=i%2;
        assert(webSearchSubmit198(&row)==&submit);
    }
    other.hidden=false;
    assert(!webSearchSubmit198(&row));
    check(CGRectMake(0,54,440,58.3333),CGRectMake(40,63,384,44.6667),CGRectMake(371.3333,63.3333,52.6667,44));
"""


def children(rows, parent, kind):
    return [node for node in rows if node[1]==parent and node[2]==kind and not node[4]]


for path in sys.argv[1:]:
    trace = Path(path).read_text()
    tree = trace.split('TOP TREE', 1)[1].split('BOTTOM TREE', 1)[0]
    rows = []
    for line in tree.splitlines():
        m = re.match(r'^(\d+) parent=(\d+) depth=\d+ (\S+) rect=\{\{([^}]+)\}, \{([^}]+)\}\} .*? hidden=(\d)', line)
        if m:
            i, p, kind, xy, wh, hidden = m.groups()
            rows.append((i,p,kind,tuple(map(float,(xy+','+wh).split(','))),int(hidden)))
    bar, = [r for r in rows if r[2]=='WCWebSearchBar' and not r[4]]
    row, = children(rows,bar[0],'UIStackView')
    stack, = children(rows,row[0],'UIStackView')
    if 'chatClass=FTSHomeViewController ' in trace:
        assert children(rows,stack[0],'WCSearchTextView') and row[3][3]==55
        print('Excluded original FTS search landing page.')
        continue
    assert 'chatClass=WCWebSearchViewControllerNewH5 ' in trace
    assert children(rows,stack[0],'WeChat.WCSearchTextField')
    slot, = children(rows,row[0],'MMBarItemCustomView')
    assert children(rows,slot[0],'MMBarButton')
    plate, = [r for r in children(rows,stack[0],'UIView') if r[3][2] > 200]
    submit, = [r for r in children(rows,stack[0],'MMUIButton') if r[3][2]>=36]
    art, = children(rows,submit[0],'UIImageView')
    assert art[3]==submit[3]
    args = ['CGRectMake('+','.join(map(str,n[3]))+')' for n in (bar,plate,submit)]
    cpp += 'check('+','.join(args)+');\n'
with tempfile.TemporaryDirectory() as tmp:
    exe = Path(tmp) / 'search'
    subprocess.run(['c++','-std=c++17','-x','c++','-','-o',exe],text=True,input=cpp+'}',check=True)
    subprocess.run([exe],check=True)
print('PASS category selection, hidden cancel, 36 pt alignment, submit and clear coexistence.')
