# 原神英灵殿主插件（Genshin-Valhalla MainPlugin，嵌入式）

来源仓库：<https://github.com/ChiyukiKazama/Genshin-Valhalla> · 来源提交：`a4712d8ab182d63b74627878e7af3bd9f604ee1f`（2026-12-30） · 上游发布：`v1.0.0.0`（启动器安装包）

## 概览

| 项目 | 值 |
| --- | --- |
| 插件显示名 | 主插件（配置中 `Name = 主插件`） |
| 插件文件 | `MainPlugin.dll` |
| 版本 | 随 Genshin-Valhalla `Version.props` 的 `LauncherVersion`（当前 `1.0.0.0`） |
| 游戏版本 | 7.3（`GameVersion = 7.3`） |
| 语言 / 工具集 | C++ / MSVC v145 |
| 许可证 | 原生目录为 AGPL-3.0（`native/LICENSE`）；仓库根 C# 启动器为 MIT |
| 收录位置 | [`embedded/Genshin-Valhalla`](../../embedded/Genshin-Valhalla) |
| 发布包 | 无独立插件包；随 Genshin-Valhalla 安装包发布 |

## 收录范围

本插件不是独立仓库，而是 `Genshin-Valhalla` 仓库内嵌的主插件。本仓库按原相对路径抽取：

```text
embedded/Genshin-Valhalla/
├── Version.props                    # 启动器与主插件共用版本号
├── native/
│   ├── LICENSE                      # AGPL-3.0
│   ├── MinHook-LICENSE
│   ├── Native.targets
│   └── MainPlugin/                  # 主插件完整源码（已去除构建产物）
└── GenshinValhalla/Plugins/Main/
    └── config.ini                   # 主插件配置模板
```

上游仓库根目录的 `LICENSE` 为 MIT，但 `native/LICENSE` 为 AGPL-3.0，且 `native/MainPlugin` 源码文件头声明 `Licensed under the AGPL-3.0 License`、版权归 FufuLauncher Dev Team。两套许可并存，分发或再利用时需分别遵守，必要时向作者确认。

## 功能

- 由 `FufuLauncher.UnlockerIsland` 派生并针对原神英灵殿启动器调整，包含主插件常见的帧率、画质、镜头、界面、快捷操作与隐私功能。
- 相比独立主插件仓库，额外包含 `Core/GameShortcuts`（快捷领取 / 快捷锻造等）与 `HideUI/UIDLabel`；配置模板含 `EnableQuickClaim`、`EnableQuickForge` 与快捷领取 / 锻造热键。
- 配置模板中的 `Version` 与 `Description` 含 `@LauncherVersion@` 占位符，由 Genshin-Valhalla 构建过程替换。
- 依赖 `Version.props` 生成 `GV_MAJOR/GV_MINOR/GV_BUILD/GV_REV` 宏。

## 配置项（67 项）

完整配置表见 [`docs/plugins/genshin-valhalla-main-plugin-config.md`](genshin-valhalla-main-plugin-config.md)。配置模板来自上游 `GenshinValhalla/Plugins/Main/config.ini`。

## 构建

抽取后的目录保留了 `../../Version.props` 的相对路径，可在本仓库根目录执行：

```powershell
$msb = 'C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\MSBuild\Current\Bin\MSBuild.exe'
& $msb '.\embedded\Genshin-Valhalla\native\MainPlugin\MainPlugin.vcxproj' /p:Configuration=Release /p:Platform=x64 /p:PlatformToolset=v143 /m
```

本收录仓库在 Visual Studio 2022 Build Tools（v143）下对该工程做过一次 Release|x64 构建验证（输出 `MainPlugin.dll`）。上游默认使用 v145；如使用 Visual Studio 2026 可去掉 `/p:PlatformToolset=v143`。

## 与独立主插件的关系

它和 [`FufuLauncher.UnlockerIsland`](fufuplugin-unlocker-island.md) 有大量同名模块，但并非同一份代码：配置节、`Core/GameShortcuts`、`HideUI/UIDLabel` 与部分实现均有差异。更新时请分别对照各自上游，不要直接互相覆盖。
