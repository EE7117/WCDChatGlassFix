// No call handling or video sources. Only the two observed UI layouts.
#import "WCDVoIP333.inc"
#define MOCK333(c,b) @interface c : b @end @implementation c @end
MOCK333(VoIPMainWindow,UIWindow)
MOCK333(VoIPInvitationBreadthView,UIView)
MOCK333(VoIPNewMTInvitationBreadthInviteView,UIView)
MOCK333(VoIPMiniInAppView,UIView)
MOCK333(VoipMinimizeView,UIView)
MOCK333(MinimizeAbsorbFloatingView,UIView)
MOCK333(VoipAutoUpdateLabel,UILabel)
MOCK333(MultiTalkHDHeadView,UIView)
MOCK333(VoipDescriptionButton,UIControl)
MOCK333(MMTimerLabel,UILabel)
#undef MOCK333

static id fixturePart333(UIView *parent,Class cls,CGRect frame){
    UIView *v=[[cls alloc] initWithFrame:frame];[parent addSubview:v];return v;
}
static BOOL fixtureMini333(UIView *root,BOOL video){
    CGRect bounds=CGRectMake(0,0,video?88:72,video?132:72);
    CGRect barRect=CGRectOffset(bounds,18,290);
    UIView *bar=fixturePart333(root,MinimizeAbsorbFloatingView.class,barRect);
    UIView *mini=fixturePart333(bar,VoIPMiniInAppView.class,bounds);
    UIView *face=fixturePart333(mini,UIView.class,bounds);
    face.clipsToBounds=YES;face.layer.cornerRadius=12;face.backgroundColor=UIColor.whiteColor;
    UIView *hud=fixturePart333(face,VoipMinimizeView.class,bounds);
    UILabel *timer=fixturePart333(hud,MMTimerLabel.class,CGRectMake(4,38,64,16));
    timer.hidden=YES;
    UIVisualEffectView *blur=fixturePart333(hud,UIVisualEffectView.class,bounds);
    blur.hidden=!video;
    fixturePart333(hud,UILabel.class,CGRectMake(4,42,64,16));
    fixturePart333(hud,UIImageView.class,CGRectMake(21,8,30,30));
    UIButton *tap=fixturePart333(mini,UIButton.class,bounds);
    UIView *spare=fixturePart333(mini,UIView.class,CGRectOffset(bounds,0,bounds.size.height));
    UIView *extra=fixturePart333(spare,VoipMinimizeView.class,bounds);
    [mini setNeedsLayout];[mini layoutIfNeeded];
    WCDCall333 *s=callState333(mini);
    BOOL mounted=s.mode==CallSmall333&&s.glass.superview==hud&&!s.glass.hidden&&
        face.layer.cornerRadius==(video?25:22)&&!settingsHasFill530(face)&&!extra.subviews.count&&
        [mini hitTest:CGPointMake(10,10) withEvent:nil]==tap;
    timer.hidden=NO;[hud setNeedsLayout];[hud layoutIfNeeded];
    BOOL live=!timer.hidden&&s.glass.hidden==video;
    [bar removeFromSuperview];
    return mounted&&live&&face.layer.cornerRadius==12&&settingsHasFill530(face)&&!s.glass;
}
static void fixtureCalls333(UIWindow *w){
    voipInstall333();voipInstall333();
    UIViewController *page=[UIViewController new];
    w.rootViewController=page;[w makeKeyAndVisible];
    dispatch_async(dispatch_get_main_queue(),^{
        UIView *panel=fixturePart333(page.view,VoIPInvitationBreadthView.class,w.bounds);
        CGFloat width=w.bounds.size.width-32;
        UIView *v=fixturePart333(panel,VoIPNewMTInvitationBreadthInviteView.class,CGRectMake(16,60,width,144));
        v.clipsToBounds=YES;v.layer.cornerRadius=24;
        UIImageView *plate=fixturePart333(v,UIImageView.class,v.bounds);
        fixturePart333(plate,UIVisualEffectView.class,plate.bounds);
        fixturePart333(v,MMUIButton.class,v.bounds);
        fixturePart333(v,MultiTalkHDHeadView.class,CGRectMake(20,20,48,48));
        UIControl *answer=nil;
        for(int k=0;k<2;k++){
            UIControl *btn=fixturePart333(v,VoipDescriptionButton.class,CGRectMake(width-60-60*k,84,40,40));
            if(!k)answer=btn;
            fixturePart333(btn,UIImageView.class,btn.bounds);
            fixturePart333(btn,UIImageView.class,CGRectMake(10,10,20,20));
        }
        MMUIButton *hide=fixturePart333(v,MMUIButton.class,CGRectMake(20,86,80,36));
        [hide setTitle:@"Hide" forState:UIControlStateNormal];
        CGRect old=CGRectMake(76,33,46,21);
        UILabel *name=fixturePart333(v,MMUILabel.class,old);
        UILabel *type=fixturePart333(v,VoipAutoUpdateLabel.class,CGRectMake(126,33,110,21));
        [v setNeedsLayout];[v layoutIfNeeded];
        WCDCall333 *s=callState333(v);UIView *glass=s.glass;
        BOOL mount=callHooks333==8&&glass.superview==v&&!glass.userInteractionEnabled&&plate.alpha==0&&
            s.hide.superview==v&&s.yes.superview==v&&s.no.superview==v&&CGRectGetMaxY(name.frame)<CGRectGetMinY(type.frame);
        BOOL hit=[v hitTest:answer.center withEvent:nil]==answer&&[v hitTest:hide.center withEvent:nil]==hide;
        for(int i=0;i<50;i++){[v setNeedsLayout];[v layoutIfNeeded];}
        BOOL reuse=s.glass==glass&&invites333==1;
        name.textColor=UIColor.orangeColor;
        fixtureEnabled307=NO;voipRefresh333(nil);
        BOOL off=!s.glass&&plate.alpha==1&&v.layer.cornerRadius==24&&CGRectEqualToRect(old,name.frame)&&
            [name.textColor isEqual:UIColor.orangeColor];
        fixtureEnabled307=YES;voipRefresh333(nil);
        BOOL on=s.glass.superview==v&&plate.alpha==0;
        [v removeFromSuperview];
        BOOL detach=!s.glass&&plate.alpha==1;
        UIView *compact=fixturePart333(panel,UIView.class,CGRectMake(16,60,width,56));
        compact.backgroundColor=UIColor.darkGrayColor;
        fixturePart333(compact,UILabel.class,CGRectMake(30,12,100,30));
        fixturePart333(compact,UIButton.class,CGRectMake(width-82,8,76,40));
        callPanel333(panel);callPanel333(panel);
        BOOL result=callState333(compact).mode==CallResult333&&compact.layer.cornerRadius==28;
        BOOL voice=fixtureMini333(panel,NO),video=fixtureMini333(panel,YES);
        UILabel *stats=fixturePart333(panel,UILabel.class,CGRectMake(10,440,width,140));
        stats.numberOfLines=0;stats.accessibilityIdentifier=@"calls333";
        stats.text=[NSString stringWithFormat:@"mount=%d hit=%d reuse=%d off=%d on=%d detach=%d result=%d voice=%d video=%d clean=%d",
            mount,hit,reuse,off,on,detach,result,voice,video,!errors333];
    });
}
