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
