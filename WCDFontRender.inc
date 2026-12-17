// WCDGlass117 font integration. The public Flutter embedding locates flutter_assets
// via NSBundle and resolves text families in FontManifest.json before first paint.
// Keep the real bundle read-only and leave all unrelated resource lookups alone.
static atomic_uint WCD182FlutterRequests, WCD182FlutterPrepared, WCD182FlutterFailures;
static atomic_uint WCD182FontRetries, WCD182FontWindows;
static atomic_bool WCD182ProcessFont, WCD182AssetLookup;
static NSURL *WCD182OwnedFontURL;
static _Thread_local BOOL WCD182ResolvingAssets;

static void WCD182RegisterFont(BOOL active) {
    NSURL *url=active?WCD117FSCurrentSelection().sourceURL:nil;
    if([url isEqual:WCD182OwnedFontURL])return;
    // Never unregister a font registered by the app or by another plug-in.
    if(WCD182OwnedFontURL){
        CTFontManagerUnregisterFontsForURL((__bridge CFURLRef)WCD182OwnedFontURL,kCTFontManagerScopeProcess,NULL);
        WCD182OwnedFontURL=nil;
    }
    if(url&&CTFontManagerRegisterFontsForURL((__bridge CFURLRef)url,kCTFontManagerScopeProcess,NULL))
        WCD182OwnedFontURL=url;
    atomic_store(&WCD182ProcessFont,WCD182OwnedFontURL!=nil);
}

static NSArray<NSString *> *WCD182TextFamilies(void) {
    static NSArray *names;
    static dispatch_once_t once;
    dispatch_once(&once,^{
        names=@[@".AppleSystemUIFont",@"AppleSystemUIFont",@"CupertinoSystemText",@"CupertinoSystemDisplay",
                @".SF UI Text",@".SF UI Display",@"SF Pro Text",@"SF Pro Display",@"Helvetica Neue",
                @"PingFang SC",@"PingFangSC",@"PingFangSC-Regular",@"PingFangSC-Medium",@"PingFangSC-Semibold",
                @"PingFang SC Regular",@"PingFang SC Medium",@"PingFangSC-Light",@"PingFangSC-Bold",
                @"WeChat Sans",@"WeChatSans",@"WeChatSansStd",@"WeChatSansSC",@"Weixin Sans",@"WeixinSans",
                @"WeChatSansStd-Regular",@"WeChatSansStd-Medium",@"WeChatSansStd-Bold",@"Roboto",@"sans-serif"];
    });
    return names;
}

static NSData *WCD182Manifest(NSData *data, NSString *face, NSString *asset) {
    id parsed=data?[NSJSONSerialization JSONObjectWithData:data options:0 error:NULL]:@[];
    if(![parsed isKindOfClass:NSArray.class]||[parsed count]>1024)return nil;
    NSMutableOrderedSet *families=[NSMutableOrderedSet orderedSetWithArray:WCD182TextFamilies()];
    BOOL addFace=face.length>0;
    NSMutableArray *output=[NSMutableArray array];
    for(id entry in parsed){
        if(![entry isKindOfClass:NSDictionary.class]||![entry[@"family"] isKindOfClass:NSString.class]||
           ![entry[@"fonts"] isKindOfClass:NSArray.class])return nil;
        NSString *family=entry[@"family"];
        // Only opt known text names into substitution. Preserve package icons,
        // custom symbols, emoji and unrelated assets with their full metadata.
        if([family isEqualToString:face])addFace=NO;
        if(![families containsObject:family])[output addObject:entry];
    }
    if(addFace)[families addObject:face];
    for(NSString *family in families)
        [output addObject:@{@"family":family,@"fonts":@[@{@"asset":asset}]}];
    return [NSJSONSerialization dataWithJSONObject:output options:0 error:NULL];
}

static NSString *WCD182MakeAssets(NSString *source,WCD117FSSelection *font) {
    NSFileManager *fm=NSFileManager.defaultManager;
    NSArray<NSString *> *names=[fm contentsOfDirectoryAtPath:source error:NULL];
    NSString *manifest=@"FontManifest.json";
    if(!names.count||names.count>512||!font.sourceURL.isFileURL||
       (![names containsObject:@"AssetManifest.bin"]&&![names containsObject:@"AssetManifest.json"]&&
        ![names containsObject:manifest]))return nil;
    NSString *asset=[@"WCDGlass117-Text." stringByAppendingString:font.sourceURL.pathExtension];
    if([names containsObject:asset])return nil;
    NSData *original=nil;
    if([names containsObject:manifest]){
        NSString *path=[source stringByAppendingPathComponent:manifest];
        if([fm attributesOfItemAtPath:path error:NULL].fileSize>2*1024*1024)return nil;
        original=[NSData dataWithContentsOfFile:path];
        if(!original)return nil;
    }
    NSData *updated=WCD182Manifest(original,font.font.familyName,asset);
    if(!updated)return nil;
    NSString *base=[WCD117FSStorageURL().path stringByAppendingPathComponent:@"FlutterAssets182"];
    static dispatch_once_t clean;
    dispatch_once(&clean,^{
        // Remove only obsolete directories previously created by this module.
        for(NSString *n in [fm contentsOfDirectoryAtPath:base error:NULL])
            if([[NSUUID alloc]initWithUUIDString:n])
                [fm removeItemAtPath:[base stringByAppendingPathComponent:n] error:NULL];
    });
    NSString *root=[base stringByAppendingPathComponent:NSUUID.UUID.UUIDString];
    NSString *result=[root stringByAppendingPathComponent:@"flutter_assets"];
    if(![fm createDirectoryAtPath:result withIntermediateDirectories:YES attributes:nil error:NULL])return nil;
    BOOL complete=NO;
    @try {
        [[NSURL fileURLWithPath:root] setResourceValue:@YES forKey:NSURLIsExcludedFromBackupKey error:NULL];
        for(NSString *name in names){
            if([name isEqualToString:manifest])continue;
            NSString *link=[result stringByAppendingPathComponent:name];
            if(![fm createSymbolicLinkAtPath:link withDestinationPath:[source stringByAppendingPathComponent:name] error:NULL]||
               ![fm isReadableFileAtPath:link])return nil;
        }
        NSString *file=[result stringByAppendingPathComponent:asset];
        if(![fm createSymbolicLinkAtPath:file withDestinationPath:font.sourceURL.path error:NULL]||
           ![fm isReadableFileAtPath:file])return nil;
        NSString *target=[result stringByAppendingPathComponent:manifest];
        if(![updated writeToFile:target options:NSDataWritingAtomic error:NULL]||
           ![updated isEqualToData:[NSData dataWithContentsOfFile:target]])return nil;
        complete=YES;
        return result;
    } @finally {
        if(!complete)[fm removeItemAtPath:root error:NULL];
    }
}

static NSString *WCD182FlutterAssets(NSString *path) {
    if(![path.lastPathComponent isEqualToString:@"flutter_assets"]||
       NSClassFromString(@"FlutterViewController")==Nil)return path;
    NSString *source=path.stringByResolvingSymlinksInPath;
    NSString *app=[NSBundle.mainBundle.bundlePath.stringByResolvingSymlinksInPath stringByAppendingString:@"/"];
    if(![source hasPrefix:app])return path;
    WCD117FSSelection *font=WCD117FSCurrentSelection();
    if(!font)return path;
    atomic_fetch_add(&WCD182FlutterRequests,1);
    @synchronized(font){
        if(!font.assetPaths)font.assetPaths=[NSMutableDictionary dictionary];
        NSString *mapped=font.assetPaths[source];
        // An incomplete directory must not be cached as a successful override.
        if(!mapped){
            mapped=WCD182MakeAssets(source,font);
            if(mapped)atomic_fetch_add(&WCD182FlutterPrepared,1);
            else atomic_fetch_add(&WCD182FlutterFailures,1);
            if(mapped)font.assetPaths[source]=mapped;
        }
        if(!fontEnabled180()||WCD117FSCurrentSelection()!=font)return path;
        return mapped?:path;
    }
}

static void WCD182InstallAssets(void) {
    Class cls=NSBundle.class;
    SEL selector=@selector(pathForResource:ofType:);
    Method method=WCD117FSMethod(cls,selector,"@@@");
    if(!method)return;
    NSString *(*original)(NSBundle *,SEL,NSString *,NSString *)=(void *)method_getImplementation(method);
    IMP replacement=imp_implementationWithBlock(^NSString *(NSBundle *bundle,NSString *name,NSString *extension){
        NSString *path=original(bundle,selector,name,extension);
        if(!fontEnabled180()||WCD182ResolvingAssets||extension.length||!path||
           ![name hasSuffix:@"flutter_assets"])return path;
        WCD182ResolvingAssets=YES;
        @try {return WCD182FlutterAssets(path);}
        @catch(__unused NSException *error){atomic_fetch_add(&WCD182FlutterFailures,1);return path;}
        @finally {WCD182ResolvingAssets=NO;}
    });
    WCD117FSReplace(cls,selector,method,replacement);
    atomic_store(&WCD182AssetLookup,replacement&&class_getMethodImplementation(cls,selector)==replacement);
}

static NSString *WCD182FontReport(void) {
    return [NSString stringWithFormat:@"font182 process=%d assetLookup=%d flutterRequests=%u prepared=%u fallback=%u retries=%u windows=%u",
            atomic_load(&WCD182ProcessFont),atomic_load(&WCD182AssetLookup),atomic_load(&WCD182FlutterRequests),
            atomic_load(&WCD182FlutterPrepared),atomic_load(&WCD182FlutterFailures),atomic_load(&WCD182FontRetries),
            atomic_load(&WCD182FontWindows)];
}
