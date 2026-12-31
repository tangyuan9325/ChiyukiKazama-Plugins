# 自动拾取（Auto-Pickup-Plugin）

上游仓库：<https://github.com/ChiyukiKazama/Auto-Pickup-Plugin> · 收录提交：`9dbeaf150718897c766a92d9c5c9aca3b5979179`（2026-12-30） · 最新发布：`v2.2.0`

## 概览

| 项目 | 值 |
| --- | --- |
| 插件显示名 | 自动拾取 |
| 插件文件 | `Autopickup.dll` |
| 版本 | 2.2.0 |
| 游戏版本 | 7.3（国服 / 国际服） |
| 语言 / 工具集 | C++ / MSVC v145 |
| 许可证 | 上游仓库未附根 `LICENSE`；来源与第三方声明见 `NOTICE.md` |
| 收录源码 | [`plugins/Auto-Pickup-Plugin`](../../plugins/Auto-Pickup-Plugin) |
| 收录发布包 | [`releases/Auto-Pickup-Plugin/Autopickup-2.2.0.zip`](../../releases/Auto-Pickup-Plugin/Autopickup-2.2.0.zip) |
| 发布包 SHA-256 | `a4fac86d2bf7c33e558c61ee1a8d3b4a5c5dda64240d63d2255397245d433b0d` |

## 功能

- 按星级（一至四星掉落材料）和分类（圣遗物、采集物）自动拾取。
- 支持三组黑名单预设、白名单模式和按当前游戏语言的物品名称或数字 ID 过滤。
- 自动调查单选调查点（需开启采集物并关闭白名单模式）。
- 过滤自动拾取后 1.5 秒内同一物品的满包提示。
- 保存设置后约 1 秒生效；已在面板中的物品需离开拾取范围再靠近。
- 客户端版本或关键函数指纹不匹配时停用对应功能。
- 冷却记录保存在 DLL 同目录的 `Autopickup.cooldown`。

## 安装

发布 ZIP 根目录包含 `Autopickup.dll` 与 `config.ini`。解压到同一个插件子目录，例如 `Plugins/Autopickup/`，再通过注入器启用。升级时保留自己的 `Value`，不要用发布包默认配置直接覆盖个人设置；不要同时加载多个版本。

## 配置项（15 项）

完整配置表见 [`docs/plugins/auto-pickup-config.md`](auto-pickup-config.md)。

## 构建与发布

需要 Visual Studio 2026 C++ 构建工具、MSVC v145 和 Windows SDK，在项目根目录执行：

```powershell
.\build.ps1
```

脚本构建 `Release|x64`，生成 `bin\x64\Release\Autopickup.dll` 与 `dist\Autopickup-<版本号>.zip`，并检查文件列表、架构、版本、内容哈希与第三方声明。也可用 Visual Studio 打开 `Autopickup.sln` 后运行 `publish.ps1`。

版本来自根目录 `config.ini` 的 `[General] Version`。上游发布流程：推送到 `master` 或发起 PR 只构建检查；手动运行 **Build and release** 时，`master` 发布正式版，其他分支发布带提交短哈希的预览版。

## 许可与来源

`NOTICE.md` 说明本插件基于花生的自动拾取插件开发，保留原作者署名；项目内含 MinHook 1.3.4 源码，其许可见 `vendor/minhook/LICENSE.txt`。上游当前没有根 LICENSE 文件，本收录仓库不额外声明其许可证。
