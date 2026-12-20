// Typography for WeChat's in-app browser. No navigation delegate replacement,
// network loads, document reloads or scripts in the page world. A document-start
// pulse carries only a constant in our own isolated world, never page data.
#import "WCDFontSFNT.h"

#define WCD183JS(...) @#__VA_ARGS__

// One transfer per main-frame document and font revision. Only the isolated
// content world holds the temporary bytes. FontFace receives an ArrayBuffer,
// never a file path, data URL or inline stylesheet containing the font.
// The document can be on screen well before body/estimatedProgress is ready.
// Suppress just article glyph paint until the real FontFace and cascade are
// installed. No whole-webview fade, page mutation or timer on ordinary sites.
static NSString *const WCD183StartJS=WCD183JS(
    (()=>{
        const signal=globalThis.webkit?.messageHandlers?.wcdFontReady299;
        if(!signal||!document.documentElement||!globalThis.FontFace||!document.fonts||
           !["text/html","application/xhtml+xml"].includes(document.contentType))return;
        const answer=signal.postMessage(1);
        if(globalThis.__wcd299||
           globalThis.__wcd183?.face||!CSSStyleSheet.prototype.replaceSync||
           !("adoptedStyleSheets" in document))return;
        const mask=new CSSStyleSheet();
        mask.replaceSync(":is(#js_article,#js_content,#activity-name,#js_name,.rich_media_area_primary,.rich_media_content,.rich_media_title,article h1,article p):not([contenteditable]){-webkit-text-fill-color:transparent!important;text-shadow:none!important;}");
        document.adoptedStyleSheets=[...document.adoptedStyleSheets,mask];
        const end=()=>{
            clearTimeout(timer);
            document.adoptedStyleSheets=document.adoptedStyleSheets.filter(x=>x!==mask);
            removeEventListener("pagehide",end);
            if(globalThis.__wcd299===end)delete globalThis.__wcd299;
        };
        const timer=setTimeout(end,650);
        globalThis.__wcd299=end;
        addEventListener("pagehide",end,{once:true});
        answer.then(active=>{if(!active)end();},end);
    })();
);

static NSString *const WCD183BeginJS=WCD183JS(
    const old=globalThis.__wcd183;
    if(!revision){
        if(old)old.remove();
        globalThis.__wcd299?.();
        return "removed";
    }
    if(!document.documentElement)return "wait";
    if(!["text/html","application/xhtml+xml"].includes(document.contentType))return "skip";
    if(old&&old.document===document&&old.revision===revision&&old.face&&
       document.fonts.has(old.face)&&old.visible()){globalThis.__wcd299?.();return "kept";}
    if(old)old.remove();
    if(!globalThis.FontFace||!document.fonts)return "unsupported";
    const s={token,revision,document,offset:0,bytes:null,face:null,sheet:null,node:null,watch:null};
    globalThis.__wcd183=s;
    const name="WCDGlass117Text183";
    const family=name+", -apple-system, BlinkMacSystemFont, sans-serif";
    const protect="svg,math,canvas,video,audio,picture,script,style,noscript,pre,code,kbd,samp,textarea,select,input[type=password],[contenteditable]:not([contenteditable=false]),[role=img],[data-icon],.icon,[class*=iconfont i],[class^=icon- i],[class*=' icon-' i],[class*=weui-icon i],[class*=material-symbol i],[class*=material-icon i],[class*=emoji i],[style*=iconfont i],[style*=symbol i],[style*=monospace i]";
    const omit=":not("+protect+",:is("+protect+") *)";
    const targets=":is(#js_content,#activity-name,#js_name,body,article,section,header,footer,main,nav,aside,div,p,span,a,em,strong,b,i,u,s,small,big,font,mark,del,ins,q,cite,sub,sup,h1,h2,h3,h4,h5,h6,figcaption,blockquote,li,ul,ol,dt,dd,table,tr,th,td,time,button,label,summary,input[type=text],input[type=search])";
    const css=":root:is(html,#js_article) "+targets+omit+"{font-family:"+family+" !important;}";
    const saved=new Map();
    const force=el=>{
        const st=el.style;
        if(!st||st.getPropertyPriority("font-family")!=="important")return;
        const value=st.getPropertyValue("font-family");
        if(!value||value.includes(name)||!el.matches(targets+omit))return;
        saved.set(el,value);
        st.setProperty("font-family",name+", "+value,"important");
    };
    const visit=root=>{
        if(root.nodeType!==1)return;
        force(root);
        root.querySelectorAll("[style*='font' i][style*='important' i]").forEach(force);
    };
    const restore=(el,value)=>{
        if(el.style.getPropertyValue("font-family").startsWith(name+","))
            el.style.setProperty("font-family",value,"important");
    };
    s.visible=()=>s.sheet?document.adoptedStyleSheets.includes(s.sheet):!!s.node?.isConnected;
    s.remove=()=>{
        s.watch?.disconnect();
        if(s.sheet)document.adoptedStyleSheets=document.adoptedStyleSheets.filter(x=>x!==s.sheet);
        s.node?.remove();
        for(const [el,value] of saved)restore(el,value);
        saved.clear();
        if(s.face)document.fonts.delete(s.face);
        s.bytes=null;
        if(globalThis.__wcd183===s)delete globalThis.__wcd183;
    };
    s.install=async()=>{
        const f=new FontFace(name,s.bytes.buffer);
        s.bytes=null;
        await f.load();
        if(globalThis.__wcd183!==s||s.document!==document)return "stale";
        s.face=f;
        document.fonts.add(f);
        if("adoptedStyleSheets" in document&&globalThis.CSSStyleSheet&&CSSStyleSheet.prototype.replaceSync){
            const sheet=new CSSStyleSheet();
            sheet.replaceSync(css);
            if(!sheet.cssRules.length)throw Error("style");
            document.adoptedStyleSheets=[...document.adoptedStyleSheets,sheet];
            s.sheet=sheet;
        }else{
            s.node=document.createElement("style");
            s.node.textContent=css;
            (document.head||document.documentElement).appendChild(s.node);
            if(!s.node.sheet)throw Error("style");
        }
        visit(document.documentElement);
        s.watch=new MutationObserver(changes=>{
            let removed=false;
            for(const change of changes){
                if(change.type==="attributes")force(change.target);
                else {
                    if(change.removedNodes.length)removed=true;
                    change.addedNodes.forEach(visit);
                }
            }
            if(removed)for(const [el,value] of saved){
                if(el.isConnected&&el.ownerDocument===document)continue;
                restore(el,value);
                saved.delete(el);
            }
        });
        s.watch.observe(document.documentElement,{childList:true,subtree:true,attributes:true,attributeFilter:["style"]});
        globalThis.__wcd299?.();
        return f.status==="loaded"&&s.visible()?"applied":"failed";
    };
    return "begin";
);

static NSString *const WCD183PartJS=WCD183JS(
    const s=globalThis.__wcd183;
    if(!s||s.token!==token||s.document!==document)return "stale";
    try{
        if(!s.bytes)s.bytes=new Uint8Array(total);
        if(offset!==s.offset||total!==s.bytes.length)throw Error("order");
        if(s.bytes.setFromBase64){
            const count=s.bytes.subarray(offset).setFromBase64(payload);
            if(count.read!==payload.length)throw Error("size");
            s.offset+=count.written;
        }else{
            const raw=atob(payload);
            if(offset+raw.length>total)throw Error("size");
            for(let i=0;i<raw.length;i++)s.bytes[offset+i]=raw.charCodeAt(i);
            s.offset+=raw.length;
        }
        if(s.offset<total)return "next";
        return await s.install();
    }catch(e){
        s.remove();
        if(!globalThis.__wcd183)globalThis.__wcd299?.();
        return "failed";
    }
);

static NSString *const WCD183StopJS=WCD183JS(
    const s=globalThis.__wcd183;
    if(s&&s.token===token&&!s.face){s.remove();globalThis.__wcd299?.();}
    return "stopped";
);
#undef WCD183JS


static NSCache<NSURL *,NSData *> *WCD183CollectionCache(void) {
    static NSCache *cache;
    static dispatch_once_t once;
    dispatch_once(&once,^{cache=[NSCache new];cache.countLimit=1;cache.totalCostLimit=WCD183WebLimit;});
    return cache;
}
static NSData *WCD183WebFace(WCD117FSSelection *selection) {
    NSData *source=selection.fontData;
    if(source.length<12)return nil;
    if(memcmp(source.bytes,"ttcf",4))return source.length<=WCD183WebLimit?source:nil;
    NSData *cached=[WCD183CollectionCache() objectForKey:selection.sourceURL];
    if(cached)return cached;
    size_t size=WCD183FirstFace(source.bytes,source.length,NULL,0);
    if(!size)return nil;
    NSMutableData *single=[NSMutableData dataWithLength:size];
    if(!single||WCD183FirstFace(source.bytes,source.length,single.mutableBytes,size)!=size)return nil;
    if(fontEnabled180()&&WCD117FSCurrentSelection()==selection)
        [WCD183CollectionCache() setObject:single forKey:selection.sourceURL cost:size];
    return single;
}
static dispatch_queue_t WCD183Queue(void) {
    static dispatch_queue_t queue;
    static dispatch_once_t once;
    dispatch_once(&once,^{
        queue=dispatch_queue_create("WCDGlass117.WebFont",dispatch_queue_attr_make_with_qos_class(
            DISPATCH_QUEUE_SERIAL,QOS_CLASS_USER_INITIATED,0));
    });
    return queue;
}
static WKContentWorld *WCD183World(void) {
    static WKContentWorld *world;
    if(!world){
        Class cls=NSClassFromString(@"WKContentWorld");
        if([cls respondsToSelector:@selector(worldWithName:)])
            world=[cls worldWithName:@"WCDGlass117.WebFont.183"];
    }
    return world;
}

static char WCD183WebKey;
static NSUInteger WCD183Applied, WCD183Kept, WCD183Failed, WCD183Removed, WCD183Stale;
static BOOL WCD183AttachedHook;
@interface WCD183Reader : NSObject
@property(nonatomic,weak) WKWebView *web;
@property(nonatomic,copy) NSString *token;
@property(nonatomic,copy) NSString *status;
@property(nonatomic) unsigned revision;
@property(nonatomic) NSUInteger observers;
@property(nonatomic) BOOL queued,busy,again,early,preparing;
- (void)check;
- (void)request;
- (void)cancel;
- (void)watch:(WKWebView *)web;
@end

static NSHashTable<WCD183Reader *> *WCD183Readers;
static NSArray<NSString *> *WCD183Keys(void) {
    static NSArray *keys;
    if(!keys)keys=@[@"loading",@"URL",@"estimatedProgress"];
    return keys;
}

@implementation WCD183Reader
- (void)watch:(WKWebView *)web {
    _web=web;
    NSUInteger index=0;
    for(NSString *key in WCD183Keys()){
        @try{
            [web addObserver:self forKeyPath:key options:0 context:&WCD183WebKey];
            _observers|=(1u<<index);
        }@catch(__unused NSException *error){}
        index++;
    }
}
- (void)dealloc {
    NSUInteger index=0;
    for(NSString *key in WCD183Keys()){
        if(_observers&(1u<<index))[_web removeObserver:self forKeyPath:key context:&WCD183WebKey];
        index++;
    }
}
- (void)observeValueForKeyPath:(NSString *)key ofObject:(id)object change:(NSDictionary *)change context:(void *)context {
    if(context!=&WCD183WebKey){
        [super observeValueForKeyPath:key ofObject:object change:change context:context];
        return;
    }
    if(!NSThread.isMainThread){
        dispatch_async(dispatch_get_main_queue(),^{[self request];});
        return;
    }
    if([key isEqualToString:@"estimatedProgress"]&&_early)return;
    if([key isEqualToString:@"loading"]&&_web.loading)_early=NO;
    [self request];
}
- (void)cancel {
    NSString *token=_token;
    BOOL stop=_busy&&token&&_web;
    _token=nil;
    _busy=NO;
    _again=NO;
    if(stop){
        [_web callAsyncJavaScript:WCD183StopJS arguments:@{@"token":token}
            inFrame:nil inContentWorld:WCD183World() completionHandler:nil];
    }
}
- (void)finish:(NSString *)result {
    if([result isEqualToString:@"wait"])_early=NO;
    _status=result;
    if([result isEqualToString:@"applied"])WCD183Applied++;
    else if([result isEqualToString:@"kept"])WCD183Kept++;
    else if([result isEqualToString:@"removed"])WCD183Removed++;
    else if([result isEqualToString:@"stale"])WCD183Stale++;
    else if([result isEqualToString:@"failed"]||[result isEqualToString:@"unsupported"]||
            [result isEqualToString:@"source"]||[result isEqualToString:@"script"])WCD183Failed++;
    BOOL repeat=_again;
    if([result isEqualToString:@"source"]||[result isEqualToString:@"script"])[self cancel];
    _busy=NO;_again=NO;
    if(repeat)[self request];
}
- (BOOL)current:(NSString *)token {
    if(!_busy||![_token isEqualToString:token])return NO;
    if(!_web||(_revision&&((!_web.window&&!_preparing)||!fontEnabled180()||_revision!=atomic_load(&WCD182Revision)))){
        [self cancel];
        return NO;
    }
    return YES;
}
- (void)sendPart:(NSData *)data offset:(NSUInteger)offset token:(NSString *)token {
    // Encode exactly one bounded chunk off the main thread. WebKit acknowledges
    // it before the next one is made. Never cache a full base64 font string.
    __weak typeof(self) weak=self;
    dispatch_async(WCD183Queue(),^{
        @autoreleasepool {
            NSData *face=data?:WCD183WebFace(WCD117FSCurrentSelection());
            NSUInteger length=face.length>offset?MIN((NSUInteger)WCD183Chunk,face.length-offset):0;
            NSString *payload=length?[[face subdataWithRange:NSMakeRange(offset,length)] base64EncodedStringWithOptions:0]:nil;
            dispatch_async(dispatch_get_main_queue(),^{
                WCD183Reader *reader=weak;
                if(![reader current:token])return;
                if(!payload){[reader finish:@"source"];return;}
                NSDictionary *args=@{@"token":token,@"total":@(face.length),@"offset":@(offset),@"payload":payload};
                [reader.web callAsyncJavaScript:WCD183PartJS arguments:args inFrame:nil inContentWorld:WCD183World()
                    completionHandler:^(id result,NSError *error){
                    WCD183Reader *state=weak;
                    if(![state current:token])return;
                    if(error||![result isKindOfClass:NSString.class]){[state finish:@"script"];return;}
                    if([result isEqualToString:@"next"]){
                        [state sendPart:face offset:offset+length token:token];
                    }else [state finish:result];
                }];
            });
        }
    });
}
- (void)check {
    WKWebView *web=_web;
    if(!web)return;
    unsigned revision=fontEnabled180()?atomic_load(&WCD182Revision):0;
    if(_busy&&revision!=_revision)[self cancel];
    if(_busy){_again=YES;return;}
    if(revision&&((!web.window&&!_preparing)||UIApplication.sharedApplication.applicationState==UIApplicationStateBackground))return;
    _early=YES;
    _revision=revision;
    _busy=YES;
    _status=@"checking";
    NSString *token=NSUUID.UUID.UUIDString;
    _token=token;
    __weak typeof(self) weak=self;
    [web callAsyncJavaScript:WCD183BeginJS arguments:@{@"token":token,@"revision":@(revision)}
        inFrame:nil inContentWorld:WCD183World() completionHandler:^(id result,NSError *error){
        WCD183Reader *state=weak;
        if(![state current:token])return;
        if(error||![result isKindOfClass:NSString.class]){[state finish:@"script"];return;}
        if([result isEqualToString:@"begin"]){
            state.status=@"loading";
            [state sendPart:nil offset:0 token:token];
        }else [state finish:result];
    }];
}
- (void)request {
    if(_queued)return;
    _queued=YES;
    dispatch_async(dispatch_get_main_queue(),^{self.queued=NO;[self check];});
}
@end

static void WCD299Prime(WKWebView *web);
static void WCD183Attach(WKWebView *web,BOOL moved) {
    if(!web||!NSThread.isMainThread)return;
    WCD183Reader *reader=objc_getAssociatedObject(web,&WCD183WebKey);
    if((moved||!reader)&&web.window)WCD299Prime(web);
    if(!web.window&&moved){reader.preparing=NO;[reader cancel];return;}
    if(web.window)reader.preparing=NO;
    if(!reader){
        if(!fontEnabled180()||!WCD183World()||
           ![web respondsToSelector:@selector(callAsyncJavaScript:arguments:inFrame:inContentWorld:completionHandler:)])return;
        reader=[WCD183Reader new];
        objc_setAssociatedObject(web,&WCD183WebKey,reader,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
        if(!WCD183Readers)WCD183Readers=[NSHashTable weakObjectsHashTable];
        [WCD183Readers addObject:reader];
        [reader watch:web];
        if(web.window)[reader request];
    }else if(moved)[reader request];
}

static NSUInteger WCD299Starts,WCD299Preloads;
static char WCD299PrimeKey;
static NSHashTable<WKUserContentController *> *WCD299Controllers;
@interface WCD299Pulse : NSObject<WKScriptMessageHandlerWithReply>
@property(nonatomic,strong) WKUserScript *start;
@property(nonatomic) BOOL armed;
@end
@implementation WCD299Pulse
- (void)userContentController:(WKUserContentController *)controller
      didReceiveScriptMessage:(WKScriptMessage *)message replyHandler:(void (^)(id,NSString *))reply {
    WKWebView *web=message.webView;
    if(!_armed||!fontEnabled180()||![message.body isEqual:@1]||!message.frameInfo.mainFrame||
       ![web isKindOfClass:NSClassFromString(@"YYWKWebView")]||
       web.configuration.userContentController!=controller||
       UIApplication.sharedApplication.applicationState==UIApplicationStateBackground){
        reply(@NO,nil);return;
    }
    WCD183Attach(web,NO);
    WCD183Reader *reader=objc_getAssociatedObject(web,&WCD183WebKey);
    if(!reader){reply(@NO,nil);return;}
    WCD299Starts++;
    reader.preparing=!web.window;
    if(reader.preparing)WCD299Preloads++;
    // A fresh main document invalidates pending chunks from the previous one.
    // The new document has no state belonging to that token.
    reader.token=nil;reader.busy=NO;reader.again=NO;
    reply(@YES,nil);
    [reader check];
}
@end
static void WCD299SetPulse(WKUserContentController *controller,BOOL enabled){
    if(!controller||!WCD183World())return;
    WCD299Pulse *pulse=objc_getAssociatedObject(controller,&WCD299PrimeKey);
    @try{
        if(!enabled){
            if(pulse.armed)[controller removeScriptMessageHandlerForName:@"wcdFontReady299" contentWorld:WCD183World()];
            pulse.armed=NO;
            return;
        }
        if(!pulse){
            Class script=NSClassFromString(@"WKUserScript");
            if(![script instancesRespondToSelector:@selector(initWithSource:injectionTime:forMainFrameOnly:inContentWorld:)])return;
            pulse=[WCD299Pulse new];
            pulse.start=[[script alloc] initWithSource:WCD183StartJS injectionTime:WKUserScriptInjectionTimeAtDocumentStart
                forMainFrameOnly:YES inContentWorld:WCD183World()];
            objc_setAssociatedObject(controller,&WCD299PrimeKey,pulse,OBJC_ASSOCIATION_RETAIN_NONATOMIC);
            if(!WCD299Controllers)WCD299Controllers=[NSHashTable weakObjectsHashTable];
            [WCD299Controllers addObject:controller];
        }
        if(!pulse.armed){
            [controller addScriptMessageHandlerWithReply:pulse contentWorld:WCD183World() name:@"wcdFontReady299"];
            pulse.armed=YES;
        }
        // Never remove or reorder WeChat's own scripts on pooled controllers.
        for(WKUserScript *s in controller.userScripts)
            if(s==pulse.start||[s.source isEqualToString:WCD183StartJS])return;
        [controller addUserScript:pulse.start];
    }@catch(__unused NSException *exception){/* Existing KVO path stays active. */}
}
static void WCD299Prime(WKWebView *web){
    if(!NSThread.isMainThread||!fontEnabled180()||!web)return;
    WCD299SetPulse(web.configuration.userContentController,YES);
    // Warm just TTC extraction while the request is still in flight. The serial
    // queue and original cache avoid concurrent builds or a second font copy.
    WCD117FSSelection *selection=WCD117FSCurrentSelection();
    NSData *data=selection.fontData;
    if(data.length<12||memcmp(data.bytes,"ttcf",4)||[WCD183CollectionCache() objectForKey:selection.sourceURL])return;
    dispatch_async(WCD183Queue(),^{
        @autoreleasepool{
            if(fontEnabled180()&&WCD117FSCurrentSelection()==selection)WCD183WebFace(selection);
        }
    });
}
static void WCD299LoadHooks(Class cls){
    SEL load=@selector(loadRequest:), html=@selector(loadHTMLString:baseURL:);
    Method first=WCD117FSMethod(cls,load,"@@"),second=WCD117FSMethod(cls,html,"@@@");
    if(first){
        WKNavigation *(*next)(WKWebView *,SEL,NSURLRequest *)=(void *)method_getImplementation(first);
        WCD117FSReplace(cls,load,first,imp_implementationWithBlock(^WKNavigation *(WKWebView *web,NSURLRequest *request){
            WCD299Prime(web);
            return next(web,load,request);
        }));
    }
    if(second){
        WKNavigation *(*next)(WKWebView *,SEL,NSString *,NSURL *)=(void *)method_getImplementation(second);
        WCD117FSReplace(cls,html,second,imp_implementationWithBlock(^WKNavigation *(WKWebView *web,NSString *string,NSURL *base){
            WCD299Prime(web);
            return next(web,html,string,base);
        }));
    }
}
static void WCD183InstallReader(void) {
    if(WCD183AttachedHook)return;
    Class cls=NSClassFromString(@"YYWKWebView");
    if(!cls||![cls isSubclassOfClass:NSClassFromString(@"WKWebView")])return;
    SEL selector=@selector(didMoveToWindow);
    Method method=WCD117FSMethod(cls,selector,"v");
    if(!method)return;
    void (*original)(WKWebView *,SEL)=(void *)method_getImplementation(method);
    IMP hook=imp_implementationWithBlock(^(WKWebView *web){
        original(web,selector);
        WCD183Attach(web,YES);
    });
    WCD117FSReplace(cls,selector,method,hook);
    WCD183AttachedHook=hook&&class_getMethodImplementation(cls,selector)==hook;
    if(WCD183AttachedHook)WCD299LoadHooks(cls);
}

static void WCD183RefreshReaders(void) {
    if(!NSThread.isMainThread)return;
    if(fontEnabled180())WCD183InstallReader();
    else [WCD183CollectionCache() removeAllObjects];
    for(WKUserContentController *controller in WCD299Controllers.allObjects)WCD299SetPulse(controller,fontEnabled180());
    for(WCD183Reader *reader in WCD183Readers.allObjects){
        WCD299Prime(reader.web);
        [reader request];
    }
}

// Reuse the existing web controller callback for already-attached or pooled
// readers. One direct-child lookup, no DOM calls during repeated layouts.
static void WCD183ReaderPage(UIViewController *page) {
    if(!fontEnabled180())return;
    for(UIView *child in page.viewIfLoaded.subviews){
        if([child isKindOfClass:NSClassFromString(@"WKWebView")])WCD183Attach((WKWebView *)child,NO);
    }
}
static NSString *WCD183Report(void) {
    WCD183Reader *active=nil;
    for(WCD183Reader *reader in WCD183Readers.allObjects)
        if(reader.web.window&&!reader.web.hidden){active=reader;break;}
    return [NSString stringWithFormat:@"font183 webHook=%d readers=%lu state=%@ applied=%lu reused=%lu removed=%lu stale=%lu failed=%lu\nfont299 starts=%lu preloads=%lu",
        WCD183AttachedHook,(unsigned long)WCD183Readers.count,active.status?:@"none",
        (unsigned long)WCD183Applied,(unsigned long)WCD183Kept,(unsigned long)WCD183Removed,
        (unsigned long)WCD183Stale,(unsigned long)WCD183Failed,(unsigned long)WCD299Starts,(unsigned long)WCD299Preloads];
}
