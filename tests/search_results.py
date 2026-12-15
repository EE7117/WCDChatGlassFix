"""Check the FTS overview and history buckets, optionally against the two UI traces."""
from pathlib import Path
import re
import subprocess
import sys
import tempfile

source = (Path(__file__).resolve().parents[1] / 'Tweak.m').read_text()


def function(name):
    start = re.search(r'^static [^\n]*[ *]' + name + r'\([^;\n]*?\) *\{', source, re.M).start()
    return source[start:source.index('\n}', start)+2]


sync = function('ftsResultsSync198')
assert 'table.superview.superview!=root' in sync
assert 'ftsMessage198(rows[i])' in sync and 'WCGRowLimit655' in sync
assert sync.index('profileBackdropBehind532(host,table)') < sync.index('contactCardsApply531') < sync.index('contactDetailsTableFill539')
assert 'profileBackdropAlign532' in sync and 'profileCardsHaveRepaint535' in sync
assert 'signature==prior.groupLayoutSignature' in sync
assert 'ftsResultsSync198(page,table)' in function('contentTableFirstLayout564')
assert "if(!detail)ftsVisibility198(state);" in sync
assert "host.hidden=table.layer.hidden" in source and "removeObserver:self forKeyPath:@\"hidden\" context:&FTSVisibilityKey198" in source
assert 'ftsClear198(page,YES)' in function('ftsDetailGone198')
assert 'else if(enterprise||history)frame=noticeSearchActions619' in function('directSearchSync599')
assert 'settingsSearchClear592(page)' in function('ftsClear198')
for op in ('reloadData', 'layoutIfNeeded', 'setContentOffset', 'dispatch_after', 'CADisplayLink', 'addTarget:', '.text', '.delegate='):
    assert op not in source[source.index('static char FTSResultsKey198'):source.index('static char WebSearchGlassKey567')]

cpp = r"""
#include <cassert>
#include <cmath>
#include <algorithm>
using namespace std;
using CGFloat=double;
using BOOL=bool;
using NSUInteger=size_t;
struct NSRange{NSUInteger location,length;};
#define NSMakeRange(s,l) (NSRange{s,l})
struct CGRect { struct {double x,y;} origin; struct {double width,height;} size; };
constexpr CGRect CGRectNull{};
#define MIN min
#define CGRectGetMinY(r) ((r).origin.y)
#define CGRectGetMaxY(r) ((r).origin.y+(r).size.height)
static CGRect CGRectMake(double x,double y,double w,double h){return {{x,y},{w,h}};}
""" + function('goodRect') + function('ftsBucket198') + function('ftsCardFrame198') + r"""
int main(){
    for(unsigned first=0;first<=1;first++){
        for(unsigned n=0;n<=256;n++){
            for(unsigned row=0;row<=n+1;row++){
                NSRange r=ftsBucket198(row,n,first);
                if(row<first||row>=n){assert(!r.length);continue;}
                assert(r.location>=first&&(r.location-first)%7==0);
                assert(r.length>0&&r.length<=7&&r.location+r.length<=n);
                assert(r.location<=row&&row<r.location+r.length);
                if(r.location+r.length<n)assert(r.length==7);
            }
        }
    }
    auto first=CGRectMake(0,42.333,440,71.666);
    auto seventh=CGRectMake(0,472.333,440,98.666);
    auto eighth=CGRectMake(0,571,440,71.666);
    auto card=ftsCardFrame198(first,seventh,440);
    assert(card.origin.x==8&&card.size.width==424);
    assert(fabs(CGRectGetMaxY(card)-568)<.01);
    assert(!goodRect(ftsCardFrame198(eighth,seventh,440)));
    assert(!goodRect(ftsCardFrame198(first,CGRectMake(0,1499,440,99),440)));
    assert(!goodRect(ftsCardFrame198(first,seventh,375)));
    auto card2=ftsCardFrame198(eighth,eighth,440);
    assert(fabs(card2.origin.y-CGRectGetMaxY(card)-6)<.01);
"""
for path in sys.argv[1:]:
    text = Path(path).read_text()
    tree = text.split('TOP TREE',1)[1].split('BOTTOM TREE',1)[0]
    cells = []
    table = re.search(r'^(\d+) parent=\d+ depth=\d+ MMTableView rect=',tree,re.M)[1]
    for line in tree.splitlines():
        m = re.match(r'^\d+ parent='+table+r' depth=\d+ (\S+Cell) rect=\{\{([^}]+)\}, \{([^}]+)\}\} .*? hidden=0 ',line)
        if m:
            name,xy,size=m.groups()
            cells.append((name,tuple(map(float,(xy+','+size).split(',')))))
    cells.sort(key=lambda row:row[1][1])
    assert cells[0][0]=='FTSFirstTitleCell'
    if 'chatClass=FTSDetailResultViewController ' in text:
        assert ' WCSearchBar rect=' in tree and ' MMTagTextField rect=' in tree
        assert len(cells)==12 and all(name=='FTSMsgCell' for name,_ in cells[1:])
        for i in (1,8):
            a,b=cells[i][1],cells[min(i+6,11)][1]
            pair=','.join('CGRectMake('+','.join(map(str,v))+')' for v in (a,b))
            cpp+='assert(goodRect(ftsCardFrame198('+pair+',440)));\n'
        print('History sample: title excluded, 11 visible messages across 2 cards.')
    else:
        assert 'chatClass=FTSHomeViewController ' in text
        buckets=[]
        for name,_ in cells:
            assert '@"'+name+'"' in source[source.index('static BOOL ftsTitle198'):source.index('static CGRect ftsCardFrame198')]
            if name.endswith('TitleCell'):buckets.append(0)
            else:buckets[-1]+=1
        assert buckets==[1,3,4,2]
        print('Overview sample: four sections including More and network suggestions.')
with tempfile.TemporaryDirectory() as tmp:
    exe = Path(tmp) / 'results'
    subprocess.run(['c++','-std=c++17','-x','c++','-','-o',exe],text=True,input=cpp+'}',check=True)
    subprocess.run([exe],check=True)
print('PASS zero through 256 rows, title on/off, variable heights, reuse and cleanup.')
