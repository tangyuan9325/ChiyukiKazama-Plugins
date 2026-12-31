# 构建与发布指引

## 环境

- Windows；Visual Studio 2026 C++ Build Tools，安装 C++ 桌面开发组件、`v145` 工具集与 Windows SDK。
- PowerShell 7（`pwsh.exe`）；构建与打包脚本不再使用 Windows PowerShell 5.1。
- 工程文件为 `GamepadCustomPlugin.vcxproj`。构建直接编译 `vendor/minhook` 内的 MinHook v1.3.4 源码，无需其他源码仓库、游戏文件或预编译库。

## 修改文本

- `config.ini`：插件名称、描述、开发者、版本号、设置标题和默认值。可修改 `[General]` 的展示内容及各设置的 `Name`；保留节名、`File`、`Type` 及三个热重载参数。使用 UTF-8 保存。
- `README.md`：开源仓库中的使用说明。
- `src/`：运行实现与日志文本，仅在需要修改代码时编辑。
- `docs/input-backends-2026-10-14.md`：当前输入路径及验证记录，不进入发布包。
- `diagnostics.example.ini`：开发排障示例，不进入发布包；不要把两个诊断节加回正式 `config.ini`。

升级版本只需修改根目录 [`config.ini`](config.ini) 中 `[General]` 下的 `Version`。使用三段十进制整数，每段为 0 到 65535，不带前导零。`GameVersion` 单独表示支持的游戏版本。

直接打开工程或运行脚本时，MSBuild 都会在中间目录生成版本头文件。DLL、`GamepadCustomPlugin-<版本号>.zip` 和 GitHub Release 均使用这个版本。打包直接读取仓库默认配置。

`MapButton` 的 `Type = enum` 和 `OptionsSource = gamepad` 是启动器通用候选协议。原生插件只读取 Value，因此不影响原来的别名与热重载；升级旧配置时保留个人 Value，只更新这两个元数据字段。不要把手柄按键改成保存键盘虚拟键码的 Type=key。

## 手动构建发布包

保存修改后，双击项目根目录的 **`publish.cmd`**。它执行 Release x64 构建、UPX 压缩及正式打包校验；失败时停止，不会上传或修改游戏安装目录。控制台保留结果，便于查看错误。首次压缩需要联网下载经过固定 SHA256 校验的官方 UPX 5.2.0。

也可在 PowerShell 中运行：

```powershell
Set-Location 'C:\Repos\XboxGamepadPlugin'
.\publish.ps1
```

`publish.cmd` 与 `build.cmd` 调用 PowerShell 7，不更改系统或用户执行策略。

脚本自动使用 Visual Studio 安装查询工具寻找 C++ 构建环境。无法找到时明确指定：

```powershell
.\publish.ps1 -MSBuildPath 'C:\VSTool\VSBuildTools2026\MSBuild\Current\Bin\MSBuild.exe'
```

只编译、不打包：双击 **`build.cmd`**，或运行 `.\build.ps1`。两个 `.cmd` 也允许传入上述参数。

## 产物

- `bin/x64/Release/GamepadCustomPlugin.dll`：编译的 DLL。构建时自动更新未经修改的默认配置副本，保留手动调整过的输出配置。
- `obj/x64/Release/`：编译中间文件及生成的版本头文件。
- `obj/release/`：UPX、压缩 DLL、解压检查副本和压缩报告。
- `dist/GamepadCustomPlugin-<版本号>.zip`：可上传的发布包。
- `dist/package-hashes.json` 和 `dist/compression.json` 保存校验信息，放在 ZIP 外。

脚本拒绝覆盖非空输出目录和复用已有压缩目录。重复打包可指定新目录，例如：

```powershell
.\publish.ps1 -OutputDirectory .\dist\retry -CompressionDirectory .\obj\release-retry
```

CI 将构建、压缩和打包分为独立步骤，通过 `publish.ps1 -DllPath .\obj\release\GamepadCustomPlugin.dll` 打包已校验的压缩 DLL；要求旁边存在匹配的 `compression.json`。普通本地调用不需要传 `-DllPath`。

ZIP 根目录严格只包含：`GamepadCustomPlugin.dll`、`config.ini`。使用说明、`LICENSE` 和 `THIRD_PARTY_NOTICES.md` 保留在开源仓库，发布时提供对应版本源码及许可。正式配置里的新增节会随包发布，诊断节请留在 `diagnostics.example.ini` 中。

`bin/`、`obj/`、`dist/`、`.tools/`、根目录 `tests/` 和 `docs/` 等已在 `.gitignore` 中排除。`vendor/minhook/`、`scripts/` 和工作流需要提交。`scripts/tests/` 的离线发布状态测试随源码保留。`bin/backups/` 中旧文件保持可恢复，不作为发布输入。不要把 PDB、测试程序、日志或游戏文件手动加进发布包。

## 发布前验收

发布流程验证编译、压缩、x64 PE DLL 及版本资源、默认配置、ZIP 成员和各项 SHA256。Actions 在推送和 PR 上还执行离线发布状态测试。这些检查不证明游戏内 Hook 和可见效果。加载检查在独立非游戏 PowerShell 子进程进行：当前 Worker 在安装 Hook 前返回，配置监视器析构时取消通知；DLL 保持加载直到进程退出，不调用不受支持的实时 FreeLibrary。更新 DLL 后须完全重启游戏，再验证：

1. 地图开关、按键在运行中修改后生效，按住旧绑定键时改绑不误触。
2. 从启动系数 `1.0` 热改为 `2.0`，再改回 `1.0`；手柄速度正确，键鼠不受影响。
3. 修改游戏内灵敏度、保存设置及进出菜单后，系数不叠乘、不污染原设置。
4. 默认配置包含六项设置，不显示两个诊断项。检查 Edge 兼容视图、全局热切换和手柄界面缩放的启动开关。
5. 分别在单独启用本插件和与其他插件共同启用时验证上述功能。两个注入器共用同一份 ZIP，测试时保留原有个人配置。

发布对应版本源码与许可证。用户安装到启动器的 `Plugins/GamepadCustomPlugin`；从旧 DLL 升级时，替换旧 `XboxGamepadPlugin.dll`，更新 `[General].Name` 与 `[General].File`，保留个人配置，避免两份插件同时加载。构建/打包入口不注入、不启动或关闭游戏，也不自动部署。

GitHub 自动构建与手动发布入口、草稿处理和权限说明见 [README.md](README.md#github-actions)。发布失败留下的草稿由维护者检查处理，后续运行不会自动删除或覆盖。更新 MinHook 时，同步核对 `vendor/minhook/SOURCE.json`、许可文件与第三方声明，并重新执行构建和独立加载测试。
