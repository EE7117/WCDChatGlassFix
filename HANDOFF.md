# WCDChatGlassFix 技术交接（2026-12-08，0.5.23）

## 1. 入口、基线和状态
- 仓库：https://github.com/EE7117/WCDChatGlassFix
- 编译：https://github.com/EE7117/WCDChatGlassFix/actions/workflows/build.yml
- 交接源码：0.5.23，4707行，341123字节，SHA-256 `9bdfde40f961c71834ef653297f297a4eafc2143e2a6bd31070a2ea97ef20266`。
- 用户在本轮0.5.23交付后表示“好了，先这样吧，接下来让codex接手”。这表示接受暂停迭代并交接，不代表所有测试项都已逐项确认。不得声称加号防闪等已完整验证。先核对仓库实际 HEAD 与交接文件；若不一致，报告差异，不覆盖用户更新。
- iOS 27.0.1（日志 24A446）、LCSign 注入、WCDuoStyle 1.3.0；微信版本以用户实际环境为准。目标原生、通透、流畅、低功耗；不改业务逻辑、点击、手势、字体、原有尺寸及主题。
- 当前首页联系人卡片美化已明确删除；以后无用户授权不恢复。聊天内部置顶消息是另一功能，必须保留。

## 2. 构建与交付
原 workflow_dispatch / macos-15；clang -arch arm64 -dynamiclib -fobjc-arc -O2 -Wall -Wextra，iPhoneOS SDK，最低部署15.0，链接 Foundation/UIKit/QuartzCore。现有工作流不变。产物 dist/WCDChatGlassFix.dylib，artifact WCDChatGlassFix-dylib，保留14天。历史构建曾使用 Xcode16.4 / SDK18.5；不是强制要求最新 SDK。新系统 API 动态探测。上传文件名必须为 Tweak.m。Codex 环境如无 macOS/iPhoneOS SDK，做静态检查并依赖现有 Actions；不得把静态检查称为编译或真机验证。独立分支/PR，维护者审核合并；可在分支上手动运行 workflow（权限允许时）。

## 3. 早期历史经验（按当时反馈，不是当前全面验收）
- 0.4.11 左右：群聊置顶消息玻璃的真实折射依赖处理原有背景遮挡，例如 MMMsgTipsTopBackdropView；折叠、展开每条分别玻璃化。不要重新盖一层不透明背景。
- 0.4.17–0.4.20：原生未读控件 MMNavigationNumberBadgeView 挂在 WCCustomNavigationBar，不在返回按钮内部；提前抑制外部数字、使用原生返回底座 48×44pt，黑底白字角标。动态色/系统前景着色曾使角标变白，故采用独立黑白绘制。禁止改变返回胶囊尺寸。
- 0.4.21–0.4.22：标题/置顶保留到转场结束，标题跟随页面；首页标题缓存复用，解决返回时闪框。不能手动平移固定屏宽假设滑动方向。
- 0.4.23：左右玻璃副本方案出现原生胶囊残影、卡顿，废弃该直接叠加方法。
- 0.4.25–0.4.26：全局窗口诊断；旧 coordinator 持续存在导致补丁转场保护残留，增加安全离屏恢复。0.4.26 一轮18次转场全部收尾，但不能证明永不死锁。
- 0.4.27：共享 UIKit.NavigationBarPlatterContainer_v2 互斥接管，左右玻璃与页面同步退出；全部准备成功再交接，失败保留原按钮；取消和完成各自恢复；避免独立放大消失和静态残影。用户确认随页面移动。
- 0.4.28：右侧聊天按钮进入时尺寸保护；首页两套 MFTitleView 与对应玻璃绑定，随原生文字滚动。用户认可该阶段，保留为聊天功能回退。
- 0.5.1–0.5.4：折叠聊天实际控制器 ChatBoxSessionListViewController，标题“折叠的聊天”（含“的”）；双玻璃曾相差5pt；返回聊天列表时提前缓存目标标题和返回玻璃。0.5.4 用户确认标题返回已好，但静止时返回背景不显。
- 0.5.5：折叠页使用互斥的常驻原生玻璃，用户确认基本完成，现冻结。首页搜索终于挂载成功；原背景约5%不透明度，不能以65%阈值过滤。置顶尚未实现；当前布局无 WXMCCardCanvas，不可依赖该类存在。
- 0.5.6–0.5.7：首页搜索移出 UIStackView 的新增约束，直接绑定 WCSearchBar 并缓存；用户在0.5.7后认可搜索框效果。联系人卡片渲染遮挡、滚动开销等问题未达标。


## 4. 0.5.8–0.5.23 重要历史与回归边界
- 0.5.8：用户明确要求删除首页置顶和普通联系人卡片代码，恢复原列表。移除分组、Cell 背景拦截及复用 Hook。保留搜索框和聊天内部置顶。
- 0.5.9–0.5.10：正常首页与下拉首页有不同的 NewMainFrameRightTopMenuBtn，后者位于 WAMainFrameTaskBarCloseArea；分别缓存。聊天退出时共享导航栏被旧转场机制隐藏，目标首页加号必须提前准备。加号典型48×44pt，合并搜索时约104×44pt。
- 0.5.11–0.5.12：通讯录添加联系人按钮复用相关机制；长胶囊内小圆重复玻璃曾出现，合并时应让位给原生长胶囊。零聊天私有共享背板0×0，滚动可恢复至400×44；反复切换备用背景出现异常、卡死/闪退。不能把视图存在等同实际材质显示。
- 0.5.13–0.5.14：改为页面独立左右视觉层（原生玻璃+图标），原按钮负责点击；通过公开 hidesSharedBackground 控制背景，删除短会话私有背板接管。0.5.13 因动态对象 count 类型冲突编译失败，0.5.14 使用明确 NSArray 类型修复，用户反馈基本可以。
- 0.5.15–0.5.16：提前挂载，左右胶囊随真实页面移动，中间标题复用 visual hold；取消侧滑恢复，不接管短会话共享背板。快速退出后再次点击同一好友曾闪退。
- 0.5.17–0.5.18：快速重入 fence 等导航项提交再清理，合并重复 push；LoadControl 崩溃日志记录 SIGSEGV，visualHoldForBar +276、barLayout +56（日志未嵌版本，无法确定确切机器指令）。移除 NSValue 非持有协调器引用；查询只读，生命周期注册，布局防重入，清理先标记 finishing。用户明确反馈0.5.18快速重入卡死已解决。不要回退此保护。
- 0.5.19：空聊天发一条消息后列表高度59pt，但原生背板仍0×0，旧高度0规则漏判。短会话按真实可用视口识别，不按联系人或消息数；已挂载保持到退出。0.5.19 日志一次挂载延迟4599.4ms。
- 0.5.20–0.5.21：尝试短会话提前挂载但诊断 shortEarlyProofs/shortEarlyMounts 仍为0；0.5.20 删除了仍被调用的 plusRectNear515，0.5.21恢复原函数修复编译。禁止未经调用链检查删除函数。
- 0.5.22：短会话明确进入时不再强制重复检测瞬态背板；独立加号新增基于真实导航项的 compact lease，合并时恢复系统长胶囊。用户仍反馈加号闪动；有未读消息时短会话左右玻璃缺失。0.5.22 日志累计115次首页玻璃交接、1161次覆盖未通过、430次追加检查（非单次）。
- 0.5.23：移除角标存在时跳过短会话 pair 的条件，复用既有黑底白字图像和箭头，角标变化只刷新前景；首页独立加号在交接前先取得真实按钮的 compact lease，再移除 proxy，合并仍让位原生；保留有限重试和超时回退。用户接受在本版暂停。详见原 README.md。仍需保留复现时诊断，不宣称最终无闪动。

## 5. 当前源码导航（行号仅参考本版，未来以符号搜索为准）
| 位置 | 关键符号与用途 |
|---|---|
| 340–430 附近 | wcgNativeSurface / wcgOriginalSurface / WCGGlassSurface；原生工厂与兼容材质 |
| 657–1000 附近 | badgeDispose / badgeEntryPrime / badgeEntryBegin / badgeOriginalArtwork / fixBadge；角标身份、前景、抑制 |
| 1090 起 | 聊天内部置顶消息处理 |
| 1715、1855–2083 | plusCompactRestore522 / homeNativePlusPlate / homePlusNativeDraws / plusCompactItem522 / plusCompactAcquire523 / homePlusUpdate / homePlusSync；首页加号 |
| 2686–2800 | foldController / foldBackWithNodes / foldApply；折叠聊天 |
| 3001 起 | contactsPlusHost511 / steadySync511；通讯录导航 |
| 3083–3300+ | emptyChat512 / shortChat519 / emptyItems513 / shortMissingBacking519 / emptyBackgroundAPI513 / emptyPairRefreshBadge523 / emptyPageSync513；短会话与角标协同 |
| 3489–3670 | homeReturnPlusCache / plusRectNear515 / plusPresentation515 / plusIconReady515 / homeReturnPlusUpdate / homeReturnPlusCommit512 / homeReturnPlusFinish；加号交接 |
| 3822–4186 | visualHoldPrepareHome / visualHoldFinishNow517 / emptyFinishAttempt517 / visualHoldRegister / visualHoldBegin / visualHoldForBar / barLayout；转场和崩溃保护 |
| 4420–4640 | emptyFenceReady517 / emptyReplayPush517 / pushChat / chatWillAppear / chatWillDisappear / chatDidAppear / chatDidDisappear513；快速重入、生命周期 |

## 6. 诊断与验收
原蓝色诊断按钮保留，首页与聊天页均可导出。先核对每份日志的版本；同一进程多份导出为累计计数，不能相加当独立样本。关注 shortEntryDirect522 / shortEarlyMounts / emptyLastMountMs / shortBadgeMount523 / shortBadgeRefresh523 / plusCompactCommits523 / plusCompactWait523 / plusHostCommits520 / plusReturnTimeouts，实际字段以代码为准。若出现崩溃，要求 LoadControl 或系统 .ips、版本、动作及复现入口。诊断仅在必要时导出，不提交私人录屏、聊天内容、签名或第三方二进制。
必测：冷启动；首页搜索框及加号静止、上下滑动、合并/分离、点击菜单；普通聊天、零聊天、发一条消息后短会话、短会话有未读角标、长会话；搜索/通讯录/首页各入口；左右侧滑、取消侧滑、点击返回、快速进出；折叠聊天及群聊置顶；无双层玻璃、残影、闪底、卡死。对功耗、帧率、内存的改善需要实际测量。

## 7. 下一步（先只读接管，不自动开发）
1. 读取 AGENTS.md、HANDOFF.md、README.md、Tweak.m、build.yml，核实 commit、版本、已有 Hook、构建能力及风险。
2. 保留0.5.23基线，先提交接管报告，不盲目升级或开始美化。等待维护者指定下一项需求。
3. 建议路线：通讯录搜索与功能分组（保留索引）；发现与我页面圆角分组（不加“我”标题）；朋友圈；其他控件/设置开关；最后逐步抽象玻璃生命周期和布局、性能验证。每页单独验收。首页联系人卡片默认维持删除，只有用户再次提出才恢复开发。
4. 参考链接（历史调研入口，重新检查许可证与实际源码，不表示已获复用授权）：https://github.com/Ssiswent/WCLiquidGlass 、https://github.com/HamizDev/WeaveGlass 、https://github.com/PIE-xu/WCDuoGlass 、https://developer.apple.com/documentation/uikit/uiglasscontainereffect 。尤其 https://github.com/Ssiswent/WCLiquidGlass/blob/main/docs/solutions/integration-issues/wcglass-3.0.1-home-plus-menu-and-ios27-return.md 。借鉴原生交互、真实宿主及状态复用，不照搬不明授权源码。若加号仍复现，先隔离现有三路视觉源做对照测试，再决定修复，避免反复叠加延时。

## 8. 交接限制
交接时只核对本地0.5.23源码与 ZIP 原文件完全一致、现有编译配置及静态符号。未运行 iOS 编译、未检查远程 main 的 HEAD，未连接 Codex 或代为上传。用户的暂停认可不是完整真机测试报告。回退包保留本地，不必上传 GitHub。
