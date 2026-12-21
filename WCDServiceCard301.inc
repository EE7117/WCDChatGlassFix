#import "WCDServiceGeometry301.h"

// Reached only through the chat table route. The title belongs to an
// arbitrary account, so qualify the row and its visible content instead.
static BOOL serviceReader301(UIView *row){
    return row.class==NSClassFromString(@"ReaderMessageCellView")||
           row.class==NSClassFromString(@"ImageReaderMessageCellView");
}
static WCDServiceBox301 serviceBounds301(UIView *view,UIView *row){
    CGRect r=view==row?row.bounds:[view convertRect:view.bounds toView:row];
    return (WCDServiceBox301){r.origin.x,r.origin.y,r.size.width,r.size.height};
}
static WCGMessageCandidate608 *serviceCard301(UIView *row,NSArray<WCGMessageSurface608 *> *current){
    if(!On176(G_bubble_article)||!goodRect(row.bounds))return nil;
    NSMutableArray<UIView *> *nodes=[NSMutableArray arrayWithCapacity:12];
    NSUInteger budget=40;
    messageProbeViews608(row,4,&budget,nodes);
    if(!budget)return nil;
    UIView *plate=nil,*cover=nil;
    WCDServiceBox301 bounds=serviceBounds301(row,row),card={0},art={0};
    WCGMessageSurface608 *old=current.count==1?current.firstObject:nil;
    for(UIView *v in nodes){
        if(v.class!=UIView.class||v.layer.contents||v.layer.mask||!addressBookNeutral558(v))continue;
        BOOL ours=old.kind==WCGMessageArticle610&&old.anchor==v&&old.paints.firstObject.view==v;
        if(!ours&&!settingsHasFill530(v))continue;
        WCDServiceBox301 box=serviceBounds301(v,row);
        if(!serviceBacking301(bounds,box))continue;
        if(plate)return nil;
        plate=v;card=box;
    }
    if(!plate)return nil;
    for(UIView *v in nodes){
        if(v.class!=NSClassFromString(@"MMWebImageView"))continue;
        WCDServiceBox301 box=serviceBounds301(v,row);
        if(!serviceCover301(card,box))continue;
        if(cover)return nil;
        cover=v;art=box;
    }
    if(!cover)return nil;
    BOOL headline=NO;
    for(UIView *v in nodes){
        if(!messageTextNode608(v)||!serviceTitle301(card,art,serviceBounds301(v,row)))continue;
        headline=YES;break;
    }
    if(!headline)return nil;
    // The plain UIView is either the actual body or a sibling underneath
    // the artwork. Retain its local origin, even while the table is moving.
    WCGMessageCandidate608 *candidate=[WCGMessageCandidate608 new];
    candidate.service301=YES;
    candidate.anchor=plate;
    candidate.plate=plate;
    candidate.rect=[plate convertRect:plate.bounds toView:row];
    candidate.artwork=@[cover];
    return candidate;
}
