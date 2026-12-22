#import <UIKit/UIGestureRecognizerSubclass.h>
static NSInteger avatarPercent331=100;
#import "WCDAppearance331.inc"
static NSString *rightSource661,*rightHandler661,*rightDelegate660;
static BOOL rightEdgeEnabled661,rightContentEnabled661;
#import "RightPan331.inc"
#import "VoiceHost331.inc"

@interface MMHeadImageView : UIView @end
@implementation MMHeadImageView
- (void)setHeadImageViewCornerRadius:(double)radius {self.layer.cornerRadius=radius;}
@end
@interface FakeHeadImageView : UIView @end
@implementation FakeHeadImageView @end
@interface WCSearchController : UISearchController
@property(nonatomic,weak) UIView *fixtureRoot;
@property(nonatomic,weak) id wcSearchControllDelegate;
@end
@implementation WCSearchController
- (UIView *)viewIfLoaded {return self.fixtureRoot;}
- (BOOL)isActive {return YES;}
@end
@interface MsgSearchHelper : NSObject
@property(nonatomic,weak) UILabel *report;
@property(nonatomic,weak) UIWindow *window;
@property(nonatomic) NSInteger starts,ends,moves,points;
@end
@implementation MsgSearchHelper
- (void)handlePanGesture:(UIPanGestureRecognizer *)pan {
    UIWindow *window=self.window;
    if(pan.state==UIGestureRecognizerStateBegan){
        self.starts++;
        if([pan locationInView:window].x<window.bounds.size.width*.3&&
           [pan locationOfTouch:0 inView:window].x<window.bounds.size.width*.3)self.points++;
    }
    if(pan.state==UIGestureRecognizerStateChanged&&[pan translationInView:window].x>10&&[pan velocityInView:window].x>0)self.moves++;
    if(pan.state==UIGestureRecognizerStateEnded){
        self.ends++;
        dispatch_async(dispatch_get_main_queue(),^{
            self.report.text=[NSString stringWithFormat:@"starts=%ld ends=%ld moves=%ld points=%ld reset=%d",
                (long)self.starts,(long)self.ends,(long)self.moves,(long)self.points,((WCGRightPan660 *)pan).wcgHandler660==nil];
        });
    }
}
@end
@interface FixtureOwner331 : UIViewController <UIGestureRecognizerDelegate>
@property(nonatomic,strong) MsgSearchHelper *m_oMsgSearchHelper;
@property(nonatomic,strong) WCSearchController *fixtureSearch;
@end
@implementation FixtureOwner331
- (BOOL)gestureRecognizerShouldBegin:(UIGestureRecognizer *)pan {
    return [(WCGRightPan660 *)pan wcgSearch331:self.fixtureSearch owner:self];
}
@end
static void installAppearanceFixture331(UIWindow *window){
    installLooks331();NSUInteger hooks=installed331;installLooks331();
    FixtureOwner331 *owner=[FixtureOwner331 new];
    window.rootViewController=owner;
    [window makeKeyAndVisible];
    UIView *root=owner.view;
    root.backgroundColor=UIColor.systemBackgroundColor;
    dispatch_async(dispatch_get_main_queue(),^{
        UIView *fake=[[FakeHeadImageView alloc] initWithFrame:CGRectMake(20,90,54,54)];
        [root addSubview:fake];
        BOOL cold=fake.layer.cornerRadius==27&&fake.clipsToBounds&&hooks>0&&hooks==installed331;
        UIView *head=[[MMHeadImageView alloc] initWithFrame:CGRectMake(100,90,56,56)];
        head.layer.cornerRadius=5;
        UIImageView *image=[[UIImageView alloc] initWithFrame:head.bounds];
        image.layer.borderWidth=2;
        [head addSubview:image];[root addSubview:head];
        BOOL first=head.layer.cornerRadius==28;
        [(MMHeadImageView *)head setHeadImageViewCornerRadius:5];
        BOOL initial=first&&head.layer.cornerRadius==28&&image.layer.cornerRadius==28&&image.layer.borderWidth==2;
        [image removeFromSuperview];
        head.frame=CGRectMake(100,90,40,40);
        UIImageView *next=[[UIImageView alloc] initWithFrame:head.bounds];[head addSubview:next];
        [head setNeedsLayout];[head layoutIfNeeded];
        BOOL swap=next.layer.cornerRadius==20&&head.layer.cornerRadius==20;
        UIView *badge=[[UIView alloc] initWithFrame:CGRectMake(32,-3,12,12)];
        [head addSubview:badge];[head setNeedsLayout];[head layoutIfNeeded];
        BOOL badges=!head.clipsToBounds&&badge.layer.cornerRadius==0&&next.clipsToBounds;
        avatarPercent331=60;refreshLooks331(YES,NO);
        BOOL percent=next.layer.cornerRadius==12;
        MMTableView *list=[[MMTableView alloc] initWithFrame:CGRectMake(10,156,320,40) style:UITableViewStylePlain];
        list.separatorStyle=UITableViewCellSeparatorStyleSingleLine;list.separatorColor=UIColor.grayColor;
        [root addSubview:list];
        MMTableViewCell *cell=[[MMTableViewCell alloc] initWithStyle:UITableViewCellStyleDefault reuseIdentifier:nil];
        cell.frame=CGRectMake(10,202,320,58);
        [root addSubview:cell];[cell layoutIfNeeded];
        UIView *row=cell.contentView;
        UIView *line=block314(row,CGRectMake(18,row.bounds.size.height-.333,280,.333),UIColor.lightGrayColor);
        UIView *keep=block314(row,CGRectMake(18,25,280,.5),UIColor.grayColor);
        UIView *control=block314(row,CGRectMake(18,0,280,1),UIColor.systemBlueColor);
        [cell setNeedsLayout];[cell layoutIfNeeded];
        BOOL lines=[line.backgroundColor isEqual:UIColor.clearColor]&&[list.separatorColor isEqual:UIColor.clearColor]&&
            [keep.backgroundColor isEqual:UIColor.grayColor]&&[control.backgroundColor isEqual:UIColor.systemBlueColor];
        line.frame=CGRectMake(10,18,200,1);[cell setNeedsLayout];[cell layoutIfNeeded];
        BOOL reuse=[line.backgroundColor isEqual:UIColor.lightGrayColor];
        line.frame=CGRectMake(18,0,280,.333);[cell setNeedsLayout];[cell layoutIfNeeded];
        next.layer.cornerRadius=7;
        fixtureEnabled307=NO;refreshLooks331(YES,YES);
        BOOL restore=[list.separatorColor isEqual:UIColor.grayColor]&&[line.backgroundColor isEqual:UIColor.lightGrayColor]&&
            !fake.clipsToBounds&&head.layer.cornerRadius==5&&image.layer.cornerRadius==0&&next.layer.cornerRadius==7;
        fixtureEnabled307=YES;avatarPercent331=100;refreshLooks331(YES,YES);
        BOOL live=next.layer.cornerRadius==20&&[line.backgroundColor isEqual:UIColor.clearColor];
        MsgSearchHelper *helper=[MsgSearchHelper new];helper.window=window;
        owner.m_oMsgSearchHelper=helper;
        WCSearchController *search=[[WCSearchController alloc] initWithSearchResultsController:nil];
        owner.fixtureSearch=search;search.fixtureRoot=root;
        MsgSearchHelper *stale=[MsgSearchHelper new];search.wcSearchControllDelegate=stale;
        BOOL scope=!searchTarget331(search,owner,window);
        search.wcSearchControllDelegate=helper;
        scope=scope&&searchTarget331(search,owner,window)==helper;
        WCGRightPan660 *pan=[WCGRightPan660 new];pan.delegate=owner;
        [window addGestureRecognizer:pan];
        UILabel *report=[[UILabel alloc] initWithFrame:CGRectMake(8,290,root.bounds.size.width-16,190)];
        report.accessibilityIdentifier=@"looksStats";report.numberOfLines=0;
        report.text=[NSString stringWithFormat:@"cold=%d initial=%d swap=%d badge=%d percent=%d lines=%d reuse=%d restore=%d live=%d scope=%d voice=%d",
           cold,initial,swap,badges,percent,lines,reuse,restore,live,scope,flightTest331(root)];
        [root addSubview:report];
        UILabel *drag=[[UILabel alloc] initWithFrame:CGRectMake(8,486,root.bounds.size.width-16,84)];
        drag.accessibilityIdentifier=@"panStats";drag.numberOfLines=0;drag.text=@"等待滑动";
        helper.report=drag;[root addSubview:drag];
    });
}
