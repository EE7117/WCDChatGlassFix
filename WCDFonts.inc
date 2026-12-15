// Adapted from the supplied WCFontSwitch 1.2.2 source (59d5ba4).
// One initializer in Tweak.m. Keep the original manifest format and directory.
#import <UniformTypeIdentifiers/UniformTypeIdentifiers.h>
#import <CoreText/CoreText.h>
#import <os/lock.h>
#import <stdatomic.h>
#import <mach-o/dyld.h>

static NSString *const fontSwitchKey180=@"WCDGlass117.FontEnabled";
static BOOL fontLegacy180, fontDeferred180;
static atomic_bool fontActive180;
static BOOL fontEnabled180(void){return atomic_load_explicit(&fontActive180,memory_order_acquire);}


@interface WCD117FSSelection : NSObject
@property(nonatomic, strong, readonly) UIFont *font;
@property(nonatomic, copy, readonly) NSString *displayName;
@property(nonatomic, strong, readonly) NSCache<UIFont *, UIFont *> *variants;
@property(nonatomic, readonly) NSUInteger faceCount;
@end

@interface WCD117FSSelection ()
@property(nonatomic, strong, readwrite) UIFont *font;
@property(nonatomic, copy, readwrite) NSString *displayName;
@property(nonatomic, strong, readwrite) NSCache<UIFont *, UIFont *> *variants;
@property(nonatomic, readwrite) NSUInteger faceCount;
@property(nonatomic, strong) NSData *fontData;
@property(nonatomic, copy) NSURL *sourceURL;
@property(nonatomic, strong) NSMutableDictionary<NSString *,NSString *> *assetPaths;
@end

@implementation WCD117FSSelection
@end

static NSString *const WCD117FSErrorDomain = @"org.wcfontswitch.font";
static NSString *const WCD117FSManifestName = @"selection.plist";
static os_unfair_lock WCD117FSStateLock = OS_UNFAIR_LOCK_INIT;
static WCD117FSSelection *WCD117FSSelectedFont;
static NSString *WCD117FSStartupError;

static NSError *WCD117FSError(NSString *description) {
    return [NSError errorWithDomain:WCD117FSErrorDomain code:1 userInfo:@{NSLocalizedDescriptionKey: description}];
}

static NSURL *WCD117FSStorageURL(void) {
    NSURL *support = [NSFileManager.defaultManager URLsForDirectory:NSApplicationSupportDirectory
                                                         inDomains:NSUserDomainMask].firstObject;
    return [support URLByAppendingPathComponent:@"WCFontSwitch" isDirectory:YES];
}

static NSDictionary *WCD117FSReadManifest(NSURL *directory) {
    NSURL *manifest = [directory URLByAppendingPathComponent:WCD117FSManifestName isDirectory:NO];
    NSDictionary *record = manifest ? [NSDictionary dictionaryWithContentsOfURL:manifest error:NULL] : nil;
    return [record isKindOfClass:NSDictionary.class] ? record : nil;
}

static NSString *WCD117FSStoredFilename(NSDictionary *record) {
    id value = record[@"file"];
    if (![value isKindOfClass:NSString.class]) return nil;
    NSString *filename = value;
    if (![filename isEqualToString:filename.lastPathComponent]) return nil;
    if (![[NSUUID alloc] initWithUUIDString:filename.stringByDeletingPathExtension]) return nil;
    return [@[@"ttf", @"otf", @"ttc", @"otc"] containsObject:filename.pathExtension.lowercaseString] ? filename : nil;
}

static WCD117FSSelection *WCD117FSSelectionFromFile(NSURL *file, NSError **error) {
    NSData *data = [NSData dataWithContentsOfURL:file options:NSDataReadingMappedIfSafe error:error];
    if (!data) return nil;

    NSArray *faces = CFBridgingRelease(CTFontManagerCreateFontDescriptorsFromData((__bridge CFDataRef)data));
    if (!faces.count) {
        if (error) *error = WCD117FSError(@"Core Text 无法读取这个字体文件。");
        return nil;
    }
    CTFontDescriptorRef descriptor = (__bridge CTFontDescriptorRef)faces.firstObject;
    UIFont *font = CFBridgingRelease(CTFontCreateWithFontDescriptor(descriptor, 17, NULL));
    NSString *expectedName = CFBridgingRelease(CTFontDescriptorCopyAttribute(descriptor, kCTFontNameAttribute));
    if (!font || !font.fontName.length || (expectedName.length && ![expectedName isEqualToString:font.fontName])) {
        if (error) *error = WCD117FSError(@"无法使用这个字体的字形。");
        return nil;
    }

    WCD117FSSelection *selection = [WCD117FSSelection new];
    selection.font = font;
    selection.fontData = data;
    selection.sourceURL = file;
    selection.displayName = CFBridgingRelease(CTFontCopyDisplayName((__bridge CTFontRef)font)) ?: font.fontName;
    selection.faceCount = faces.count;
    selection.variants = [NSCache new];
    selection.variants.countLimit = 192;
    return selection;
}

static void WCD117FSPublishSelection(WCD117FSSelection *selection, NSString *startupError) {
    os_unfair_lock_lock(&WCD117FSStateLock);
    // Release the old face and its cache outside the lock.
    __attribute__((objc_precise_lifetime)) WCD117FSSelection *prior = WCD117FSSelectedFont;
    WCD117FSSelectedFont = selection;
    WCD117FSStartupError = startupError;
    os_unfair_lock_unlock(&WCD117FSStateLock);
    (void)prior;
}

static WCD117FSSelection *WCD117FSCurrentSelection(void) {
    os_unfair_lock_lock(&WCD117FSStateLock);
    WCD117FSSelection *selection = WCD117FSSelectedFont;
    os_unfair_lock_unlock(&WCD117FSStateLock);
    return selection;
}

static NSString *WCD117FSFontStatus(void) {
    os_unfair_lock_lock(&WCD117FSStateLock);
    NSString *failure = WCD117FSStartupError;
    WCD117FSSelection *selection = WCD117FSSelectedFont;
    os_unfair_lock_unlock(&WCD117FSStateLock);
    if (selection) return [NSString stringWithFormat:@"当前字体  %@", selection.displayName];
    return failure ?: @"当前使用系统字体";
}

// A locked data container may temporarily hide a valid selection. Only
// successful reads are final. Never overwrite the switch on a failed read.
static BOOL WCD182RetryPending;
static BOOL WCD182Importing;
static void WCD117FSInitializeFontStore(void) {
    if(WCD117FSCurrentSelection()||WCD182Importing)return;
    NSURL *directory=WCD117FSStorageURL();
    NSDictionary *record=WCD117FSReadManifest(directory);
    NSString *filename=WCD117FSStoredFilename(record);
    if(!filename){
        // A new install with no saved switch or file should not reread disk
        // on every launch event. Keep the protected-data recovery path.
        WCD182RetryPending=!record;
        return;
    }
    NSError *error=nil;
    WCD117FSSelection *selection=WCD117FSSelectionFromFile([directory URLByAppendingPathComponent:filename],&error);
    WCD182RetryPending=!selection;
    NSString *name=[record[@"name"] isKindOfClass:NSString.class]?record[@"name"]:filename;
    WCD117FSPublishSelection(selection,selection?nil:
        [NSString stringWithFormat:@"未能载入 %@ · %@",name,error.localizedDescription?:@"无法读取保存的字体文件。"]);
}

static BOOL WCD117FSWriteManifest(NSURL *directory, NSDictionary *record, NSError **error) {
    NSData *plist = [NSPropertyListSerialization dataWithPropertyList:record format:NSPropertyListBinaryFormat_v1_0
                                                              options:0 error:error];
    return [plist writeToURL:[directory URLByAppendingPathComponent:WCD117FSManifestName]
                    options:NSDataWritingAtomic | NSDataWritingFileProtectionCompleteUntilFirstUserAuthentication
                      error:error];
}

static BOOL WCD117FSCopyFont(NSURL *source, NSURL *target, NSError **error) {
    BOOL securityScope = [source startAccessingSecurityScopedResource];
    NSError *coordinationError = nil;
    __block NSError *copyError = nil;
    __block BOOL copied = NO;
    @try {
        NSFileCoordinator *coordinator = [[NSFileCoordinator alloc] initWithFilePresenter:nil];
        [coordinator coordinateReadingItemAtURL:source options:0 error:&coordinationError byAccessor:^(NSURL *url) {
            NSData *data = [NSData dataWithContentsOfURL:url options:NSDataReadingMappedIfSafe error:&copyError];
            copied = [data writeToURL:target
                              options:NSDataWritingAtomic | NSDataWritingFileProtectionCompleteUntilFirstUserAuthentication
                                error:&copyError];
        }];
    } @finally {
        if (securityScope) [source stopAccessingSecurityScopedResource];
    }
    if (!copied && error) *error = copyError ?: coordinationError ?: WCD117FSError(@"无法复制所选字体。");
    return copied;
}

static BOOL WCD117FSImportFont(NSURL *source, NSURL **retired, NSError **error) {
    NSString *extension = source.pathExtension.lowercaseString;
    if (!source.isFileURL || ![@[@"ttf", @"otf", @"ttc", @"otc"] containsObject:extension]) {
        if (error) *error = WCD117FSError(@"请选择 TTF、OTF、TTC 或 OTC 字体文件。");
        return NO;
    }
    NSURL *directory = WCD117FSStorageURL();
    NSFileManager *files = NSFileManager.defaultManager;
    if (!directory || ![files createDirectoryAtURL:directory withIntermediateDirectories:YES attributes:nil error:error]) {
        if (!directory && error) *error = WCD117FSError(@"无法打开微信的字体存储目录。");
        return NO;
    }

    NSString *previous = WCD117FSStoredFilename(WCD117FSReadManifest(directory));
    NSString *filename = [NSUUID.UUID.UUIDString stringByAppendingPathExtension:extension];
    NSURL *target = [directory URLByAppendingPathComponent:filename isDirectory:NO];
    if (!WCD117FSCopyFont(source, target, error)) return NO;

    WCD117FSSelection *font = WCD117FSSelectionFromFile(target, error);
    if (!font || !WCD117FSWriteManifest(directory, @{@"file": filename, @"name": font.displayName}, error)) {
        [files removeItemAtURL:target error:NULL];
        return NO;
    }
    WCD117FSPublishSelection(font, nil);
    if(previous&&retired)*retired=[directory URLByAppendingPathComponent:previous];
    return YES;
}

static BOOL WCD117FSRestoreSystemFont(NSURL **retired,NSError **error) {
    NSURL *directory = WCD117FSStorageURL();
    NSString *previous = WCD117FSStoredFilename(WCD117FSReadManifest(directory));
    NSURL *manifest = [directory URLByAppendingPathComponent:WCD117FSManifestName];
    NSFileManager *files = NSFileManager.defaultManager;
    if (manifest && [files fileExistsAtPath:manifest.path] && !WCD117FSWriteManifest(directory, @{}, error)) return NO;
    WCD117FSPublishSelection(nil, nil);
    if(previous&&retired)*retired=[directory URLByAppendingPathComponent:previous];
    return YES;
}

static char WCD117FSOriginalFontKey;
static _Thread_local NSUInteger WCD117FSFontDepth;
static _Thread_local BOOL WCD117FSRestoring;

static BOOL WCD117FSUsesTextTypeface(UIFont *font) {
    NSString *name = font.fontName.lowercaseString;
    UIFontDescriptorSymbolicTraits traits = font.fontDescriptor.symbolicTraits;
    if (!name.length || (traits & UIFontDescriptorTraitMonoSpace) ||
        [name containsString:@"emoji"] || [name containsString:@"icon"] ||
        [name containsString:@"symbol"] || [name containsString:@"dingbat"] ||
        [name containsString:@"barcode"] || [name containsString:@"qrcode"] ||
        [name containsString:@"fontawesome"] || [name containsString:@"glyph"]) return NO;

    static NSArray<NSString *> *textFamilies;
    static dispatch_once_t once;
    dispatch_once(&once, ^{
        textFamilies = @[@".sf", @"sfui", @"sfpro", @".applesystemui", @"applesystemui",
                         @"pingfang", @".pingfang", @"stheiti", @"heiti", @"hiragino",
                         @"helvetica", @"arialmt", @"arial-", @"timesnewroman"];
    });
    for (NSString *prefix in textFamilies) if ([name hasPrefix:prefix]) return YES;
    // Other WeChat text families may have a custom name. Require real
    // CJK or Latin letter coverage before opting an unfamiliar font in.
    static char textFace;
    NSNumber *known=objc_getAssociatedObject(font,&textFace);
    if(known)return known.boolValue;
    const UniChar cjk[]={0x4e2d,0x6587,0x5fae,0x4fe1}, latin[]={'A','a','G','x'};
    CGGlyph glyphs[4];
    CTFontRef face=(__bridge CTFontRef)font;
    BOOL usable=CTFontGetGlyphsForCharacters(face,cjk,glyphs,4)||CTFontGetGlyphsForCharacters(face,latin,glyphs,4);
    objc_setAssociatedObject(font,&textFace,@(usable),OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    return usable;
}

static UIFont *WCD117FSAdjustedFont(UIFont *font, BOOL systemFactory) {
    if (![font isKindOfClass:UIFont.class]) return font;
    UIFont *original = objc_getAssociatedObject(font, &WCD117FSOriginalFontKey) ?: font;
    if (!fontEnabled180()) return original;
    WCD117FSSelection *selection = WCD117FSCurrentSelection();
    if (!selection) return original;
    UIFont *cached = [selection.variants objectForKey:original];
    if (cached) return cached;
    if ([original.fontName isEqualToString:selection.font.fontName] ||
        (!systemFactory && !WCD117FSUsesTextTypeface(original))) return original;
    CTFontRef face = (__bridge CTFontRef)selection.font;
    CTFontRef originalFont = (__bridge CTFontRef)original;
    CTFontSymbolicTraits styleMask = kCTFontBoldTrait | kCTFontItalicTrait;
    CTFontSymbolicTraits style = CTFontGetSymbolicTraits(originalFont) & styleMask;
    CTFontRef styled = style ? CTFontCreateCopyWithSymbolicTraits(face, original.pointSize, NULL, style, styleMask) : NULL;
    if (styled) {
        NSString *family = CFBridgingRelease(CTFontCopyFamilyName(styled));
        if ([family isEqualToString:selection.font.familyName]) face = styled;
    }

    id fallback = CFBridgingRelease(CTFontCopyFontDescriptor(originalFont));
    NSDictionary *attributes = fallback ? @{(__bridge NSString *)kCTFontCascadeListAttribute: @[fallback]} : @{};
    CTFontDescriptorRef descriptor = CTFontDescriptorCreateWithAttributes((__bridge CFDictionaryRef)attributes);
    UIFont *replacement = CFBridgingRelease(CTFontCreateCopyWithAttributes(face, original.pointSize, NULL, descriptor));
    NSString *faceName = CFBridgingRelease(CTFontCopyPostScriptName(face));
    if (![replacement.fontName isEqualToString:faceName]) {
        CGFontRef graphics = CTFontCopyGraphicsFont(face, NULL);
        replacement = graphics ? CFBridgingRelease(CTFontCreateWithGraphicsFont(graphics, original.pointSize, NULL, descriptor)) : nil;
        if (graphics) CGFontRelease(graphics);
    }
    if (descriptor) CFRelease(descriptor);
    if (styled) CFRelease(styled);

    if (![replacement.fontName isEqualToString:faceName] || replacement == original) return original;
    objc_setAssociatedObject(replacement, &WCD117FSOriginalFontKey, original, OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    [selection.variants setObject:replacement forKey:original];
    return replacement;
}

static UIFont *WCD117FSFontFromFactory(UIFont *(^factory)(void), BOOL systemFactory) {
    if (WCD117FSFontDepth || !fontEnabled180()) return factory();
    WCD117FSFontDepth++;
    @try {
        return WCD117FSAdjustedFont(factory(), systemFactory);
    } @finally {
        WCD117FSFontDepth--;
    }
}

static Method WCD117FSMethod(Class cls, SEL selector, const char *types) {
    Method method = class_getInstanceMethod(cls, selector);
    size_t length = strlen(types);
    if (!method || method_getNumberOfArguments(method) != length + 1) return NULL;
    for (size_t index = 0; index < length; index++) {
        char type[30] = {0};
        if (index) method_getArgumentType(method, (unsigned int)index + 1, type, sizeof(type));
        else method_getReturnType(method, type, sizeof(type));
        if (type[0] != types[index] || (type[0] == '@' && type[1] == '?')) return NULL;
    }
    return method;
}

static void WCD117FSReplace(Class cls, SEL selector, Method method, IMP replacement) {
    if (!replacement) return;
    if (class_addMethod(cls, selector, replacement, method_getTypeEncoding(method))) return;
    if (class_getInstanceMethod(cls, selector) == method &&
        class_getInstanceMethod(class_getSuperclass(cls), selector) != method) {
        method_setImplementation(method, replacement);
    } else imp_removeBlock(replacement);
}

#import "WCDFontRender.inc"

static void WCD117FSInstallSizeFactory(Class cls, SEL selector) {
    Method method = WCD117FSMethod(cls, selector, "@d");
    if (!method) return;
    UIFont *(*original)(id, SEL, CGFloat) = (void *)method_getImplementation(method);
    IMP replacement = imp_implementationWithBlock(^UIFont *(id self, CGFloat size) {
        return WCD117FSFontFromFactory(^{ return original(self, selector, size); }, YES);
    });
    WCD117FSReplace(cls, selector, method, replacement);
}

static void WCD117FSInstallWeightedFactories(Class cls) {
    SEL weighted = @selector(systemFontOfSize:weight:);
    Method method = WCD117FSMethod(cls, weighted, "@dd");
    if (method) {
        UIFont *(*original)(id, SEL, CGFloat, UIFontWeight) = (void *)method_getImplementation(method);
        WCD117FSReplace(cls, weighted, method, imp_implementationWithBlock(^UIFont *(id self, CGFloat size, UIFontWeight weight) {
            return WCD117FSFontFromFactory(^{ return original(self, weighted, size, weight); }, YES);
        }));
    }
    SEL withWidth = NSSelectorFromString(@"systemFontOfSize:weight:width:");
    method = WCD117FSMethod(cls, withWidth, "@ddd");
    if (method) {
        UIFont *(*original)(id, SEL, CGFloat, UIFontWeight, CGFloat) = (void *)method_getImplementation(method);
        WCD117FSReplace(cls, withWidth, method, imp_implementationWithBlock(^UIFont *(id self, CGFloat size, UIFontWeight weight, CGFloat width) {
            return WCD117FSFontFromFactory(^{ return original(self, withWidth, size, weight, width); }, YES);
        }));
    }
}

static void WCD117FSInstallNamedFactory(Class cls, SEL selector) {
    Method method = WCD117FSMethod(cls, selector, "@@d");
    if (!method) return;
    UIFont *(*original)(id, SEL, id, CGFloat) = (void *)method_getImplementation(method);
    WCD117FSReplace(cls, selector, method, imp_implementationWithBlock(^UIFont *(id self, id identity, CGFloat size) {
        return WCD117FSFontFromFactory(^{ return original(self, selector, identity, size); }, NO);
    }));
}

static void WCD117FSInstallTextStyleFactories(Class cls) {
    SEL style = @selector(preferredFontForTextStyle:);
    Method method = WCD117FSMethod(cls, style, "@@");
    if (method) {
        UIFont *(*original)(id, SEL, NSString *) = (void *)method_getImplementation(method);
        WCD117FSReplace(cls, style, method, imp_implementationWithBlock(^UIFont *(id self, NSString *textStyle) {
            return WCD117FSFontFromFactory(^{ return original(self, style, textStyle); }, YES);
        }));
    }
    SEL compatible = @selector(preferredFontForTextStyle:compatibleWithTraitCollection:);
    method = WCD117FSMethod(cls, compatible, "@@@");
    if (method) {
        UIFont *(*original)(id, SEL, NSString *, UITraitCollection *) = (void *)method_getImplementation(method);
        WCD117FSReplace(cls, compatible, method, imp_implementationWithBlock(^UIFont *(id self, NSString *textStyle, UITraitCollection *traits) {
            return WCD117FSFontFromFactory(^{ return original(self, compatible, textStyle, traits); }, YES);
        }));
    }
}

static NSAttributedString *WCD117FSAdjustedAttributedText(NSAttributedString *text) {
    if (![text isKindOfClass:NSAttributedString.class] || !text.length) return text;
    __block NSMutableAttributedString *updated;
    [text enumerateAttribute:NSFontAttributeName inRange:NSMakeRange(0, text.length) options:0
        usingBlock:^(id value, NSRange range, __unused BOOL *stop) {
            if (![value isKindOfClass:UIFont.class]) return;
            UIFont *font = WCD117FSAdjustedFont(value, NO);
            if (font == value) return;
            if (!updated) updated = [text mutableCopy];
            [updated addAttribute:NSFontAttributeName value:font range:range];
        }];
    return updated ?: text;
}

static void WCD117FSInstallTextSetter(Class cls, SEL selector, BOOL attributed) {
    Method method = WCD117FSMethod(cls, selector, "v@");
    if (!method) return;
    void (*original)(id, SEL, id) = (void *)method_getImplementation(method);
    IMP replacement = imp_implementationWithBlock(^(id self, id value) {
        if (WCD117FSFontDepth || (!fontEnabled180() && !WCD117FSRestoring)) {
            original(self, selector, value);
            return;
        }
        WCD117FSFontDepth++;
        @try {
            id adjusted = attributed ? WCD117FSAdjustedAttributedText(value) : WCD117FSAdjustedFont(value, NO);
            original(self, selector, adjusted);
        } @finally {
            WCD117FSFontDepth--;
        }
    });
    WCD117FSReplace(cls, selector, method, replacement);
}

// Cover default and decoded fonts that never pass through a public UIFont
// factory. Work at attachment, not on each layout or scrolling frame.
static atomic_uint WCD182Revision;
static char WCD182AppliedRevision, WCD182WindowRevision;
static void WCD182RefreshControl(UIView *view) {
    if(view.isFirstResponder||WCD117FSFontDepth||!NSThread.isMainThread)return;
    unsigned revision=atomic_load(&WCD182Revision);
    NSNumber *previous=objc_getAssociatedObject(view,&WCD182AppliedRevision);
    if(previous.unsignedIntValue==revision||(!previous&&!fontEnabled180()&&!WCD117FSRestoring))return;
    WCD117FSFontDepth++;
    @try {
        if([view isKindOfClass:UILabel.class]){
            UILabel *label=(UILabel *)view;
            NSAttributedString *text=label.attributedText;
            NSAttributedString *updated=WCD117FSAdjustedAttributedText(text);
            if(updated!=text)label.attributedText=updated;
            else if(!text.length||([text isKindOfClass:NSAttributedString.class]&&![text attribute:NSFontAttributeName atIndex:0 effectiveRange:NULL])){
                UIFont *font=WCD117FSAdjustedFont(label.font,NO);
                if(font&&font!=label.font)label.font=font;
            }
        }else if([view isKindOfClass:UITextField.class]){
            UITextField *field=(UITextField *)view;
            if(field.markedTextRange||field.secureTextEntry)return;
            NSAttributedString *placeholder=field.attributedPlaceholder;
            NSAttributedString *updated=WCD117FSAdjustedAttributedText(placeholder);
            if(updated!=placeholder)field.attributedPlaceholder=updated;
            // Do not reassign user input or reset the current selection.
            if(!field.attributedText.length||!field.allowsEditingTextAttributes){
                UIFont *font=WCD117FSAdjustedFont(field.font,NO);
                if(font&&font!=field.font)field.font=font;
            }
        }else if([view isKindOfClass:UITextView.class]){
            UITextView *field=(UITextView *)view;
            if(field.markedTextRange||field.secureTextEntry)return;
            if(!field.editable&&field.attributedText.length){
                NSAttributedString *text=field.attributedText;
                NSAttributedString *updated=WCD117FSAdjustedAttributedText(text);
                if(updated!=text)field.attributedText=updated;
            }else if(!field.attributedText.length){
                UIFont *font=WCD117FSAdjustedFont(field.font,NO);
                if(font&&font!=field.font)field.font=font;
            }
        }else return;
        objc_setAssociatedObject(view,&WCD182AppliedRevision,@(revision),OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    } @finally {
        WCD117FSFontDepth--;
    }
}

static void WCD182InstallAttachment(Class cls) {
    SEL selector=@selector(didMoveToWindow);
    Method method=WCD117FSMethod(cls,selector,"v");
    if(!method)return;
    void (*original)(UIView *,SEL)=(void *)method_getImplementation(method);
    IMP hook=imp_implementationWithBlock(^(UIView *view){
        original(view,selector);
        if(WCD117FSFontDepth||!NSThread.isMainThread||!view.window)return;
        if(!fontEnabled180()&&!objc_getAssociatedObject(view,&WCD182AppliedRevision))return;
        WCD182RefreshControl(view);
    });
    WCD117FSReplace(cls,selector,method,hook);
}

#import "WCDFontWeb.inc"

static void WCD117FSInstallTypography(void) {
    WCD183InstallReader();
    WCD182InstallAssets();
    Class factory = object_getClass(UIFont.class);
    WCD117FSInstallSizeFactory(factory, @selector(systemFontOfSize:));
    WCD117FSInstallSizeFactory(factory, @selector(boldSystemFontOfSize:));
    WCD117FSInstallSizeFactory(factory, @selector(italicSystemFontOfSize:));
    WCD117FSInstallWeightedFactories(factory);
    WCD117FSInstallNamedFactory(factory, @selector(fontWithName:size:));
    WCD117FSInstallNamedFactory(factory, @selector(fontWithDescriptor:size:));
    WCD117FSInstallTextStyleFactories(factory);

    for (Class cls in @[UILabel.class, UITextField.class, UITextView.class]) {
        WCD117FSInstallTextSetter(cls, @selector(setFont:), NO);
        WCD117FSInstallTextSetter(cls, @selector(setAttributedText:), YES);
        WCD182InstallAttachment(cls);
    }
    WCD117FSInstallTextSetter(UITextField.class,@selector(setAttributedPlaceholder:),YES);
}

static void WCD117FSRefreshTypography(UIView *view) {
    if (view.hidden || view.alpha < .02 || view.isFirstResponder) return;
    if([view isKindOfClass:NSClassFromString(@"WKWebView")]){
        if([view isKindOfClass:NSClassFromString(@"YYWKWebView")])WCD183Attach((WKWebView *)view,NO);
        return;
    }
    if([view isKindOfClass:UILabel.class]||[view isKindOfClass:UITextField.class]||[view isKindOfClass:UITextView.class])
        WCD182RefreshControl(view);
    for(UIView *child in view.subviews)WCD117FSRefreshTypography(child);
}

static void WCD117FSRefreshWindowTypography(UIWindow *window) {
    if (!window || !NSThread.isMainThread || WCD117FSRestoring || [window isKindOfClass:WCD117MWWindow.class]) return;
    unsigned revision=atomic_load(&WCD182Revision);
    NSNumber *seen=objc_getAssociatedObject(window,&WCD182WindowRevision);
    if(!revision||seen.unsignedIntValue==revision||window.hidden||!window.rootViewController.viewIfLoaded)return;
    WCD117FSRestoring=YES;
    @try {
        WCD117FSRefreshTypography(window);
        objc_setAssociatedObject(window,&WCD182WindowRevision,@(revision),OBJC_ASSOCIATION_RETAIN_NONATOMIC);
        atomic_fetch_add(&WCD182FontWindows,1);
    } @finally {WCD117FSRestoring=NO;}
}

static BOOL fontReady180(void){
    return !fontLegacy180 && WCD117FSCurrentSelection()!=nil;
}
static NSString *fontSummary180(void){
    if(fontLegacy180)return @"请先移除独立版 WCFontSwitch.dylib";
    if(fontDeferred180)return @"系统字体 · 导入与管理";
    WCD117FSSelection *selection=WCD117FSCurrentSelection();
    if(selection&&!fontEnabled180())return [@"已暂停 · " stringByAppendingString:selection.displayName];
    return WCD117FSFontStatus();
}
// Only install the original font hooks on first use. While paused, the
// selection stays on disk so re-enabling requires no import or I/O.
static void fontActivate180(BOOL enabled,BOOL save){
    if(fontLegacy180)return;
    enabled=enabled&&fontReady180();
    if(enabled){
        static dispatch_once_t once;
        dispatch_once(&once,^{ WCD117FSInstallTypography(); });
    }
    WCD182RegisterFont(enabled);
    atomic_store_explicit(&fontActive180,enabled,memory_order_release);
    if(enabled||save)atomic_fetch_add(&WCD182Revision,1);
    if(save)WCD182RetryPending=NO;
    if(save)[NSUserDefaults.standardUserDefaults setBool:enabled forKey:fontSwitchKey180];
    if(save)WCD183RefreshReaders();
}
static void fontReset180(void){
    BOOL refresh=fontEnabled180();
    fontActivate180(NO,YES);
    if(refresh)for(UIScene *scene in UIApplication.sharedApplication.connectedScenes){
        if(![scene isKindOfClass:UIWindowScene.class])continue;
        for(UIWindow *window in ((UIWindowScene *)scene).windows)
            if(window.isKeyWindow)WCD117FSRefreshWindowTypography(window);
    }
}

@interface WCDGlassSettings176Font : UITableViewController <UIDocumentPickerDelegate>
@property(nonatomic, weak) UIWindow *hostWindow;
@property(nonatomic) BOOL working;
@property(nonatomic) BOOL changed;
@property(nonatomic, copy) NSString *pendingImportError;
@end

@implementation WCDGlassSettings176Font

- (instancetype)init {
    return [super initWithStyle:UITableViewStyleGrouped];
}

- (void)viewDidLoad {
    [super viewDidLoad];
    self.title = @"字体设置";
    if(fontDeferred180){
        fontDeferred180=NO;
        WCD117FSInitializeFontStore();
    }
    self.navigationItem.rightBarButtonItem = [[UIBarButtonItem alloc]
        initWithBarButtonSystemItem:UIBarButtonSystemItemDone target:self action:@selector(close)];
    if(!self.hostWindow)self.hostWindow=self.navigationController.viewIfLoaded.window;
    stylePreferences181(self.tableView);
    [self.tableView registerClass:WCDPreferenceCell181.class forCellReuseIdentifier:@"WCD117FSOption"];
}

- (void)close {
    if (!self.working) [self.navigationController popViewControllerAnimated:YES];
}

- (void)viewDidAppear:(BOOL)animated {
    [super viewDidAppear:animated];
    [self showPendingImportError];
}

- (void)viewDidDisappear:(BOOL)animated {
    [super viewDidDisappear:animated];
    if(self.isMovingFromParentViewController||self.navigationController.isBeingDismissed||
       ![self.navigationController.viewControllers containsObject:self])[self refreshIfNeeded];
}
- (void)refreshIfNeeded {
    if(!self.changed)return;
    self.changed=NO;
    WCD117FSRefreshWindowTypography(self.hostWindow);
    refreshEntry181();
}

- (void)showMessage:(NSString *)title body:(NSString *)message {
    UIAlertController *alert = [UIAlertController alertControllerWithTitle:title message:message
        preferredStyle:UIAlertControllerStyleAlert];
    [alert addAction:[UIAlertAction actionWithTitle:@"好" style:UIAlertActionStyleDefault handler:nil]];
    [self presentViewController:alert animated:YES completion:nil];
}

- (void)showDiagnostics {
    if (self.working) return;
    WCD117FSSelection *selection = WCD117FSCurrentSelection();
    NSString *status = fontSummary180();
    NSString *message = selection ?
        [NSString stringWithFormat:@"%@\n字型  %@\n字体面数  %lu\n启动方式  应用界面绘制前读取",
           status, selection.font.fontName, (unsigned long)selection.faceCount] : status;
    [self showMessage:@"字体诊断" body:[message stringByAppendingFormat:@"\n%@\n%@",WCD182FontReport(),WCD183Report()]];
}

- (void)showPendingImportError {
    if (!self.pendingImportError || self.presentedViewController || !self.viewIfLoaded.window) return;
    NSString *message = self.pendingImportError;
    self.pendingImportError = nil;
    [self showMessage:@"导入失败" body:message];
}

- (NSInteger)tableView:(UITableView *)tableView numberOfRowsInSection:(NSInteger)section {
    return 5;
}

- (NSString *)tableView:(UITableView *)tableView titleForHeaderInSection:(NSInteger)section {
    return self.working ? @"正在保存字体…" : fontSummary180();
}

- (NSString *)tableView:(UITableView *)tableView titleForFooterInSection:(NSInteger)section {
    return @"支持 TTF、OTF、TTC 和 OTC，字体集合使用第一个字型。导入后自动启用。关闭开关保留字体。更换字体后，已打开的 Flutter 页面可能需要重启微信刷新。图片、图标和字体中缺少的字形保留原样。";
}

- (UITableViewCell *)tableView:(UITableView *)tableView cellForRowAtIndexPath:(NSIndexPath *)path {
    WCDPreferenceCell181 *cell = [tableView dequeueReusableCellWithIdentifier:@"WCD117FSOption" forIndexPath:path];
    UIListContentConfiguration *content = [UIListContentConfiguration subtitleCellConfiguration];
    UIView *trailing=nil;
    content.imageProperties.tintColor=UIColor.systemIndigoColor;
    BOOL canUse=!self.working&&!fontLegacy180;
    if(path.row==0){
        content.text=@"启用自定义字体";
        content.image=[UIImage systemImageNamed:@"textformat.size"];
        if(!fontReady180())content.secondaryText=fontLegacy180?@"移除旧字体插件并重新签名后使用。":@"请先导入字体";
        UISwitch *toggle=[UISwitch new];
        toggle.on=fontEnabled180();
        toggle.enabled=canUse&&fontReady180();
        toggle.accessibilityLabel=content.text;
        [toggle addTarget:self action:@selector(changeFont:) forControlEvents:UIControlEventValueChanged];
        trailing=toggle;
    }else if(path.row==1){
        content.text=@"山川湖海，见字如面。\nWeChat  Aa  0123456789";
        content.secondaryText=@"当前效果预览";
        content.textProperties.font=fontEnabled180()?WCD117FSCurrentSelection().font:[UIFont systemFontOfSize:17];
    }else if(path.row==2){
        content.text=@"从文件导入字体";
        content.image=[UIImage systemImageNamed:@"folder"];
        trailing=preferenceArrow181(nil,NO);
    }else if(path.row==3){
        content.text=@"字体诊断";
        content.image=[UIImage systemImageNamed:@"info.circle"];
        trailing=preferenceArrow181(nil,NO);
    }else{
        content.text=@"恢复系统字体";
        content.image=[UIImage systemImageNamed:@"arrow.counterclockwise"];
        content.imageProperties.tintColor=UIColor.systemRedColor;
        content.textProperties.color=UIColor.systemRedColor;
    }
    if(!canUse)content.textProperties.color=UIColor.tertiaryLabelColor;
    cell.userInteractionEnabled=canUse;
    cell.selectionStyle=canUse&&path.row>=2?UITableViewCellSelectionStyleDefault:UITableViewCellSelectionStyleNone;
    [cell bind:content trailing:trailing];
    return cell;
}
- (void)changeFont:(UISwitch *)toggle {
    if(self.working||fontLegacy180)return;
    fontActivate180(toggle.on,YES);
    self.changed=YES;
    [self.tableView reloadData];
}
- (void)tableView:(UITableView *)tableView didSelectRowAtIndexPath:(NSIndexPath *)path {
    [tableView deselectRowAtIndexPath:path animated:YES];
    if(self.working||fontLegacy180||path.row<2||self.presentedViewController)return;
    if(path.row==3){[self showDiagnostics];return;}
    if(path.row==2){
        NSMutableOrderedSet<UTType *> *types = [NSMutableOrderedSet orderedSetWithObject:UTTypeFont];
        for (NSString *extension in @[@"ttf", @"otf", @"ttc", @"otc"]) {
            UTType *type = [UTType typeWithFilenameExtension:extension];
            if (type) [types addObject:type];
        }
        UIDocumentPickerViewController *picker = [[UIDocumentPickerViewController alloc]
            initForOpeningContentTypes:types.array asCopy:YES];
        picker.delegate = self;
        picker.allowsMultipleSelection = NO;
        [self presentViewController:picker animated:YES completion:nil];
        return;
    }

    UIAlertController *alert=[UIAlertController alertControllerWithTitle:@"恢复系统字体？"
        message:@"这会删除微信内保存的字体副本。只想暂停时，关闭上面的开关即可。" preferredStyle:UIAlertControllerStyleAlert];
    [alert addAction:[UIAlertAction actionWithTitle:@"取消" style:UIAlertActionStyleCancel handler:nil]];
    [alert addAction:[UIAlertAction actionWithTitle:@"恢复" style:UIAlertActionStyleDestructive handler:^(__unused UIAlertAction *action){
        [self restoreFont];
    }]];
    [self presentViewController:alert animated:YES completion:nil];
}
- (void)restoreFont {
    NSError *error = nil;
    NSURL *retired=nil;
    if (!WCD117FSRestoreSystemFont(&retired,&error)) {
        [self showMessage:@"无法恢复字体" body:error.localizedDescription ?: @"无法保存设置。"];
        return;
    }
    fontActivate180(NO,YES);
    if(retired)[NSFileManager.defaultManager removeItemAtURL:retired error:NULL];
    self.changed=YES;
    [self.tableView reloadData];
    [self showMessage:@"已恢复系统字体" body:@"重启微信后，已打开的页面会使用系统字体。"];
}

- (void)documentPicker:(UIDocumentPickerViewController *)controller didPickDocumentsAtURLs:(NSArray<NSURL *> *)urls {
    NSURL *source = urls.firstObject;
    if (!source || self.working || fontLegacy180) return;
    self.working = YES;
    WCD182Importing=YES;
    self.navigationItem.hidesBackButton=YES;
    self.modalInPresentation = YES;
    self.navigationController.modalInPresentation = YES;
    self.navigationItem.rightBarButtonItem.enabled = NO;
    [self.tableView reloadData];

    dispatch_async(dispatch_get_global_queue(QOS_CLASS_USER_INITIATED, 0), ^{
        NSError *error = nil;
        NSURL *retired=nil;
        BOOL imported = WCD117FSImportFont(source, &retired, &error);
        dispatch_async(dispatch_get_main_queue(), ^{
            self.working = NO;
            WCD182Importing=NO;
            self.navigationItem.hidesBackButton=NO;
            if(imported){
                fontActivate180(YES,YES);
                if(retired)[NSFileManager.defaultManager removeItemAtURL:retired error:NULL];
                self.changed=YES;
            }
            self.modalInPresentation = NO;
            self.navigationController.modalInPresentation = NO;
            self.navigationItem.rightBarButtonItem.enabled = YES;
            [self.tableView reloadData];
            if (!imported) {
                self.pendingImportError = error.localizedDescription ?: @"请重新选择字体文件。";
                [self showPendingImportError];
            }
        });
    });
}

@end


static void fontLoad180(NSUserDefaults *defaults){
    fontLegacy180=NSClassFromString(@"WCFSSettings")!=Nil||NSClassFromString(@"WCFSSelection")!=Nil;
    for(uint32_t i=0,n=_dyld_image_count();!fontLegacy180&&i<n;++i){
        const char *p=_dyld_get_image_name(i);
        const char *slash=p?strrchr(p,'/'):NULL;
        if(p&&!strcasecmp(slash?slash+1:p,"WCFontSwitch.dylib"))fontLegacy180=YES;
    }
    if(fontLegacy180)return;
    // A paused font need not be read or parsed during cold start.
    id value=[defaults objectForKey:fontSwitchKey180];
    if([value isKindOfClass:NSNumber.class]&&![value boolValue]){
        fontDeferred180=YES;
        return;
    }
    WCD117FSInitializeFontStore();
    if(fontReady180())fontActivate180(YES,NO);
}

// A scene can be opened directly by a notification or an URL, before
// applicationDidBecomeActive. Recover once at the earliest available event.
static BOOL WCD182CanRetry(BOOL unlocked,BOOL legacy,BOOL importing,BOOL pending,BOOL active,unsigned attempts){
    return pending&&!legacy&&!importing&&!active&&(unlocked||attempts<3);
}
static void WCD182RecoverFont(BOOL unlocked){
    if(!NSThread.isMainThread||!WCD182CanRetry(unlocked,fontLegacy180,WCD182Importing,
        WCD182RetryPending,fontEnabled180(),atomic_load(&WCD182FontRetries)))return;
    NSUserDefaults *defaults=NSUserDefaults.standardUserDefaults;
    id saved=[defaults objectForKey:fontSwitchKey180];
    if(!saved&&!unlocked&&atomic_load(&WCD182FontRetries)>0)return;
    if([saved isKindOfClass:NSNumber.class]&&![saved boolValue]){
        WCD182RetryPending=NO;
        fontDeferred180=YES;
        return;
    }
    atomic_fetch_add(&WCD182FontRetries,1);
    WCD117FSInitializeFontStore();
    if(!fontReady180()){
        if(unlocked&&!saved)WCD182RetryPending=NO;
        return;
    }
    WCD182RetryPending=NO;
    fontActivate180(YES,NO);
    refreshEntry181();
    for(UIScene *scene in UIApplication.sharedApplication.connectedScenes)
        if([scene isKindOfClass:UIWindowScene.class])WCD117FSRefreshWindowTypography(((UIWindowScene *)scene).keyWindow);
}
