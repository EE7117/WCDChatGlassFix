@import UIKit;
@import XCTest;

@interface TitleUI : XCTestCase @end
@implementation TitleUI
- (void)testRealTitleTracking {
    XCUIApplication *app = [XCUIApplication new];
    [app launch];
    XCUIElement *status = app.staticTexts[@"stats"];
    XCTAssertTrue([status waitForExistenceWithTimeout:12]);
    NSLog(@"TITLE305_UI start %@",status.label);
    // Offset probes by ~12 pt to miss the 1 pt alignment host on purpose.
    for(int i=0;i<4;i++){
        XCUICoordinate *point=[app coordinateWithNormalizedOffset:CGVectorMake(.53,.20+i*.15)];
        [point pressForDuration:(i==0?0.85:0.45)];
        NSLog(@"TITLE305_UI layout %d %@",i,status.label);
    }
    XCUICoordinate *point=[app coordinateWithNormalizedOffset:CGVectorMake(.53,.20)];
    [point pressForDuration:.45 thenDragToCoordinate:[app coordinateWithNormalizedOffset:CGVectorMake(.94,.20)]];
    NSString *report=status.label;
    NSLog(@"TITLE305_UI drag %@",report);
    NSMutableDictionary *values=[NSMutableDictionary dictionary];
    for(NSString *part in [report componentsSeparatedByCharactersInSet:NSCharacterSet.whitespaceAndNewlineCharacterSet]){
        NSArray *pair=[part componentsSeparatedByString:@"="];
        if(pair.count==2)values[pair[0]]=@([pair[1] integerValue]);
    }
    XCTAssertGreaterThan([values[@"during"] integerValue], [values[@"restored"] integerValue]+10,
                         @"Title pixels must change on press and return towards rest");
    XCTAssertGreaterThanOrEqual([values[@"restored"] integerValue],0);
    for(NSString *key in @[@"buttons",@"bar",@"caption",@"narrow",@"down",@"tracking",@"highlight",
                           @"release",@"upIn",@"exit",@"upOut"]){
        NSInteger expected=[@{@"buttons":@4,@"bar":@4,@"caption":@1,@"narrow":@1,@"upIn":@4,
                               @"exit":@1,@"upOut":@1}[key] integerValue];
        XCTAssertEqual([values[key] integerValue],expected?:5,@"Unexpected %@ in %@",key,report);
    }
}
@end
