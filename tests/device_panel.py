"""Compile the production navigation seam, title, device tile and confirmation fitting rules.
Optionally check a WCDGlass117 UI trace, without extracting label text.
"""
from pathlib import Path
import subprocess, tempfile, re, sys

root = Path(__file__).resolve().parents[1]
plugin = (root / 'Tweak.m').read_text()
style = (root / 'WCDDevice194.inc').read_text()

def body(text, signature):
    i = text.index('static '+signature)
    return text[i:text.index('\n}',i)+2]

assert plugin.count('#import "WCDDevice194.inc"') == 1
assert 'MultiDeviceCardManageContentView' in plugin
assert 'MultiDeviceCardLoginContentView' in plugin and 'MultiDeviceCardLoginContentView' in style
for hook in ['deviceLoginLayout','deviceLoginWindow']:
    original=hook+'IMP196(content,cmd);'
    handler=body(style,'void '+hook+'Hook196(')
    assert handler.count(original)==1 and handler.index(original)<handler.index('deviceSync194(content);')
login=body(style,'NSUInteger deviceLoginLayout196(')
assert 'FixTitleColorButton' in login and 'WCAgreementCheckBox' in login and 'UIButton.class' in login
assert 'deviceLoginGroup260(' in login and 'if(agreement)return 0' not in login
assert 'if(count<2)options[count]=inRoot(child,card);' in login
assert 'deviceRoundLogin196(self,nil)' in style and 'previous.layer.cornerRadius=style.nativeRadius' in style
assert 'if(!logout||!logout.enabled' in style
assert not re.search(r'\.(selected|enabled|checked|mask)\s*=(?!=)',style)
for token in ('setTitle:', 'setSelected:', 'setEnabled:'):
    assert token not in style,token
assert '@"MultiDeviceManageViewController"' in body(plugin,'BOOL deviceTitlePage195(')
assert 'deviceTitlePage195(' in body(style,'UIViewController *deviceOwner194(')
assert 'deviceTitlePage195(page)' in body(plugin,'BOOL managedTitle195(')
assert '&&managedTitle195(page)' in body(plugin,'void settingsTitleNativeLayout596(')
assert '!visualHoldForBar(self)&&managedTitle195(page)' in plugin
assert 'if(settings||deviceTitlePage195(page))settingsTitleSync529(page,bar,YES)' in plugin
assert 'managedTitle195(page))settingsTitleClear529(page)' in body(plugin,'void globalReset544(')
assert 'relevant&&deviceTitlePage195(page)' in body(plugin,'void syncPage176(')
sync=body(plugin,'void settingsTitleSync529(')
for token in ('!title176()', '!topPage176(page)', 'device&&!On176(G_home_device)', 'bar.topItem!=page.navigationItem',
              'title.bounds:label.frame', 'flexible=settings||device', 'settingsTitleWidth596(bar,title,textFrame)',
              'titleCapsuleFrame195(textFrame,textWidth,available,flexible)', 'glass.superview!=host',
              'wcgSearchStyleSurface573(', 'glass.userInteractionEnabled=NO', 'belowSubview:foreground'):
    assert token in sync,token
for name in ('WCSheetView','MultiDeviceCardView',
             'MultiDeviceActionButton','MMUIButton','WCActionSheet'):
    assert name in style, name
assert 'On176(G_home_device)&&groupRoomAllowed545()' in style
assert 'glass.userInteractionEnabled=NO' in style
assert 'insertSubview:glass belowSubview:content' in style
assert 'deviceLayoutIMP194(content,cmd);' in style and 'deviceWindowIMP194(content,cmd);' in style
assert '_card.backgroundColor=_saved' in style and 'deviceUnstyle194(content)' in style
assert 'deviceReconcile194(window,session)' in plugin and 'deviceRefresh194();' in plugin
for token in ('sendActionsForControlEvents:', 'sendAction:', 'performSelector:',
              'addGestureRecognizer:', 'hitTest:', 'addTarget:', 'setHidden:', 'NSTimer','CADisplayLink'):
    assert token not in style, token
edge=body(style,'void deviceEdgeApply196(')
release=body(style,'void deviceEdgeRelease196(')
for token in ('On176(G_global_background)', 'deviceAllowed194()', 'style.plates.count',
              'isKindOfClass:UIScrollView.class','@"WCSheetView"', 'root!=sheet.superview',
              'root.backgroundColor', 'sheet.backgroundColor', 'bar.window!=sheet.window',
              'bar.topItem!=owner.navigationItem', 'deviceTopOverlap196(', 'tableTopScrollEdge585(sheet)',
              'setScrollEdgeHidden585(effect,YES,&changed)&&changed', 'topScrollEdgeView196(sheet,i==0)',
              'reconcileSources(edge.muted,wanted)'):
    assert token in edge,token
for token in ('backgroundColor=', 'contentOffset=', 'contentInset=', 'addSubview:', 'bar.layer', 'bar.hidden='):
    assert token not in edge,token
assert 'edge.cards.anyObject' in release and 'restoreSources(edge.muted)' in release
assert 'setScrollEdgeHidden585(edge.effect,NO,' in release
assert 'deviceEdgeRelease196(self);' in style and 'deviceEdgeSync196(style,owner)' in style
assert 'return topScrollEdgeView196(table,YES);' in plugin
assert 'deviceEdge196 overlap=' in style
assert 'if(ownsCard&&_cleared' in style
assert '[previous restore];' in style and 'DeviceCardOwner196,style,OBJC_ASSOCIATION_RETAIN_NONATOMIC' in style
bind=body(style,'BOOL deviceBind194(')
for check in ['found.count!=3','!exit||!cancel||!prompt','exit.superview!=cancel.superview',
              'deviceQuestion194(labelText(prompt),labelText(style.deviceType))',
              'devicePosition194(face,sheet)','face.window!=sheet']:
    assert bind.index(check)<bind.index('clearSheetMaskPanel557('), check
assert 'clearSheetWatchCancel556(session,cancel)' in bind
assert 'openConfirmation194(session,sheet)' in bind
assert (plugin+style).count('openConfirmation194(session,')==2
assert 'self.device194?@"退出":@"清空聊天记录"' in plugin
assert 'containsPoint:p' in plugin and 'CGRectContainsPoint(confirm.bounds' in plugin
assert 'session.backdrop.device194&&hidden&&!session.dismissing' in plugin
assert 'clearSheetReleaseMasks557(session)' in plugin
assert 'base.windowScene!=sheet.windowScene' in style
assert 'live.deadline!=deadline' in style and 'CACurrentMediaTime()>style.deadline' in style

program=r"""
#include <assert.h>
#include <stddef.h>
#include <stdbool.h>
#include <math.h>
typedef bool BOOL;
typedef double CGFloat;
typedef unsigned long NSUInteger;
typedef struct {double x,y;} CGPoint;
typedef struct {double width,height;} CGSize;
typedef struct {CGPoint origin;CGSize size;} CGRect;
#define YES true
#define NO false
#define CGRectMake(x,y,w,h) ((CGRect){{x,y},{w,h}})
#define CGRectNull CGRectMake(INFINITY,INFINITY,0,0)
#define MIN fmin
#define MAX fmax
#define CGRectGetMinX(a) ((a).origin.x)
#define CGRectGetMinY(a) ((a).origin.y)
#define CGRectGetMidX(a) ((a).origin.x+(a).size.width/2)
#define CGRectGetMidY(a) ((a).origin.y+(a).size.height/2)
#define CGRectGetMaxX(a) ((a).origin.x+(a).size.width)
#define CGRectGetMaxY(a) ((a).origin.y+(a).size.height)
static CGRect CGRectInset(CGRect r,double x,double y){
    return CGRectMake(r.origin.x+x,r.origin.y+y,r.size.width-2*x,r.size.height-2*y);
}
static bool CGRectContainsRect(CGRect r,CGRect s){
    return CGRectGetMinX(r)<=CGRectGetMinX(s)&&CGRectGetMaxX(r)>=CGRectGetMaxX(s)&&
           CGRectGetMinY(r)<=CGRectGetMinY(s)&&CGRectGetMaxY(r)>=CGRectGetMaxY(s);
}
static bool CGRectIntersectsRect(CGRect a,CGRect b){
    return CGRectGetMinX(a)<CGRectGetMaxX(b)&&CGRectGetMinX(b)<CGRectGetMaxX(a)&&
        CGRectGetMinY(a)<CGRectGetMaxY(b)&&CGRectGetMinY(b)<CGRectGetMaxY(a);
}
""" + '\n'.join([
    body(plugin,'BOOL goodRect(CGRect r) {'), body(plugin,'CGRect titleCapsuleFrame195('),
    body(style,'BOOL deviceTopOverlap196('), body(plugin,'BOOL scrollEdgeFits196('),
    body(style,'NSUInteger deviceLoginFrames196('), body(style,'NSUInteger deviceLoginGroup260('), body(style,'BOOL deviceTiles194('),
    body(style,'CGRect deviceConfirmBox194(')
]) + r"""
int main(void) {
    // The visible strip starts at the sheet's top at 108pt, eight points under the bar.
    for(int width=320;width<=768;width++){
        CGRect root=CGRectMake(0,0,width,956),bar=CGRectMake(0,62,width,54);
        assert(deviceTopOverlap196(root,bar,CGRectMake(0,108,width,848)));
        assert(deviceTopOverlap196(root,bar,CGRectMake(0,116,width,840)));
        assert(!deviceTopOverlap196(root,bar,CGRectMake(0,0,width,956)));
        assert(!deviceTopOverlap196(root,bar,CGRectMake(16,108,width-32,848)));
        assert(!deviceTopOverlap196(root,bar,CGRectMake(0,124,width,832)));
        assert(!deviceTopOverlap196(root,bar,CGRectMake(0,108,width,48)));
        assert(!deviceTopOverlap196(root,bar,CGRectMake(0,NAN,width,848)));
        for(int offset=-16;offset<=64;offset++){
            CGRect viewport=CGRectMake(0,offset,width,848);
            assert(scrollEdgeFits196(viewport,CGRectMake(0,offset,width,48)));
            assert(!scrollEdgeFits196(viewport,CGRectMake(0,offset+800,width,48)));
            assert(!scrollEdgeFits196(viewport,CGRectMake(16,offset,width-32,48)));
            assert(!scrollEdgeFits196(viewport,CGRectMake(0,offset,width,848)));
            assert(!scrollEdgeFits196(viewport,CGRectNull));
        }
    }
    // The login card has a native green primary button and an optional import checkbox.
    CGRect loginArea=CGRectMake(16,124,408,782),primary=CGRectMake(128,754,184,48);
    CGRect cancel=CGRectMake(191.3333,834,57,48),check=CGRectMake(113.6667,719,213,23),plates[3];
    assert(deviceLoginFrames196(loginArea,primary,cancel,check,plates)==3);
    assert(CGRectContainsRect(plates[0],primary) && CGRectContainsRect(plates[2],check));
    assert(plates[0].size.width==190 && plates[0].size.height==54);
    assert(plates[1].size.width==89 && plates[1].size.height==44);
    assert(plates[2].size.width==237 && plates[2].size.height==31);
    assert(CGRectGetMidY(plates[1])==CGRectGetMidY(cancel));
    assert(CGRectGetMaxY(plates[2])+4<=CGRectGetMinY(plates[0]));
    assert(CGRectGetMaxY(plates[0])+4<=CGRectGetMinY(plates[1]));
    assert(deviceLoginFrames196(loginArea,primary,cancel,CGRectNull,plates)==2);
    assert(deviceLoginFrames196(loginArea,primary,cancel,CGRectMake(50,724,340,23),plates)==2);
    assert(!deviceLoginFrames196(loginArea,cancel,primary,check,plates));
    assert(!deviceLoginFrames196(loginArea,primary,primary,check,plates));
    assert(!deviceLoginFrames196(loginArea,CGRectNull,cancel,check,plates));
    assert(!deviceLoginFrames196(loginArea,primary,cancel,primary,plates));
    assert(!deviceLoginFrames196(loginArea,CGRectMake(16,754,184,48),cancel,check,plates));
    // 258 login: independent import and automatic login checkboxes. The
    // rounded glass is entirely behind the controls and stays off the buttons.
    CGRect both[]={CGRectMake(113.6667,684,213,23),CGRectMake(160,719,120,23)};
    CGRect flipped[]={both[1],both[0]},other[3];
    assert(deviceLoginGroup260(loginArea,primary,cancel,NULL,0,plates)==2);
    assert(deviceLoginGroup260(loginArea,primary,cancel,both,1,plates)==3);
    assert(deviceLoginGroup260(loginArea,primary,cancel,both,2,plates)==3);
    assert(deviceLoginGroup260(loginArea,primary,cancel,flipped,2,other)==3);
    for(int i=0;i<3;i++){
        assert(CGRectContainsRect(loginArea,plates[i]));
        assert(CGRectContainsRect(plates[i],other[i])&&CGRectContainsRect(other[i],plates[i]));
    }
    assert(CGRectContainsRect(plates[2],both[0])&&CGRectContainsRect(plates[2],both[1]));
    assert(fabs(plates[2].size.width-237)<.001&&plates[2].size.height==66);
    assert(CGRectGetMinY(plates[0])-CGRectGetMaxY(plates[2])==5);
    assert(!CGRectIntersectsRect(plates[1],plates[0]));
    assert(deviceLoginGroup260(loginArea,primary,cancel,both,3,plates)==2);
    CGRect invalid[]={both[0],primary};
    assert(!deviceLoginGroup260(loginArea,primary,cancel,invalid,2,plates));
    for(int y=580;y<=744;y++)for(int delta=0;delta<=65;delta++){
        CGRect rows[]={CGRectMake(113.6667,y,213,23),CGRectMake(160,y+delta,120,23)};
        NSUInteger n=deviceLoginGroup260(loginArea,primary,cancel,rows,2,plates);
        if(n==3){
            assert(CGRectContainsRect(plates[2],rows[0])&&CGRectContainsRect(plates[2],rows[1]));
            assert(!CGRectIntersectsRect(rows[0],rows[1]));
            assert(CGRectGetMaxY(plates[2])+4<=CGRectGetMinY(plates[0]));
            assert(CGRectContainsRect(loginArea,plates[2]));
        }else if(!n)assert(y+delta+23>751);
        else assert(n==2);
    }
    CGRect loginTitle=titleCapsuleFrame195(CGRectMake(-32,0,65,36),65,260,YES);
    assert(loginTitle.size.width==93 && CGRectGetMidX(loginTitle)==.5);
    // The 1 x 36 host is at (219 1/3, 66). Its label extends outside both edges.
    CGRect label=CGRectMake(-40,0,81,36),title=titleCapsuleFrame195(label,81,300,YES);
    assert(title.size.width==109 && title.size.height==36);
    assert(CGRectGetMidX(title)==.5 && CGRectGetMidY(title)==18);
    assert(CGRectGetMinX(title)+219.333>68+8 && CGRectContainsRect(title,label));
    for(int width=40;width<=196;width++){
        CGRect text=CGRectMake((1.-width)/2,6,width,24);
        CGRect fitted=titleCapsuleFrame195(text,width,200,YES);
        assert(CGRectGetMidX(fitted)==.5 && CGRectGetMidY(fitted)==18);
        assert(fitted.size.width<=200 && CGRectContainsRect(fitted,text));
    }
    assert(!goodRect(titleCapsuleFrame195(label,81,84,YES)));
    assert(!goodRect(titleCapsuleFrame195(label,81,100,NO)));
    assert(!goodRect(titleCapsuleFrame195(CGRectMake(0,0,1,0),81,300,YES)));
    CGRect area=CGRectMake(16,124,408,782),logout=CGRectMake(16,836,408,70);
    CGRect items[]={CGRectMake(40.333334,478.33334,124,83),CGRectMake(158,478.33334,124,83),
                    CGRectMake(275.333313,478.33334,124,83)},glass[5];
    assert(deviceTiles194(area,logout,items,3,glass));
    for(int i=0;i<3;i++){
        assert(glass[i].size.width==104 && glass[i].size.height==105);
        assert(CGRectGetMidX(glass[i])==CGRectGetMidX(items[i]));
        assert(!CGRectIntersectsRect(glass[i],glass[i+1]));
    }
    assert(glass[3].size.width==176 && glass[3].size.height==50);
    assert(CGRectGetMidY(glass[3])==871 && CGRectGetMidX(glass[3])==220);
    // The single iPad action has a double-width hit region. Fit the glyph
    // and label like one Windows tile, including while the sheet scrolls.
    for(int offset=0;offset<=16;offset++){
        CGRect card=CGRectMake(16,124-offset,408,782),exitRow=CGRectMake(16,836-offset,408,70);
        CGRect single[]={CGRectMake(96,478.33334-offset,248,83),CGRectMake(28,478.33334-offset,72,83)};
        assert(deviceTiles194(card,exitRow,single,1,glass));
        assert(glass[0].size.width==104 && glass[0].size.height==105);
        assert(CGRectGetMidX(glass[0])==220 && CGRectGetMidY(glass[0])==CGRectGetMidY(single[0]));
        assert(glass[1].size.width==176 && glass[1].size.height==50);
        assert(CGRectGetMidX(glass[1])==220 && CGRectGetMidY(glass[1])==871-offset);
        assert(!deviceTiles194(card,exitRow,single,2,glass));
        single[0].origin.x+=4;
        assert(!deviceTiles194(card,exitRow,single,1,glass));
        single[0]=CGRectMake(16,478-offset,408,83);
        assert(!deviceTiles194(card,exitRow,single,1,glass));
        single[0]=CGRectMake(96,750-offset,248,83);
        assert(!deviceTiles194(card,exitRow,single,1,glass));
    }
    assert(!deviceTiles194(area,logout,items,0,glass));
    assert(!deviceTiles194(area,logout,items,5,glass));
    items[1]=items[0];assert(!deviceTiles194(area,logout,items,3,glass));
    for(int w=320;w<=768;w++){
        for(int step=51;step<=90;step++){
            CGRect safe=CGRectMake(0,62,w,860),red,gray;
            double y=888-step;
            CGRect a=CGRectMake(0,y-25,w,50),b=CGRectMake(0,863,w,93);
            CGRect box=deviceConfirmBox194(safe,a,b,y,888,&red,&gray);
            assert(goodRect(box)&&CGRectContainsRect(safe,box));
            assert(CGRectContainsRect(box,red)&&CGRectContainsRect(box,gray));
            assert(CGRectContainsRect(a,red)&&CGRectContainsRect(b,gray));
            assert(red.size.height>=44&&gray.size.height>=44&&!CGRectIntersectsRect(red,gray));
            assert(!goodRect(deviceConfirmBox194(safe,b,a,888,y,&red,&gray)));
            assert(!goodRect(deviceConfirmBox194(safe,a,a,y,888,&red,&gray)));
            assert(!goodRect(deviceConfirmBox194(safe,a,b,y,NAN,&red,&gray)));
            assert(!goodRect(deviceConfirmBox194(safe,a,b,y+8,888,&red,&gray)));
            assert(!goodRect(deviceConfirmBox194(safe,a,b,y,912,&red,&gray)));
        }
    }
}
"""
with tempfile.TemporaryDirectory() as d:
    path=Path(d)/'check'
    subprocess.run(['cc','-std=c11','-Wall','-Wextra','-Werror','-x','c','-','-lm','-o',str(path)],
                   input=program,text=True,check=True)
    subprocess.run([str(path)],check=True)
print('PASS top seam across 449 widths and 81 offsets, login with zero, one or two checks and 10,890 option layouts, centered device title, 3 Windows tiles or 1 iPad tile and logout pill. 17,960 action geometries plus negative cases.')
for source in sys.argv[1:]:
    trace=Path(source).read_text()
    assert 'chatClass=MultiDeviceManageViewController' in trace
    offset=float(re.search(r'WCSheetView rect=.*?bounds=\{\{0, ([-.\d]+)\}',trace)[1])
    confirmation='MultiDeviceCardLoginContentView rect=' in trace
    fixtures=[('WCCustomNavigationBar',(0,62,440,54)),('WCSheetView',(0,108,440,848)),
              ('MMTitleView',(219.333,66,1,36)),('MultiDeviceCardView',(16,124-offset,408,782))]
    if confirmation:
        fixtures.extend([('MultiDeviceCardLoginContentView',(16,124-offset,408,782)),
                         ('MMUILabel',(187.333,66,65,36)),('FixTitleColorButton',(128,754-offset,184,48)),
                         ('UIButton',(191.333,834-offset,57,48))])
        paired='WCAgreementCheckBox rect={{160,' in trace
        if paired:
            fixtures.extend([('WCAgreementCheckBox',(113.667,684-offset,213,23)),
                             ('WCAgreementCheckBox',(160,719-offset,120,23))])
        else:
            fixtures.append(('WCAgreementCheckBox',(113.667,719-offset,213,23)))
    else:
        fixtures.extend([('MultiDeviceCardManageContentView',(16,124-offset,408,782)),
                         ('MMUILabel',(179.333,66,81,36)),('MMUIButton',(16,836-offset,408,70))])
        actions=set(re.findall(r'MultiDeviceActionButton rect=([^ ]+)',trace))
        if len(actions)==1:
            fixtures.extend([('MultiDeviceActionButton',(96,478.33-offset,248,83)),
                             ('UIImageView',(192,478.33-offset,56,56)),
                             ('UIButtonLabel',(96,542.33-offset,248,19))])
        else:
            fixtures.extend([('MultiDeviceActionButton',(40.33,478.33-offset,124,83)),
                             ('MultiDeviceActionButton',(158,478.33-offset,124,83)),
                             ('MultiDeviceActionButton',(275.33,478.33-offset,124,83))])
    for name,coords in fixtures:
        matches=re.findall(r'\b'+name+r' rect=\{\{([.\d]+), ([.\d]+)\}, \{([.\d]+), ([.\d]+)\}\}',trace)
        assert any(all(abs(float(n)-c)<.01 for n,c in zip(m,coords)) for m in matches),name
    if '0.5.196 diagnostic' in trace:
        assert 'deviceEdge196 overlap=' in trace, 'Edge handling inactive. Check background and device preferences.'
    if 'deviceEdge196 overlap=' in trace:
        if confirmation:
            assert 'deviceLogin196 plates=3 rounded=1 edge=1' in trace
        assert 'deviceEdge196 overlap=8.00' in trace
        for line in trace.splitlines():
            if 'ScrollEdgeEffectView' in line and 'rect={{0, 108}, {440, 48}}' in line:
                assert any(t in line for t in ['hidden=1','alpha=0.00','layerOpacity=0.00']), 'Visible sheet edge'
    else:
        assert 'UIKit.ScrollEdgeEffectView rect={{0, 108}, {440, 48}}' in trace
        assert 'ScrollEdgeEffectView12BackdropView rect={{0, 108}, {440, 48}}' in trace
    print(f'Device trace matches. Login={confirmation}. Sheet offset {offset:g} pt. Navigation overlap 8 pt.')
