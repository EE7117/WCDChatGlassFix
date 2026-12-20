"""Verify early directory entry without separating the native right-hand platter."""
from pathlib import Path
import subprocess
import tempfile

root = Path(__file__).resolve().parents[1]
main = (root / 'Tweak.m').read_text()
nav = (root / 'WCDNativeEntry264.inc').read_text()


def function(source, signature, result='BOOL'):
    start = source.index(f'static {result} {signature}(')
    return source[start:source.index('\n}', start) + 2]


stage = nav.split(' *prepareDeclared265(', 1)[1].split('\n}', 1)[0]
assert 'directory=addressBookKind558(page)==WCGAddressBookBrandsContainer560;' in stage
assert 'WCGAddressBookBrandsContainer560)return nil;' not in stage
for token in ('!On176(G_contacts_brands)', 'directoryNavHeld639(page)', 'item.searchController.active',
              'visualGestureActive(nav)', 'page.isMovingFromParentViewController', 'page.isBeingDismissed'):
    assert token in stage
assert stage.index('directory&&!directorySide285(') < stage.index('entryCandidate264(') < stage.index('nativeReveal264(')
candidate = function(nav, 'entryCandidate264')
assert 'arriving=directory&&objc_getAssociatedObject(page,&AddressBookEntryKey558)' in candidate
assert candidate.index('if(attached&&!live)return NO') < candidate.index('if(!split&&!arriving)') < candidate.index('CGRect r=inBar(host,bar)')
assert stage.count('timeline,tab,split,directory,&plans[i]')==2
side = function(nav, 'directorySide285')
for token in ('items.count!=(right?2U:1U)', 'declaredControl265(host)', 'MMBarButton',
              'nativeShape264(item,control)', 'directoryHost285(host.bounds.size,!host.window)'):
    assert token in side
for forbidden in ('setSharesBackground:', 'setHidesSharedBackground:', 'dispatch_', 'setNeedsLayout', 'layoutIfNeeded'):
    assert forbidden not in stage + side
assert 'directoryEntry=entering&&kind==WCGAddressBookBrandsContainer560' in main
assert 'directoryEntry&&!visualBarLayout518&&!visualFinishing)nativeArrival265(navigationPage)' in main
assert 'if(!mounted&&(!entering||!title||title.window||title.superview))return;' in main
assert 'if(!entering&&bar.topItem!=page.navigationItem)return;' in main
assert 'state.nav.topViewController==owner&&bar.topItem==owner.navigationItem' in nav

# Execute the production geometry against the measured title and item bounds.
code = r"""
#include <math.h>
#include <assert.h>
#include "WCDEntryPolicy265.h"
#include "WCDButtonPolicy242.h"
typedef int BOOL;
typedef double CGFloat;
typedef struct {double x,y;} CGPoint;
typedef struct {double width,height;} CGSize;
typedef struct {CGPoint origin; CGSize size;} CGRect;
#define NO 0
#define MIN fmin
#define CGRectGetMinX(r) ((r).origin.x)
#define CGRectGetMaxX(r) ((r).origin.x+(r).size.width)
#define CGRectGetMidY(r) ((r).origin.y+(r).size.height/2)
static CGRect CGRectOffset(CGRect r,double x,double y){r.origin.x+=x;r.origin.y+=y;return r;}
static CGRect CGRectInset(CGRect r,double x,double y){
    r.size.width-=2*x;r.size.height-=2*y;return CGRectOffset(r,x,y);
}
static int CGRectContainsRect(CGRect a,CGRect b){
    return a.origin.x<=b.origin.x&&a.origin.y<=b.origin.y&&CGRectGetMaxX(b)<=CGRectGetMaxX(a)&&
        b.origin.y+b.size.height<=a.origin.y+a.size.height;
}
"""
code += '\n'.join([function(nav, 'directoryHost285'), function(main, 'goodRect'),
                   function(main, 'directoryShift634', 'CGFloat'), function(main, 'directoryLocal285')])
code += r"""
int main(void){
    CGRect title={{0,0},{223.666667,54}}, left={{56.5,0},{100,54}}, right={{180.5,0},{43,54}};
    CGRect frame={{40.5,7},{199,40}};
    assert(directoryLocal285(title,left,right,frame,440));
    assert(!directoryLocal285(title,right,left,frame,440));
    assert(!directoryLocal285(title,left,right,frame,300));
    assert(!directoryLocal285(title,left,CGRectOffset(right,0,20),frame,440));
    assert(!directoryLocal285(title,left,right,CGRectOffset(frame,0,90),440));
    assert(directoryHost285((CGSize){0,0},1)&&!directoryHost285((CGSize){0,0},0));
    assert(!directoryHost285((CGSize){104,44},1)&&!directoryHost285((CGSize){NAN,44},0));
    assert(directoryHost285((CGSize){48,44},0)&&directoryHost285((CGSize){48,44},1));
    assert(wcdFirst265(0,1,0,0,0,1,0,0)==WCDPrepare265);
    assert(wcdFirst265(1,0,1,1,0,1,0,0)==WCDPrepare265);
    assert(wcdFirst265(1,0,1,1,1,0,0,0)==WCDKeep265);
    assert(wcdFirst265(1,0,1,1,0,1,0,1)==WCDWait265);
    assert(wcdFirst265(1,0,1,1,0,1,1,0)==WCDWait265);
    assert(wcdBarPlan242(1,1,1,1,0,1,0)==WCDKeep242);
    assert(wcdBarPlan242(0,1,1,1,0,1,0)==WCDRelease242);
}
"""
with tempfile.TemporaryDirectory() as temp:
    exe = Path(temp) / 'directory'
    subprocess.run(['cc', '-std=c11', '-Wall', '-Wextra', '-Werror', '-I', str(root),
                    '-x', 'c', '-', '-lm', '-o', str(exe)], input=code, text=True, check=True)
    subprocess.run([str(exe)], check=True)
print('285: directory title, native single/pair hosts, claim and restore checks passed')
