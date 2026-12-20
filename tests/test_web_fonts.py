"""Run the exact embedded font scripts on offline fixtures using WebKit/Chromium.
Usage: python tests/test_web_fonts.py [--webkit | --chromium] --collection FILE.ttc
The default run needs a C compiler, Python and Node but no browser or font fixture.
"""
import argparse
import base64
import json
from pathlib import Path
import re
import subprocess
import tempfile

root = Path(__file__).resolve().parents[1]
reader = (root/'WCDFontWeb.inc').read_text()
fonts = (root/'WCDFonts.inc').read_text()
main = (root/'Tweak.m').read_text()
assert 'WCD183ReaderPage(page);' in main
assert 'WCD183RefreshReaders();' in fonts and 'WCD183InstallReader();' in fonts
assert 'original(web,selector);' in reader and reader.count('original(web,selector);')==1
assert 'NSClassFromString(@"YYWKWebView")' in reader
assert 'inContentWorld:WCD183World()' in reader and 'worldWithName:' in reader
assert all(x not in reader for x in ('setNavigationDelegate:', 'addScriptMessageHandler:', 'pageWorld',
                                     'innerHTML', 'document.cookie', 'localStorage', 'fetch(', 'XMLHttpRequest'))
assert 'atomic_load(&WCD182Revision)' in reader and '[reader current:token]' in reader
assert 'font183 webHook=' in reader and 'WCD183Report()' in main
assert 'removeObserver:self' in reader and 'WCD183StopJS' in reader

def extract(name):
    raw=reader.split('WCD183'+name+'JS=WCD183JS(',1)[1].split('\n);',1)[0]
    compiled=subprocess.run(['cc','-E','-P','-x','c','-'],input='#define JS(...) #__VA_ARGS__\nJS('+raw+'\n)\n',
                            capture_output=True,text=True,check=True).stdout
    return json.loads(compiled)

start,begin,part,stop=map(extract,('Start','Begin','Part','Stop'))
assert 'WKUserScriptInjectionTimeAtDocumentStart' in reader and 'forMainFrameOnly:YES' in reader
assert 'message.frameInfo.mainFrame' in reader and 'message.webView' in reader
assert 'addScriptMessageHandlerWithReply:pulse contentWorld:WCD183World()' in reader
assert 'removeScriptMessageHandlerForName:' in reader and 'removeAllUserScripts' not in reader
assert 'estimatedProgress<' not in reader and '!document.body' not in begin
assert 'signal.postMessage(1)' in start and 'setTimeout(end,650)' in start
assert 'payload' not in start and 'document.documentElement' in begin
assert 'new FontFace(' in begin and 'document.fonts.delete' in begin and 'new MutationObserver(' in begin
assert 's.token!==token' in part and 's.document!==document' in part
assert 's.token===token' in stop
assert 'data:font' not in begin+part and 'font-size' not in begin and 'font-weight' not in begin
subprocess.run(['node','-e','for (let s of process.argv.slice(1)) new (async()=>{}).constructor(s);',
                start,begin,part,stop],check=True)

fixture=r'''
#include "WCDFontSFNT.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
int main(int argc, char **argv){
    uint8_t fake[64]={'t','t','c','f'},dst[64];
    WCD183Write32(fake+4,0x10000);WCD183Write32(fake+8,1);WCD183Write32(fake+12,16);
    WCD183Write32(fake+16,0x10000);fake[21]=1;
    memcpy(fake+28,"head",4);
    WCD183Write32(fake+36,44);WCD183Write32(fake+40,19);
    for(unsigned i=0;i<63;i++) assert(!WCD183FirstFace(fake,i,NULL,0));
    size_t n=WCD183FirstFace(fake,sizeof fake,NULL,0);
    assert(n==48);
    for(unsigned i=0;i<n;i++)assert(!WCD183FirstFace(fake,sizeof fake,dst,i));
    assert(WCD183FirstFace(fake,sizeof fake,dst,n)==n);
    assert(WCD183Read32(dst+20)==28);
    uint32_t sum=0;
    for(size_t i=0;i<n;i+=4)sum+=WCD183Read32(dst+i);
    assert(sum==0xb1b0afbaU);
    for(unsigned i=0;i<4;i++){
        unsigned field=(unsigned[]){8,12,36,40}[i];
        uint32_t old=WCD183Read32(fake+field);
        WCD183Write32(fake+field,UINT32_MAX);assert(!WCD183FirstFace(fake,sizeof fake,NULL,0));
        WCD183Write32(fake+field,old);
    }
    if(argc!=3)return 0;
    FILE *in=fopen(argv[1],"rb");assert(in);
    assert(!fseek(in,0,SEEK_END));long len=ftell(in);rewind(in);assert(len>0);
    uint8_t *raw=malloc(len);assert(raw&&fread(raw,1,len,in)==(size_t)len);fclose(in);
    n=WCD183FirstFace(raw,len,NULL,0);assert(n>0);
    uint8_t *out=malloc(n);assert(out&&WCD183FirstFace(raw,len,out,n)==n);
    FILE *o=fopen(argv[2],"wb");assert(o&&fwrite(out,1,n,o)==n);
    fclose(o);free(raw);free(out);return 0;
}
'''
html="""<!doctype html><html lang="zh-CN">
<head><meta charset="utf-8"><style>
body { font-family:sans-serif; } #js_content p {font: 18px/27px sans-serif;}
#js_content span {font-family: sans-serif !important;}
.iconfont {font-family: fixtureIcons !important}
</style></head><body><article id="js_article"><h1 id="activity-name">春日的信</h1>
<div id="js_content"><p id="sample">读一首诗，去远方。<span id="nest">中文标题</span>
<b id="strong" style="font-family: serif !important; color:#328354">第二段</b></p>
<code style="font-family:monospace">1+1</code><span class="iconfont" style="font-family:fixtureIcons!important">◆</span>
<img alt="封面"></div></article><footer><button>关注</button><div>喜欢</div></footer></body></html>"""
def invoke(page,script,**args):
    return page.evaluate("async ({"+','.join(args)+"})=>{"+script+"}",args)

def run_browser(engine,face):
    from playwright.sync_api import sync_playwright
    with sync_playwright() as pw:
        selected=getattr(pw,engine)
        exe=selected.executable_path
        if engine=='chromium' and not Path(exe).exists():
            exe='/usr/bin/chromium'
        browser=selected.launch(executable_path=exe,headless=True)
        page=browser.new_page(viewport={'width':440,'height':956})
        errors=[]
        page.on('pageerror',lambda error: errors.append(str(error)))
        page.set_content(html)
        page.evaluate("""()=>{let root=document.querySelector('#js_content');for(let i=0;i<300;i++){
          const p=document.createElement("p");p.textContent="中文段落";root.appendChild(p)
        }}""")
        family=lambda query: page.locator(query).first.evaluate("el=>getComputedStyle(el).fontFamily")
        props=lambda:page.locator('#strong').evaluate("el=>{let s=getComputedStyle(el);return [s.color,s.fontSize,s.fontWeight,s.lineHeight]}")
        raster=lambda:page.evaluate("""()=>{let c=document.createElement("canvas");c.width=180;c.height=56;
            let t=c.getContext("2d"); t.font="32px "+getComputedStyle(document.querySelector("#sample")).fontFamily;
            t.fillText("阅读中文 Aa",1,36);return c.toDataURL()}""")
        original=raster()
        attributes=props()
        before=[family(q) for q in ('#nest','code','.iconfont','#strong','button')]
        assert invoke(page,begin,revision=1,token='a')=='begin'
        assert invoke(page,part,token='a',offset=0,total=8,payload='YWJj')=='next'
        assert invoke(page,stop,token='a')=='stopped'
        assert invoke(page,part,token='a',offset=3,total=8,payload='YWJj')=='stale'
        assert invoke(page,begin,revision=2,token='b')=='begin'
        assert invoke(page,part,token='b',offset=0,total=3,payload='YWJj')=='failed'
        assert family('#strong')==before[3]
        assert invoke(page,begin,revision=3,token='c')=='begin'
        for i in range(0,len(face),768*1024):
            piece=face[i:i+768*1024]
            status=invoke(page,part,token='c',offset=i,total=len(face),payload=base64.b64encode(piece).decode())
            assert status==('next' if i+len(piece)<len(face) else 'applied'),(status,errors)
        print(engine,browser.version,len(face),'bytes',status,flush=True)
        assert page.evaluate('document.fonts.check("18px WCDGlass117Text183","阅读中文")')
        assert original!=raster(),'Custom glyphs not rendered'
        assert attributes==props()
        for query in ['#activity-name','#sample','#strong','button','footer div','#nest']:
            assert 'WCDGlass117Text183' in family(query),(query,family(query))
        assert before[1]==family('code') and before[2]==family('.iconfont')
        page.evaluate("""()=>{const p=document.createElement("p");p.id="added";p.style.setProperty("font-family","serif","important");
            p.textContent="延迟加载";document.querySelector("#js_content").appendChild(p)}""")
        assert 'WCDGlass117Text183' in family('#added')
        page.evaluate("()=>{window.moved=document.getElementById('added');window.moved.remove()}")
        assert page.evaluate("()=>window.moved.style.fontFamily")=='serif'
        page.evaluate("()=>{document.body.appendChild(window.moved)}")
        assert 'WCDGlass117Text183' in family('#added')
        assert invoke(page,begin,revision=3,token='d')=='kept'
        assert invoke(page,begin,revision=0,token='e')=='removed'
        assert original==raster()
        assert before==[family(q) for q in ('#nest','code','.iconfont','#strong','button')]
        assert 'WCDGlass117Text183' not in family('#added')
        # Offline main-frame reproduction. Validate before body exists, while
        # the font is arriving, and on timeout/removal/error, without a network.
        page.set_content(html)
        setup=start
        page.evaluate("""()=>{window.webkit={messageHandlers:{wcdFontReady299:{
          postMessage:n=>Promise.resolve(n===1)}}};}""")
        check=lambda:page.locator('#sample').evaluate("el=>getComputedStyle(el).webkitTextFillColor")
        normal=check()
        invoke(page,setup)
        assert check()!=normal
        assert invoke(page,begin,revision=7,token='pre')=='begin'
        assert invoke(page,part,token='pre',offset=0,total=3,payload='YWJj')=='failed'
        assert check()==normal
        invoke(page,setup)
        assert check()!=normal
        page.evaluate("()=>dispatchEvent(new Event('pagehide'))")
        assert check()==normal
        invoke(page,setup)
        page.wait_for_function("()=>!globalThis.__wcd299",timeout=2000)
        assert check()==normal
        page.evaluate("()=>{window.hold=document.body;hold.remove()}")
        assert invoke(page,begin,revision=9,token='early')=='begin'
        page.evaluate("()=>document.documentElement.appendChild(hold)")
        for i in range(0,len(face),768*1024):
            piece=face[i:i+768*1024]
            if i+len(piece)==len(face):
                invoke(page,setup)
                assert check()!=normal
            status=invoke(page,part,token='early',offset=i,total=len(face),payload=base64.b64encode(piece).decode())
        assert check()==normal
        assert status=='applied' and 'WCDGlass117Text183' in family('#sample')
        assert invoke(page,begin,revision=0,token='off')=='removed'
        assert check()==normal
        print("PASS document before body, first paint, failure, pagehide, timeout, removal")
        assert not errors,errors
        browser.close()

if __name__=='__main__':
    ap=argparse.ArgumentParser()
    ap.add_argument('--webkit',action='store_true')
    ap.add_argument('--chromium',action='store_true')
    ap.add_argument('--collection',type=Path)
    ap.add_argument('--font',type=Path)
    args=ap.parse_args()
    with tempfile.TemporaryDirectory() as tmp:
        exe=Path(tmp)/'check'
        subprocess.run(['cc','-std=c11','-Wall','-Wextra','-Werror','-O2','-I',str(root),
                        '-x','c','-','-o',str(exe)],input=fixture,text=True,check=True)
        subprocess.run([exe],check=True)
        print('PASS embedded scripts, isolated reader guards, collection bounds, offsets and checksum.')
        if args.collection:
            path=Path(tmp)/'face.otf'
            subprocess.run([exe,args.collection,path],check=True)
        else:
            path=args.font
        for engine in ['webkit','chromium']:
            if getattr(args,engine):
                assert path,'--collection or --font is needed'
                run_browser(engine,path.read_bytes())
