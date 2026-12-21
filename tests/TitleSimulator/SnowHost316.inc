// Production weather engine and renderer, with deterministic display samples.
// UIKit presents real sibling stacks. The device controls are synthetic.
#import <AVFoundation/AVPlayerLayer.h>
static char WCGSnapshotRadiusKey551;
#import "WCDSnow291.inc"

static void installSnowFixture316(UIWindow *w){
    UIViewController *home=[UIViewController new];
    UINavigationController *root=[[UINavigationController alloc] initWithRootViewController:home];
    w.rootViewController=root;w.overrideUserInterfaceStyle=UIUserInterfaceStyleLight;
    [w makeKeyAndVisible];
    home.view.backgroundColor=UIColor.systemBackgroundColor;
    dispatch_async(dispatch_get_main_queue(),^{
        WCDSnowOverlay291 *snow=[[WCDSnowOverlay291 alloc] initWithFrame:root.view.bounds];
        [root.view addSubview:snow];snow->_baseWindow=w;
        WSWorld *world=snow->_world;
        WSConfig cfg=wsDefaults();cfg.enabled=true;cfg.gravity=false;
        wsInit(world,316,cfg);
        [snow transition:nil page:home];
        [snow render:CACurrentMediaTime() elapsed:WSN_DT gravity:0 shake:0];
        double clock=world->time;
        int count=world->count;
        UIViewController *shortPage=[UIViewController new];
        shortPage.view.frame=CGRectMake(0,300,w.bounds.size.width,200);
        [w addSubview:shortPage.view];
        BOOL partial=wsHost316(w,shortPage)==root.view;
        [shortPage.view removeFromSuperview];
        UIViewController *device=[UIViewController new];
        UINavigationController *nav=[[UINavigationController alloc] initWithRootViewController:device];
        nav.modalPresentationStyle=UIModalPresentationFullScreen;
        device.view.backgroundColor=UIColor.systemBackgroundColor;
        UIScrollView *sheet=[[UIScrollView alloc] initWithFrame:device.view.bounds];
        sheet.autoresizingMask=UIViewAutoresizingFlexibleWidth|UIViewAutoresizingFlexibleHeight;
        sheet.contentInsetAdjustmentBehavior=UIScrollViewContentInsetAdjustmentNever;
        [device.view addSubview:sheet];
        UIButton *action=[[UIButton alloc] initWithFrame:CGRectMake(60,290,104,105)];
        [sheet addSubview:action];
        wsDeviceRim316(action,26);
        UIView *logout=[[UIView alloc] initWithFrame:CGRectMake(88,540,176,50)];
        [sheet addSubview:logout];wsDeviceRim316(logout,25);
        [root presentViewController:nav animated:NO completion:^{
            wsRememberNav292(nav,nav.navigationBar);
            UIViewController *page=wsFront313(w,root,nav);
            BOOL full=page==device&&[snow follow316:page moving:NO]&&snow.superview==nav.view;
            [snow transition:nil page:page];
            BOOL contiguous=world->time==clock&&world->count==count&&count>0;
            [snow render:CACurrentMediaTime() elapsed:WSN_DT gravity:0 shake:0];
            BOOL visible=NO;
            for(CALayer *layer in snow.layer.sublayers)
                if(!layer.hidden&&layer.contents&&[layer animationForKey:@"snow.flight"]){visible=YES;break;}
            BOOL touch=!snow.userInteractionEnabled&&snow.accessibilityElementsHidden&&
                [nav.view hitTest:[action convertPoint:CGPointMake(52,52) toView:nav.view] withEvent:nil]==action;
            int hits=0,surfaces=0;
            for(int k=0;k<WSN_SURFACES;k++){
                WSSurface *s=world->surfaces+k;
                UIView *anchor=[snow faceAt:k].anchor;
                if(!s->visible||(anchor!=action&&anchor!=logout))continue;
                surfaces++;
                double x=s->x+.5*s->width;
                WSParticle flake={.x=x,.previousX=x,.previousY=s->y-10,.y=s->y+2,.active=true,
                    .source=-1,.type=WSN_PUFF,.size=4,.mass=16};
                if(wsLand(world,&flake)&&s->loaded&&s->contacts==1&&s->radius==(anchor==action?26:25))hits++;
            }
            [snow placeSnow:CACurrentMediaTime()];
            BOOL tint=NO;
            int paths=0;
            for(CALayer *box in snow.layer.sublayers){
                if(box.hidden)continue;
                for(CALayer *layer in box.sublayers)if([layer isKindOfClass:CAShapeLayer.class]){
                    CAShapeLayer *cap=(id)layer;
                    if(!cap.path||CGPathIsEmpty(cap.path))continue;
                    paths++;
                    const CGFloat *c=CGColorGetComponents(cap.fillColor),*s=CGColorGetComponents(cap.strokeColor);
                    tint=CGColorGetNumberOfComponents(cap.fillColor)==4&&c[0]>.98&&c[2]>=c[0]&&c[3]>.94&&
                         s[0]>.49&&s[2]-s[0]<.21&&cap.lineWidth<.6;
                }
            }
            BOOL caps=surfaces==2&&hits==2&&paths>=2;
            [nav dismissViewControllerAnimated:NO completion:^{
                UIViewController *under=wsFront313(w,root,root);
                BOOL back=under==home&&[snow follow316:under moving:NO]&&snow.superview==root.view;
                BOOL clean=YES;
                for(int k=0;k<WSN_SURFACES;k++)
                    if(world->surfaces[k].loaded||[snow faceAt:k].anchor==action)clean=NO;
                UIViewController *another=[UIViewController new];
                another.modalPresentationStyle=UIModalPresentationOverFullScreen;
                another.view.backgroundColor=UIColor.systemBackgroundColor;
                [root presentViewController:another animated:NO completion:^{
                    UIViewController *front=wsFront313(w,root,root);
                    BOOL over=front==another&&[snow follow316:front moving:NO]&&snow.superview==another.view;
                    for(int i=0;i<100;i++)[snow follow316:front moving:NO];
                    [another dismissViewControllerAnimated:NO completion:^{
                        BOOL resumed=[snow follow316:wsFront313(w,root,root) moving:NO]&&snow.superview==root.view;
                        BOOL reuse=contiguous&&world==snow->_world&&count==world->count&&world->time>clock;
                        UILabel *status=[[UILabel alloc] initWithFrame:CGRectMake(12,170,w.bounds.size.width-24,280)];
                        status.numberOfLines=0;status.accessibilityIdentifier=@"snowStats";
                        status.text=[NSString stringWithFormat:@"full=%d over=%d back=%d caps=%d tint=%d visible=%d touch=%d reuse=%d clean=%d partial=%d moves=%lu hits=%d paths=%d surfaces=%d count=%d",
                            full,over,back&&resumed,caps,tint,visible,touch,reuse,clean,partial,snow->_moves316,hits,paths,surfaces,count];
                        [home.view addSubview:status];
                    }];
                }];
            }];
        }];
    });
}
