"""Run the actual timeline geometry on generated inputs and optional device trees."""
from pathlib import Path
import os, re, subprocess, sys, tempfile
root=Path(__file__).resolve().parents[1]
main=(root/'Tweak.m').read_text()
mom=(root/'WCDMoments341.inc').read_text()
sticker=(root/'WCDSticker340.inc').read_text()
for marker in ['sticker341 hidden=', 'moments342 tags=', 'momentJoin341(card.comments342,part,row)',
               'momentsSync341(state,backdrop?groups:nil)', 'plane.bounds=supportBounds',
               'momentReuse341(state,cell)', '[capsule bind341:web.scrollView]', 'card.brokenComments342=!goodRect(card.comments342)']:
    assert marker in main+mom,marker
for marker in ['momentTag341(', 'momentDots341(', 'momentShareSize341(', 'WCContentItemViewTemplateNews',
               'Music', 'Fav', 'Image', 'Grid', 'Video', 'Finder', 'WCTimeLineOperateButtonView',
               'RichTextView', 'if(!outer.superview', 'groupRoomNoExistingGlass545(action,icon,16)',
               'MomentLikes342,like,back.reactionPlane341', 'MomentReplies341,outer,back.reactionPlane341', 'On176(G_moments_reply)',
               'updatePlates642:', 'removeObjectForKey:', 'momentRegions342(likes,group.brokenComments342?', 'momentsClear341(state)']:
    assert marker in mom,marker
for retired in ['WCOperateFloatView', 'momentMenu341', 'momentFloatLayout341', 'priorMomentFloat341',
                'menu341', 'nativeMenu341', 'reactions341', 'split341']:
    assert retired not in main+mom,retired
for marker in ['UIKeyboardWillHideNotification', 'UIKeyboardDidHideNotification','UIGestureRecognizerStateBegan',
               'UIGestureRecognizerStateEnded','UIGestureRecognizerStateCancelled','[self track341:nil]',
               'material.layer.cornerRadius=radius','[self bind341:nil]','v.hidden=YES', 'old.hidden=NO']:
    assert marker in sticker, marker
for key in ['addObserver:', 'removeObserver:']:
    assert sticker.count(key+'self forKeyPath:@"hidden"')==1
for avoid in ['CADisplayLink','dispatch_after','setContentOffset:', '.delegate=', 'setImage:', '.text=', 'addGestureRecognizer:']:
    assert avoid not in mom+sticker,avoid
assert 'UIGestureRecognizerStateChanged' not in sticker
c=r'''
#include <math.h>
#include <stdbool.h>
#include <assert.h>
typedef bool BOOL;
typedef double CGFloat;
typedef struct{struct{double x,y;} origin;struct{double width,height;} size;} CGRect;
#define MIN fmin
#define R(x,y,w,h) ((CGRect){{x,y},{w,h}})
#define CGRectZero R(0,0,0,0)
#define CGRectGetMinX(r) ((r).origin.x)
#define CGRectGetMinY(r) ((r).origin.y)
#define CGRectGetMaxX(r) ((r).origin.x+(r).size.width)
#define CGRectGetMaxY(r) ((r).origin.y+(r).size.height)
#define CGRectGetMidX(r) ((r).origin.x+(r).size.width/2)
#define CGRectGetMidY(r) ((r).origin.y+(r).size.height/2)
static CGRect CGRectInset(CGRect r,double x,double y){
    return R(r.origin.x+x,r.origin.y+y,r.size.width-2*x,r.size.height-2*y);
}
static bool CGRectContainsRect(CGRect a,CGRect b){
    return a.origin.x<=b.origin.x && a.origin.y<=b.origin.y && CGRectGetMaxX(a)>=CGRectGetMaxX(b)&&CGRectGetMaxY(a)>=CGRectGetMaxY(b);
}
static CGRect CGRectIntersection(CGRect a,CGRect b){
    double x=fmax(a.origin.x,b.origin.x),y=fmax(a.origin.y,b.origin.y);
    return R(x,y,fmin(CGRectGetMaxX(a),CGRectGetMaxX(b))-x,fmin(CGRectGetMaxY(a),CGRectGetMaxY(b))-y);
}
static CGRect CGRectUnion(CGRect a,CGRect b){
    double x=fmin(a.origin.x,b.origin.x),y=fmin(a.origin.y,b.origin.y);
    return R(x,y,fmax(CGRectGetMaxX(a),CGRectGetMaxX(b))-x,fmax(CGRectGetMaxY(a),CGRectGetMaxY(b))-y);
}
'''
c+=re.search(r'static BOOL goodRect\(CGRect r\) \{.*?\n}',main,re.S)[0]
c+='''
#include "WCDMomentGeometry341.h"
int main(void){
    for(int w=320;w<=1024;w++) {
        CGRect post=R(0,0,w-18,385),action=R(w-62,341,44,44),tag=R(135,351,100,24);
        assert(goodRect(momentTag341(post,tag,action,true)));
        assert(!goodRect(momentTag341(post,R(76,22,70,27),action,false)));
        assert(goodRect(momentTag341(post,R(76,317,113,24),action,false)));
        assert(!goodRect(momentTag341(post,R(135,351,w-155,24),action,true)));
        assert(!goodRect(momentTag341(post,tag,CGRectZero,true)));
        assert(momentShareSize341(post,R(76,55,w-100,59)));
        assert(!momentShareSize341(post,R(76,55,46,46)));
        assert(!momentShareSize341(post,R(76,55,223,223)));
        CGRect dots=momentDots341(action,R(w-56,353,32,20));
        assert(dots.size.width==38&&dots.size.height==26);
        assert(!goodRect(momentDots341(action,R(w-56,333,32,20))));
        CGRect prior=R(76,20,w-100,38),row=R(0,58,w,40);
        assert(!goodRect(momentJoin341(prior,R(76,62,w-100,30),row)));
        assert(!goodRect(momentJoin341(prior,R(92,58,w-115,30),row)));
        assert(momentJoin341(prior,R(76,58,w-100,35),row).size.height==73);
        CGRect card=R(15,0,w-30,250),replies=R(76,58,w-100,104);
        WCDMomentRegions342 b=momentRegions342(prior,replies,card);
        assert(b.likes.size.height==36 && b.comments.size.height==102);
        assert(b.likes.origin.y==20 && CGRectGetMaxY(b.comments)==162);
        assert(b.comments.origin.y-CGRectGetMaxY(b.likes)==4);
        assert(b.likes.origin.x==76 && b.comments.size.width==w-100);
        b=momentRegions342(prior,CGRectZero,card);
        assert(b.likes.size.height==38 && !goodRect(b.comments));
        b=momentRegions342(CGRectZero,replies,card);
        assert(!goodRect(b.likes) && b.comments.size.height==104);
        b=momentRegions342(prior,R(76,66,w-100,104),card);
        assert(b.likes.size.height==38 && b.comments.size.height==104);
        b=momentRegions342(prior,R(76,57.5,w-100,104),card);
        assert(b.comments.origin.y-CGRectGetMaxY(b.likes)==4);
        b=momentRegions342(prior,R(76,42,w-100,104),card);
        assert(goodRect(b.likes) && !goodRect(b.comments));
        b=momentRegions342(prior,replies,R(15,72,w-30,60));
        assert(!goodRect(b.likes) && b.comments.origin.y==72 && b.comments.size.height==60);
        b=momentRegions342(prior,replies,R(15,0,w-30,68));
        assert(b.likes.size.height==38 && !goodRect(b.comments));
        b=momentRegions342(R(76,NAN,w-100,38),replies,card);
        assert(!goodRect(b.likes) && b.comments.size.height==104);
        b=momentRegions342(prior,replies,CGRectZero);
        assert(!goodRect(b.likes) && !goodRect(b.comments));
    }
    assert(!goodRect(momentDots341(R(0,0,44,44),R(NAN,12,32,20))));
'''
for path in sys.argv[1:]:
    log=Path(path).read_text()
    if 'chatClass=NewEmoticonSearchViewController' in log:
        assert 'sticker340 capsule=1 radius=20.17 covers=2 watching=1 band=30.00' in log
        assert re.search(r'WCDStickerCapsule340 rect=.*?clips=1 corner=20.2',log)
        assert re.search(r'WCGlassEffectView rect=.*?416, 40.*?hidden=0 alpha=1.00 layerOpacity=0.00.*?mask=CALayer',log)
        assert 'offset=50.0' in log
        print('340: rounded wrapper, visible native sibling with zero layer opacity, offset 50')
        continue
    assert 'chatClass=WCTimeLineViewController' in log
    tree=max(re.split(r'^(?:TOP|BOTTOM) TREE',log,flags=re.M),key=lambda t:(
        'WCContentItemViewTemplateNews rect=' in t, t.count('WCTimeLineCellView rect='),t.count('WCCommentViewFB rect=')))
    nodes={}
    for i,par,name,xy,wh in re.findall(r'^(\d+) parent=(\d+) depth=\d+ (\S+) rect=\{\{(.*?)\}, \{(.*?)\}\}',tree,re.M):
        nodes[i]=(par,name,tuple(map(float,(xy+','+wh).split(','))))
    def rect(r):
        return 'R('+','.join(map(str,r))+')'
    def kids(i):
        return [(j,n,r) for j,(p,n,r) in nodes.items() if p==i]
    counts=[0,0,0,0,0]
    comments=[]
    for i,(par,n,r) in nodes.items():
        if n=='WCTimeLineCellView':
            action=next((v for j,k,v in kids(i) if k=='WCTimeLineOperateButtonView'),None)
            if not action:continue
            for j,cls,b in kids(i):
                if cls=='WCTimeLineOperateButtonView':
                    for _,k,ic in kids(j):
                        if k!='UIImageView':continue
                        c+=f'assert(goodRect(momentDots341({rect(b)},{rect(ic)}))=={int(ic[2]>0)});\n'
                        counts[0]+=ic[2]>0
                if cls in ('InteractionLabel','UrlLabel'):
                    inline=cls=='InteractionLabel'
                    expected=inline or b[1]-r[1]>44
                    c+=f'assert(goodRect(momentTag341({rect(r)},{rect(b)},{rect(action)},{int(inline)}))=={int(expected)});\n'
                    counts[1]+=expected
                if cls=='WCContentItemViewTemplateNews':
                    counts[2]+=1
                    c+=f'assert(momentShareSize341({rect(r)},{rect(b)}));\n'
        if n=='WCTimeLineCommentCellView':
            for j,cls,b in kids(i):
                if cls=='WCCommentViewFB' or any(k=='RichTextView' for _,k,_ in kids(j)):
                    comments.append((b[1],r,b,cls!='WCCommentViewFB'))
    groups=[]
    last=-10000
    for y,r,b,is_like in sorted(comments):
        if not groups or is_like or abs(y-last)>1.5:
            groups.append([])
        groups[-1].append((r,b,is_like))
        last=y+b[3]
    for group in groups:
        has_like=group[0][2]
        has_comments=not group[-1][2]
        counts[3]+=has_like
        counts[4]+=has_comments
        c+='{ CGRect likes=CGRectZero,merged=CGRectZero;\n'
        for r,b,is_like in group:
            kind='likes' if is_like else 'merged'
            c+=f'{kind}=momentJoin341({kind},{rect(b)},{rect(r)});assert(goodRect({kind}));\n'
        c+='WCDMomentRegions342 boxes=momentRegions342(likes,merged,R(-5000,-50000,10000,100000));\n'
        c+=f'assert(goodRect(boxes.likes)=={int(has_like)} && goodRect(boxes.comments)=={int(has_comments)});\n'
        if has_like and has_comments:
            c+='assert(fabs(CGRectGetMinY(boxes.comments)-CGRectGetMaxY(boxes.likes)-4)<.001);\n'
            c+='assert(fabs(CGRectGetMaxY(boxes.comments)-CGRectGetMaxY(merged))<.001);\n'
        else:
            c+='assert(boxes.likes.size.height==likes.size.height && boxes.comments.size.height==merged.size.height);\n'
        if 'reactions=2 nativeMenu=1 menu=0' in log and len(group)==4:
            c+='assert(fabs(boxes.likes.size.height-36)<.01 && fabs(boxes.comments.size.height-102)<.01);\n'
        c+='}\n'
    if 'reactions=2 nativeMenu=1 menu=0' in log:
        assert counts[3:]==[2,1] and sorted(map(len,groups))==[1,4]
        assert any(k=='WCGlassEffectView' and abs(box[2]-r[2])<1 and abs(box[3]-r[3])<1
                   for i,(_,n,r) in nodes.items() if n=='WCOperateFloatView'
                   for j,cls,_ in kids(i) if cls=='UIImageView' for _,k,box in kids(j))
    print('device dots, labels, shares, likes, comments',counts)
c+='}\n'
with tempfile.TemporaryDirectory() as tmp:
    exe=str(Path(tmp)/'moments341')
    subprocess.run([os.environ.get('CC','cc'),'-std=c11','-Wall','-Werror','-I',str(root),'-x','c','-','-lm','-o',exe],input=c,text=True,check=True)
    subprocess.run([exe],check=True)
print('PASS 342 sticker first pan, native menu, separate likes and comments, 705 widths and captures',len(sys.argv)-1)
