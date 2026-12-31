# Genshin-Valhalla 内嵌主插件（抽取）

本目录是从 <https://github.com/ChiyukiKazama/Genshin-Valhalla> 提交 `a4712d8ab182d63b74627878e7af3bd9f604ee1f`（2026-12-30）抽取的主插件源码，保留上游相对路径以支持原有工程导入：

- `native/MainPlugin/` ← 上游同名目录（去除 `x64/`、`*.obj`、`*.tlog` 等构建产物）
- `native/LICENSE`、`native/MinHook-LICENSE`、`native/Native.targets` ← 上游 `native/` 同名文件
- `Version.props` ← 上游根目录文件
- `GenshinValhalla/Plugins/Main/config.ini` ← 上游主插件配置模板

## 构建

需要 Visual Studio C++ 构建工具（上游默认 v145，本仓库验证使用 VS 2022 的 v143）、Windows SDK 与 MASM（`AssetRegion.asm`）。在**本仓库根目录**执行：

```powershell
$msb = 'C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\MSBuild\Current\Bin\MSBuild.exe'
& $msb '.\embedded\Genshin-Valhalla\native\MainPlugin\MainPlugin.vcxproj' /p:Configuration=Release /p:Platform=x64 /p:PlatformToolset=v143 /m
```

2026-12-31 在本机以 v143 构建通过，生成 `MainPlugin.dll`。默认输出位于工程目录的 `x64\Release\`（受 .gitignore 忽略）。

## 配置

`GenshinValhalla/Plugins/Main/config.ini` 是上游模板，`Version` 与 `Description` 中的 `@LauncherVersion@` 由 Genshin-Valhalla 启动器构建过程替换；单独构建插件时不会自动替换。配置表见 [`docs/plugins/genshin-valhalla-main-plugin.md`](../../docs/plugins/genshin-valhalla-main-plugin.md)。

## 许可

- 主插件源码文件头声明 AGPL-3.0；`native/LICENSE` 为 AGPL-3.0。
- Genshin-Valhalla 仓库根 `LICENSE` 为 MIT（C# 启动器部分）；本目录不包含启动器代码。
- 使用、修改或分发时请遵守 AGPL-3.0，并保留文件头与第三方声明。
