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
            if(!s->visible)continue;
            if(w->config.weather!=WS297_RAIN)wsDust(w,s,8);
            if(w->config.weather!=WS297_SNOW){
                WSParticle test={.type=WSN_RAIN,.mass=2};
                for(int j=0;j<5;j++)wsRainContact297(w,k,&test,s->x+s->width*(j+1)/6,1);
            }
        }
        if(row==6||row==8)[v clearSnow];
        if(row==8){wsInit(w,291,wsOptions291);v->_resetFlights=YES;wsSim291=3;}
    }
}
#endif

static NSArray<NSString *> *wsNames297(void){
    return @[@"雪天",@"雨天",@"雨雪"];
}
static NSString *wsValue291(NSInteger row,double v){
    if(row==2&&wsOptions291.weather==WS297_RAIN)
        return [NSString stringWithFormat:@"%.1f pt",2*wsBeadRadius297(wsCapacity297(v))];
    return row==2?[NSString stringWithFormat:@"%.0f pt",v]:[NSString stringWithFormat:@"%.2f×",v];
}
@interface WCDGlassSettings176Snow291 : UITableViewController
@end
@implementation WCDGlassSettings176Snow291
- (void)viewDidLoad {
    [super viewDidLoad];
    self.title=@"天气特效";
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
    return section==0?5:section==1?4:section==2?1:9;
}
- (NSString *)tableView:(UITableView *)table titleForHeaderInSection:(NSInteger)section {
    return section==0?@"天气与玻璃":section==1?@"调整效果":section==3?@"调试":nil;
}
- (NSString *)tableView:(UITableView *)table titleForFooterInSection:(NSInteger)section {
    if(section==0){
        if(!On176(G_master))return @"插件总开关已关闭，天气特效已暂停。";
        if(UIAccessibilityIsReduceMotionEnabled())return @"系统已打开“减弱动态效果”，天气特效已暂停。";
        if(wsOptions291.weather==WS297_RAIN)return @"雨滴落在玻璃上会溅起水花，聚成水珠。开启重力感应后，倾斜手机可让水珠滑落。";
        if(wsOptions291.weather==WS297_MIXED)return @"雨滴和雪花各占一半。玻璃上的水珠与积雪会随手机倾斜而移动。";
        return @"雪花落在玻璃上后逐渐堆积。开启重力感应后，倾斜手机可移动积雪。";
    }
    if(section!=1)return nil;
    if(wsOptions291.weather==WS297_RAIN)return @"水珠大小表示水珠滴落前的参考直径。";
    if(wsOptions291.weather==WS297_MIXED)return @"密度控制雨雪总量。积雪越厚，玻璃上能留住的水珠也越大。";
    return @"积雪厚度决定雪峰的上限。";
}
- (UITableViewCell *)tableView:(UITableView *)table cellForRowAtIndexPath:(NSIndexPath *)path {
    WCDPreferenceCell181 *cell=[table dequeueReusableCellWithIdentifier:@"wc.snow"];
    if(!cell)cell=[[WCDPreferenceCell181 alloc]initWithStyle:UITableViewCellStyleDefault reuseIdentifier:@"wc.snow"];
    UIListContentConfiguration *c=[UIListContentConfiguration subtitleCellConfiguration];
    WSConfig opt=wsOptions291;
    NSInteger j=path.row;
    UIView *trailing=nil;
    cell.selectionStyle=UITableViewCellSelectionStyleNone;
    if(path.section==0&&j==1){
        c.text=@"模式";
        UISegmentedControl *modes=[[UISegmentedControl alloc]initWithItems:wsNames297()];
        modes.selectedSegmentIndex=opt.weather;
        modes.accessibilityLabel=@"天气模式";
        [modes addTarget:self action:@selector(weatherChanged:) forControlEvents:UIControlEventValueChanged];
        [modes.widthAnchor constraintEqualToConstant:MIN(220,table.bounds.size.width*.55)].active=YES;
        trailing=modes;
    }else if(path.section==0){
        if(j>1)j--;
        NSString *surface=@[@"动态积雪",@"玻璃挂水",@"雨雪附着"][opt.weather];
        c.text=@[@"开启天气特效",surface,@"重力感应",@"晃动抖落"][j];
        if(j==3&&!opt.gravity)c.secondaryText=@"需开启重力感应";
        BOOL on[]={opt.enabled,opt.accumulate,opt.gravity,opt.shake};
        UISwitch *toggle=[UISwitch new];toggle.on=on[j];toggle.tag=j;
        toggle.accessibilityLabel=c.text;
        [toggle addTarget:self action:@selector(toggle:) forControlEvents:UIControlEventValueChanged];
        trailing=toggle;
    }else if(path.section==1){
        c.text=@[@[@"雪花速度",@"雪花密度",@"积雪厚度",@"重力灵敏度"],
                 @[@"雨滴速度",@"雨滴密度",@"水珠大小",@"重力灵敏度"],
                 @[@"雨雪速度",@"雨雪密度",@"积雪厚度",@"重力灵敏度"]][opt.weather][j];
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
        c.text=@"恢复天气默认设置";c.textProperties.color=UIColor.systemRedColor;
        cell.selectionStyle=UITableViewCellSelectionStyleDefault;
    }
#if DEBUG
    else{
        c.text=@[@"真实重力",@"模拟向左",@"模拟向右",@"恢复水平",@"晃动",@"填充玻璃表面",@"清空玻璃表面",@"边界、采样点与帧率",@"固定种子重建"][j];
        if((j<=3&&wsSim291==j)||(j==7&&wsBoundaries291))c.secondaryText=@"已启用";
        cell.selectionStyle=UITableViewCellSelectionStyleDefault;
    }
#endif
    [cell bind:c trailing:trailing];
    if(path.section==1||[trailing isKindOfClass:UISegmentedControl.class]){
        cell.isAccessibilityElement=NO;cell.body.accessibilityElementsHidden=YES;
    }
    return cell;
}
- (void)weatherChanged:(UISegmentedControl *)sender {
    NSInteger index=sender.selectedSegmentIndex;
    if(index<WS297_SNOW||index>WS297_MIXED||index==wsOptions291.weather)return;
    WSConfig c=wsOptions291;c.weather=(int)index;
    wsSave291(c);
    [self.tableView reloadData];
}
- (void)toggle:(UISwitch *)sender {
    WSConfig c=wsOptions291;
    bool *flags[]={&c.enabled,&c.accumulate,&c.gravity,&c.shake};
    *flags[sender.tag]=sender.on;
    wsSave291(c);
    if(sender.tag==2)[self.tableView reloadRowsAtIndexPaths:@[[NSIndexPath indexPathForRow:4 inSection:0]]
                                         withRowAnimation:UITableViewRowAnimationNone];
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
