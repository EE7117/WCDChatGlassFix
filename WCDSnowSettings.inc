#if DEBUG
static void wsDebug291(NSInteger row){
    if(row<=3){wsSim291=row;return;}
    if(row==7){wsBoundaries291=!wsBoundaries291;return;}
    if(!wsManager291)return;
    for(WCDSnowOverlay291 *v in wsManager291->_overlays){
        WSWorld *w=v->_world;
        if(row==4)wsShake(w,1);
        if(row==5)for(int k=0;k<WSN_SURFACES;k++){
            WSSurface *s=&w->surfaces[k];
            if(s->visible)wsDust(w,s,8);
        }
        if(row==6){
            for(int j=WSN_FLAKES;j<WSN_COUNT;j++)w->particles[j].active=false;
            for(int k=0;k<WSN_SURFACES;k++){
                WSSurface *s=&w->surfaces[k];
                memset(s->height,0,sizeof(s->height)); memset(s->speed,0,sizeof(s->speed));
                memset(s->pending,0,sizeof(s->pending));s->dirty=true;
            }
            w->landed=w->escaped=0;
        }
        if(row==8){wsInit(w,291,wsOptions291);wsSim291=3;}
    }
}
#endif

static NSString *wsValue291(NSInteger row,double v){
    return row==2?[NSString stringWithFormat:@"%.0f pt",v]:[NSString stringWithFormat:@"%.2f×",v];
}
@interface WCDGlassSettings176Snow291 : UITableViewController
@end
@implementation WCDGlassSettings176Snow291
- (void)viewDidLoad {
    [super viewDidLoad];
    self.title=@"圣诞飘雪";
    stylePreferences181(self.tableView);
}
- (NSInteger)numberOfSectionsInTableView:(UITableView *)table {
#if DEBUG
    return 4;
#else
    return 3;
#endif
}
- (NSInteger)tableView:(UITableView *)table numberOfRowsInSection:(NSInteger)section {
    return section<2?4:section==2?1:9;
}
- (NSString *)tableView:(UITableView *)table titleForHeaderInSection:(NSInteger)section {
    return section==0?@"飘雪与积雪":section==1?@"调整效果":section==3?@"调试":nil;
}
- (NSString *)tableView:(UITableView *)table titleForFooterInSection:(NSInteger)section {
    if(section==0){
        if(!On176(G_master))return @"插件总开关已关闭，飘雪已暂停。";
        if(UIAccessibilityIsReduceMotionEnabled())return @"系统已打开“减弱动态效果”，飘雪已暂停。";
        return @"开启后全年可用。开启重力感应时，左右倾斜可移动积雪，晃动可抖落部分积雪。";
    }
    return section==1?@"积雪厚度决定雪峰的上限。雪会随落点逐渐堆积。":nil;
}
- (UITableViewCell *)tableView:(UITableView *)table cellForRowAtIndexPath:(NSIndexPath *)path {
    WCDPreferenceCell181 *cell=[table dequeueReusableCellWithIdentifier:@"wc.snow"];
    if(!cell)cell=[[WCDPreferenceCell181 alloc]initWithStyle:UITableViewCellStyleDefault reuseIdentifier:@"wc.snow"];
    UIListContentConfiguration *c=[UIListContentConfiguration subtitleCellConfiguration];
    WSConfig opt=wsOptions291;
    NSInteger j=path.row;
    UIView *trailing=nil;
    cell.selectionStyle=UITableViewCellSelectionStyleNone;
    if(path.section==0){
        c.text=@[@"开启飘雪特效",@"开启动态积雪",@"开启重力感应",@"开启晃动掉雪"][j];
        BOOL on[]={opt.enabled,opt.accumulate,opt.gravity,opt.shake};
        UISwitch *toggle=[UISwitch new];toggle.on=on[j];toggle.tag=j;
        toggle.accessibilityLabel=c.text;
        [toggle addTarget:self action:@selector(toggle:) forControlEvents:UIControlEventValueChanged];
        trailing=toggle;
    }else if(path.section==1){
        c.text=@[@"雪花速度",@"雪花密度",@"积雪厚度",@"重力灵敏度"][j];
        double values[]={opt.speed,opt.density,opt.thickness,opt.sensitivity};
        UISlider *slider=[UISlider new];slider.tag=j;
        slider.minimumValue=j==2?2:j==3?.2:.25;
        slider.maximumValue=j==2?20:3; slider.value=values[j];
        slider.accessibilityLabel=c.text;
        slider.accessibilityValue=wsValue291(j,values[j]);
        slider.minimumTrackTintColor=preferenceTint181();
        [slider addTarget:self action:@selector(adjust:) forControlEvents:UIControlEventValueChanged];
        UILabel *amount=[UILabel new]; amount.text=slider.accessibilityValue;
        amount.textColor=UIColor.secondaryLabelColor;
        amount.font=[UIFont monospacedDigitSystemFontOfSize:13 weight:UIFontWeightMedium];
        amount.isAccessibilityElement=NO;
        UIStackView *stack=[[UIStackView alloc]initWithArrangedSubviews:@[slider,amount]];
        stack.spacing=7; stack.alignment=UIStackViewAlignmentCenter;
        [stack.widthAnchor constraintEqualToConstant:MIN(215,table.bounds.size.width*.46)].active=YES;
        [amount setContentCompressionResistancePriority:UILayoutPriorityRequired forAxis:UILayoutConstraintAxisHorizontal];
        trailing=stack;
    }else if(path.section==2){
        c.text=@"恢复飘雪默认设置";c.textProperties.color=UIColor.systemRedColor;
        cell.selectionStyle=UITableViewCellSelectionStyleDefault;
    }
#if DEBUG
    else{
        c.text=@[@"真实重力",@"模拟向左",@"模拟向右",@"恢复水平",@"晃动",@"堆高积雪",@"清空积雪",@"边界、采样点与帧率",@"固定种子重建"][j];
        if((j<=3&&wsSim291==j)||(j==7&&wsBoundaries291))c.secondaryText=@"已启用";
        cell.selectionStyle=UITableViewCellSelectionStyleDefault;
    }
#endif
    [cell bind:c trailing:trailing];
    if(path.section==1){cell.isAccessibilityElement=NO;cell.body.accessibilityElementsHidden=YES;}
    return cell;
}
- (void)toggle:(UISwitch *)sender {
    WSConfig c=wsOptions291;
    bool *flags[]={&c.enabled,&c.accumulate,&c.gravity,&c.shake};
    *flags[sender.tag]=sender.on;
    wsSave291(c);
}
- (void)adjust:(UISlider *)sender {
    NSInteger i=sender.tag;
    WSConfig c=wsOptions291;
    double *values[]={&c.speed,&c.density,&c.thickness,&c.sensitivity};
    double unit=i==2?1:20;
    double v=round(sender.value*unit)/unit;
    if(v==*values[i])return;
    *values[i]=v;
    sender.accessibilityValue=wsValue291(i,v);
    UIStackView *stack=(id)sender.superview;
    UILabel *label=(id)stack.arrangedSubviews.lastObject;
    label.text=sender.accessibilityValue;
    wsSave291(c);
}
- (void)tableView:(UITableView *)table didSelectRowAtIndexPath:(NSIndexPath *)path {
    [table deselectRowAtIndexPath:path animated:YES];
    if(path.section==2)wsSave291(wsDefaults());
#if DEBUG
    if(path.section==3)wsDebug291(path.row);
#endif
    if(path.section>=2)[table reloadData];
}
@end
