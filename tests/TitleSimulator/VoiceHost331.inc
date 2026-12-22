// Synthetic shapes only. Exercise the production colour policy, registry, presentation
// frame and mask ownership without a microphone, conversation or message sender.
#import "FlightFunctions331.inc"
#import "WCDVoice331.inc"
@interface RecordInfoContentView : UIView
@property(nonatomic,strong) CALayer *fakeAnimateLayer;
@end
@implementation RecordInfoContentView @end
static BOOL flightTest331(UIView *root){
    installRecord331();
    RecordInfoContentView *info=[[RecordInfoContentView alloc] initWithFrame:root.bounds];
    [root addSubview:info];
    CALayer *tile=[CALayer layer];
    CGFloat width=info.bounds.size.width,height=info.bounds.size.height;
    CGRect start=CGRectMake(width-150,height*.72,84,42);
    tile.frame=start;
    UIColor *green=[UIColor colorWithRed:0 green:173./255 blue:74./255 alpha:1];
    tile.backgroundColor=green.CGColor;
    info.fakeAnimateLayer=tile;
    [info.layer addSublayer:tile];
    BOOL record=activeRecord331(root.window)==info&&recordLayer331(info)==tile&&flightCarrier331(tile,root.window)==info;
    UIGraphicsImageRenderer *r=[[UIGraphicsImageRenderer alloc] initWithSize:start.size];
    UIImage *image=[r imageWithActions:^(UIGraphicsImageRendererContext *ctx){
        [green setFill];[ctx fillRect:CGRectMake(0,0,84,42)];
    }];
    BOOL bitmap=voiceBitmapGreen331(image.CGImage)&&!voiceTileGreen624(UIColor.systemBlueColor);
    CALayer *foreign=[CALayer layer];tile.mask=foreign;
    BOOL guarded=flightCarrier331(tile,root.window)==nil;
    tile.mask=nil;
    WCDFlightPlate331 *plate=[WCDFlightPlate331 new];
    UIView *glass=[[UIView alloc] initWithFrame:start];
    [info addSubview:glass];plate.source=tile;plate.glass=glass;
    plate.owned=[CALayer layer];tile.mask=plate.owned;
    BOOL follows=[plate align]&&CGRectEqualToRect(glass.frame,start);
    [tile removeFromSuperlayer];
    BOOL removed=![plate align];[plate detach];
    removed=removed&&!tile.mask&&!glass.superview;
    tile.mask=foreign;[plate detach];guarded=guarded&&tile.mask==foreign;
    [info removeFromSuperview];
    return record&&bitmap&&guarded&&follows&&removed;
}
