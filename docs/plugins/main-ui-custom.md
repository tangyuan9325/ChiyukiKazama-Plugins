# 主界面 UI 自定义（Main-UI-Custom-Plugin）

上游仓库：<https://github.com/ChiyukiKazama/Main-UI-Custom-Plugin> · 收录提交：`e323ceca4afcb292ff4f2e1538747b4279c3cfcc`（2026-12-26） · 最新发布：`v1.1.2`

## 概览

| 项目 | 值 |
| --- | --- |
| 插件显示名 | 主界面UI自定义 |
| 插件文件 | `MainUICustomizer.dll` |
| 版本 | 1.1.2 |
| 游戏版本 | 7.3（国服 / 国际服） |
| 语言 / 工具集 | C++ / MSVC v145 |
| 许可证 | AGPL-3.0 |
| 收录源码 | [`plugins/Main-UI-Custom-Plugin`](../../plugins/Main-UI-Custom-Plugin) |
| 收录发布包 | [`releases/Main-UI-Custom-Plugin/MainUICustomizer-1.1.2.zip`](../../releases/Main-UI-Custom-Plugin/MainUICustomizer-1.1.2.zip) |
| 发布包 SHA-256 | `37b95db095cef4d8a34c03b87a25901541ab43708e5b7687de0b081040674301` |

## 功能

- 26 个显隐开关：全局隐藏、左上按钮组、右上按钮组、独立区域与入口、键位提示、教程入口等。
- 主界面元素整体缩放（`Scale` 0.25～2.5），完整 HUD 单元保持原生定位点缩放。
- 四边边距独立调整（`MarginLeft/Right/Top/Bottom` -4000～4000）；边距不随倍率放大或缩小。
- 隐藏右上角部分按钮后，可自动将剩余按钮按原顺序右对齐（`AlignRightButtons`）。
- 父级开关覆盖子项，但各子项自己的配置保持可编辑；隐藏使用 HUD 区域内绘制组件的透明度与绘制状态，保留节点、输入与点击区域。
- 已识别 HUD 区域统一处理附属绘制（Renderer 组件随区域隐藏或恢复），不要求 MonoUIEffect 或固定节点名。
- 支持热重载与对象缓存；布局应用 / 恢复后刷新受影响的平滑遮罩与矩形遮罩裁剪范围。

## 安装与配置

将同一份发布 ZIP 导入注入器，或把 `MainUICustomizer.dll` 和 `config.ini` 解压到同一个插件子目录（例如 `Plugins/MainUICustomizer/`）。默认不隐藏元素，缩放为 1，边距为 0。已有配置可从发布包的 `config.ini` 复制新增配置节（例如 `[HideTutorialEntry]`），保留个人设置。

## 配置项（36 项）

完整配置表见 [`docs/plugins/main-ui-custom-config.md`](main-ui-custom-config.md)。

## 构建与打包

需要 Visual Studio C++ v145、Windows SDK 与 PowerShell 7，在项目根目录执行：

```powershell
.\build.ps1
.\package.ps1
```

默认 `Release/x64`，可用 `-Configuration Debug` 构建调试版本。DLL 位于 `bin/x64/Release/`，中间文件位于 `obj/`；构建会补齐缺失配置并更新未经修改的默认副本，手动调整过的输出配置会保留。使用 `-SyncDefaultConfig` 可明确覆盖输出配置。打包核对 DLL 产品版本与 ZIP 内容哈希；发布包顶层只含 `MainUICustomizer.dll` 和默认 `config.ini`。

## 许可证

AGPL-3.0，见 [`LICENSE`](../../plugins/Main-UI-Custom-Plugin/LICENSE)。
