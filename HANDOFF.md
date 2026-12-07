# WCDChatGlassFix 开发交接（2026-12-08）

## 1. 项目入口
仓库：https://github.com/EE7117/WCDChatGlassFix
编译：https://github.com/EE7117/WCDChatGlassFix/actions/workflows/build.yml
当前交接源码：0.5.6，3644 行 Tweak.m。以仓库当前 commit 对比附件源码，勿覆盖更晚的用户修改。交接包提供原样源码及 0.5.5、0.4.28 回退 ZIP；回退包不必上传到仓库。
目标：在已有 WCDuoStyle 1.3.0 基础上逐步实现全微信原生液态玻璃 UI，原生、通透、流畅、低功耗。保留圆角布局、字号、颜色、图标、交互。用户偏好一次一个页面，确认后再扩展。

## 2. 构建
当前 workflow_dispatch，macos-15，Xcode iPhoneOS SDK，clang -arch arm64 -dynamiclib -fobjc-arc -O2，链接 Foundation/UIKit/QuartzCore；最低部署目标 iOS 15.0（实际玻璃调用有版本限制）。产物 dist/WCDChatGlassFix.dylib，artifact WCDChatGlassFix-dylib。GitHub 排队不等于编译报错。不要擅改 runner。CI 只负责构建；实际 LCSign 注入、触控、渲染、功耗由用户真机验收。

## 3. 历史稳定边界与教训
- 0.4.11 左右：群聊置顶消息玻璃的真实折射依赖处理原有背景遮挡，例如 MMMsgTipsTopBackdropView；折叠、展开每条分别玻璃化。不要重新盖一层不透明背景。
- 0.4.17–0.4.20：原生未读控件 MMNavigationNumberBadgeView 挂在 WCCustomNavigationBar，不在返回按钮内部；提前抑制外部数字、使用原生返回底座 48×44pt，黑底白字角标。动态色/系统前景着色曾使角标变白，故采用独立黑白绘制。禁止改变返回胶囊尺寸。
- 0.4.21–0.4.22：标题/置顶保留到转场结束，标题跟随页面；首页标题缓存复用，解决返回时闪框。不能手动平移固定屏宽假设滑动方向。
- 0.4.23：左右玻璃副本方案出现原生胶囊残影、卡顿，废弃该直接叠加方法。
- 0.4.25–0.4.26：全局窗口诊断；旧 coordinator 持续存在导致补丁转场保护残留，增加安全离屏恢复。0.4.26 一轮18次转场全部收尾，但不能证明永不死锁。
- 0.4.27：共享 UIKit.NavigationBarPlatterContainer_v2 互斥接管，左右玻璃与页面同步退出；全部准备成功再交接，失败保留原按钮；取消和完成各自恢复；避免独立放大消失和静态残影。用户确认随页面移动。
- 0.4.28：右侧聊天按钮进入时尺寸保护；首页两套 MFTitleView 与对应玻璃绑定，随原生文字滚动。用户认可该阶段，保留为聊天功能回退。
- 0.5.1–0.5.4：折叠聊天实际控制器 ChatBoxSessionListViewController，标题“折叠的聊天”（含“的”）；双玻璃曾相差5pt；返回聊天列表时提前缓存目标标题和返回玻璃。0.5.4 用户确认标题返回已好，但静止时返回背景不显。
- 0.5.5：折叠页使用互斥的常驻原生玻璃，用户确认基本完成，现冻结。首页搜索终于挂载成功；原背景约5%不透明度，不能以65%阈值过滤。置顶尚未实现；当前布局无 WXMCCardCanvas，不可依赖该类存在。
- 0.5.6：最近一次交付，未获编译/真机反馈。不要重新设计此前已修好的功能。

## 4. 当前任务：先验收和完善 0.5.6 首页
上一轮用户提出：① 重启微信搜索框不要加载才出现；② 滑动不闪原底色；③ 从聊天返回不闪原底色；④ 右上角加号原生玻璃常显、尺寸合适、点击菜单动画丝滑；⑤ 实现首页置顶与普通会话卡片。
0.5.5 两份真机日志 F7F69A46… 与 C9D64B16… 的有效摘要：搜索命中42/49次，挂载6/8，恢复5/8；原生创建6/8，置顶挂载0；MainFrameTableView section 1 连续5条每行约80.67pt，背景 RGB 243/243/243；section 2 普通会话背景 RGB255/255/255。第0区并非置顶。尺寸和颜色仅针对当前设备布局，需支持主题/无置顶/数量变化，不得硬编码5条置顶。搜索背景位于 WCSearchBar 的装饰视图，约404×42.33pt（旧布局也见418pt）。加号类 NewMainFrameRightTopMenuBtn，典型48×44pt；必须判断原生容器是否真正渲染，不能只凭类名断言已经常显。
0.5.6 已写入：搜索玻璃随首页控制器缓存，在原生 layout/window 回调挂载；装饰层独立抑制，保持原生前景；加号背景仅在无原生玻璃时添加，不改点击；置顶按分区全部行 rect 计算；普通会话每5行一块，近可视区、有限总面积（正常1.12个视口、低电量0.65），不改行高。可能存在相邻接缝或预算不足时保持原底色。这些是实现设计，非已验证结果。
下一步先收集用户实际 0.5.6 编译和真机结果，再根据日志修复未达标点；如果暂时没有结果，先只读审查、提出风险和验证项，不盲目升版或开始其他页面。
验收：冷启动、上下滑动含快速滚动、进入搜索/退出、点击返回及左右侧滑返回、加号打开关闭、增加/取消全部置顶、列表复用和切换主题/低电量；检查原有折叠/私群聊/置顶及转场；比较实际卡顿、耗电、内存，不宣称无测试的性能改善。

## 5. 源码导航（0.5.6，行号仅供定位）
- 约340–430：wcgNativeSurface / wcgOriginalSurface / WCGGlassSurface，动态调用 attachCapsuleGlassBackgroundToEntryView:、glassEffectViewWithContentView:style:cornerRadius:tintColor:interactive:；旧模块兼容 WCDFauxGlassView。
- 约500–600：首页 MFTitleView 绑定与复用。
- 约1161 起：置顶消息系统原生 UIGlassEffect clear 路径。
- 约1588–2084：WCGCardRecord / WCGCardState、cardNewSurface（新增模块真实玻璃检查）、homeSearchUpdate、homePlusUpdate、homeConfirmSections、homeGroupsUpdate、cardUpdate / cardInstallHooks。下一阶段重点；注意 homeNativePlusPlate 只判容器的潜在局限、冷启动挂载时序、复用/背景恢复。
- 约2085 起：diagReport，首页与聊天页导出。新增计数 homeSearchReuses/Repaints、homePlusMounts/NativeKeeps、homeNormalMounts/Hits、homeSectionMisses（查看实际拼写）。
- 约2555–2678：foldController、foldBackWithNodes、foldApply；冻结。
- 约2772–3220：sideGate/Ungate、sideMount/Update/Finish、foldCacheBeforePush、visualHoldPrepareHome/Finish/Watch 等共享导航转场；冻结。
- 约3282 起：badge 与右上角进入保护、生命周期和 Hook 安装。修改前确认调用链，保持原有行为。

## 6. 后续路线（首页通过后）
0.6.x 通讯录搜索、功能入口、字母分组（保留索引）；0.7.x 发现和我页面圆角分组（不新增“我”顶部标题）；0.8.x 朋友圈独立动态卡片及原生菜单；0.9.x 聊天菜单/面板及设置开关；1.0.0 冗余清理、性能和兼容验收。逐步抽象统一玻璃工厂/生命周期/布局/转场/预算，先小步验证，保持 Tweak.m 可编译。
参考（需再次核查许可证和当前源码）：https://github.com/Ssiswent/WCLiquidGlass （HomeCorners.m 分组几何与复用思路）、https://github.com/HamizDev/WeaveGlass 、https://github.com/PIE-xu/WCDuoGlass 、https://github.com/5hux1n/WCDuoStyle 、https://developer.apple.com/documentation/uikit/uiglasscontainereffect 。不假设第三方功能已真机验证，不直接引入其他 dylib。

## 7. 隐私与交付状态
本交接文档仅包含 UI 技术摘要，未打包私人录屏、原始日志、签名材料、IPA 或第三方 dylib。用户可在 Codex 任务中单独提供脱敏日志。交接包制作时只核对本地 0.5.6 文件及原始构建配置，未运行 iOS 编译、未验证用户 GitHub main 当前版本、未替用户连接账号或提交仓库。
