@import UIKit;
@import XCTest;

static NSDictionary *readStats(XCUIElement *status,NSString *step){
    NSString *report=status.label;
    NSLog(@"TITLE306_UI %@ %@",step,report);
    NSMutableDictionary *values=[NSMutableDictionary dictionary];
    for(NSString *part in [report componentsSeparatedByCharactersInSet:NSCharacterSet.whitespaceAndNewlineCharacterSet]){
        NSArray *pair=[part componentsSeparatedByString:@"="];
        if(pair.count==2)values[pair[0]]=@([pair[1] doubleValue]);
    }
    return values;
}

@interface TitleUI : XCTestCase @end
@implementation TitleUI
- (void)testSticker340 {
    XCUIApplication *app=[XCUIApplication new];
    app.launchArguments=@[@"-Sticker340"];
    [app launch];
    XCUIElement *status=app.staticTexts[@"sticker340"];
    XCTAssertTrue([status waitForExistenceWithTimeout:15]);
    NSDictionary *v=readStats(status,@"sticker340");
    for(NSString *key in @[@"shares",@"guarded",@"edges",@"glass",@"round",@"hit",@"restore",@"rest",@"up",@"reverse",@"back",@"reused",@"off",@"safe"])
        XCTAssertEqual([v[key] intValue],1,@"missing %@ in %@",key,v);
    [app terminate];
}
- (void)testPad338 {
    XCUIApplication *app=[XCUIApplication new];
    app.launchArguments=@[@"-Pad338"];
    [app launch];
    XCUIElement *status=app.staticTexts[@"pad338"];
    XCTAssertTrue([status waitForExistenceWithTimeout:15]);
    NSDictionary *v=readStats(status,@"pad338");
    for(NSString *key in @[@"mount",@"order",@"hit",@"repair",@"held",@"change",@"secure",@"off"])
        XCTAssertEqual([v[key] intValue],1,@"missing %@ in %@",key,v);
    [app terminate];
}
- (void)testVoIP333 {
    XCUIApplication *app=[XCUIApplication new];
    app.launchArguments=@[@"-Calls333"];
    [app launch];
    XCUIElement *status=app.staticTexts[@"calls333"];
    XCTAssertTrue([status waitForExistenceWithTimeout:15]);
    NSDictionary *v=readStats(status,@"calls333");
    for(NSString *key in @[@"mount",@"hit",@"reuse",@"off",@"on",@"detach",@"result",@"nested",@"voice",@"video",@"clean"])
        XCTAssertEqual([v[key] intValue],1,@"missing %@ in %@",key,v);
    [app terminate];
}
- (void)testLooks331 {
    XCUIApplication *app=[XCUIApplication new];
    app.launchArguments=@[@"-Looks331"];
    [app launch];
    XCUIElement *status=app.staticTexts[@"looksStats"];
    XCTAssertTrue([status waitForExistenceWithTimeout:15]);
    NSDictionary *v=readStats(status,@"looks331");
    for(NSString *key in @[@"cold",@"initial",@"swap",@"badge",@"percent",@"lines",@"reuse",@"restore",@"live",@"scope",@"voice"])
        XCTAssertEqual([v[key] intValue],1,@"missing %@ in %@",key,v);
    XCUICoordinate *start=[app coordinateWithNormalizedOffset:CGVectorMake(.96,.72)];
    XCUICoordinate *end=[app coordinateWithNormalizedOffset:CGVectorMake(.4,.72)];
    for(int i=1;i<=2;i++){
        [start pressForDuration:.1 thenDragToCoordinate:end];
        NSDictionary *pan=readStats(app.staticTexts[@"panStats"],@"right331");
        for(NSString *key in @[@"starts",@"ends",@"points"])XCTAssertEqual([pan[key] intValue],i);
        XCTAssertGreaterThan([pan[@"moves"] intValue],0);
        XCTAssertEqual([pan[@"reset"] intValue],1);
    }
    [app terminate];
}
- (void)testHomeEdge330 {
    XCUIApplication *app=[XCUIApplication new];
    app.launchArguments=@[@"-Home330"];
    [app launch];
    XCUIElement *status=app.staticTexts[@"homeStats"];
    XCTAssertTrue([status waitForExistenceWithTimeout:15]);
    NSDictionary *v=readStats(status,@"home330");
    for(NSString *key in @[@"scope",@"chat",@"home",@"cancel",@"replace",@"foreign",@"release",@"live"])
        XCTAssertEqual([v[key] intValue],1,@"missing %@ in %@",key,v);
    [app terminate];
}
- (void)testCold326 {
    XCUIApplication *app=[XCUIApplication new];
    app.launchArguments=@[@"-Cold326"];
    [app launch];
    XCUIElement *status=app.staticTexts[@"coldStats"];
    XCTAssertTrue([status waitForExistenceWithTimeout:15]);
    NSDictionary *v=readStats(status,@"cold326");
    for(NSString *key in @[@"scope",@"untouched",@"empty",@"cancel",@"caption",@"rows",@"leave",@"once"])
        XCTAssertEqual([v[key] intValue],1,@"missing %@ in %@",key,v);
    XCTAssertEqual([v[@"resumes"] intValue],2);
    [app terminate];
}
- (void)testToastPlate320 {
    XCUIApplication *app=[XCUIApplication new];
    app.launchArguments=@[@"-Plate320"];
    [app launch];
    XCUIElement *status=app.staticTexts[@"plateStats"];
    XCTAssertTrue([status waitForExistenceWithTimeout:18]);
    NSDictionary *v=readStats(status,@"plate320");
    for(NSString *key in @[@"pre",@"stable",@"busy",@"bare",@"repaint",@"off",@"on",@"own",@"sibling"])
        XCTAssertEqual([v[key] intValue],1,@"missing %@ in %@",key,v);
    XCTAssertEqual([v[@"errors"] intValue],0);
    // Probe the actual composited image, not just the view's color property.
    UIImage *image=[[XCUIScreen mainScreen] screenshot].image;
    size_t width=(size_t)round(app.frame.size.width),height=(size_t)round(app.frame.size.height);
    XCTAssertTrue(width>=300&&height>=600&&image.CGImage!=NULL);
    if(width>=300&&height>=600&&image.CGImage){
        NSMutableData *pixels=[NSMutableData dataWithLength:width*height];
        CGColorSpaceRef gray=CGColorSpaceCreateDeviceGray();
        CGContextRef c=CGBitmapContextCreate(pixels.mutableBytes,width,height,8,width,gray,kCGImageAlphaNone);
        CGColorSpaceRelease(gray);
        XCTAssertTrue(c!=NULL);
        if(c){
            CGContextDrawImage(c,CGRectMake(0,0,width,height),image.CGImage);
            CGContextRelease(c);
            const uint8_t *data=pixels.bytes;
            int delta=0,caption=0,count=0;
            for(int dy=-55;dy<=55;dy++){
                const uint8_t *row=data+((int)height/2+dy)*width+width/2;
                for(int x=-50;x<=50;x++){
                    int diff=abs((int)row[x]-(int)row[-130]);
                    if(abs(dy)>=49){delta=MAX(delta,diff);count++;}
                    if(abs(dy)<12&&diff>55)caption++;
                }
            }
            NSLog(@"TITLE306_UI plate320 samples=%d maxDelta=%d ink=%d",count,delta,caption);
            XCTAssertLessThan(delta,22);
            XCTAssertGreaterThan(caption,12);
        }
    }
    [app terminate];
}
- (void)testSnack319 {
    XCUIApplication *app=[XCUIApplication new];
    app.launchArguments=@[@"-Snack319"];
    [app launch];
    XCUIElement *status=app.staticTexts[@"snackStats"];
    XCTAssertTrue([status waitForExistenceWithTimeout:18]);
    NSDictionary *v=readStats(status,@"snack319");
    for(NSString *key in @[@"save",@"loading",@"custom",@"fallback",@"ready",@"material",@"pass",
                            @"stable",@"follow",@"clean",@"guard",@"off",@"back",@"hide"])
        XCTAssertEqual([v[key] intValue],1,@"missing %@ in %@",key,v);
    XCTAssertEqual([v[@"errors"] intValue],0);
    XCTAssertEqual([v[@"sticker"] intValue],63,@"sticker result flags %@",v);
    XCTAssertEqual([v[@"adding"] intValue],127,@"loading transition flags %@",v);
    XCTAssertEqual([v[@"style"] intValue],1);
    XCTAssertEqual([v[@"pristine"] intValue],1);
    XCTAssertLessThanOrEqual([v[@"fill"] intValue],0);
    XCTAssertLessThanOrEqual([v[@"layer"] intValue],0);
    XCTAssertEqual([v[@"clear"] intValue],127,@"clear bubble flags %@",v);
    XCTAssertEqual([v[@"request"] intValue],1);
    XCTAssertEqualObjects(v[@"reported"],v[@"reference"]);
    // Compare identical interior regions in the rendered sample, native
    // Clear control and Regular negative control on a two-tone background.
    UIImage *image=[[XCUIScreen mainScreen] screenshot].image;
    int w=(int)round(app.frame.size.width),h=(int)round(app.frame.size.height);
    XCTAssertTrue(w>=320&&h>660&&image.CGImage);
    if(w>=320&&h>660&&image.CGImage){
        NSMutableData *data=[NSMutableData dataWithLength:w*h*4];
        CGColorSpaceRef space=CGColorSpaceCreateDeviceRGB();
        CGContextRef c=CGBitmapContextCreate(data.mutableBytes,w,h,8,w*4,space,
                                            kCGImageAlphaPremultipliedLast|kCGBitmapByteOrder32Big);
        CGColorSpaceRelease(space);
        XCTAssertTrue(c!=NULL);
        if(c){
            CGContextDrawImage(c,CGRectMake(0,0,w,h),image.CGImage);
            CGContextRelease(c);
            const uint8_t *rgb=data.bytes;
            double clearDelta=0,regularDelta=0;
            int count=0;
            for(int y=560;y<592;y++)for(int x=w/2-30;x<w/2+30;x++)for(int k=0;k<3;k++){
                int p=(y*w+x)*4+k;
                clearDelta+=abs(rgb[p-112*4]-rgb[p]);
                regularDelta+=abs(rgb[p+112*4]-rgb[p]);
                count++;
            }
            clearDelta/=count;regularDelta/=count;
            NSLog(@"TITLE306_UI bubble322 samples=%d clearDelta=%.3f regularDelta=%.3f",count,clearDelta,regularDelta);
            XCTAssertLessThan(clearDelta,10.0);
            XCTAssertGreaterThan(regularDelta,clearDelta+3.0);
        }
    }
    XCUIElement *tag=app.buttons[@"addTag319"];
    XCTAssertTrue([tag waitForExistenceWithTimeout:5]);
    [tag tap];
    XCTAssertEqual([readStats(status,@"snack319 action")[@"hits"] intValue],1);
    [app terminate];
}
- (void)testToast318 {
    XCUIApplication *app=[XCUIApplication new];
    app.launchArguments=@[@"-Toast318"];
    [app launch];
    XCUIElement *status=app.staticTexts[@"toastStats"];
    XCTAssertTrue([status waitForExistenceWithTimeout:18]);
    NSDictionary *v=readStats(status,@"toast318");
    for(NSString *key in @[@"mount",@"centered",@"pass",@"stable",@"change",@"dark",@"neutral",
          @"exit",@"loading",@"guard",@"off",@"back",@"swap",@"snow",@"rain",@"local",@"clean"])
        XCTAssertEqual([v[key] intValue],1,@"missing %@ in %@",key,v);
    XCTAssertEqual([v[@"error"] intValue],0);
    [app terminate];
}
- (void)testBanner317 {
    XCUIApplication *app=[XCUIApplication new];
    app.launchArguments=@[@"-Banner317"];
    [app launch];
    XCUIElement *status=app.staticTexts[@"bannerStats"];
    XCTAssertTrue([status waitForExistenceWithTimeout:18]);
    NSDictionary *v=readStats(status,@"banner317");
    for(NSString *key in @[@"mount",@"pass",@"stable",@"slide",@"stack",@"clean",@"dark",@"off",@"back",@"guard"])
        XCTAssertEqual([v[key] intValue],1,@"missing %@ in %@",key,v);
    XCTAssertEqual([v[@"error"] intValue],0);
    XCUICoordinate *origin=[app coordinateWithNormalizedOffset:CGVectorMake(0,0)];
    XCUICoordinate *start=[origin coordinateWithOffset:CGVectorMake(154,119)];
    [start tap];
    [start pressForDuration:.22 thenDragToCoordinate:[origin coordinateWithOffset:CGVectorMake(45,119)]];
    v=readStats(status,@"banner317 touch");
    XCTAssertEqual([v[@"taps"] intValue],1);
    XCTAssertEqual([v[@"high"] intValue],2);
    XCTAssertEqual([v[@"release"] intValue],2);
    XCTAssertEqual([v[@"drag"] intValue],1);
    XCTAssertEqual([v[@"held"] intValue],0);
    [app terminate];
}
- (void)testSnow316 {
    XCUIApplication *app=[XCUIApplication new];
    app.launchArguments=@[@"-Snow316"];
    [app launch];
    XCUIElement *status=app.staticTexts[@"snowStats"];
    XCTAssertTrue([status waitForExistenceWithTimeout:18]);
    NSDictionary *v=readStats(status,@"snow316");
    for(NSString *key in @[@"full",@"over",@"back",@"caps",@"tint",@"visible",@"touch",@"reuse",@"clean",@"partial"])
        XCTAssertEqual([v[key] intValue],1,@"missing %@ in %@",key,v);
    XCTAssertEqual([v[@"moves"] intValue],4);
    XCTAssertEqual([v[@"return325"] intValue],63,@"per-page snow %@",v);
    XCTAssertEqual([v[@"arrival327"] intValue],511,@"early page-local snow %@",v);
    XCTAssertEqual([v[@"dock328"] intValue],1023,@"dock projection and handoff %@",v);
    XCTAssertEqual([v[@"reopen325"] intValue],63,@"recreated pages %@",v);
    [app terminate];
}
- (void)testInputIcons315 {
    XCUIApplication *app=[XCUIApplication new];
    app.launchArguments=@[@"-Input315"];
    [app launch];
    XCTAssertTrue([app.staticTexts[@"inputReady"] waitForExistenceWithTimeout:12]);
    [XCUIDevice.sharedDevice pressButton:XCUIDeviceButtonHome];
    XCTAssertTrue([app waitForState:XCUIApplicationStateRunningBackground timeout:12]||
                  app.state==XCUIApplicationStateRunningBackgroundSuspended);
    [app activate];
    XCUIElement *status=app.staticTexts[@"inputStats"];
    XCTAssertTrue([status waitForExistenceWithTimeout:12]);
    NSDictionary *v=readStats(status,@"input315");
    for(NSString *key in @[@"light",@"dark",@"replaced",@"guard",@"restore",@"local"])
        XCTAssertEqual([v[key] intValue],1,@"missing %@ in %@",key,v);
    XCTAssertEqual([v[@"errors"] intValue],0);
    XCTAssertEqual([v[@"active"] intValue],2);
    [app terminate];
}
- (void)testHistoryBackground314 {
    for(int dark=0;dark<=1;dark++){
        XCUIApplication *app=[XCUIApplication new];
        app.launchArguments=dark?@[@"-History314",@"-DarkFixture"]:@[@"-History314"];
        [app launch];
        XCUIElement *status=app.staticTexts[@"baseStats"];
        XCTAssertTrue([status waitForExistenceWithTimeout:12]);
        NSDictionary *v=readStats(status,dark?@"history314-dark":@"history314-light");
        for(NSString *key in @[@"blank",@"populated",@"pixels",@"guard",@"stable",@"resume",@"restore",@"grid",@"emoji"])
            XCTAssertEqual([v[key] intValue],1,@"missing %@ in %@",key,v);
        XCTAssertEqual([v[@"errors"] intValue],0);
        XCTAssertEqual([v[@"mask"] intValue],255);
        XCTAssertEqual([v[@"base323"] intValue],1023,@"page backings %@",v);
        XCTAssertEqual([v[@"date323"] intValue],31,@"date plate %@",v);
        XCTAssertEqual([v[@"base324"] intValue],8191,@"initial, results, scope, feature detail and sheets %@",v);
        XCTAssertEqual([v[@"rim325"] intValue],15,@"stable search rim %@",v);
        [app terminate];
    }
}
- (void)testHistory313 {
    XCUIApplication *app=[XCUIApplication new];
    app.launchArguments=@[@"-History313"];
    [app launch];
    XCUIElement *status=app.staticTexts[@"historyStats"];
    XCTAssertTrue([status waitForExistenceWithTimeout:12]);
    NSDictionary *v=readStats(status,@"history313");
    for(NSString *key in @[@"field",@"base",@"cancel",@"restore",@"resize",@"emoji",@"guard",@"snow",@"resume"])
        XCTAssertEqual([v[key] intValue],1,@"missing %@ in %@",key,v);
    XCTAssertEqual([v[@"hooks"] intValue],127);
    XCTAssertEqual([v[@"errors"] intValue],0);
}
- (void)testMultiSelection {
    XCUIApplication *app=[XCUIApplication new];
    app.launchArguments=@[@"-Multi307"];
    [app launch];
    XCUIElement *status=app.staticTexts[@"multiStats"];
    XCTAssertTrue([status waitForExistenceWithTimeout:12]);
    XCUIElement *forward=app.buttons[@"forward"],*save=app.buttons[@"save"];
    XCUIElement *remove=app.buttons[@"remove"],*more=app.buttons[@"options"];
    NSDictionary *first=readStats(status,@"multi307-start");
    XCTAssertEqualObjects(first[@"active"],@1);
    XCTAssertEqualObjects(first[@"configs"],@4);
    XCTAssertEqualObjects(first[@"labels"],@3);
    XCTAssertEqualObjects(first[@"bg"],@0);
    XCTAssertFalse(save.enabled);
    XCTAssertGreaterThan(CGRectGetMinX(remove.frame),CGRectGetMaxX(more.frame)+5);
    XCTAssertEqualWithAccuracy(remove.frame.size.height,remove.frame.size.width,1);
    [[forward coordinateWithNormalizedOffset:CGVectorMake(.5,.5)] pressForDuration:.35 thenDragToCoordinate:[app coordinateWithNormalizedOffset:CGVectorMake(.5,.55)]];
    NSDictionary *cancelled=readStats(status,@"multi307-cancel");
    XCTAssertEqualObjects(cancelled[@"forward"],@0);
    XCTAssertEqualObjects(cancelled[@"held"],@0);
    [forward tap];
    XCTAssertTrue(save.enabled);
    [save tap];[more tap];[remove tap];
    NSDictionary *done=readStats(status,@"multi307-actions");
    for(NSString *key in @[@"forward",@"save",@"more",@"remove"])XCTAssertEqualObjects(done[key],@1);
    XCTAssertGreaterThanOrEqual([done[@"press"] integerValue],3);
    [app.buttons[@"toggle"] tap];
    NSDictionary *rest=readStats(status,@"multi307-off");
    XCTAssertEqualObjects(rest[@"active"],@0);
    XCTAssertEqualObjects(rest[@"configs"],first[@"initial"]);
    XCTAssertEqualObjects(rest[@"reverted"],@4);
    XCTAssertEqualObjects(rest[@"replaced"],@0);
    XCTAssertEqualObjects(rest[@"originals"],@4);
    XCTAssertEqualObjects(rest[@"labels"],@0);
    XCTAssertEqualObjects(rest[@"bg"],@1);
    XCTAssertLessThan(CGRectGetMidX(remove.frame),CGRectGetMidX(more.frame));
    [app.buttons[@"toggle"] tap];
    [app.buttons[@"hide"] tap];[app.buttons[@"hide"] tap];
    [forward tap];
    NSDictionary *back=readStats(status,@"multi307-back");
    XCTAssertEqualObjects(back[@"forward"],@2);
    XCTAssertEqualObjects(back[@"active"],@1);
    XCTAssertEqualObjects(back[@"remove"],@1);
    XCTAssertEqualObjects(back[@"errors"],@0);
}
- (void)testFiveButtonSelection {
    XCUIApplication *app=[XCUIApplication new];
    app.launchArguments=@[@"-Multi307",@"-Five309"];
    [app launch];
    XCUIElement *status=app.staticTexts[@"multiStats"];
    XCTAssertTrue([status waitForExistenceWithTimeout:12]);
    NSDictionary *first=readStats(status,@"multi309-start");
    XCTAssertEqualObjects(first[@"count"],@5);
    XCTAssertEqualObjects(first[@"roles"],@62);
    XCTAssertEqualObjects(first[@"labels"],@4);
    XCTAssertEqualObjects(first[@"glass"],@1);
    XCTAssertEqualObjects(first[@"bg"],@0);
    XCTAssertEqualObjects(first[@"active"],@1);
    XCUIElement *copyButton=app.buttons[@"duplicate"],*remove=app.buttons[@"remove"];
    XCUIElement *more=app.buttons[@"options"];
    XCTAssertGreaterThan(CGRectGetMinX(remove.frame),CGRectGetMaxX(more.frame)+5);
    XCTAssertGreaterThanOrEqual(copyButton.frame.size.width,44.);
    [[copyButton coordinateWithNormalizedOffset:CGVectorMake(.5,.5)] pressForDuration:.35
        thenDragToCoordinate:[app coordinateWithNormalizedOffset:CGVectorMake(.5,.55)]];
    NSDictionary *cancelled=readStats(status,@"multi309-cancel");
    XCTAssertEqualObjects(cancelled[@"copied"],@0);
    XCTAssertEqualObjects(cancelled[@"held"],@0);
    [app.buttons[@"forward"] tap];[copyButton tap];[app.buttons[@"save"] tap];[more tap];[remove tap];
    NSDictionary *actions=readStats(status,@"multi309-actions");
    for(NSString *key in @[@"forward",@"copied",@"save",@"more",@"remove"])XCTAssertEqualObjects(actions[key],@1);
    [app.buttons[@"toggle"] tap];
    NSDictionary *rest=readStats(status,@"multi309-off");
    XCTAssertEqualObjects(rest[@"glass"],@0);
    XCTAssertEqualObjects(rest[@"bg"],@1);
    XCTAssertEqualObjects(rest[@"originals"],@5);
    XCTAssertEqualObjects(rest[@"configs"],rest[@"initial"]);
    XCTAssertEqualWithAccuracy(copyButton.frame.size.width,36.,1.);
    XCTAssertLessThan(CGRectGetMidX(remove.frame),CGRectGetMidX(more.frame));
    [app.buttons[@"toggle"] tap];
    [app.buttons[@"uncertain"] tap];
    NSDictionary *icons=readStats(status,@"multi309-unknown");
    XCTAssertEqualObjects(icons[@"active"],@1);
    XCTAssertEqualObjects(icons[@"configs"],@1);
    XCTAssertGreaterThan([icons[@"icons"] intValue],0);
    [copyButton tap];
    [app.buttons[@"uncertain"] tap];
    NSDictionary *conflict=readStats(status,@"multi309-conflict");
    XCTAssertEqualObjects(conflict[@"active"],@0);
    XCTAssertEqualObjects(conflict[@"glass"],@1);
    XCTAssertEqualObjects(conflict[@"bg"],@0);
    XCTAssertEqualObjects(conflict[@"copied"],@2);
    XCTAssertEqualObjects(conflict[@"configs"],@0);
    XCTAssertEqualObjects(conflict[@"remove"],@1);
    XCTAssertEqualObjects(conflict[@"errors"],@0);
    XCTAssertLessThan(CGRectGetMidX(remove.frame),CGRectGetMidX(more.frame));
}
- (void)testForwardMenu {
    XCUIApplication *app=[XCUIApplication new];
    app.launchArguments=@[@"-Multi307",@"-Five309",@"-Forward310"];
    [app launch];
    XCUIElement *status=app.staticTexts[@"multiStats"];
    XCTAssertTrue([status waitForExistenceWithTimeout:12]);
    NSDictionary *initial=readStats(status,@"mf311-start");
    XCTAssertEqualObjects(initial[@"scene"],@1);
    XCUIElement *forward=app.buttons[@"forward"];
    for(int i=0;i<8;i++){
        [forward tap];
        XCUIElement *option=[[app descendantsMatchingType:XCUIElementTypeAny] matchingPredicate:
            [NSPredicate predicateWithFormat:@"label == %@",i==1?@"合并转发":@"逐条转发"]].firstMatch;
        if(![option waitForExistenceWithTimeout:5]){
            readStats(status,@"mf311-missing");
            XCTFail(@"Expected the native menu in pass %d",i);
            return;
        }
        XCTAssertFalse(app.buttons[@"original2"].exists);
        XCUIElement *other=[[app descendantsMatchingType:XCUIElementTypeAny] matchingPredicate:
            [NSPredicate predicateWithFormat:@"label == %@",i==1?@"逐条转发":@"合并转发"]].firstMatch;
        CGRect rows=CGRectUnion(option.frame,other.frame);
        CGFloat dx=CGRectGetMidX(rows)-[initial[@"safeX"] doubleValue];
        CGFloat gap=[initial[@"top312"] doubleValue]-CGRectGetMaxY(rows),dy=gap-20;
        NSLog(@"TITLE306_UI geometry312 pass=%d action=%@ other=%@ dx=%.1f gap=%.1f",i,
              NSStringFromCGRect(option.frame),NSStringFromCGRect(other.frame),dx,gap);
        XCTAssertLessThanOrEqual(fabs(dx),8.);
        XCTAssertLessThanOrEqual(fabs(dy),9.);
        if(i<2)[option tap];
        else if(i!=3)[[app coordinateWithNormalizedOffset:CGVectorMake(.8,.25)] tap];
        else {
            [XCUIDevice.sharedDevice pressButton:XCUIDeviceButtonHome];
            [app activate];
        }
        NSPredicate *closed=[NSPredicate predicateWithFormat:@"label CONTAINS 'showing=0'"];
        [self expectationForPredicate:closed evaluatedWithObject:status handler:nil];
        [self waitForExpectationsWithTimeout:5 handler:nil];
        NSDictionary *v=readStats(status,[NSString stringWithFormat:@"mf311-pass%d",i]);
        XCTAssertEqualObjects(v[@"masks"],@(i+1));
        XCTAssertEqualObjects(v[@"retired"],@(i+1));
        XCTAssertEqualObjects(v[@"instant312"],@(MAX(0,i-1)));
        XCTAssertEqualObjects(v[@"down"],@(i+1));
        if(i==5)XCTAssertGreaterThanOrEqual([v[@"repeat"] intValue],6);
        if(i==6){
            XCTAssertGreaterThanOrEqual([v[@"recoveredSheet"] intValue],1);
            XCTAssertGreaterThanOrEqual([v[@"lookup"] intValue],1);
        }
        if(i==7){
            XCTAssertEqualObjects(v[@"masked312"],@1);
            XCTAssertGreaterThanOrEqual([v[@"remask"] intValue],2);
        }
        if(i==2)XCTAssertEqualObjects(v[@"rebound"],@1);
        if(i==3){
            XCTAssertEqualObjects(v[@"woke"],@1);
            XCTAssertEqualObjects(v[@"parked"],@1);
            XCTAssertGreaterThan([v[@"waited"] integerValue],0);
        }
        if(i>=2)XCTAssertEqualObjects(v[@"covered"],@1);
        XCTAssertEqualObjects(v[@"forward"],@(i+1));
        XCTAssertEqualObjects(v[@"opened"],@(i+1));
        XCTAssertEqualObjects(v[@"singles"],@1);
        XCTAssertEqualObjects(v[@"merges"],@(i>=1));
        XCTAssertEqualObjects(v[@"cancels"],@(MAX(0,i-1)));
        XCTAssertEqualObjects(v[@"recovered"],@1);
        XCTAssertEqualObjects(v[@"remove"],@0);
        XCTAssertEqualObjects(v[@"fallback"],@0);
        XCTAssertEqualObjects(v[@"stale"],@0);
    }
    [forward tap];
    NSPredicate *interrupted=[NSPredicate predicateWithFormat:@"label CONTAINS 'showing=0' AND label CONTAINS 'forward=9 '"];
    [self expectationForPredicate:interrupted evaluatedWithObject:status handler:nil];
    [self waitForExpectationsWithTimeout:7 handler:nil];
    NSDictionary *resume=readStats(status,@"mf312-hidden");
    XCTAssertEqualObjects(resume[@"opened"],@9);
    XCTAssertEqualObjects(resume[@"retired"],@9);
    XCTAssertEqualObjects(resume[@"cancels"],@7);
    XCTAssertEqualObjects(resume[@"instant312"],@7);
    XCTAssertEqualObjects(resume[@"covered"],@1);
    XCTAssertEqualObjects(resume[@"masks"],@9);
    XCTAssertEqualObjects(resume[@"recovered"],@1);
    XCTAssertGreaterThanOrEqual([resume[@"recoveredSheet"] intValue],2);
    XCTAssertEqualObjects(resume[@"fallback"],@0);
    XCTAssertEqualObjects(resume[@"stale"],@0);
    XCTAssertEqualObjects(resume[@"expired"],@0);
    XCTAssertEqualObjects(resume[@"refused"],@0);
    XCTAssertEqualObjects(resume[@"showing"],@0);
    [forward tap];
    XCUIElement *cancel=app.buttons[@"original2"];
    XCTAssertTrue([cancel waitForExistenceWithTimeout:4]);
    [cancel tap];
    NSDictionary *v=readStats(status,@"mf311-unrelated");
    XCTAssertEqualObjects(v[@"opened"],@9);
    XCTAssertEqualObjects(v[@"cancels"],@8);
    XCTAssertEqualObjects(v[@"singles"],@1);
    XCTAssertEqualObjects(v[@"merges"],@1);
    XCTAssertEqualObjects(v[@"showing"],@0);
}
- (void)testRealTitleTracking {
    XCUIApplication *app=[XCUIApplication new];
    [app launch];
    XCUIElement *status=app.staticTexts[@"stats"];
    XCTAssertTrue([status waitForExistenceWithTimeout:12]);
    readStats(status,@"start");
    // Probe beyond a one-point alignment slot. Measure presentation geometry
    // at release for each individual press, not just tint or event counts.
    CGFloat widths[]={124,125,51,94,93,132};
    for(int i=0;i<6;i++){
        XCUICoordinate *point=[app coordinateWithNormalizedOffset:CGVectorMake(.53,.14+i*.125)];
        [point pressForDuration:(i==0?.85:.55)];
        NSDictionary *state=readStats(status,[NSString stringWithFormat:@"layout%d",i]);
        XCTAssertEqual([state[@"sampled"] integerValue],i+1);
        XCTAssertEqualWithAccuracy([state[@"lastWidthDelta"] doubleValue],MIN(18,widths[i]*.14),.8);
    }
    XCUICoordinate *point=[app coordinateWithNormalizedOffset:CGVectorMake(.53,.14)];
    [point pressForDuration:.5 thenDragToCoordinate:[app coordinateWithNormalizedOffset:CGVectorMake(.94,.14)]];
    NSPredicate *rest=[NSPredicate predicateWithFormat:@"label CONTAINS 'measured=6 residual=0.000' AND label CONTAINS 'upOut=1'"];
    [self expectationForPredicate:rest evaluatedWithObject:status handler:nil];
    [self waitForExpectationsWithTimeout:6 handler:nil];
    NSDictionary *values=readStats(status,@"drag");
    XCTAssertGreaterThan([values[@"during"] integerValue], [values[@"restored"] integerValue]+10);
    XCTAssertGreaterThanOrEqual([values[@"restored"] integerValue],0);
    NSDictionary *expected=@{@"buttons":@6,@"bar":@5,@"caption":@2,@"narrow":@2,
        @"down":@7,@"tracking":@7,@"highlight":@7,@"release":@7,@"upIn":@6,@"exit":@1,
        @"upOut":@1,@"lift":@7,@"drop":@7,@"moved":@7,@"measured":@6};
    for(NSString *key in expected)
        XCTAssertEqualObjects(values[key],expected[key],@"Unexpected %@ in %@",key,values);
    // A normal quick tap can end before UIKit commits its first frame.
    // It must still lift once, return once and leave no expanded title.
    [point tap];
    NSPredicate *tapRest=[NSPredicate predicateWithFormat:@"label CONTAINS 'measured=6 residual=0.000' AND label CONTAINS 'drop=8 '"];
    [self expectationForPredicate:tapRest evaluatedWithObject:status handler:nil];
    [self waitForExpectationsWithTimeout:6 handler:nil];
    NSDictionary *tap=readStats(status,@"tap");
    XCTAssertEqualObjects(tap[@"upIn"],@7);
    XCTAssertEqualObjects(tap[@"lift"],@8);
    XCTAssertEqualObjects(tap[@"moved"],@8);
}
@end
