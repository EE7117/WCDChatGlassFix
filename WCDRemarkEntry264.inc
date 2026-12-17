#import "WCDRemarkPolicy264.h"
// Only the native "add" prompt has this stack. A selected photo, its
// thumbnail and its controls must never be used as clearable backgrounds.
enum { WCDLabel264=1, WCDPhoto264, WCDBlank264 };
static NSUInteger remarkRebinds264;
static BOOL remarkPrompt264(UIView *tile,UITableView *table){
    if(!table||tile.hidden||tile.alpha<.98||tile.class!=NSClassFromString(@"CardImageView")||
       tile.bounds.size.width<40||tile.bounds.size.height>240||
       fabs(tile.bounds.size.width-tile.bounds.size.height)>.75)return NO;
    UIView *content=tile.superview;
    UITableViewCell *row=(UITableViewCell *)content.superview;
    if(row.class!=UITableViewCell.class||row.superview!=table||row.contentView!=content)return NO;
    UIView *stack=remarkChild538(tile,@"UIStackView");
    return stack.alpha>.98&&remarkChild538(stack,@"MMUILabel")&&remarkChild538(stack,@"UIImageView");
}
static UIView *remarkBlank264(UIView *tile){
    UIImageView *cover=(UIImageView *)remarkChild538(tile,@"UIImageView");
    if(!cover||!wcdBlank264(remarkFillsRow538(cover,tile),cover.subviews.count!=0,cover.image!=nil,
       cover.highlightedImage!=nil,cover.animationImages.count||cover.highlightedAnimationImages.count,
       cover.layer.contents!=nil))return nil;
    return cover;
}
static unsigned remarkPart264(UIView *plate,UITableView *table){
    if(remarkTagContent262(plate,table))return WCDLabel264;
    if(remarkPrompt264(plate,table))return WCDPhoto264;
    if(plate.class==UIImageView.class&&remarkPrompt264(plate.superview,table)&&
       remarkBlank264(plate.superview)==plate)return WCDBlank264;
    return 0;
}
static void remarkRadius264(WCGSettingsCards530 *state,UIView *tile,WCDTagFill262 *record){
    UITableViewCell *cell=(UITableViewCell *)tile.superview.superview;
    NSIndexPath *path=[state.table indexPathForCell:cell];
    UIView *glass=path?state.surfaces[path]:nil;
    CGFloat radius=[objc_getAssociatedObject(glass,&RemarkGlassRadiusKey538) doubleValue];
    if(!glass||glass.superview!=state.profileBackdrop||glass.hidden||!tile.clipsToBounds||
       radius<=0||radius>MIN(tile.bounds.size.height,tile.bounds.size.width)/2)return;
    CGFloat current=tile.layer.cornerRadius;
    if(fabs(current-radius)<.01)return;
    if(!record.rounded264||fabs(current-record.appliedRadius264)>.01)record.originalRadius264=current;
    record.rounded264=YES;
    record.appliedRadius264=radius;
    tile.layer.cornerRadius=radius;
}

// A reload can replace the cell at the very same index path. Compare the
// mounted card with the actual visible children, not just the old weak map.
// Diagnostics use the same read-only pass and never repair the UI.
static BOOL remarkCheck264(WCGSettingsCards530 *state,NSMutableString *out){
    UITableView *table=state.table;
    if(!table||!state.surfaces.count||!remarkEditorPage538(state.page566)||
       !profileBackdropBehind532(state.profileBackdrop,table))return NO;
    NSArray<UITableViewCell *> *rows=table.visibleCells;
    if(!rows.count||rows.count>16)return NO;
    unsigned tags=0,photos=0,blanks=0,paint=0,changed=0,expected=0;
    for(UITableViewCell *cell in rows){
        if(cell.class!=UITableViewCell.class||cell.hidden||cell.superview!=table||cell.alpha<.98)continue;
        NSIndexPath *path=[table indexPathForCell:cell];
        UIView *glass=path?state.surfaces[path]:nil;
        if(!glass||glass.superview!=state.profileBackdrop||glass.hidden)continue;
        UIView *content=cell.contentView,*target=nil,*blank=nil;
        if(remarkTagContent262(content,table)){target=content;tags++;}
        else{
            for(UIView *part in content.subviews){
                if(!remarkPrompt264(part,table))continue;
                if(target){target=nil;break;}
                target=part;
            }
            if(!target)continue;
            photos++;
            blank=remarkBlank264(target);
            if(blank)blanks++;
        }
        for(unsigned i=0;i<(blank?2u:1u);i++){
            UIView *plate=i?blank:target;
            WCDTagFill262 *record=tagRecord262([state.fills objectForKey:plate]);
            unsigned kind=i?WCDBlank264:(target==content?WCDLabel264:WCDPhoto264);
            expected++;
            if(record.kind264!=kind)changed++;
            if(tagPainted262(plate)||plate.opaque)paint++;
            if(kind==WCDPhoto264&&record.rounded264&&fabs(plate.layer.cornerRadius-record.appliedRadius264)>.01)
                changed++;
        }
    }
    unsigned held=0;
    for(UIView *view in state.fills)if(tagRecord262([state.fills objectForKey:view]))held++;
    if(out)[out appendFormat:@"remarkEntry264 tags=%lu photos=%lu blanks=%lu filled=%lu changed=%lu held=%lu rebinds=%lu\n",
        (unsigned long)tags,(unsigned long)photos,(unsigned long)blanks,(unsigned long)paint,
        (unsigned long)changed,(unsigned long)held,(unsigned long)remarkRebinds264];
    return wcdRefresh264(expected,held,changed,paint);
}
static void remarkLayout264(WCGSettingsCards530 *state,UIViewController *editor){
    static __thread BOOL checking;
    if(checking||state.profileFillObserver.editorMotion||!state.profileFillObserver||
       UIApplication.sharedApplication.applicationState!=UIApplicationStateActive)return;
    checking=YES;
    @try{
        if(remarkCheck264(state,nil)){
            remarkRebinds264++;
            remarkEditorCardsSync538(editor);
        }
    }@catch(__unused NSException *exception){}
    @finally{checking=NO;}
}
