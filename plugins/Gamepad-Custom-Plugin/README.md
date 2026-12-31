# 手柄自定义插件（GamepadCustomPlugin）

原神 Xbox / DualSense（PS5）手柄自定义插件，插件文件为 `GamepadCustomPlugin.dll`。

当前版本见 [config.ini](config.ini) 的 `[General] Version`。

## 功能

- 将打开地图绑定到 Xbox 或 DualSense 单个按键，不模拟键盘输入；
- 根据已连接的手柄类型，自动切换配置页下拉框中候选的键位库；
- 将手柄镜头灵敏度乘以自定义系数，键鼠灵敏度保持原样；
- 全场景可用的手柄/键鼠输入模式热切换，个别场景仍存在响应问题；
- 强制手柄输入时界面UI也使用键鼠输入时的缩放与位置，避免文字过小等问题。

## 安装与更新

1. 完全退出游戏，用注入器的「添加插件」导入发布 ZIP。也可以解压到 `Plugins/GamepadCustomPlugin`，将 `GamepadCustomPlugin.dll` 和 `config.ini` 放在同一层。
2. 启用本插件，按需修改设置，选择插件启动方式进入游戏。

更新 DLL 必须重启游戏，运行中仅支持热重载快捷键和镜头灵敏度系数。升级时保留原有地图开关、按键和灵敏度值，不直接用发布包默认配置覆盖个人设置。

从旧版配置升级时，将 `[General] GameVersion` 更新为 `7.3`，保留各功能节的个人 `Value`。

从旧 `XboxGamepadPlugin` 升级时，完全退出游戏，用新 DLL 替换旧 `XboxGamepadPlugin.dll`，并将原配置 `[General]` 的 `Name` 改为 `手柄自定义功能插件`、`File` 改为 `GamepadCustomPlugin.dll`。功能节名及个人 `Value` 保持原样；旧目录可以继续使用，也可改名为 `GamepadCustomPlugin`。确保注入器的插件目录内只保留一份本插件，避免同时加载两个版本。

## 设置

| 配置节 | 默认值 | 作用 | 热重载 |
| --- | --- | --- | --- |
| `MapBinding` | `1` | 启用自定义地图快捷键 | 支持 |
| `MapButton` | `View` | 自定义地图快捷键键位 | 支持 |
| `GamepadSensitivityMultiplier` | `1.0` | 手柄专用镜头灵敏度系数 | 支持 |
| `DualSenseEdgeView` | `1` | 把 DualSense Edge 呈现为标准 DualSense | 启动时读取 |
| `GlobalInputSwitch` | `0` | 全局手柄与键鼠热切换 | 启动时读取 |
| `GamepadUseKeyboardScale` | `0` | 手柄界面UI使用键鼠参考分辨率 | 启动时读取 |

在注入器中修改设置，或直接编辑同目录的 `config.ini`。地图开关、地图按键及灵敏度在保存后自动生效。其余三项需重启游戏。改绑或切换地图开关时，已按住的键需先松开再按，避免误触。

`GamepadUseKeyboardScale` 启用后，两服 7.3 的手柄 UI 请求 1920×1080 参考分辨率时改用 1600×900。由游戏原有的画布布局流程应用，独立于全局热切换，沿用手柄输入模式、UI 类型和按键提示逻辑。

地图按键使用通用配置协议 `Type = enum`、`OptionsSource = gamepad`，需要支持该协议的注入器。Xbox 连接时显示 Xbox 按键名，标准 DualSense 连接时显示 DS 按键名；两者同时可见或都未连接时显示合并名称，插拔后刷新。换库保留已有绑定，只有主动选择才保存。旧配置只需修改这两个元数据字段，保留原 Value；旧注入器仍可用文本输入编辑按键名称。

### DualSense 连接

适配接入游戏的原生 DualSense 驱动与 Windows HID 路径；游戏需先识别手柄。匹配 PS5 设备 `VID 054C / PID 0CE6`，以及 `PID 0DF2` 的 DualSense Edge，不包含 DS4 适配。只按产品 ID 选择 DualSense 支持的宿主会忽略 Edge，它的陀螺仪校准、触觉与自适应扳机因此不会初始化；`DualSenseEdgeView` 打开时，本进程内的 `HidD_GetAttributes` 与产品名会把 Edge 呈现为标准 DualSense，使该宿主创建完整的 DualSense 驱动；标准 DualSense、DS4 与其他设备保持原身份。原生驱动支持 USB 与蓝牙报告布局；Windows HID 的 USB 输入在游戏读取到的报告副本中转换绑定按键，使后续原始报告读取和 HID 解码看到同一状态。蓝牙报告仍沿用解码适配，不改写其校验码；该路径的改绑效果需在实际蓝牙设备上确认。灵敏度复用手柄模式，多个手柄的按键状态独立。设备描述按手柄缓存，连续输入不会重新查询或解析描述。

身份呈现只作用于本进程的 `hid.dll` 查询，不改动设备本身：其他进程、设备管理器与 Raw Input 设备路径仍显示物理设备的 `0DF2` 身份。报告内容、摇杆与陀螺仪数据、震动与自适应扳机输出保持原样，只有身份字段不同。

通过 DS4Windows / Steam 等转换为虚拟 Xbox 控制器时，沿用原有 XInput 路径；虚拟 XInput 不提供独立触摸板按键。插件跟随游戏已有的输入读取，不注册额外 HID 接收窗口或向设备发送输入。USB 转换仅改变游戏报告副本中的绑定按键和中转按键，保留摇杆、陀螺仪、触摸坐标和厂商字段；震动与自适应扳机输出保持原样。

候选库以 Windows 当前识别到的设备为准；系统隐藏的物理手柄无法用于识别。候选刷新不代表游戏已使用该输入后端，也不会自动改写地图绑定。使用前请在游戏设置中选择手柄控制设备。

### 地图按键

支持 `View`、`Menu`、`A`、`B`、`X`、`Y`、`LB`、`RB`、`LS`、`RS`、`Up`、`Down`、`Left`、`Right`、`LT`、`RT`，不区分大小写。

`LS`/`RS` 表示摇杆按下；方向名称表示十字键。兼容 `Back` = `View`、`Start` = `Menu` 和 `DPadUp/Down/Left/Right`。`None`、空值或无效名称表示不绑定，不回退到默认键。Xbox Logo 键、独立背键、组合键和摇杆方向不支持。绑定按键在触发地图时会占用其原有动作，地图是否能打开仍遵循游戏本身的限制。

DualSense 名称也可用于配置，不区分大小写。`X` 仍表示 Xbox X / PS Square；PS 的叉键请填写 `Cross`。

| DualSense 名称 | 现有名称 |
| --- | --- |
| `Create` / `Share` | `View` / `Back` |
| `Options` | `Menu` / `Start` |
| `Cross` / `Circle` / `Square` / `Triangle` | `A` / `B` / `X` / `Y` |
| `L1` / `R1`、`L2` / `R2`、`L3` / `R3` | `LB` / `RB`、`LT` / `RT`、`LS` / `RS` |
| `Touchpad` | DualSense 触摸板按下，原生驱动与 Windows HID 解码路径支持 |

在 `[MapButton]` 节设置 `Value = Touchpad` 可将触摸板按下作为地图快捷键，`Value = R3` 则绑定右摇杆按下。地图中转使用默认聊天按键动作：Xbox 使用 View，DualSense 使用 Touchpad。绑定其他按键时只占用该按键的原动作；未绑定的 Touchpad 仍按游戏原来的聊天键处理。游戏内自定义聊天按键映射需另行核对。

### 灵敏度系数

`1.0` 为原速，`0.5` 为半速，`2.0` 为两倍，必须是正的有限小数。仅改变手柄镜头的原生横纵轴灵敏度，不改变死区、角色移动、菜单滚动或游戏保存的灵敏度设置。

启动时配置读取失败，则保持地图绑定关闭、灵敏度系数为 `1.0`，直到收到有效保存；热重载时配置不完整、文件正在写入或系数无效，则保留上一份有效配置。不要重命名配置节或删除三个热重载参数。

## 性能与诊断

配置更新使用 Windows [文件变更通知](https://learn.microsoft.com/en-us/windows/win32/api/winbase/nf-winbase-readdirectorychangesw)，合并保存事件后读取一次，不增加配置轮询或线程。插件根据游戏版本独立初始化地图入口，灵敏度在首次使用非默认系数时初始化。只有启用全局热切换且初始化成功后，才会每 50 毫秒检查一次 XInput 活动，以便在键鼠模式下识别手柄操作。

文件通知不可用时，重启游戏应用配置，不设置轮询兜底。正式默认配置不启用输入诊断，也不写插件日志。排障配置示例保留在源码的 `diagnostics.example.ini`，不进入发布包；诊断开关只在游戏启动时读取。

## 构建与发布

工程文件为 `GamepadCustomPlugin.vcxproj`。`src/XInputBackend.cpp/.h` 负责 Xbox 及虚拟 Xbox 的 XInput 接入，`src/DualSenseBackend.cpp/.h` 负责原生 DualSense 驱动接入，`src/DualSenseHidBackend.cpp/.h` 负责 PS5 的 Windows HID 报告副本及解码接入，`src/DualSenseIdentity.cpp/.h` 负责把 DualSense Edge 的身份呈现为标准 DualSense。`DualSenseState.h` 负责通用状态转换，`DualSenseHidState.h` 负责解码数据与按键路由之间的转换。入口、配置、地图、灵敏度与按键路由使用通用文件名。

需要 Windows、PowerShell 7、Visual Studio 2026 C++ 构建工具、Windows SDK 和 `v145` 工具集。构建脚本通过 `vswhere` 查找 MSBuild，直接编译仓库内的 MinHook 源码。

在源码目录双击 `publish.cmd`，或运行：

```powershell
.\publish.ps1
```

此命令仅在本地构建、压缩、校验和打包，不会上传文件。包生成到 `dist/GamepadCustomPlugin-<版本号>.zip`，ZIP 根目录只有 `GamepadCustomPlugin.dll` 和仓库默认 `config.ini`。DLL 使用官方 UPX 5.2.0 的 `--best --ultra-brute` 压缩，下载附件先核对固定 SHA256，再执行完整性测试、解压与 x64 PE/版本检查、独立非游戏宿主加载检查并确认体积减小。解压后的 DLL 不要求与原文件哈希相同。此检查不代表游戏内功能验收。

升级版本只需修改根目录 [`config.ini`](config.ini) 中 `[General]` 下的 `Version`。使用三段十进制整数，每段为 0 到 65535，不带前导零。`GameVersion` 单独表示支持的游戏版本。 DLL 的 FileVersion 和 ProductVersion 文本均使用该三段版本，Windows 固定版本结构的第四段为零。

SHA256 清单和压缩校验报告单独保存在 ZIP 外。脚本拒绝覆盖非空输出目录或复用已有压缩目录；再次构建时指定新的 `-OutputDirectory` 与 `-CompressionDirectory`。不读取本地部署配置，也不修改任何用户安装目录。仅编译请运行 `build.cmd` 或 `build.ps1`。完整指引见 [BUILDING.md](BUILDING.md)。

### GitHub Actions

- 在 **Actions → Build and release → Run workflow** 中选择要发布的分支。工作流读取所选提交的 `config.ini`。`master` 发布正式版 `v<版本号>`，其他分支发布 `v<版本号>-preview.<提交哈希前12位>`，保留正式版的 Latest 标记。
- 工作流创建草稿并上传成品 ZIP，确认上传状态、大小和 SHA256 后公开。预发布后缀用于 GitHub tag 和标题，DLL、配置和 ZIP 文件名仍使用三段版本号。哈希清单和压缩校验报告保存在 Actions 构建产物中。
- 遇到已公开的同名 tag 时跳过发布，遇到未完成的同名草稿时停止。预发布 tag 必须指向本次构建提交。正式发布可沿用已有 tag 的原指向，此时 GitHub 的源码归档对应原 tag，ZIP 来自本次构建提交。

## 许可

AGPL-3.0，详见 `LICENSE`；MinHook 的许可见 `THIRD_PARTY_NOTICES.md`。发布时同时提供对应版本源码，保留许可证和第三方声明。
