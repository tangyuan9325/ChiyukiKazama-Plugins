# 手柄自定义功能插件（Gamepad-Custom-Plugin）

上游仓库：<https://github.com/ChiyukiKazama/Gamepad-Custom-Plugin> · 收录提交：`109ef5c0017bc6f524eaf9d2c899709904134b1d`（2026-12-26） · 最新发布：`v1.2.3`

## 概览

| 项目 | 值 |
| --- | --- |
| 插件显示名 | 手柄自定义功能插件 |
| 插件文件 | `GamepadCustomPlugin.dll` |
| 版本 | 1.2.3 |
| 游戏版本 | 7.3（国服 / 国际服） |
| 语言 / 工具集 | C++ / MSVC v145 |
| 许可证 | AGPL-3.0 |
| 收录源码 | [`plugins/Gamepad-Custom-Plugin`](../../plugins/Gamepad-Custom-Plugin) |
| 收录发布包 | [`releases/Gamepad-Custom-Plugin/GamepadCustomPlugin-1.2.3.zip`](../../releases/Gamepad-Custom-Plugin/GamepadCustomPlugin-1.2.3.zip) |
| 发布包 SHA-256 | `f68f8bcf3b8c66596a2170fcda5f3d3094bad746be86df59cbb58dba9ae64036` |

## 功能

- 将打开地图绑定到 Xbox 或 DualSense 单个按键，不模拟键盘输入。
- 按已连接手柄类型自动切换配置页候选键位库（`Type = enum`、`OptionsSource = gamepad`）。
- 将手柄镜头灵敏度乘以自定义系数，键鼠灵敏度保持原样。
- 全场景可用的手柄 / 键鼠输入模式热切换（个别场景仍可能存在响应问题）。
- `GamepadUseKeyboardScale`：强制手柄界面使用键鼠参考分辨率，避免文字过小。
- `DualSenseEdgeView`：将 DualSense Edge 呈现为标准 DualSense，以便宿主创建完整驱动。
- 支持 USB 与蓝牙报告布局；适配原生 DualSense 驱动与 Windows HID 路径。

## 安装与更新

1. 完全退出游戏，用注入器的「添加插件」导入发布 ZIP；或解压到 `Plugins/GamepadCustomPlugin/`，让 `GamepadCustomPlugin.dll` 与 `config.ini` 位于同一层。
2. 启用插件，按需修改设置，选择插件启动方式进入游戏。
3. 更新 DLL 必须重启游戏；运行中仅支持热重载快捷键和镜头灵敏度系数。升级时保留原有地图开关、按键和灵敏度值。

从旧版配置升级时，将 `[General] GameVersion` 更新为 `7.3`，保留各功能节的个人 `Value`。从旧 `XboxGamepadPlugin` 升级时，用新 DLL 替换旧 `XboxGamepadPlugin.dll`，并将旧配置 `[General]` 的 `Name` 改为 `手柄自定义功能插件`、`File` 改为 `GamepadCustomPlugin.dll`；确保插件目录内只保留一份本插件。

## 配置项（6 项）

完整配置表见 [`docs/plugins/gamepad-custom-config.md`](gamepad-custom-config.md)。

热重载：`MapBinding`、`MapButton`、`GamepadSensitivityMultiplier` 支持热重载；`DualSenseEdgeView`、`GlobalInputSwitch`、`GamepadUseKeyboardScale` 在启动时读取。

## 构建与发布

需要 Windows、PowerShell 7、Visual Studio 2026 C++ 构建工具、Windows SDK 与 `v145` 工具集。构建脚本通过 `vswhere` 查找 MSBuild，并直接编译仓库内的 MinHook 源码：

```powershell
.\build.ps1
```

仅编译可运行 `build.cmd` 或 `build.ps1`；完整打包运行 `publish.ps1`，输出 `dist/GamepadCustomPlugin-<版本号>.zip`（根目录仅含 DLL 与默认 `config.ini`）。打包会使用官方 UPX 5.2.0 压缩并校验固定 SHA256、PE 架构与版本、独立宿主加载检查。完整指引见 [`BUILDING.md`](../../plugins/Gamepad-Custom-Plugin/BUILDING.md)。

## 许可证

AGPL-3.0，见 [`LICENSE`](../../plugins/Gamepad-Custom-Plugin/LICENSE)；第三方声明见 [`THIRD_PARTY_NOTICES.md`](../../plugins/Gamepad-Custom-Plugin/THIRD_PARTY_NOTICES.md)。
