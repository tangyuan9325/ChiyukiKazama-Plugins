# CommissionQuickClaim（委托奖励快捷领取）

上游仓库：<https://github.com/ChiyukiKazama/Commission-Quick-Claim> · 收录提交：`931338d032b5b788a5e16a90542f2267e4f59af5`（2026-10-20） · 最新发布：`v0.2.0`

## 概览

| 项目 | 值 |
| --- | --- |
| 插件文件 | `CommissionQuickClaim.dll` |
| 版本 | 0.2.0 |
| 游戏版本 | 上游 README 未标注固定版本；初始化时校验游戏构建与函数签名 |
| 语言 / 工具集 | C++20 / 默认 MSVC v143（可用 `/p:PlatformToolset=v145`） |
| 许可证 | AGPL-3.0 |
| 收录源码 | [`plugins/Commission-Quick-Claim`](../../plugins/Commission-Quick-Claim) |
| 收录发布包 | [`releases/Commission-Quick-Claim/CommissionQuickClaim.zip`](../../releases/Commission-Quick-Claim/CommissionQuickClaim.zip) |
| 发布包 SHA-256 | `3e57a69f4db933f419937eb1cc8ba859b9b7faf210dbf5f9d810b4d0d117b6d9` |

## 功能

- 注入并加载后，在游戏处于前台时按下热键启动两阶段委托奖励领取，两个阶段之间至少间隔 600 ms。
- 默认热键为 F9（Windows 虚拟键码 120），可在下拉列表选择或直接输入虚拟键码。
- 按住热键不会重复触发；两阶段执行期间的额外按键会被忽略并记为 busy。
- 两阶段之间客户端对象失效时取消待执行的第二阶段。
- 在游戏更新线程上构造并发送请求，后端为独立 C++ 实现。
- 初始化前检查游戏构建与函数签名；不匹配时不启用领取后端。
- 运行状态和失败原因写入 DLL 同目录的 `CommissionQuickClaim.log`。

## 安装

将 `CommissionQuickClaim.dll` 与 `config.ini` 放入同一插件目录，例如 `Plugins/CommissionQuickClaim/`。发布 ZIP 内已包含 `CommissionQuickClaim/` 文件夹。修改热键后需重启游戏生效；插件首次加载时会自动初始化，无需管理员权限运行 DLL。

## 配置项（1 项）

完整配置表见 [`docs/plugins/commission-quick-claim-config.md`](commission-quick-claim-config.md)。

默认配置中的 `[ClaimAllKey] Value = 120` 对应 F9。

## 构建

需要 Windows x64、Visual Studio C++ Build Tools 与 Windows SDK；项目使用 C++20，默认 `v143` 工具集，MinHook 源码随仓库提供。在 Visual Studio Developer Command Prompt 中执行：

```powershell
msbuild CommissionQuickClaim.sln /m /p:Configuration=Release /p:Platform=x64
```

如果环境只安装了 v145 工具集，追加 `/p:PlatformToolset=v145`。输出为 `bin/x64/Release/CommissionQuickClaim.dll` 与缺失时复制的 `config.ini`。

## 许可证

AGPL-3.0，见 [`LICENSE`](../../plugins/Commission-Quick-Claim/LICENSE)。
