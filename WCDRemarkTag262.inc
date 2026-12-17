// The label/chevron row is already backed by a remark card. Its content
// view can start clear and acquire another opaque rounded fill after layout.
// Keep its layer in the existing observer from the first successful mount.
@interface WCDTagFill262 : NSObject
@property(nonatomic,strong) UIColor *viewColor;
@property(nonatomic,strong) UIColor *layerColor;
@property(nonatomic) BOOL opaque;
@property(nonatomic) BOOL changed;
@property(nonatomic) BOOL madeTransparent264,rounded264;
@property(nonatomic) CGFloat originalRadius264,appliedRadius264;
@property(nonatomic) unsigned kind264;
@end
@implementation WCDTagFill262
@end

static BOOL remarkTagContent262(UIView *plate,UITableView *table){
    UIView *row=plate.superview;
    if(!table||row.superview!=table||row.class!=UITableViewCell.class||
       ((UITableViewCell *)row).contentView!=plate||!remarkFillsRow538(plate,row))return NO;
    UIView *arrow=remarkChild538(plate,@"UIImageView");
    return remarkChild538(plate,@"MMUILabel")&&arrow.bounds.size.width>0&&arrow.bounds.size.width<=20;
}
static WCDTagFill262 *tagRecord262(NSArray *original){
    return original.count==1&&[original.firstObject isKindOfClass:WCDTagFill262.class]?original.firstObject:nil;
}
static BOOL tagPainted262(UIView *plate){
    CGColorRef paint=plate.layer.backgroundColor;
    return settingsHasFill530(plate)||(paint&&CGColorGetAlpha(paint)>.01);
}
static void clearTag262(WCGSettingsCards530 *state,UIView *plate){
    WCDTagFill262 *record=tagRecord262([state.fills objectForKey:plate]);
    if(!record){
        record=[WCDTagFill262 new];
        [state.fills setObject:@[record] forKey:plate];
    }
    // An empty image view can be declared opaque with no background
    // color. It still sits in front of the glass. Save that flag separately.
    if(!record.changed&&!record.madeTransparent264)record.opaque=plate.opaque;
    if(plate.opaque){record.madeTransparent264=YES;plate.opaque=NO;}
    if(wcdTagPaint262(1,tagPainted262(plate),record.changed)!=WCDClear262)return;
    CGColorRef paint=plate.layer.backgroundColor;
    if(!record.changed||settingsHasFill530(plate))record.viewColor=plate.backgroundColor;
    BOOL distinct=paint&&(!record.viewColor||!CGColorEqualToColor(paint,record.viewColor.CGColor));
    record.layerColor=distinct?[UIColor colorWithCGColor:paint]:nil;
    record.changed=YES;
    if(settingsHasFill530(plate))plate.backgroundColor=UIColor.clearColor;
    paint=plate.layer.backgroundColor;
    if(paint&&CGColorGetAlpha(paint)>.01)plate.layer.backgroundColor=UIColor.clearColor.CGColor;
    if(plate.opaque){record.madeTransparent264=YES;plate.opaque=NO;}
}
static void restoreTag262(UIView *plate,WCDTagFill262 *record){
    if(record.rounded264&&fabs(plate.layer.cornerRadius-record.appliedRadius264)<.01)
        plate.layer.cornerRadius=record.originalRadius264;
    if(record.madeTransparent264&&!plate.opaque)plate.opaque=record.opaque;
    if(wcdTagPaint262(0,tagPainted262(plate),record.changed)!=WCDRestore262)return;
    plate.backgroundColor=record.viewColor;
    if(record.layerColor&&(!plate.layer.backgroundColor||!CGColorEqualToColor(record.layerColor.CGColor,plate.layer.backgroundColor)))
        plate.layer.backgroundColor=record.layerColor.CGColor;
}
