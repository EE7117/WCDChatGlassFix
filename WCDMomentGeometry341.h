#pragma once
// Frames are in the post's coordinate system. The author is another
// UrlLabel at the top of the same post. Never style that label or the time.
static CGRect momentTag341(CGRect post,CGRect label,CGRect action,BOOL inlineTag){
    if(!goodRect(post)||!goodRect(label)||!goodRect(action)||
       !CGRectContainsRect(CGRectInset(post,-1,-1),label)||
       label.size.width<18||label.size.height<16||label.size.height>40||
       CGRectGetMinY(label)<CGRectGetMinY(post)+44)return CGRectZero;
    CGFloat dy=CGRectGetMidY(action)-CGRectGetMidY(label);
    if(inlineTag){
        if(fabs(dy)>3||CGRectGetMinX(label)<CGRectGetMinX(post)+90||
           CGRectGetMaxX(label)>CGRectGetMinX(action)+1)return CGRectZero;
    }else if(dy<label.size.height||dy>label.size.height+28||
             CGRectGetMinX(label)<CGRectGetMinX(post)+42)return CGRectZero;
    CGFloat right=inlineTag?CGRectGetMinX(action)-2:CGRectGetMaxX(post)-1;
    CGFloat pad=MIN(inlineTag?5:7,right-CGRectGetMaxX(label));
    if(pad<0)return CGRectZero;
    return CGRectInset(label,-pad,-2);
}
static CGRect momentDots341(CGRect button,CGRect icon){
    if(!goodRect(button)||!goodRect(icon)||button.size.width<32||button.size.width>70||
       button.size.height<30||button.size.height>64||icon.size.width<18||icon.size.height<12||
       icon.size.width<icon.size.height||fabs(CGRectGetMidX(icon)-CGRectGetMidX(button))>2||
       fabs(CGRectGetMidY(icon)-CGRectGetMidY(button))>2)return CGRectZero;
    return CGRectIntersection(button,CGRectInset(icon,-3,-3));
}
static BOOL momentShareSize341(CGRect post,CGRect item){
    return goodRect(post)&&goodRect(item)&&CGRectContainsRect(CGRectInset(post,-1,-1),item)&&
        item.size.width>=MIN(178,post.size.width*.55)&&item.size.height>=38&&item.size.height<=220&&
        item.size.width>=item.size.height*1.25&&CGRectGetMinY(item)>=CGRectGetMinY(post)+38;
}
// A gap or a different left edge indicates unrelated content. Never span it.
static CGRect momentJoin341(CGRect prior,CGRect panel,CGRect row){
    if(!goodRect(panel)||!goodRect(row)||panel.size.width<row.size.width*.55||
       panel.size.height<20||!CGRectContainsRect(CGRectInset(row,-1,-1),panel))return CGRectZero;
    if(!goodRect(prior))return panel;
    if(fabs(CGRectGetMinX(prior)-CGRectGetMinX(panel))>1||
       fabs(CGRectGetMaxX(prior)-CGRectGetMaxX(panel))>1||
       fabs(CGRectGetMaxY(prior)-CGRectGetMinY(panel))>1.5)return CGRectZero;
    return CGRectUnion(prior,panel);
}

// Keep the native rows fixed. Cut a 4 pt gutter only at a shared edge.
// Rows that have already scrolled off the card cannot shrink the other box.
typedef struct { CGRect likes,comments; } WCDMomentRegions342;
static CGRect momentClip342(CGRect panel,CGRect card){
    if(!goodRect(panel)||!goodRect(card))return CGRectZero;
    CGRect f=CGRectIntersection(panel,card);
    return goodRect(f)&&f.size.width>=20&&f.size.height>=20?f:CGRectZero;
}
static WCDMomentRegions342 momentRegions342(CGRect likes,CGRect comments,CGRect card){
    WCDMomentRegions342 boxes={momentClip342(likes,card),momentClip342(comments,card)};
    if(!goodRect(boxes.likes)||!goodRect(boxes.comments))return boxes;
    CGFloat gap=CGRectGetMinY(boxes.comments)-CGRectGetMaxY(boxes.likes);
    if(gap>=4)return boxes;
    if(gap< -1.5){
        boxes.comments=CGRectZero;
        return boxes;
    }
    CGFloat inset=MIN((4-gap)*.5,MIN(boxes.likes.size.height-20,boxes.comments.size.height-20));
    boxes.likes.size.height-=inset;
    boxes.comments.origin.y+=inset;
    boxes.comments.size.height-=inset;
    return boxes;
}
