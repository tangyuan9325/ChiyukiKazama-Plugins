# FufuLauncher 主插件核心（FufuLauncher.UnlockerIsland）

上游仓库：<https://github.com/ChiyukiKazama/FufuLauncher.UnlockerIsland> · 收录提交：`83aa338168512d34885796bd990522cd48a7fb16`（2026-12-20） · 上游无 Release

## 概览

| 项目 | 值 |
| --- | --- |
| 组件 | 主插件 `FufuLauncher.UnlockerIsland.dll` + 注入器 `Launcher.dll` + 启动器 `Launcher_2.exe` |
| 版本 | 仓库未写死版本；随 FufuLauncher 版本发布（配套配置参考为 1.7.3） |
| 游戏版本 | 7.3（Patterns/Game73.h） |
| 语言 / 工具集 | C++ / 主插件 v145，Launcher 为 v143，Launcher_2 部分配置为 v145 |
| 许可证 | AGPL-3.0（根 `LICENSE`） |
| 收录源码 | [`plugins/FufuLauncher.UnlockerIsland`](../../plugins/FufuLauncher.UnlockerIsland) |
| 配套配置参考 | [`configs/FufuLauncher-FuFuPlugin/config.ini`](../../configs/FufuLauncher-FuFuPlugin/config.ini) |
| 发布包 | 无独立 Release；历史上由启动器构建与 `FuFuPlugin.zip` 分发 |

## 组件与作用

仓库包含三个 Visual Studio 工程：

| 工程 | 产物 | 说明 |
| --- | --- | --- |
| `FufuLauncher.UnlockerIsland` | `FufuLauncher.UnlockerIsland.dll` | 主插件本体，注入游戏后提供下述功能 |
| `Launcher` | `Launcher.dll` | 泛型注入器（供启动器调用） |
| `Launcher_2` | `Launcher_2.exe` | 独立注入启动程序 |

## 功能模块（按源码目录）

- `AntiCensor`：反和谐 / 资源区域处理。
- `Automation`：自动烹饪、自动探索派遣、时钟加速等。
- `Camera`、`CameraOffset`、`CameraDistance`、`CameraCollision`、`CameraTweaks`、`FreeCamera`：视角、镜头距离、碰撞、偏移与自由相机。
- `DomainMap`：秘境地图相关。
- `HideUI`：隐藏游戏 UI、UID 与资料信息等。
- `PaimonFollow`：派蒙跟随。
- `Patterns`：`Game73.h` 游戏版本签名与 `Patterns.cpp` 扫描/校验。
- `RainbowDamage`：彩虹伤害数字。
- `ResinChoices`：树脂道具快捷选择。
- `TransparentJitter`：透明抖动。
- `UnderwaterMask`：水下遮罩。
- `Visual`：雾气、云、草、角色淡出等视觉项。
- `VolumetricCloud`：体积云。
- `Config` / `Core`：配置读写、Hook、共享状态与注入入口；`il2cpp` 为 IL2CPP 对象封装，`MinHook` 为 Hook 库。

配套 `config.ini` 中的功能开关覆盖：帧率与画质（`FpsUnlock`、`TargetFps`、`PreventDetectionPopup`、`LowRenderScale`、`RenderScaleValue`、`VSync`、`TouchScreen`）、广角与镜头、界面与显示、快捷操作、奖励领取、隐私与调试等。完整配置表见 [`docs/plugins/fufuplugin-unlocker-island-config.md`](fufuplugin-unlocker-island-config.md)。

## 安装与使用

启动器侧常规布局为 `Plugins/FuFuPlugin/`，其中包含 `config.ini` 与 `FufuLauncher.UnlockerIsland.dll`；然后把 `Launcher.dll` 与 `Launcher_2.exe` 放在启动器输出根目录。主插件的 `config.ini` 通常由 FufuLauncher 仓库提供，本仓库在 `configs/FufuLauncher-FuFuPlugin/` 中保留了一份参考副本（来自 ChiyukiKazama/FufuLauncher 的 `master` 提交 `1f9e009bb0bd1e3134a608728b40019f5f5742fa`）。

`config.ini` 的 `[General] Description` 需保持 `M月D号/日构建版本` 形式，以便启动器解析构建日期；`File` 必须为 `FufuLauncher.UnlockerIsland.dll`。适配新游戏版本时参考本仓库根目录之外的 FufuLauncher 维护指南，或直接阅读 `Patterns` 与各功能模块。

## 构建

主插件工程默认 `PlatformToolset=v145`，而 `Launcher` 工程为 `v143`。在 `plugins/FufuLauncher.UnlockerIsland/` 目录下，使用 Visual Studio 2022 Build Tools 时可以统一覆盖为 `v143`：

```powershell
$msb = 'C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\MSBuild\Current\Bin\MSBuild.exe'
& $msb '.\FufuLauncher.UnlockerIsland.sln' /p:Configuration=Release /p:Platform=x64 /p:PlatformToolset=v143 /m
```

若安装的是 Visual Studio 2026 / MSVC v145，可去掉 `/p:PlatformToolset=v143`（主插件与 Launcher_2 使用 v145），但需确认 `Launcher` 工程也能找到 `v143` 或自行调整工具集。构建产物为 `FufuLauncher.UnlockerIsland.dll`、`Launcher.dll` 与 `Launcher_2.exe`。

## 许可证

AGPL-3.0，见 [`LICENSE`](../../plugins/FufuLauncher.UnlockerIsland/LICENSE)。本仓库仅原样收录上游源码，未修改代码，也未重新发布二进制。
