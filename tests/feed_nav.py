"""Compile the real navigation page gates and verify the scope of the removal."""
from pathlib import Path
import subprocess
import tempfile

root = Path(__file__).resolve().parents[1]
src = (root/'WCDFeedHeader205.inc').read_text()
main = (root/'Tweak.m').read_text()
assert main.count('#import "WCDFeedHeader205.inc"') == 1
assert 'feedInstall205();' in main and 'feedTouch205(window,touch);' in main
assert 'feedList203(feedKind203(owner))' in src
assert 'class_getSuperclass(cls)!=objc_lookUpClass("MMFlutterViewController")' in src
assert '!feedWeChat205(cls)' in src and '!feedWeChat205(class_getSuperclass(cls))' in src
assert 'feedKVO204(class_getName(cls),class_getName(base))?base:cls' in src
for other in ('液态玻璃设置','G_contacts_brands','搜索公众号','搜索服务号','diagSetHidden664',
              'forwardRefresh212()', 'linkRefresh217()', '字体设置'):
    assert other in main,other
owners = src.split('// BEGIN feed owners 237')[1].split('// END feed owners 237')[0]
switches = src[src.index('static unsigned feedParts205('):src.index('// BEGIN feed placement 205')]
code = r"""
#include <assert.h>
#include <string.h>
static int top,allow,flat,sides,title;
#define On176(x) ((x)==G_global_top && top)
enum {G_global_top};
#define listCardsAllowed592() allow
#define flatListMaterials592() flat
#define sides176() sides
#define title176() title
""" + owners + switches + r"""
int main(void){
    const char *base[]={"BrandTLFlutterViewController","BSTimelineFlutterViewController"};
    const char *wrapped[]={"NSKVONotifying_BrandTLFlutterViewController",
                           "NSKVONotifying_BSTimelineFlutterViewController"};
    for(int i=0;i<2;i++){
        assert(feedPage203(base[i])==i+1 && feedList203(i+1));
        assert(!feedPage203(wrapped[i]));
        assert(feedKVO204(wrapped[i],base[i]));
        assert(!feedKVO204(wrapped[i],base[1-i]));
        assert(!feedKVO204(base[i],base[i]));
    }
    assert(!feedKVO204(NULL,NULL) && !feedKVO204("NSKVONotifying_",""));
    assert(!feedKVO204("NSKVONotifying_NSKVONotifying_X","NSKVONotifying_X"));
    assert(!feedPage203("MMWebViewController") && !feedPage203("OtherFlutterViewController"));
    assert(feedPage203("FlutterViewController")==3 && !feedList203(3));
    assert(!feedPage203(NULL) && !feedList203(0) && !feedList203(4));
    for(unsigned i=0;i<32;i++){
        top=i&1;allow=i&2;flat=i&4;sides=i&8;title=i&16;
        unsigned expected = top&&allow&&!flat ? (sides?5u:0u)+(title?2u:0u) : 0u;
        assert(feedParts205()==expected);
    }
}
"""
with tempfile.TemporaryDirectory() as tmp:
    exe = Path(tmp)/'nav'
    subprocess.run(['cc','-std=c11','-O2','-Wall','-Wextra','-Werror','-x','c','-','-o',exe],
                   input=code,text=True,check=True)
    subprocess.run([exe],check=True)
print('PASS two navigation owners, KVO, 32 switch combinations and unrelated pages')
