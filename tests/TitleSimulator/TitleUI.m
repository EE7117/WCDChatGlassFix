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
