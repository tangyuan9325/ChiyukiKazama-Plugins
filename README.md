# ChiyukiKazama 原神插件收录

> 私有收录仓库：汇总 [ChiyukiKazama](https://github.com/ChiyukiKazama) 当前公开仓库中的《原神》插件源码、发布包与参考配置，并为每个插件补充中文说明。

- **收录日期**：2026-12-31（UTC+8）
- **枚举范围**：ChiyukiKazama 账号当时全部 17 个公开仓库
- **收录结果**：6 个独立插件仓库 + 1 个内嵌主插件（从 Genshin-Valhalla 抽取）+ 1 份主插件参考配置 + 5 个最新 Release 资源
- **维护指引**：见 [`AGENTS.md`](AGENTS.md)（AI 代理与维护者更新本仓库前必读）

## 插件总览

| 插件 | 源码 | DLL / 产物 | 版本 | 游戏版本 | 许可证 | 发布包 |
| --- | --- | --- | --- | --- | --- | --- |
| [自动拾取](docs/plugins/auto-pickup.md) | [`plugins/Auto-Pickup-Plugin`](plugins/Auto-Pickup-Plugin) | `Autopickup.dll` | 2.2.0 | 7.3 国服 / 国际服 | 未声明（见 NOTICE） | [`Autopickup-2.2.0.zip`](releases/Auto-Pickup-Plugin/Autopickup-2.2.0.zip) |
| [委托奖励快捷领取](docs/plugins/commission-quick-claim.md) | [`plugins/Commission-Quick-Claim`](plugins/Commission-Quick-Claim) | `CommissionQuickClaim.dll` | 0.2.0 | 运行时校验构建与签名 | AGPL-3.0 | [`CommissionQuickClaim.zip`](releases/Commission-Quick-Claim/CommissionQuickClaim.zip) |
| [手柄自定义功能](docs/plugins/gamepad-custom.md) | [`plugins/Gamepad-Custom-Plugin`](plugins/Gamepad-Custom-Plugin) | `GamepadCustomPlugin.dll` | 1.2.3 | 7.3 国服 / 国际服 | AGPL-3.0 | [`GamepadCustomPlugin-1.2.3.zip`](releases/Gamepad-Custom-Plugin/GamepadCustomPlugin-1.2.3.zip) |
| [主界面 UI 自定义](docs/plugins/main-ui-custom.md) | [`plugins/Main-UI-Custom-Plugin`](plugins/Main-UI-Custom-Plugin) | `MainUICustomizer.dll` | 1.1.2 | 7.3 国服 / 国际服 | AGPL-3.0 | [`MainUICustomizer-1.1.2.zip`](releases/Main-UI-Custom-Plugin/MainUICustomizer-1.1.2.zip) |
| [显示全队技能 CD](docs/plugins/skill-cd-display.md) | [`plugins/Skill-CD-Display-Plugin`](plugins/Skill-CD-Display-Plugin) | `DisplayCD.dll` | 1.2.0 | 7.3.0 国服 / 国际服 | AGPL-3.0 | [`DisplayCD-1.2.0.zip`](releases/Skill-CD-Display-Plugin/DisplayCD-1.2.0.zip) |
| [FufuLauncher 主插件核心](docs/plugins/fufuplugin-unlocker-island.md) | [`plugins/FufuLauncher.UnlockerIsland`](plugins/FufuLauncher.UnlockerIsland) | `FufuLauncher.UnlockerIsland.dll`、`Launcher.dll`、`Launcher_2.exe` | 随启动器发布（配置参考 1.7.3） | 7.3 国服 / 国际服 | AGPL-3.0 | 上游无独立 Release |
| [原神英灵殿主插件（内嵌）](docs/plugins/genshin-valhalla-main-plugin.md) | [`embedded/Genshin-Valhalla`](embedded/Genshin-Valhalla) | `MainPlugin.dll` | 随启动器 `1.0.0.0` | 7.3 国服 / 国际服 | AGPL-3.0（`native/LICENSE`） | 随 Genshin-Valhalla 安装包发布 |

各插件的功能、安装方式、构建命令与完整配置表见上表“插件”链接及 [`docs/plugins/`](docs/plugins)。

## 收录范围说明

### 作为独立插件收录

- `Auto-Pickup-Plugin`
- `Commission-Quick-Claim`
- `Gamepad-Custom-Plugin`
- `Main-UI-Custom-Plugin`
- `Skill-CD-Display-Plugin`
- `FufuLauncher.UnlockerIsland`（主插件本体 + 注入器工程）

### 从其他仓库抽取

- `embedded/Genshin-Valhalla`：`Genshin-Valhalla` 是原神启动器，但其 `native/MainPlugin` 是完整主插件工程，故按原相对目录抽取（移除上游误提交的构建产物）。许可为 `native/LICENSE` 的 AGPL-3.0。
- `configs/FufuLauncher-FuFuPlugin/config.ini`：`FufuLauncher` fork 中的主插件配套配置；UnlockerIsland 仓库本身不含 `config.ini`，故作为参考配置收录。

### 未收录

启动器、工具、脚本、模型 / 演示项目等非插件仓库不收录；完整清单与判断理由见 [`docs/excluded-repositories.md`](docs/excluded-repositories.md)。

## 目录结构

```text
.
├── README.md                         # 本文件：总览与使用说明
├── AGENTS.md                         # 维护者 / AI 代理指南
├── catalog.json                      # 机器可读的收录清单（版本、提交、发布、哈希、许可）
├── docs/
│   ├── excluded-repositories.md      # 未收录仓库与原因
│   └── plugins/                      # 每个插件的说明与由 config.ini 生成的配置表
├── plugins/                          # 6 个独立插件仓库源码（不含 .git）
├── embedded/Genshin-Valhalla/        # 从启动器仓库抽取的主插件工程
├── configs/FufuLauncher-FuFuPlugin/  # 主插件参考配置
├── releases/                         # 5 个最新 Release ZIP 与 SHA256SUMS.txt
└── tools/
    ├── check_repo.py                 # 哈希 / catalog / 链接 / 清洁度自检
    └── gen_config_tables.py          # 从 config.ini 生成配置表
```

## 安装与使用

插件使用同一套目录约定：**每个插件一个 `Plugins/<子目录>/`，目录内放 `config.ini` 与对应 DLL**。常见布局：

```text
Plugins/
├── Autopickup/
│   ├── Autopickup.dll
│   └── config.ini
├── CommissionQuickClaim/
│   ├── CommissionQuickClaim.dll
│   └── config.ini
├── GamepadCustomPlugin/
│   ├── GamepadCustomPlugin.dll
│   └── config.ini
├── MainUICustomizer/
│   ├── MainUICustomizer.dll
│   └── config.ini
├── DisplayCD/
│   ├── DisplayCD.dll
│   └── config.ini
├── FuFuPlugin/
│   ├── FufuLauncher.UnlockerIsland.dll
│   └── config.ini
└── Main/
    ├── MainPlugin.dll
    └── config.ini
```

说明：

- 发布 ZIP 布局不完全相同：`CommissionQuickClaim.zip` 内含 `CommissionQuickClaim/` 文件夹，其余四个插件 ZIP 的根目录直接是 DLL + `config.ini`。解压后确认 DLL 与配置在同一层。
- 修改配置前请先退出游戏；多数配置保存后自动生效或需重启游戏，具体见各插件文档。
- 同一插件不要同时安装多个版本。升级时保留原有 `Value`，对照新版配置补充新增配置节。
- 主插件 `FuFuPlugin` 的配置中 `@LauncherVersion@` 由 FufuLauncher 构建时替换；版本 / 构建日期解析要求见 [`configs/FufuLauncher-FuFuPlugin/README.md`](configs/FufuLauncher-FuFuPlugin/README.md)。

## 发布包与完整性

`releases/` 保存的是各插件上游最新 GitHub Release 的 ZIP 原文件（未重新打包、未重新编译），哈希取自 GitHub Release 资产 digest，下载后已复核：

| 插件 | 版本 | 文件 | 大小（字节） | SHA-256 |
| --- | --- | --- | ---: | --- |
| Auto-Pickup-Plugin | 2.2.0 | `Autopickup-2.2.0.zip` | 105155 | `a4fac86d2bf7c33e558c61ee1a8d3b4a5c5dda64240d63d2255397245d433b0d` |
| Commission-Quick-Claim | 0.2.0 | `CommissionQuickClaim.zip` | 36091 | `3e57a69f4db933f419937eb1cc8ba859b9b7faf210dbf5f9d810b4d0d117b6d9` |
| Gamepad-Custom-Plugin | 1.2.3 | `GamepadCustomPlugin-1.2.3.zip` | 165417 | `f68f8bcf3b8c66596a2170fcda5f3d3094bad746be86df59cbb58dba9ae64036` |
| Main-UI-Custom-Plugin | 1.1.2 | `MainUICustomizer-1.1.2.zip` | 486111 | `37b95db095cef4d8a34c03b87a25901541ab43708e5b7687de0b081040674301` |
| Skill-CD-Display-Plugin | 1.2.0 | `DisplayCD-1.2.0.zip` | 410961 | `001c4d9a31a57ab6c14c452feacad05ab2d1532379135a57d35d284e0aae90a7` |

校验命令（在仓库根目录）：

```powershell
Get-Content releases\SHA256SUMS.txt | ForEach-Object {
  $hash, $path = $_ -split '  ', 2
  $actual = (Get-FileHash -LiteralPath $path -Algorithm SHA256).Hash.ToLower()
  '{0}  {1}' -f ($(if ($actual -eq $hash) { 'OK' } else { 'MISMATCH' })), $path
}
```

`FufuLauncher.UnlockerIsland` 与 `Genshin-Valhalla` 主插件没有独立 Release 资产，因此不在上表。

## 来源、改动与同步

- 6 个独立插件仓库的源码来自各自上游默认分支的浅克隆快照（具体提交见 `catalog.json` 与各插件文档），复制时仅去掉 `.git`。
- `embedded/Genshin-Valhalla` 来自上游提交 `a4712d8ab182d63b74627878e7af3bd9f604ee1f`，抽取 `native/MainPlugin` 并去除 `x64/` 下的 `.obj`、`.tlog` 等构建产物；其余文件按上游原样保留。
- `configs/FufuLauncher-FuFuPlugin/config.ini` 来自 `ChiyukiKazama/FufuLauncher` 提交 `1f9e009bb0bd1e3134a608728b40019f5f5742fa`，文件未改动。
- `README.md`、`AGENTS.md`、`docs/`、`catalog.json` 为本收录仓库新增内容；`docs/plugins/*-config.md` 由对应 `config.ini` 自动生成。
- 本仓库是**时间点快照**，不自动跟随上游；如需更新，按 [`AGENTS.md`](AGENTS.md) 的流程重新拉取、校验并提交。

## 许可与免责声明

- 各插件版权归原作者所有，许可沿用上游：多数为 AGPL-3.0；`Auto-Pickup-Plugin` 上游未附根 LICENSE，仅保留 `NOTICE.md` 与第三方许可；`Genshin-Valhalla` 的启动器代码为 MIT，但抽取的 `native/MainPlugin` 为 AGPL-3.0。
- 本仓库不改变、不替代任何上游许可证；根目录不额外授予许可。使用、修改、分发或再发布前请阅读对应插件的 `LICENSE`、`NOTICE.md` 与文件头。
- 所有插件都涉及向游戏进程注入 / Hook 或修改界面，存在账号受限、封禁或游戏崩溃风险；使用前请自行评估并遵守游戏服务条款与当地法律。
- 本项目与米哈游（miHoYo / HoYoverse）及其关联公司无隶属、合作、授权或背书关系。
- 发布包为上游原始二进制文件，本仓库未对其进行杀毒、签名验证或功能审计；请自行核对哈希并在隔离环境测试。

## 维护

新增 / 更新插件、校验发布包、处理内嵌插件或回答“哪些仓库被收录”等问题时，先阅读 [`AGENTS.md`](AGENTS.md)。日常只读浏览可用 `catalog.json` 与 `docs/plugins/`。
