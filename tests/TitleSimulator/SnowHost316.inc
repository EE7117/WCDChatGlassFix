// Production weather engine and renderer, with deterministic display samples.
// UIKit presents real sibling stacks. The device controls are synthetic.
#import <AVFoundation/AVPlayerLayer.h>
static char WCGSnapshotRadiusKey551;
#import "WCDSnow291.inc"

static double mass325(WSSurface *s){
    double mass=0;
    for(int i=0;i<s->n;i++)mass+=s->height[i]*s->dx;
    return mass;
}
// Re-enter the same child through fresh controllers, with another page
// using identical input geometry in between. The old UI can disappear
// before the renderer is told about the pop.
static unsigned snowReopen325(void){
    WCDSnowOverlay291 *snow=[[WCDSnowOverlay291 alloc] initWithFrame:CGRectMake(0,0,440,956)];
    WSWorld *w=snow->_world;
    wsResize(w,440,956);
    UIViewController *home=[UIViewController new];
    home.view.frame=snow.bounds;
    UINavigationController *nav=[[UINavigationController alloc] initWithRootViewController:home];
    [nav loadViewIfNeeded];
    [snow transition:nil page:home];
    unsigned bits=0;
    for(int i=0;i<5;i++){
        @autoreleasepool {
            UIViewController *child=[UIViewController new];
            child.title=(i==1||i==3)?@"Second":@"First";
            child.view.frame=snow.bounds;
            [nav pushViewController:child animated:NO];
            [snow transition:nil page:child];
            UIView *input=[[UIView alloc] initWithFrame:CGRectMake(21,680,290,48)];
            [child.view addSubview:input];
            WCDSnowSurface291 *face=[WCDSnowSurface291 on:input rect:CGRectNull shape:WCDSnowCapsule291 radius:0];
            face.part=WS295_MAIN;face.role=WS293_INPUT;face.interior=YES;
            int slot=3+i;
            [snow bind:face slot:slot];
            WSSurface *s=w->surfaces+slot;
            wsGeometry(w,s,21,680,290,24);
            double expected=i==2?16:i==3?6:0;
            if(s->loaded==(expected>0)&&fabs(mass325(s)-expected)<1e-6)bits|=1u<<i;
            if(i<2)wsDeposit(w,s,102,i==0?16:6,6);
            [nav popViewControllerAnimated:NO];
        }
        [snow transition:nil page:home];
        if(i==3){
            WSConfig c=w->config;c.weather=WS297_RAIN;[snow applyWeather:c];
            c.weather=WS297_SNOW;[snow applyWeather:c];
        }
    }
    if(snow->_rebuilt325==2)bits|=32;
    return bits;
}
static unsigned snowReturn325(WCDSnowOverlay291 *snow,UIViewController *home,UIView *rim){
    WSWorld *w=snow->_world;
    unsigned mask=0;
    WSSurface *a=&w->surfaces[0],*b=&w->surfaces[1];
    // First attachment after dismiss, at a new location and width.
    [snow updateSurfaces:CACurrentMediaTime()];
    if(a->visible&&a->loaded&&a->dirty&&a->width==216&&fabs(mass325(a)-16)<1e-6)mask|=1;
    [snow placeSnow:CACurrentMediaTime()];
    if(!a->dirty&&a->loaded&&fabs(w->landed-16)<1e-6)mask|=2;
    // Shared control on a different page must get a separate field.
    UIViewController *other=[UIViewController new];
    other.view.frame=home.view.bounds;
    WCDSnowSurface291 *original=[snow faceAt:0];
    [snow transition:nil page:other];
    [snow bind:original slot:0];
    wsGeometry(w,a,32,212,216,22);
    if(!a->loaded&&mass325(a)==0)mask|=4;
    wsDeposit(w,a,90,4,4);
    [snow transition:nil page:home];
    UIView *wrong=[[UIView alloc] initWithFrame:rim.frame];
    [snow bind:[WCDSnowSurface291 on:wrong rect:CGRectNull shape:WCDSnowCapsule291 radius:0] slot:0];
    if(!a->loaded&&mass325(a)==0)mask|=8;
    // Leave again before the original control is rediscovered, then
    // restore into a different slot. Neither page may gain mass.
    BOOL stable=YES;
    for(int pass=0;pass<40;pass++){
        [snow transition:nil page:other];
        [snow bind:original slot:0];wsGeometry(w,a,32,212,216,22);
        if(!a->loaded||fabs(mass325(a)-4)>1e-6)stable=NO;
        [snow transition:nil page:home];
        [snow bind:original slot:1];wsGeometry(w,b,32,212,216,22);
        if(!b->loaded||fabs(mass325(b)-16)>1e-6)stable=NO;
    }
    if(stable)mask|=16;
    WSConfig c=w->config;c.accumulate=false;
    [snow applyWeather:c];c.accumulate=true;[snow applyWeather:c];
    [snow transition:nil page:other];[snow bind:original slot:0];
    if(!a->loaded&&!b->loaded&&mass325(a)==0&&mass325(b)==0)mask|=32;
    [snow transition:nil page:home];
    [WCDSnowSurface291 setSurfaces:nil forRoot:snow.superview];
    [rim removeFromSuperview];
    return mask;
}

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
        UIView *rim=[[UIView alloc] initWithFrame:CGRectMake(42,245,160,44)];
        [home.view addSubview:rim];
        [WCDSnowSurface291 setSurfaces:@[[WCDSnowSurface291 on:rim rect:CGRectNull shape:WCDSnowCapsule291 radius:0]]
                               forRoot:root.view];
        [snow transition:nil page:home];
        [snow render:CACurrentMediaTime() elapsed:WSN_DT gravity:0 shake:0];
        wsDeposit(world,&world->surfaces[0],110,16,5);
        [snow placeSnow:CACurrentMediaTime()];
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
            rim.frame=CGRectMake(32,212,216,44);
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
                        unsigned returned=snowReturn325(snow,home,rim);
                        UILabel *status=[[UILabel alloc] initWithFrame:CGRectMake(12,170,w.bounds.size.width-24,280)];
                        status.numberOfLines=0;status.accessibilityIdentifier=@"snowStats";
                        status.text=[NSString stringWithFormat:@"full=%d over=%d back=%d caps=%d tint=%d visible=%d touch=%d reuse=%d clean=%d partial=%d moves=%lu hits=%d paths=%d surfaces=%d count=%d",
                            full,over,back&&resumed,caps,tint,visible,touch,reuse,clean,partial,snow->_moves316,hits,paths,surfaces,count];
                        status.text=[status.text stringByAppendingFormat:@" return325=%u",returned];
                        status.text=[status.text stringByAppendingFormat:@" reopen325=%u",snowReopen325()];
                        [home.view addSubview:status];
                    }];
                }];
            }];
        }];
    });
}
