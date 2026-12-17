// Keep the two layouts in WCD's own settings. Stored values come solely
// from the fixed localization list, never from a conversation or a contact.
static NSArray<NSString *> *plusNames250(BOOL group){
    return group?@[@"照片",@"拍摄",@"语音通话",@"位置",@"红包",@"礼物",@"转账",@"语音输入",
                   @"收藏",@"群工具",@"接龙",@"直播",@"个人名片",@"文件",@"卡券",@"音乐"]:
                 @[@"照片",@"拍摄",@"视频通话",@"位置",@"红包",@"礼物",@"转账",@"语音输入",
                   @"收藏",@"个人名片",@"文件",@"卡券",@"音乐"];
}
static NSString *plusLayoutKey250(BOOL group){return group?@"plusGroup250":@"plusPrivate250";}
static NSArray *plusSaved250(BOOL group,NSString *field){
    id state=prefs176[plusLayoutKey250(group)];
    if(![state isKindOfClass:NSDictionary.class])return @[];
    NSArray *a=state[field];
    return [a isKindOfClass:NSArray.class]&&[a count]<=32?a:@[];
}
static NSMutableArray *plusOrder250(BOOL group){
    NSArray *known=plusNames250(group);
    NSMutableArray *items=[NSMutableArray array];
    for(id key in plusSaved250(group,@"order"))
        if([known containsObject:key]&&![items containsObject:key])[items addObject:key];
    for(id key in known)if(![items containsObject:key])[items addObject:key];
    return items;
}
static BOOL plusOnly251(BOOL group){
    NSDictionary *state=prefs176[plusLayoutKey250(group)];
    id enabled=[state isKindOfClass:NSDictionary.class]?state[@"only"]:nil;
    if([enabled isKindOfClass:NSNumber.class])return [enabled boolValue];
    // Existing 250 hide choices must not disappear on upgrade.
    return plusSaved250(group,@"hidden").count>0;
}
static NSMutableSet *plusHidden250(BOOL group){
    NSMutableSet *hidden=[NSMutableSet setWithArray:plusSaved250(group,@"hidden")];
    NSDictionary *state=prefs176[plusLayoutKey250(group)];
    if(![state isKindOfClass:NSDictionary.class]||!state[@"hidden"]){
        // Preset matters only after opting into the favorites filter.
        [hidden addObjectsFromArray:plusNames250(group)];
        [hidden minusSet:[NSSet setWithArray:@[@"照片",@"拍摄",group?@"语音通话":@"视频通话",@"位置",@"红包",@"转账"]]];
    }
    [hidden intersectSet:[NSSet setWithArray:plusNames250(group)]];
    if(hidden.count==plusNames250(group).count)[hidden removeAllObjects];
    return hidden;
}
// The result contains indexes of original controls. Never use edited row
// numbers as attachment tags. Unrecognized items keep their original order.
static NSUInteger plusMap250(NSUInteger count,const NSInteger *ranks,uint32_t hidden,NSUInteger *out){
    if(count>32)return 0;
    NSUInteger used=0;
    for(NSUInteger i=0;i<count;i++){
        if(hidden&(UINT32_C(1)<<i))continue;
        NSUInteger pos=used++;
        while(pos&&ranks[out[pos-1]]>ranks[i]){out[pos]=out[pos-1];pos--;}
        out[pos]=i;
    }
    return used;
}
static NSArray<NSNumber *> *plusRows250(NSArray<NSString *> *titles){
    if(titles.count>32)return nil;
    // Use visible feature names to distinguish contexts. Unknown locales
    // or conflicting markers retain WeChat's full order.
    BOOL group=[titles containsObject:@"群工具"]||[titles containsObject:@"接龙"]||[titles containsObject:@"语音通话"];
    BOOL direct=[titles containsObject:@"视频通话"];
    BOOL custom=group!=direct;
    NSArray *order=custom&&plusSaved250(group,@"order").count?plusOrder250(group):@[];
    BOOL only=custom&&plusOnly251(group);
    NSSet *hidden=only?plusHidden250(group):nil;
    NSArray *known=only?plusNames250(group):nil;
    uint32_t skip=0;
    NSInteger rank[32]={0};
    NSUInteger out[32];
    for(NSUInteger i=0;i<titles.count;i++){
        NSString *name=titles[i];
        if([name isEqualToString:@"名片"])name=@"个人名片";
        if(only&&(![known containsObject:name]||[hidden containsObject:name]))skip|=UINT32_C(1)<<i;
        NSUInteger r=[order indexOfObject:name];
        rank[i]=r==NSNotFound?32:(NSInteger)r;
    }
    NSUInteger count=plusMap250(titles.count,rank,skip,out);
    NSMutableArray *result=[NSMutableArray arrayWithCapacity:count];
    for(NSUInteger i=0;i<count;i++)[result addObject:@(out[i])];
    return result;
}
@interface WCDGlassSettings176Plus250 : UITableViewController
@property(nonatomic,strong) NSArray<NSMutableArray *> *orders;
@property(nonatomic,strong) NSArray<NSMutableSet *> *hiddenItems;
@property(nonatomic,strong) NSMutableArray<NSNumber *> *only251;
@end
@implementation WCDGlassSettings176Plus250
- (void)viewDidLoad{
    [super viewDidLoad];
    self.title=@"常用功能";
    self.only251=[@[@(plusOnly251(NO)),@(plusOnly251(YES))] mutableCopy];
    self.orders=@[plusOrder250(NO),plusOrder250(YES)];
    self.hiddenItems=@[plusHidden250(NO),plusHidden250(YES)];
    self.tableView.allowsSelectionDuringEditing=YES;
    [self.tableView setEditing:YES animated:NO];
}
- (NSInteger)numberOfSectionsInTableView:(UITableView *)table{return 2;}
- (NSInteger)tableView:(UITableView *)table numberOfRowsInSection:(NSInteger)s{return self.orders[s].count+1;}
- (NSString *)tableView:(UITableView *)table titleForHeaderInSection:(NSInteger)s{return s?@"群聊菜单":@"私聊菜单";}
- (NSString *)tableView:(UITableView *)table titleForFooterInSection:(NSInteger)s{
    return s?@"群聊单独保存。关闭筛选可暂时显示全部功能。":
        @"开启后只显示下方选中的常用功能。拖动把手调整顺序，关闭筛选仍保留选择。";
}
- (UITableViewCellEditingStyle)tableView:(UITableView *)table editingStyleForRowAtIndexPath:(NSIndexPath *)path{
    return UITableViewCellEditingStyleNone;
}
- (UITableViewCell *)tableView:(UITableView *)table cellForRowAtIndexPath:(NSIndexPath *)path{
    UITableViewCell *cell=[table dequeueReusableCellWithIdentifier:@"plusLayout"];
    if(!cell)cell=[[UITableViewCell alloc] initWithStyle:UITableViewCellStyleDefault reuseIdentifier:@"plusLayout"];
    BOOL master=path.row==0;
    NSUInteger s=path.section;
    NSString *title=master?@"只显示常用功能":self.orders[s][path.row-1];
    BOOL only=self.only251[s].boolValue;
    UIListContentConfiguration *config=cell.defaultContentConfiguration;
    config.text=title;
    config.textProperties.font=[UIFont preferredFontForTextStyle:master?UIFontTextStyleHeadline:UIFontTextStyleBody];
    config.textProperties.color=(master||only)?UIColor.labelColor:UIColor.secondaryLabelColor;
    cell.contentConfiguration=config;
    cell.selectionStyle=UITableViewCellSelectionStyleNone;
    cell.showsReorderControl=!master;
    UISwitch *toggle=[UISwitch new];
    toggle.on=master?only:![self.hiddenItems[s] containsObject:title];
    toggle.enabled=master||only;
    toggle.accessibilityLabel=[(s?@"群聊，":@"私聊，") stringByAppendingString:title];
    [toggle addTarget:self action:@selector(toggle251:) forControlEvents:UIControlEventValueChanged];
    cell.editingAccessoryView=toggle;
    return cell;
}
- (void)save250:(NSUInteger)s moved:(BOOL)moved{
    BOOL ordered=moved||plusSaved250(s,@"order").count;
    prefs176[plusLayoutKey250(s)]=@{@"hidden":self.hiddenItems[s].allObjects,
                                    @"only":self.only251[s],
                                    @"order":ordered?[self.orders[s] copy]:@[]};
    [NSUserDefaults.standardUserDefaults setObject:prefs176 forKey:prefKey176];
}
- (void)toggle251:(UISwitch *)sender{
    UIView *cell=sender;
    while(cell&&![cell isKindOfClass:UITableViewCell.class])cell=cell.superview;
    if(!cell)return;
    NSIndexPath *path=[self.tableView indexPathForCell:(UITableViewCell *)cell];
    if(!path||path.section>=self.orders.count)return;
    NSUInteger s=path.section;
    if(!path.row){
        self.only251[s]=@(sender.on);
        [self save250:s moved:NO];
        [self.tableView reloadSections:[NSIndexSet indexSetWithIndex:s] withRowAnimation:UITableViewRowAnimationNone];
        return;
    }
    NSMutableSet *hidden=self.hiddenItems[s];
    NSArray *order=self.orders[s];
    if(path.row>order.count||!self.only251[s].boolValue)return;
    NSString *key=order[path.row-1];
    if(sender.on)[hidden removeObject:key];
    else if(hidden.count+1<order.count)[hidden addObject:key];
    else{
        [sender setOn:YES animated:YES];
        UIAlertController *alert=[UIAlertController alertControllerWithTitle:@"请至少保留一项" message:nil preferredStyle:UIAlertControllerStyleAlert];
        [alert addAction:[UIAlertAction actionWithTitle:@"好" style:UIAlertActionStyleDefault handler:nil]];
        [self presentViewController:alert animated:YES completion:nil];return;
    }
    [self save250:s moved:NO];
}
- (BOOL)tableView:(UITableView *)table canMoveRowAtIndexPath:(NSIndexPath *)path{return path.row>0;}
- (NSIndexPath *)tableView:(UITableView *)table targetIndexPathForMoveFromRowAtIndexPath:(NSIndexPath *)from toProposedIndexPath:(NSIndexPath *)to{
    return from.section==to.section&&to.row>0?to:from;
}
- (void)tableView:(UITableView *)table moveRowAtIndexPath:(NSIndexPath *)from toIndexPath:(NSIndexPath *)to{
    if(from.section!=to.section||from.row==to.row)return;
    NSMutableArray *order=self.orders[from.section];
    if(!from.row||!to.row||from.row>order.count||to.row>order.count)return;
    id value=order[from.row-1];
    [order removeObjectAtIndex:from.row-1];[order insertObject:value atIndex:to.row-1];
    [self save250:from.section moved:YES];
}
@end
