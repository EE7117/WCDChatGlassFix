// Shared only by the WCDGlass117 manager entry and its own settings controllers.
#import <CoreText/CoreText.h>

static UIView *wcgSearchStyleSurface573(CGRect frame, CGFloat radius, BOOL *fromWeChat);
static BOOL supportsGlassOS661(void);
static UIVisualEffectView *nativeHost246(CGRect frame,CGFloat radius);
static inline BOOL sides176(void);
static BOOL nativeManager242(UIBarButtonItem *item,BOOL enabled);
static NSString *const WCDEntryChanged181 = @"WCDGlass117.EntryChanged";

static void refreshEntry181(void) {
    [NSNotificationCenter.defaultCenter postNotificationName:WCDEntryChanged181 object:nil];
}

static UIColor *preferenceTint181(void) {
    return [UIColor colorWithRed:.04 green:.72 blue:.53 alpha:1];
}

// A single system button provides the material and native highlighted
// appearance. The real cell/control remains the only input and AX target.
static UIButton *nativeBacking246(CGRect bounds,CGFloat radius){
    @try{
        UIButtonConfiguration *style=nativeStyle246();
        if(!style)return nil;
        style.cornerStyle=UIButtonConfigurationCornerStyleFixed;
        UIBackgroundConfiguration *bg=style.background;
        bg.cornerRadius=radius;
        style.background=bg;
        style.contentInsets=NSDirectionalEdgeInsetsZero;
        UIButton *button=[UIButton buttonWithConfiguration:style primaryAction:nil];
        button.frame=bounds;
        wsRememberButton292(button,radius);
        button.isAccessibilityElement=NO;
        button.accessibilityElementsHidden=YES;
        button.userInteractionEnabled=NO;
        return button;
    }@catch(__unused NSException *e){return nil;}
}

// One non-interactive backing per reusable row. Position changes only move the
// enclosing view. Rebuild the material only if the corner geometry or policy changes.
@interface WCDCapsule181 : UIView
@property(nonatomic,strong) UIView *material;
@property(nonatomic) CGFloat radius;
@property(nonatomic) BOOL attempted;
@property(nonatomic) BOOL tracks246,pressed246;
@property(nonatomic,weak) UIButton *renderer246;
@end

@implementation WCDCapsule181
- (instancetype)initWithFrame:(CGRect)frame {
    if((self=[super initWithFrame:frame])){
        self.userInteractionEnabled=NO;
        self.accessibilityElementsHidden=YES;
        self.layer.cornerCurve=kCACornerCurveContinuous;
        for(NSString *name in @[UIAccessibilityReduceTransparencyStatusDidChangeNotification,
            NSProcessInfoPowerStateDidChangeNotification,NSProcessInfoThermalStateDidChangeNotification,
            UIApplicationDidBecomeActiveNotification]){
            [NSNotificationCenter.defaultCenter addObserver:self selector:@selector(recheck:) name:name object:nil];
        }
    }
    return self;
}
- (void)setPressed246:(BOOL)pressed {
    _pressed246=pressed;
    _renderer246.highlighted=pressed;
}
- (void)recheck:(NSNotification *)notification {
    if(!NSThread.isMainThread){
        dispatch_async(dispatch_get_main_queue(),^{ [self setNeedsLayout]; });
    }else [self setNeedsLayout];
}
- (void)didMoveToWindow {
    [super didMoveToWindow];
    if(self.window)[self setNeedsLayout];
}
- (void)layoutSubviews {
    [super layoutSubviews];
    if(!self.window||CGRectIsEmpty(self.bounds)||self.hidden)return;
    CGFloat r=MIN(30,MIN(self.bounds.size.width,self.bounds.size.height)*.5);
    NSProcessInfo *process=NSProcessInfo.processInfo;
    BOOL allowed=supportsGlassOS661()&&!UIAccessibilityIsReduceTransparencyEnabled()&&
        !process.lowPowerModeEnabled&&process.thermalState<NSProcessInfoThermalStateSerious;
    if(fabs(_radius-r)>.25||_attempted!=allowed){
        _radius=r;
        _attempted=allowed;
        self.layer.cornerRadius=r;
        [_material removeFromSuperview];
        UIButton *renderer=allowed&&_tracks246?nativeBacking246(self.bounds,r):nil;
        _renderer246=renderer;
        renderer.highlighted=_pressed246;
        _material=renderer?:(allowed?wcgSearchStyleSurface573(self.bounds,r,NULL):nil);
        self.backgroundColor=_material?UIColor.clearColor:UIColor.secondarySystemGroupedBackgroundColor;
        if(_material)[self addSubview:_material];
    }
    if(_material&&!CGRectEqualToRect(_material.frame,self.bounds))_material.frame=self.bounds;
}
@end

// The apparent centre of a typeface is its ink box, including overhang and
// descenders. An advance width or a baseline offset alone misses these.
static CGFloat inkScale181(CGFloat width, CGFloat height, CGFloat inkWidth, CGFloat inkHeight) {
    if(width<=0||height<=0||inkWidth<=0||inkHeight<=0)return 0;
    return MIN(1.,MIN(MAX(width-24,width*.7)/inkWidth,MAX(height-12,height*.6)/inkHeight));
}

@interface WCDEntryInk181 : UIView
@end
@implementation WCDEntryInk181
- (void)drawRect:(CGRect)rect {
    CGRect box=self.bounds;
    CGContextRef ctx=UIGraphicsGetCurrentContext();
    if(!ctx||CGRectIsEmpty(box))return;
    UIFont *font=[UIFont systemFontOfSize:15 weight:UIFontWeightMedium];
    NSAttributedString *title=[[NSAttributedString alloc] initWithString:(box.size.width<72?@"117":@"WCDGlass117")
        attributes:@{NSFontAttributeName:font,NSForegroundColorAttributeName:UIColor.labelColor}];
    CTLineRef line=CTLineCreateWithAttributedString((__bridge CFAttributedStringRef)title);
    if(!line)return;
    CGRect ink=CTLineGetBoundsWithOptions(line,kCTLineBoundsUseGlyphPathBounds);
    if(CGRectIsEmpty(ink)||CGRectIsInfinite(ink)){
        CGFloat ascent=0,descent=0;
        CGFloat advance=CTLineGetTypographicBounds(line,&ascent,&descent,NULL);
        ink=CGRectMake(0,-descent,advance,ascent+descent);
    }
    CGFloat scale=inkScale181(box.size.width,box.size.height,ink.size.width,ink.size.height);
    if(scale>0&&isfinite(scale)){
        CGContextSaveGState(ctx);
        CGContextSetTextMatrix(ctx,CGAffineTransformIdentity);
        CGContextTranslateCTM(ctx,CGRectGetMidX(box),CGRectGetMidY(box));
        CGContextScaleCTM(ctx,scale,-scale);
        CGContextSetTextPosition(ctx,-CGRectGetMidX(ink),-CGRectGetMidY(ink));
        CTLineDraw(line,ctx);
        CGContextRestoreGState(ctx);
    }
    CFRelease(line);
}
@end

@interface WCDManagerButton181 : UIControl
@property(nonatomic,weak) UIBarButtonItem *glassItem242;
@property(nonatomic) CGFloat entryWidth192;
@property(nonatomic,strong) NSLayoutConstraint *width193,*height193;
- (void)fitEntry193:(CGFloat)width;
@property(nonatomic,strong) WCDCapsule181 *capsule;
@property(nonatomic,strong) WCDEntryInk181 *ink;
- (void)refresh;
@end
@implementation WCDManagerButton181
- (instancetype)initWithFrame:(CGRect)frame {
    if((self=[super initWithFrame:frame])){
        self.isAccessibilityElement=YES;
        self.accessibilityLabel=@"WCDGlass117 设置";
        // A custom bar item may be fitted using a compressed target size,
        // ignoring the initial frame. Supply both fitting and Auto Layout sizes.
        _entryWidth192=126;
        _width193=[self.widthAnchor constraintEqualToConstant:_entryWidth192];
        _height193=[self.heightAnchor constraintEqualToConstant:44];
        _width193.priority=UILayoutPriorityRequired-1;
        _height193.priority=UILayoutPriorityRequired-1;
        [NSLayoutConstraint activateConstraints:@[_width193,_height193]];
        self.accessibilityTraits=UIAccessibilityTraitButton;
        _capsule=[WCDCapsule181 new];
        _capsule.tracks246=YES;
        _ink=[WCDEntryInk181 new];
        _ink.opaque=NO;
        _ink.backgroundColor=UIColor.clearColor;
        _ink.contentMode=UIViewContentModeRedraw;
        _ink.userInteractionEnabled=NO;
        [self addSubview:_capsule];
        [self addSubview:_ink];
        [NSNotificationCenter.defaultCenter addObserver:self selector:@selector(changed:)
            name:WCDEntryChanged181 object:nil];
        [self refresh];
    }
    return self;
}
- (CGSize)intrinsicContentSize {return CGSizeMake(_entryWidth192>0?_entryWidth192:126,44);}
- (CGSize)sizeThatFits:(CGSize)size {return self.intrinsicContentSize;}
- (CGSize)systemLayoutSizeFittingSize:(CGSize)size {return self.intrinsicContentSize;}
- (CGSize)systemLayoutSizeFittingSize:(CGSize)size withHorizontalFittingPriority:(UILayoutPriority)x
       verticalFittingPriority:(UILayoutPriority)y {return self.intrinsicContentSize;}
- (void)fitEntry193:(CGFloat)width {
    _entryWidth192=width;
    _width193.constant=width;
    if(!_width193.active||!_height193.active)
        [NSLayoutConstraint activateConstraints:@[_width193,_height193]];
    [self invalidateIntrinsicContentSize];
    if(!self.superview)self.bounds=(CGRect){CGPointZero,self.intrinsicContentSize};
    [self setNeedsLayout];
}
- (void)setHighlighted:(BOOL)highlighted {
    [super setHighlighted:highlighted];
    _capsule.pressed246=highlighted&&!_capsule.hidden;
}
- (void)changed:(NSNotification *)note {[self refresh];}
- (void)refresh {
    BOOL active=sides176();
    BOOL native=nativeManager242(self.glassItem242,active);
    _capsule.hidden=!active||native;
    [_capsule setNeedsLayout];
    [_ink setNeedsDisplay];
}
- (void)traitCollectionDidChange:(UITraitCollection *)previous {
    [super traitCollectionDidChange:previous];
    [self refresh];
}
- (void)layoutSubviews {
    [super layoutSubviews];
    CGRect frame=CGRectInset(self.bounds,0,MAX(0,(CGRectGetHeight(self.bounds)-40)*.5));
    _capsule.frame=frame;
    _ink.frame=frame;
}
@end

@interface WCDSettingsBackdrop181 : UIView
@end
@implementation WCDSettingsBackdrop181
+ (Class)layerClass {return CAGradientLayer.class;}
- (void)updateColors {
    BOOL dark=self.traitCollection.userInterfaceStyle==UIUserInterfaceStyleDark;
    NSArray *colors=dark?@[(id)[UIColor colorWithRed:.065 green:.12 blue:.18 alpha:1].CGColor,
                             (id)[UIColor colorWithWhite:.06 alpha:1].CGColor,
                             (id)[UIColor colorWithRed:.045 green:.13 blue:.12 alpha:1].CGColor]:
                          @[(id)[UIColor colorWithRed:.88 green:.93 blue:1 alpha:1].CGColor,
                             (id)[UIColor colorWithRed:.949 green:.953 blue:.976 alpha:1].CGColor,
                             (id)[UIColor colorWithRed:.874 green:.965 blue:.94 alpha:1].CGColor];
    CAGradientLayer *layer=(CAGradientLayer *)self.layer;
    layer.startPoint=CGPointMake(0,0);
    layer.endPoint=CGPointMake(1,1);
    layer.colors=colors;
}
- (void)traitCollectionDidChange:(UITraitCollection *)previous {
    [super traitCollectionDidChange:previous];
    [self updateColors];
}
@end

static void stylePreferences181(UITableView *table) {
    table.rowHeight=UITableViewAutomaticDimension;
    table.estimatedRowHeight=64;
    table.separatorStyle=UITableViewCellSeparatorStyleNone;
    table.separatorColor=UIColor.clearColor;
    table.sectionHeaderTopPadding=0;
    table.sectionFooterHeight=UITableViewAutomaticDimension;
    table.backgroundColor=UIColor.systemGroupedBackgroundColor;
    WCDSettingsBackdrop181 *background=[WCDSettingsBackdrop181 new];
    [background updateColors];
    table.backgroundView=background;
}


static UIView *preferenceArrow181(NSString *value, BOOL active) {
    UIStackView *stack=[UIStackView new];
    stack.alignment=UIStackViewAlignmentCenter;
    stack.spacing=10;
    stack.userInteractionEnabled=NO;
    if(value.length){
        UILabel *badge=[UILabel new];
        badge.text=[NSString stringWithFormat:@"  %@  ",value];
        badge.textColor=active?[UIColor colorWithDynamicProvider:^UIColor *(UITraitCollection *traits){
            return traits.userInterfaceStyle==UIUserInterfaceStyleDark?
                [UIColor colorWithRed:.39 green:.92 blue:.77 alpha:1]:
                [UIColor colorWithRed:.025 green:.45 blue:.36 alpha:1];
        }]:UIColor.secondaryLabelColor;
        badge.backgroundColor=[badge.textColor colorWithAlphaComponent:.11];
        badge.layer.cornerRadius=12;
        badge.clipsToBounds=YES;
        badge.textAlignment=NSTextAlignmentCenter;
        badge.font=[UIFont systemFontOfSize:13 weight:UIFontWeightMedium];
        [badge.heightAnchor constraintGreaterThanOrEqualToConstant:24].active=YES;
        [badge setContentCompressionResistancePriority:UILayoutPriorityRequired forAxis:UILayoutConstraintAxisHorizontal];
        [stack addArrangedSubview:badge];
    }
    UIImage *arrow=[UIImage systemImageNamed:@"chevron.forward"
        withConfiguration:[UIImageSymbolConfiguration configurationWithPointSize:12 weight:UIImageSymbolWeightSemibold]];
    UIImageView *image=[[UIImageView alloc]initWithImage:arrow];
    image.tintColor=UIColor.tertiaryLabelColor;
    [stack addArrangedSubview:image];
    return stack;
}

// Use the same content and dynamic type metrics for switches, search hits,
// colour swatches and font rows. Never draw selection outside the capsule.
@interface WCDPreferenceCell181 : UITableViewCell
@property(nonatomic,strong) WCDCapsule181 *capsule;
@property(nonatomic,strong) UIStackView *row;
@property(nonatomic,strong) UIImageView *icon;
@property(nonatomic,strong) UIView<UIContentView> *body;
@property(nonatomic,strong) UIView *trailing;
- (void)bind:(UIListContentConfiguration *)content trailing:(UIView *)view;
@end

@implementation WCDPreferenceCell181
- (instancetype)initWithStyle:(UITableViewCellStyle)style reuseIdentifier:(NSString *)identifier {
    if((self=[super initWithStyle:style reuseIdentifier:identifier])){
        self.automaticallyUpdatesBackgroundConfiguration=NO;
        self.backgroundConfiguration=[UIBackgroundConfiguration clearConfiguration];
        self.contentView.backgroundColor=UIColor.clearColor;
        _capsule=[WCDCapsule181 new];
        _capsule.tracks246=YES;
        _capsule.translatesAutoresizingMaskIntoConstraints=NO;
        [self.contentView addSubview:_capsule];
        _row=[UIStackView new];
        _row.translatesAutoresizingMaskIntoConstraints=NO;
        _row.spacing=12;
        _row.alignment=UIStackViewAlignmentCenter;
        _icon=[UIImageView new];
        _icon.contentMode=UIViewContentModeCenter;
        _icon.layer.cornerRadius=16;
        _icon.isAccessibilityElement=NO;
        [_row addArrangedSubview:_icon];
        _body=[[UIListContentConfiguration subtitleCellConfiguration] makeContentView];
        _body.userInteractionEnabled=NO;
        [_body setContentCompressionResistancePriority:UILayoutPriorityRequired-1 forAxis:UILayoutConstraintAxisVertical];
        [_body setContentCompressionResistancePriority:UILayoutPriorityDefaultLow forAxis:UILayoutConstraintAxisHorizontal];
        [_body setContentHuggingPriority:UILayoutPriorityDefaultLow-1 forAxis:UILayoutConstraintAxisHorizontal];
        [_row addArrangedSubview:_body];
        [self.contentView addSubview:_row];
        UILayoutGuide *guide=self.contentView.safeAreaLayoutGuide;
        NSLayoutConstraint *minimum=[_capsule.heightAnchor constraintGreaterThanOrEqualToConstant:54];
        minimum.priority=999;
        NSLayoutConstraint *width=[_icon.widthAnchor constraintEqualToConstant:32];
        width.priority=999; // hidden arranged subviews have zero width
        [NSLayoutConstraint activateConstraints:@[
            width,[_icon.heightAnchor constraintEqualToConstant:32],minimum,
            [_capsule.leadingAnchor constraintEqualToAnchor:guide.leadingAnchor constant:14],
            [_capsule.trailingAnchor constraintEqualToAnchor:guide.trailingAnchor constant:-14],
            [_capsule.topAnchor constraintEqualToAnchor:self.contentView.topAnchor constant:4],
            [_capsule.bottomAnchor constraintEqualToAnchor:self.contentView.bottomAnchor constant:-4],
            [_row.leadingAnchor constraintEqualToAnchor:_capsule.leadingAnchor constant:16],
            [_row.trailingAnchor constraintEqualToAnchor:_capsule.trailingAnchor constant:-17],
            [_row.centerYAnchor constraintEqualToAnchor:_capsule.centerYAnchor],
            [_row.topAnchor constraintGreaterThanOrEqualToAnchor:_capsule.topAnchor constant:10]
        ]];
    }
    return self;
}
- (void)bind:(UIListContentConfiguration *)c trailing:(UIView *)view {
    _icon.hidden=c.image==nil;
    _icon.image=[c.image imageWithConfiguration:[UIImageSymbolConfiguration configurationWithPointSize:16 weight:UIImageSymbolWeightSemibold]];
    _icon.tintColor=c.imageProperties.tintColor?:UIColor.systemBlueColor;
    _icon.backgroundColor=[_icon.tintColor colorWithAlphaComponent:.12];
    c.image=nil;
    c.axesPreservingSuperviewLayoutMargins=UIAxisNeither;
    c.directionalLayoutMargins=NSDirectionalEdgeInsetsZero;
    c.prefersSideBySideTextAndSecondaryText=NO;
    c.textToSecondaryTextVerticalPadding=3;
    c.textProperties.numberOfLines=0;
    c.secondaryTextProperties.numberOfLines=0;
    c.secondaryTextProperties.font=[UIFont preferredFontForTextStyle:UIFontTextStyleFootnote];
    c.secondaryTextProperties.color=UIColor.secondaryLabelColor;
    _body.configuration=c;
    [_trailing removeFromSuperview];
    _trailing=view;
    if(view){
        [view setContentCompressionResistancePriority:UILayoutPriorityRequired forAxis:UILayoutConstraintAxisHorizontal];
        [view setContentHuggingPriority:UILayoutPriorityRequired forAxis:UILayoutConstraintAxisHorizontal];
        [_row addArrangedSubview:view];
    }
    BOOL toggle=[view isKindOfClass:UISwitch.class];
    if(toggle){
        ((UISwitch *)view).onTintColor=preferenceTint181();
        view.accessibilityHint=c.secondaryText;
    }
    self.isAccessibilityElement=!toggle;
    self.accessibilityLabel=c.text;
    self.accessibilityValue=c.secondaryText;
    self.accessibilityTraits=self.selectionStyle==UITableViewCellSelectionStyleNone?UIAccessibilityTraitStaticText:UIAccessibilityTraitButton;
    _body.accessibilityElementsHidden=toggle;
    _capsule.pressed246=NO;
}
- (void)prepareForReuse {
    [super prepareForReuse];
    _capsule.pressed246=NO;
}
- (void)setHighlighted:(BOOL)highlighted animated:(BOOL)animated {
    [super setHighlighted:highlighted animated:NO];
    _capsule.pressed246=highlighted&&self.selectionStyle!=UITableViewCellSelectionStyleNone;
}
@end

// A table header may be created before the sheet has a width. Keep drawing
// and hit testing in the same coordinate space on every layout pass.
static CGRect preferenceSearchFrame182(CGRect bounds) {
    if(!isfinite(bounds.size.width)||!isfinite(bounds.size.height)||
       bounds.size.width<=28||bounds.size.height<=0)return CGRectZero;
    CGFloat height=MIN(46,bounds.size.height);
    return CGRectMake(CGRectGetMinX(bounds)+14,CGRectGetMidY(bounds)-height*.5,
                      bounds.size.width-28,height);
}

@interface WCDSettingsSearchHeader182 : UIView
@property(nonatomic,strong) WCDCapsule181 *capsule;
@property(nonatomic,strong) UITextField *field;
@property(nonatomic,strong) UIVisualEffectView *live246;
@end
@implementation WCDSettingsSearchHeader182
- (instancetype)initWithFrame:(CGRect)frame {
    if((self=[super initWithFrame:frame])){
        _capsule=[WCDCapsule181 new];
        [self addSubview:_capsule];
        _field=[UITextField new];
        _field.placeholder=@"搜索设置项";
        _field.accessibilityLabel=_field.placeholder;
        _field.accessibilityTraits|=UIAccessibilityTraitSearchField;
        _field.borderStyle=UITextBorderStyleNone;
        _field.font=[UIFont preferredFontForTextStyle:UIFontTextStyleBody];
        _field.adjustsFontForContentSizeCategory=YES;
        _field.contentVerticalAlignment=UIControlContentVerticalAlignmentCenter;
        _field.clearButtonMode=UITextFieldViewModeWhileEditing;
        _field.autocorrectionType=UITextAutocorrectionTypeNo;
        _field.autocapitalizationType=UITextAutocapitalizationTypeNone;
        _field.returnKeyType=UIReturnKeySearch;
        UIImageView *icon=[[UIImageView alloc]initWithImage:[UIImage systemImageNamed:@"magnifyingglass"]];
        icon.contentMode=UIViewContentModeCenter;
        icon.tintColor=UIColor.secondaryLabelColor;
        icon.frame=CGRectMake(0,0,44,44);
        icon.userInteractionEnabled=NO;
        _field.leftView=icon;
        _field.leftViewMode=UITextFieldViewModeAlways;
        [self addSubview:_field];
    }
    return self;
}
- (void)layoutSubviews {
    [super layoutSubviews];
    CGRect rect=preferenceSearchFrame182(self.bounds);
    if(!_field.isFirstResponder){
        NSProcessInfo *p=NSProcessInfo.processInfo;
        BOOL allow=!CGRectIsEmpty(rect)&&!p.lowPowerModeEnabled&&p.thermalState<NSProcessInfoThermalStateSerious&&
            !UIAccessibilityIsReduceTransparencyEnabled()&&supportsGlassOS661();
        if(allow&&!_live246){
            _live246=nativeHost246(rect,CGRectGetHeight(rect)/2);
            if(_live246){
                _capsule.hidden=YES;
                [self addSubview:_live246];
                [_live246.contentView addSubview:_field];
            }
        }else if(!allow&&_live246){
            [self addSubview:_field];
            [_live246 removeFromSuperview];
            _live246=nil;
            _capsule.hidden=NO;
        }
    }
    if(!CGRectEqualToRect(_capsule.frame,rect))_capsule.frame=rect;
    if(_live246){
        if(!CGRectEqualToRect(_live246.frame,rect))_live246.frame=rect;
        rect=(CGRect){CGPointZero,rect.size};
    }
    if(!CGRectEqualToRect(_field.frame,rect))_field.frame=rect;
}
@end
