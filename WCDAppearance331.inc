// 分割线只在微信列表宿主上随原布局同步。
static NSMapTable<UITableView *,id> *separators331;
static NSMapTable<UIView *,UIColor *> *strips331;
static NSHashTable<UIView *> *rows331,*tables331;
static NSUInteger installed331,lineWrites331,tableWrites331;
static UIView *busy331;
static Class plain331,onePx331;
static BOOL hairline331(CGRect f,CGRect b){
    if(b.size.width<64||b.size.height<8||f.size.height<=0||f.size.height>1||
       f.size.width<MAX(48,b.size.width*.5)||f.size.width>b.size.width+2)return NO;
    return fabs(CGRectGetMinY(f)-CGRectGetMinY(b))<=1.5||fabs(CGRectGetMaxY(f)-CGRectGetMaxY(b))<=1.5;
}
static void strip331(UIView *line,BOOL candidate){
    UIColor *old=[strips331 objectForKey:line];
    UIColor *color=line.backgroundColor;
    if(old&&![color isEqual:UIColor.clearColor]){
        [strips331 removeObjectForKey:line];old=nil;
    }
    if(!candidate||!On176(G_global_lines)){
        if(old){line.backgroundColor=old;[strips331 removeObjectForKey:line];}
        return;
    }
    if(old||line.hidden||line.alpha<=0||!color||line.subviews.count||line.gestureRecognizers.count||
       line.isAccessibilityElement||line.layer.mask||line.layer.contents||line.layer.borderWidth>0)return;
    CGFloat r=0,g=0,b=0,a=0;
    if(![[color resolvedColorWithTraitCollection:line.traitCollection] getRed:&r green:&g blue:&b alpha:&a]||
       a<=0||MAX(r,MAX(g,b))-MIN(r,MIN(g,b))>.08)return;
    [strips331 setObject:color forKey:line];
    line.backgroundColor=UIColor.clearColor;
    lineWrites331++;
}
static void rowLines331(UIView *host,BOOL nested){
    // 仅查看行边缘的素色横线和一层等宽内容容器，避开文本、进度条、图片与玻璃。
    CGRect b=host.bounds;
    for(UIView *v in host.subviews){
        Class cls=v.class;
        if(cls!=UIView.class&&cls!=plain331&&cls!=onePx331)continue;
        CGRect f=v.frame;
        if(hairline331(f,b))strip331(v,YES);
        else{
            if([strips331 objectForKey:v])strip331(v,NO);
            if(nested&&f.size.height>=8&&f.size.width>=b.size.width*.75&&fabs(f.size.height-b.size.height)<=3)
                rowLines331(v,NO);
        }
    }
}
static void syncRow331(UIView *row){
    if(row.class==onePx331){
        CGRect box=row.frame;
        strip331(row,box.size.height>0&&box.size.height<=1&&box.size.width>=48);
        return;
    }
    rowLines331(row,YES);
    if([row isKindOfClass:UITableViewCell.class])rowLines331(((UITableViewCell *)row).contentView,YES);
}
static void syncTable331(UITableView *table){
    id saved=[separators331 objectForKey:table];
    BOOL clear=[table.separatorColor isEqual:UIColor.clearColor];
    if(!On176(G_global_lines)){
        if(saved&&clear)table.separatorColor=saved==NSNull.null?nil:saved;
        if(saved)[separators331 removeObjectForKey:table];
    }else if(!clear&&table.separatorStyle!=UITableViewCellSeparatorStyleNone){
        [separators331 setObject:table.separatorColor?:NSNull.null forKey:table];
        table.separatorColor=UIColor.clearColor;
        tableWrites331++;
    }
}
typedef NS_ENUM(NSUInteger,WCDHost331){Row331,Table331};
static void host331(UIView *host,WCDHost331 role,BOOL moved){
    if(!NSThread.isMainThread||busy331==host)return;
    if(moved&&host.window)[(role==Table331?tables331:rows331) addObject:host];
    if(!On176(G_global_lines))return;
    if(moved&&!host.window)return;
    UIView *outer=busy331;busy331=host;
    [CATransaction begin];[CATransaction setDisableActions:YES];
    @try{
        if(role==Table331)syncTable331((UITableView *)host);
        else syncRow331(host);
    }@finally{
        [CATransaction commit];busy331=outer;
    }
}
static void refreshLines331(void){
    if(!On176(G_global_lines)){
        for(UIView *v in strips331.keyEnumerator.allObjects)strip331(v,NO);
        for(UITableView *t in separators331.keyEnumerator.allObjects)syncTable331(t);
    }else{
        for(UIView *v in tables331.allObjects)if(v.window)host331(v,Table331,NO);
        for(UIView *v in rows331.allObjects)if(v.window)host331(v,Row331,NO);
    }
}
static void hookLooks331(Class cls,WCDHost331 role,SEL sel){
    static char layoutKey,windowKey;
    BOOL moved=sel==@selector(didMoveToWindow);
    void *key=moved?&windowKey:&layoutKey;
    if(!cls||![cls isSubclassOfClass:role==Table331?UITableView.class:UIView.class]||
       cls==UIView.class||cls==UITableView.class||cls==UITableViewCell.class||objc_getAssociatedObject(cls,key))return;
    Method method=class_getInstanceMethod(cls,sel);
    char ret[8]={0};
    if(!method||method_getNumberOfArguments(method)!=2||!wcgArg(method,0,"@")||!wcgArg(method,1,":"))return;
    method_getReturnType(method,ret,sizeof(ret));if(strcmp(ret,"v"))return;
    IMP prior=method_getImplementation(method);
    for(Class p=class_getSuperclass(cls);p;p=class_getSuperclass(p))
        if(objc_getAssociatedObject(p,key)&&class_getMethodImplementation(p,sel)==prior)return;
    IMP replacement=imp_implementationWithBlock(^(UIView *view){
        ((void(*)(id,SEL))prior)(view,sel);
        host331(view,role,moved);
    });
    if(!class_addMethod(cls,sel,replacement,method_getTypeEncoding(method))){
        Method own=class_getInstanceMethod(cls,sel);
        if(!own||own==class_getInstanceMethod(class_getSuperclass(cls),sel)||method_getImplementation(own)!=prior){
            imp_removeBlock(replacement);return;
        }
        method_setImplementation(own,replacement);
    }
    objc_setAssociatedObject(cls,key,@YES,OBJC_ASSOCIATION_RETAIN_NONATOMIC);installed331++;
}
static void installLooks331(void){
    if(!rows331){
        rows331=[NSHashTable weakObjectsHashTable];tables331=[NSHashTable weakObjectsHashTable];
        strips331=[NSMapTable weakToStrongObjectsMapTable];
        separators331=[NSMapTable weakToStrongObjectsMapTable];
    }
    plain331=NSClassFromString(@"MMUIView");onePx331=NSClassFromString(@"TrueKindaOnePxLineView");
    NSArray *types=@[
        @[@"MMTableViewCell",@"ChatTableViewCell",@"FakeMainFrameCell",@"NewMainFrameCell",@"NewContactsItemCell",@"SayHelloContactsItemCell",
          @"FTSBrandContactCell",@"FTSContactCell",@"MMBaseSessionTableViewCell",@"MMMultiMenuTableViewCell",
          @"FavMultiMenuTableViewCell",@"TrueKindaOnePxLineView",@"MMTableSectionHeaderView",@"WCCustomNavigationBar",@"MMInputToolView"],
        @[@"MMTableView",@"WCTableView",@"MainFrameTableView",@"MMMainTableView",@"TextStateProfileTableView",
          @"WNTableview",@"ContactDetailSelectionTableView",@"WCTimelineTableView",@"WCSnsDetailTableView",
          @"WSNativeHotListTableView",@"SessionSelectPageSheetTableView"]];
    for(NSUInteger i=0;i<types.count;i++)for(NSString *name in types[i]){
        Class cls=NSClassFromString(name);
        hookLooks331(cls,i,@selector(layoutSubviews));
        hookLooks331(cls,i,@selector(didMoveToWindow));
    }
}
