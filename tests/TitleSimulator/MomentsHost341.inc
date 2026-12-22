// Use the real classifier with synthetic layouts. A favorite may have no
// thumbnail, while an unfamiliar card must have both leading art and text.
#import "WCDMomentGeometry341.h"
#import "ShareClassifier341.inc"
@interface WCContentItemViewTemplateNews : UIView @end
@implementation WCContentItemViewTemplateNews @end
@interface WCContentItemViewTemplateMusic : UIView @end
@implementation WCContentItemViewTemplateMusic @end
@interface WCContentItemViewTemplateFav : UIView @end
@implementation WCContentItemViewTemplateFav @end
@interface WCContentItemViewTemplateGrid : UIView @end
@implementation WCContentItemViewTemplateGrid @end
@interface WCContentItemShareFixture : UIView @end
@implementation WCContentItemShareFixture @end

static BOOL shareFixtures341(void){
    UIView *post=[[UIView alloc] initWithFrame:CGRectMake(0,0,422,260)];
    for(Class type in @[WCContentItemViewTemplateNews.class,WCContentItemViewTemplateMusic.class,
                       WCContentItemViewTemplateFav.class,WCContentItemViewTemplateGrid.class,
                       WCContentItemShareFixture.class]){
        UIView *box=[[type alloc] initWithFrame:CGRectMake(76,58,340,59)];
        [post addSubview:box];
        box.backgroundColor=UIColor.systemGray6Color;
        UILabel *text=[[UILabel alloc] initWithFrame:CGRectMake(60,7,271,45)];
        [box addSubview:text];
        UIImageView *art=[[UIImageView alloc] initWithFrame:CGRectMake(6,6,46,46)];
        if(type==WCContentItemShareFixture.class&&momentShare341(box,post))return NO;
        if(type!=WCContentItemViewTemplateFav.class)[box addSubview:art];
        UIButton *play=[UIButton buttonWithType:UIButtonTypeCustom];
        play.frame=art.frame;[box addSubview:play];
        NSArray *plates=momentShare341(box,post);
        if(type==WCContentItemViewTemplateGrid.class){
            if(plates)return NO;
        }else if(![plates containsObject:box]||![plates containsObject:text]||
                  [plates containsObject:art]||[plates containsObject:play]||
                  [box hitTest:play.center withEvent:nil]!=play)return NO;
        [box removeFromSuperview];
    }
    return YES;
}
