#import <UIKit/UIKit.h>

// Optional adapter for an app-owned navigation control. Use stable slot order.
// CGRectNull follows the complete anchor. Otherwise rect is in anchor coordinates.
typedef NS_ENUM(NSInteger, WCDSnowShape291) {
    WCDSnowRounded291, WCDSnowCapsule291, WCDSnowCircle291
};
@interface WCDSnowSurface291 : NSObject
@property(nonatomic,weak) UIView *anchor;
@property(nonatomic) CGRect rect;
@property(nonatomic) CGFloat radius;
@property(nonatomic) WCDSnowShape291 shape;
+ (instancetype)on:(UIView *)view rect:(CGRect)rect shape:(WCDSnowShape291)shape radius:(CGFloat)radius;
// Main thread. root is the scene window's rootViewController.view.
// Up to four surfaces. Pass nil to resume automatic layout discovery.
+ (void)setSurfaces:(NSArray<WCDSnowSurface291 *> *)items forRoot:(UIView *)root;
@end
