"""Check search buckets and optionally replay redacted overview and detail geometry."""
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
assert "if(!detail||ftsExtra334(objc_getAssociatedObject(page,&FTSHistoryKey198)))ftsVisibility198(state);" in sync
assert "host.hidden=table.layer.hidden" in source and "removeObserver:self forKeyPath:@\"hidden\" context:&FTSVisibilityKey198" in source
assert 'ftsClear198(page,YES)' in function('ftsDetailGone198')
assert 'else if(enterprise||history)frame=noticeSearchActions619' in function('directSearchSync599')
assert 'settingsSearchClear592(page)' in function('ftsClear198')
assert 'ftsExtra334(rows[i].class)' in sync and 'rows[i].superview!=table' in sync
assert 'ftsExtra334(leading.class)' in source
groups = source[source.index('static NSArray<WCGSettingsGroup530 *> *ftsGroups198'):source.index('static void ftsResultsSync198')]
assert 'ftsExtra334(cell.class)' in groups and 'if(!title&&!message&&!extra&&' in groups
assert 'addressBookRowPaint558(cell,WCGAddressBookNone558)' in groups
assert 'ftsExtra334(objc_getAssociatedObject(page,&FTSHistoryKey198))' in function('noticeSearchActions619')
assert 'nativeSurface246(' in function('ftsAction334') and '[plate bind:source]' in function('ftsAction334')
assert 'nativeBind246(self.material,nil)' in source
assert 'fts334 feature=' in source
for name in ('FTSFeatureCell','FTSFavCell'):
    assert '@"'+name+'"' in function('ftsExtra334')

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
using NSInteger=long;
struct NSRange{NSUInteger location,length;};
#define NSMakeRange(s,l) (NSRange{s,l})
struct CGRect { struct {double x,y;} origin; struct {double width,height;} size; };
constexpr CGRect CGRectNull{};
#define MIN min
#define CGRectGetHeight(r) ((r).size.height)
#define CGRectGetMinX(r) ((r).origin.x)
#define CGRectGetMaxX(r) ((r).origin.x+(r).size.width)
#define YES true
#define NO false
#define CGRectGetMinY(r) ((r).origin.y)
#define CGRectGetMaxY(r) ((r).origin.y+(r).size.height)
static CGRect CGRectMake(double x,double y,double w,double h){return {{x,y},{w,h}};}
""" + ''.join(function(name) for name in (
    'goodRect', 'ftsBucket198', 'ftsCardFrame198', 'ftsFirst199', 'ftsFallback199', 'ftsPending199', 'ftsTallTitle334', 'readerSearchActionFrame620'
)) + r"""
// Simulate observing row zero before scrolling. Check the actual membership
// of the first two cards, not just their number.
static void historyBoundaries(){
    const NSInteger absent=-1,unknown=-2;
    assert(ftsFirst199(absent,absent,0,9)==absent);
    assert(ftsFirst199(0,1,9,0)==absent);
    for(NSInteger title : {0,1}){
        const NSUInteger count=8+title;
        const NSInteger seen=ftsFirst199(title,absent,0,count);
        assert(seen==title);
        assert(ftsFirst199(unknown,seen,count,count)==unknown);
        assert(ftsFirst199(1-title,seen,count,count)==1-title);
        assert(ftsFirst199(absent,seen,count,count-1)==absent);
        assert(ftsFirst199(absent,seen,count,0)==absent);
        const NSInteger offscreen=ftsFirst199(absent,seen,count,count);
        assert(offscreen==title);
        const NSRange seven=ftsBucket198(title+6,count,offscreen);
        const NSRange eight=ftsBucket198(title+7,count,offscreen);
        assert(seven.location==NSUInteger(title)&&seven.length==7);
        assert(eight.location==NSUInteger(title+7)&&eight.length==1);
        // Appending another page keeps row zero, but grows the tail card.
        const NSInteger next=ftsFirst199(absent,offscreen,count,count+7);
        assert(next==title);
        const NSRange expanded=ftsBucket198(title+7,count+7,next);
        const NSRange last=ftsBucket198(title+14,count+7,next);
        assert(expanded.location==NSUInteger(title+7)&&expanded.length==7);
        assert(last.location==NSUInteger(title+14)&&last.length==1);
        assert(ftsFirst199(title,unknown,count,count)==title);
    }
    // The same pre-edit rows can move before new results arrive. A geometry
    // change alone must not make the previous first-row identity trustworthy.
    for(NSInteger old : {0,1}){
        assert(ftsPending199(true,old,old,9,9));
        assert(!ftsPending199(true,1-old,old,9,9));
        assert(!ftsPending199(true,old,old,9,8));
        assert(!ftsPending199(true,absent,old,9,9));
        assert(!ftsPending199(false,old,old,9,9));
    }
    // A cold start in the middle of a list has no conclusive evidence.
    assert(ftsFallback199(33.99)==0 && ftsFallback199(34)==1);
    assert(ftsFallback199(42.33)==1 && ftsFallback199(48.99)==1);
    assert(ftsFallback199(49)==0 && ftsFallback199(71.67)==0);
}
int main(){
    historyBoundaries();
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
    assert(ftsTallTitle334(50.33333)&&ftsTallTitle334(50.5));
    assert(!ftsTallTitle334(49)&&!ftsTallTitle334(51)&&!ftsTallTitle334(71.67));
    for(int w=280;w<=1024;w++){
        auto bar=CGRectMake(0,0,w,46),field=CGRectMake(41,10,w-94,36);
        auto back=readerSearchActionFrame620(field,bar,YES);
        auto cancel=readerSearchActionFrame620(field,bar,NO);
        back.origin.x-=3;cancel.origin.x+=3;
        assert(CGRectGetMinX(back)==3&&CGRectGetMaxX(cancel)==w-3);
        assert(CGRectGetMaxX(back)+4<=49&&CGRectGetMinX(cancel)-4>=w-61);
        assert(CGRectGetMinX(cancel)-CGRectGetMaxX(back)-8>=90);
        auto four=ftsCardFrame198(CGRectMake(0,152.333,w,71.6667),CGRectMake(0,367.333,w,71.6667),w);
        assert(four.origin.x==8&&four.size.width==w-16&&fabs(four.size.height-280.6667)<.01);
    }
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
    extras=[i for i,(name,_) in enumerate(cells) if name in ('FTSFeatureCell','FTSFavCell')]
    if extras:
        if 'chatClass=FTSDetailResultViewController ' in text:
            assert extras==[1,2,3,4] and cells[0][0]=='FTSFirstTitleCell'
            assert all(cells[i][0]=='FTSFeatureCell' for i in extras)
            assert all((' '+name+' rect=') in tree for name in ('WCSearchBar','MMTagTextField','MMBarButton','MMNavigationAdaptiveButton'))
            start,end=extras[0],extras[-1]
        else:
            assert 'chatClass=FTSHomeViewController ' in text and len(extras)==1
            start=extras[0]
            end=start+1
            assert cells[start-1][0]=='FTSFirstTitleCell' and cells[end][0]=='FTSMoreCell'
        first,last=cells[start][1],cells[end][1]
        pair=','.join('CGRectMake('+','.join(map(str,v))+')' for v in (first,last))
        cpp+='{ auto card=ftsCardFrame198('+pair+',440);'
        cpp+='assert(goodRect(card)&&card.origin.x==8&&card.size.width==424);'
        cpp+='assert(fabs(card.origin.y-'+str(first[1]+3)+')<.01);'
        cpp+='assert(fabs(CGRectGetMaxY(card)-'+str(last[1]+last[3]-3)+')<.01);}\n'
        print('Replay',cells[start][0],end-start+1,'rows, title excluded')
        continue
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
print('PASS history first-row observation, loss, correction, pagination and cold fallback.')
