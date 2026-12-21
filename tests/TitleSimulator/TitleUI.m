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
- (void)testAnchorGeometry {
    XCUIApplication *app=[XCUIApplication new];
    app.launchArguments=@[@"-Multi307",@"-Geometry311"];
    [app launch];
    for(int i=0;i<6;i++){
        [app.buttons[[NSString stringWithFormat:@"probe%d",i]] tap];
        XCUIElement *one=[[app descendantsMatchingType:XCUIElementTypeAny] matchingPredicate:
            [NSPredicate predicateWithFormat:@"label == '逐条转发'"]].firstMatch;
        XCUIElement *two=[[app descendantsMatchingType:XCUIElementTypeAny] matchingPredicate:
            [NSPredicate predicateWithFormat:@"label == '合并转发'"]].firstMatch;
        XCTAssertTrue([one waitForExistenceWithTimeout:5]);
        NSLog(@"TITLE306_UI geometry311 i=%d screen=%@ one=%@ two=%@ menu=%@",i,
              NSStringFromCGRect(app.frame),NSStringFromCGRect(one.frame),NSStringFromCGRect(two.frame),
              app.menus.firstMatch.exists?NSStringFromCGRect(app.menus.firstMatch.frame):@"-");
        [one tap];
    }
}
- (void)testForwardMenu {
    XCUIApplication *app=[XCUIApplication new];
    app.launchArguments=@[@"-Multi307",@"-Five309",@"-Forward310"];
    [app launch];
    XCUIElement *status=app.staticTexts[@"multiStats"];
    XCTAssertTrue([status waitForExistenceWithTimeout:12]);
    NSDictionary *initial=readStats(status,@"mf310-start");
    XCTAssertEqualObjects(initial[@"scene"],@1);
    XCUIElement *forward=app.buttons[@"forward"];
    for(int i=0;i<4;i++){
        CGFloat sourceY=CGRectGetMinY(forward.frame);
        [forward tap];
        XCUIElement *option=[[app descendantsMatchingType:XCUIElementTypeAny] matchingPredicate:
            [NSPredicate predicateWithFormat:@"label == %@",i==1?@"合并转发":@"逐条转发"]].firstMatch;
        if(![option waitForExistenceWithTimeout:5]){
            readStats(status,@"mf310-missing");
            XCTFail(@"Expected the native menu in pass %d",i);
            return;
        }
        XCTAssertFalse(app.buttons[@"original2"].exists);
        XCTAssertLessThan(CGRectGetMidY(option.frame),sourceY);
        if(i<2)[option tap];
        else if(i==2)[[app coordinateWithNormalizedOffset:CGVectorMake(.8,.25)] tap];
        else {
            [XCUIDevice.sharedDevice pressButton:XCUIDeviceButtonHome];
            [app activate];
        }
        NSPredicate *closed=[NSPredicate predicateWithFormat:@"label CONTAINS 'showing=0'"];
        [self expectationForPredicate:closed evaluatedWithObject:status handler:nil];
        [self waitForExpectationsWithTimeout:5 handler:nil];
        NSDictionary *v=readStats(status,[NSString stringWithFormat:@"mf310-pass%d",i]);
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
    XCUIElement *cancel=app.buttons[@"original2"];
    XCTAssertTrue([cancel waitForExistenceWithTimeout:4]);
    [cancel tap];
    NSDictionary *v=readStats(status,@"mf310-unrelated");
    XCTAssertEqualObjects(v[@"opened"],@4);
    XCTAssertEqualObjects(v[@"cancels"],@3);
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
