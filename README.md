# WCDChatGlassFix 0.5.22

基线：0.5.21。仅针对短会话首显及首页加号闪动。

- 真实的短会话进入（当前导航项、非交互 push、两个独立按钮、有效尺寸及公开背景 API）不再要求瞬态私有背板连续两次为零；无协调器时允许有界的同一控制器 push 标记。仍保留稳态缺背板证明。
- 独立首页加号在单项且非合并状态下，异步使用 UIBarButtonItem.hidesSharedBackground 管理按钮内部的原生玻璃。按实际 item/token 恢复属性，合并或替换时退回原生共享玻璃。保留点击、菜单、搜索按钮合并。
- 转场交接检查真实图标及 presentation/model 几何；合并时须验证原生覆盖。保留有界超时和取消路径。
- 诊断增加 shortEntryDirect522、plusCompactOwn522、plusCompactRelease522、plusCommitWait522。
- 0.5.18 防崩溃、快速重入 fence、侧滑、搜索及折叠聊天模块保留。未新增全局 hook 或永久定时器。

验证：静态分隔符与关键函数差异检查、ZIP 完整性检查；没有 iOS SDK 或真机，未实际编译或确认效果。单项背景 API 在微信原生合并动画中的表现需实测。

上传根目录 Tweak.m（文件名不要改）覆盖后重新 Run workflow。
