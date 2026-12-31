# AGENTS.md — ChiyukiKazama 插件收录仓库维护指南

本文件面向在本仓库工作的 AI 代理与人类维护者。开始修改前请完整阅读；任何更新、重新收录、校验或发布动作都按本指南执行。

## 1. 仓库定位

本仓库是一个**私有收录 / 镜像仓库**，汇总 [ChiyukiKazama](https://github.com/ChiyukiKazama) 当前公开仓库中的《原神》插件：

- 6 个独立插件仓库的源码快照（不含 `.git`）；
- 1 个从 `Genshin-Valhalla` 启动器仓库抽取的内嵌主插件工程；
- 1 份从 `FufuLauncher` fork 提取的主插件参考 `config.ini`；
- 5 个插件最新 GitHub Release 原始 ZIP；
- 中文总览 `README.md`、逐插件文档 `docs/plugins/*.md`、机器可读清单 `catalog.json`。

本仓库不拥有上游代码版权，不提供游戏客户端，不构建 / 修改插件业务代码。除非任务明确要求并经过验证，**默认只做收录与文档维护**。

## 2. 必须遵守的规则

- **不要修改上游业务源码**。`plugins/` 与 `embedded/` 是快照；除非任务明确要求打补丁，否则保持上游文件原样。
- **不要把 `.git`、构建产物、日志或本地配置带进仓库**：`*.obj`、`*.tlog`、`*.pdb`、`*.log`、`bin/`、`obj/`、`dist/`、`x64/`、`.vs/` 等都应排除，`releases/` 下的原始 ZIP 除外。
- **不要提交 Token、Cookie、账号数据、游戏 EXE / 资源**。认证只从环境变量或系统凭据管理器临时读取，禁止写入仓库、`.git/config`、脚本或日志。
- **不要重新打包或篡改发布 ZIP**。`releases/` 必须是上游 Release 资产的原始字节；哈希必须与 GitHub 资产 digest 一致。
- **不要删除或改名许可证 / NOTICE / 文件头**。每个插件目录内保留完整上游许可文件。
- **不要在根目录添加统一许可证**。本仓库不改变上游许可；`Auto-Pickup-Plugin` 上游无根 LICENSE，不能擅自补许可证。
- **不要移除 `.gitattributes` 的 `* -text`**。它禁止行尾自动转换，保证收录源码与上游字节一致；新增文件也按原字节提交。
- **不要把本仓库变成上游的自动镜像工作流**。除非任务要求，不做 CI 自动同步或定时任务；更新是显式、有记录的提交。
- **保持仓库私有**。创建 / 推送后核对 GitHub API 返回 `private: true`；不要把本仓库内容粘贴到公开 Issue 或公开仓库。
- **每次变更后运行** `python tools/check_repo.py`，并检查 `git status`。

## 3. 目录与职责

| 路径 | 职责 |
| --- | --- |
| `README.md` | 总览、插件表、安装说明、发布包哈希、许可与免责声明 |
| `AGENTS.md` | 本文件：维护 / 收录流程与校验 |
| `catalog.json` | 机器可读清单：源码提交、版本、许可、发布资产、哈希、排除仓库 |
| `docs/plugins/<slug>.md` | 逐插件说明（功能、安装、构建、许可） |
| `docs/plugins/<slug>-config.md` | 由 `tools/gen_config_tables.py` 根据 `config.ini` 生成的配置表 |
| `docs/excluded-repositories.md` | 未收录仓库与理由 |
| `plugins/<Repo>` | 独立插件仓库源码快照（6 个） |
| `embedded/Genshin-Valhalla/` | 抽取的 MainPlugin 源码 + `Version.props` + `config.ini` + 许可 |
| `configs/FufuLauncher-FuFuPlugin/` | 主插件参考配置 |
| `releases/<Repo>/` | 最新 Release ZIP |
| `releases/SHA256SUMS.txt` | 发布包哈希清单 |
| `tools/gen_config_tables.py` | 从配置生成 Markdown 表 |
| `tools/check_repo.py` | 自检：哈希、catalog、链接、清洁度 |

## 4. 当前快照（2026-12-31）

| 插件 ID | 源码目录 / 来源 | 提交 | 版本 | 游戏版本 | 发布包 |
| --- | --- | --- | --- | --- | --- |
| `auto-pickup` | `plugins/Auto-Pickup-Plugin` | `9dbeaf1` | 2.2.0 | 7.3 | `Autopickup-2.2.0.zip` |
| `commission-quick-claim` | `plugins/Commission-Quick-Claim` | `931338d` | 0.2.0 | 运行时校验 | `CommissionQuickClaim.zip` |
| `gamepad-custom` | `plugins/Gamepad-Custom-Plugin` | `109ef5c` | 1.2.3 | 7.3 | `GamepadCustomPlugin-1.2.3.zip` |
| `main-ui-custom` | `plugins/Main-UI-Custom-Plugin` | `e323cec` | 1.1.2 | 7.3 | `MainUICustomizer-1.1.2.zip` |
| `skill-cd-display` | `plugins/Skill-CD-Display-Plugin` | `9528a5e` | 1.2.0 | 7.3.0 | `DisplayCD-1.2.0.zip` |
| `fufuplugin-unlocker-island` | `plugins/FufuLauncher.UnlockerIsland` | `83aa338` | 随启动器（配置参考 1.7.3） | 7.3 | 无 |
| `genshin-valhalla-main-plugin` | `embedded/Genshin-Valhalla`（来源 `Genshin-Valhalla` 的 `native/MainPlugin`） | `a4712d8` | 1.0.0.0 | 7.3 | 随启动器安装包，无独立插件包 |

参考配置：`configs/FufuLauncher-FuFuPlugin/config.ini`，来自 `ChiyukiKazama/FufuLauncher` 提交 `1f9e009`，blob `96efc0484f759b4fca94eec062921d806eea116e`。

完整哈希、时间、提交与资产 digest 以 `catalog.json` 为准；本表仅为阅读方便，更新时必须同步 `catalog.json`、README 与逐插件文档。

## 5. 收录范围判定

### 5.1 什么算插件

本仓库收录满足以下之一的工程：

1. 独立仓库，产出游戏注入 DLL / 插件包（带 `config.ini` 与 DLL 约定）——如 Auto-Pickup、Gamepad、Main-UI、Skill-CD、Commission、UnlockerIsland；
2. 非插件仓库中内嵌的完整插件工程（如 `Genshin-Valhalla/native/MainPlugin`）——抽取为 `embedded/<仓库>`，保留相对路径与许可；
3. 与插件配套、但不在插件仓库内的配置 / 模板（如 FufuLauncher fork 的 `FuFuPlugin/config.ini`）——放 `configs/`，不冒充插件源码。

### 5.2 什么不算

- 启动器本体（Genshin-Valhalla 的 C# 部分、FufuLauncher、Better-PetitPlanet）；
- 注入器本体单独抽出的部分（例如 Genshin-Valhalla 的 `native/Launcher.dll` 是注入器，不是插件）；
- 独立工具 / fork / 机器人 / 用户脚本 / 演示项目 / 模型 / 场景项目（Istaroth、Osmium、QQ-agent、Bilibili-Evolved、codex-auth-helper、Text-Sentiment-Tagger、Astra 场景与模型）。

### 5.3 当前 17 个公开仓库的分类

- **独立插件（6）**：`Auto-Pickup-Plugin`、`Commission-Quick-Claim`、`FufuLauncher.UnlockerIsland`、`Gamepad-Custom-Plugin`、`Main-UI-Custom-Plugin`、`Skill-CD-Display-Plugin`。
- **启动器（3）**：`Genshin-Valhalla`（含内嵌插件，收录其 MainPlugin）、`FufuLauncher`（fork，另收录其插件配置参考）、`Better-PetitPlanet`。
- **其它（8）**：`Istaroth`（fork，剧情对话工具）、`Osmium`（fork）、`QQ-agent`（fork）、`Bilibili-Evolved`（fork）、`codex-auth-helper`（fork）、`Text-Sentiment-Tagger-Based-on-Qwen-Chat-Model`、`Realistic-Street-Corner-Scene-Made-by-Astra`、`Low-Poly-Shrine-Miniature-Made-by-Astra`。

判定有疑问时，优先查看仓库 README、默认分支文件树与是否产出插件 DLL；不要因为名字里有 Plugin 就收录，也不要忽略启动器里完整的内嵌插件工程。判定结果必须写入 `docs/excluded-repositories.md` 与 `catalog.json` 的 `excluded_repositories`。

## 6. 更新流程（推荐按 Phase 执行）

### Phase 0：准备

```powershell
cd D:\fufulauncher\investigation\ChiyukiKazama-Plugins   # 或你的克隆目录
git status --short
python tools/check_repo.py
gh auth status   # 或准备 GH_TOKEN 环境变量；不要把 Token 写入仓库
```

- 确认工作树干净；有未提交改动先说明并保留，不要覆盖。
- 本机工具：`python`、`git`、`msbuild`（VS Build Tools）、PowerShell 7。当前机器只有 VS 2022 的 `v143` 工具集，上游多个工程默认 `v145`；本地验证构建时可用 `/p:PlatformToolset=v143` 覆盖（见 §9）。
- 上游源码 / 发布包可以临时放在 `D:\fufulauncher\investigation\tmp\`（该目录被外层仓库忽略），不要提交到收录仓库。
- 如果 `gh` 未登录而需要 API：可从系统 Git 凭据管理器临时取 Token（仅用于本次进程，不落盘）。示例：

```powershell
$env:GIT_TERMINAL_PROMPT='0'; $env:GCM_INTERACTIVE='never'
$in = "protocol=https`nhost=github.com`nusername=tangyuan9325`n`n"
$tok = (($in | git credential-manager get 2>$null) | Where-Object { $_ -like 'password=*' } | Select-Object -First 1).Substring(9)
$h = @{ 'User-Agent'='PowerShell'; 'Authorization'=('Bearer ' + $tok); 'Accept'='application/vnd.github+json' }
```

> 不要把 `$tok` 写入命令输出、脚本、`.git/config` 或远端 URL。优先使用 `gh api`（如果已登录）或 `GH_TOKEN` 环境变量。

### Phase 1：枚举上游全部仓库

```powershell
$all = @()
for ($p=1; $p -le 5; $p++) {
  $page = Invoke-RestMethod "https://api.github.com/users/ChiyukiKazama/repos?per_page=100&type=owner&page=$p" -Headers $h
  if (-not $page -or $page.Count -eq 0) { break }
  $all += $page
}
$all | Select-Object name, fork, default_branch, pushed_at, description | Format-Table -AutoSize
```

- 记录枚举日期与仓库总数（当前为 17）。
- 新仓库 / 改名的仓库：按 §5 重新分类，更新 `docs/excluded-repositories.md`、`catalog.json`、README 与 `AGENTS.md` 的当前快照表。
- Fork 仓库默认不收录，除非其本身就是插件工程且任务明确要求；不要自动把 fork 当独立插件。

### Phase 2：刷新插件源码

对每个要更新的独立插件仓库：

```powershell
$tmp = 'D:\fufulauncher\investigation\tmp\chiyuki-sync'
git clone --depth 1 --single-branch https://github.com/ChiyukiKazama/<Repo>.git "$tmp\<Repo>"
git -C "$tmp\<Repo>" rev-parse HEAD
git -C "$tmp\<Repo>" log -1 --format='%h %cI %s'
```

同步到 `plugins/<Repo>` 时：

- 用 `robocopy` / `Copy-Item` 覆盖，排除 `.git`；
- 不要删除上游新文件或保留已从上游删除的文件（整体覆盖前先清空目标目录，或使用 `robocopy /MIR` 并确认路径无误）；
- 同步后核对文件数与上游（排除 `.git`）一致；
- 检查上游是否新增 / 删除 LICENSE、NOTICE、配置文件或发布脚本，并同步更新文档。

内嵌插件（`Genshin-Valhalla`）抽取：

```powershell
$src = "$tmp\Genshin-Valhalla"
# 同步 native/MainPlugin，排除 x64 / Win32 / Debug / Release 与构建产物
robocopy "$src\native\MainPlugin" 'embedded\Genshin-Valhalla\native\MainPlugin' /MIR /XD x64 Win32 Debug Release /XF *.obj *.tlog *.recipe *.lastbuildstate *.log *.pdb
Copy-Item "$src\Version.props" 'embedded\Genshin-Valhalla\Version.props' -Force
Copy-Item "$src\native\LICENSE" 'embedded\Genshin-Valhalla\native\LICENSE' -Force
Copy-Item "$src\native\MinHook-LICENSE" 'embedded\Genshin-Valhalla\native\MinHook-LICENSE' -Force
Copy-Item "$src\native\Native.targets" 'embedded\Genshin-Valhalla\native\Native.targets' -Force
Copy-Item "$src\GenshinValhalla\Plugins\Main\config.ini" 'embedded\Genshin-Valhalla\GenshinValhalla\Plugins\Main\config.ini' -Force
```

- 必须保留 `embedded/Genshin-Valhalla/Version.props` 与 `native/MainPlugin` 的相对位置（工程导入 `../../Version.props`）。
- 如果上游把内嵌插件拆成独立仓库，停止抽取并改为 `plugins/` 收录，更新文档。

参考配置：`FufuLauncher/Plugins/FuFuPlugin/config.ini` 可用 GitHub API 获取（`GET /repos/ChiyukiKazama/FufuLauncher/contents/FufuLauncher/Plugins/FuFuPlugin/config.ini?ref=master`），保存时保留原字节（UTF-8 BOM 可能有）。记录 commit 与 blob SHA。

### Phase 3：刷新 Release 资产

```powershell
$rel = Invoke-RestMethod "https://api.github.com/repos/ChiyukiKazama/<Repo>/releases?per_page=5" -Headers $h
$rel[0].tag_name; $rel[0].published_at; $rel[0].assets | Select-Object name, size, digest, browser_download_url
```

- 只取最新正式 Release 的第一个资产（通常唯一）；若上游改成多个资产，先判断哪个是插件 ZIP，并在 README / 文档中说明。
- 下载后核对：`Get-FileHash -Algorithm SHA256` 等于资产 `digest`（`sha256:...`）；大小等于 `size`。
- 用 `releases/<Repo>/<原始文件名>` 保存；若 Asset 改名，删除旧文件并更新三处：`releases/SHA256SUMS.txt`、`catalog.json`、README / 文档中的文件名与哈希。
- 生成 `SHA256SUMS.txt`：

```powershell
$root = (Get-Location).Path
$lines = Get-ChildItem "$root\releases" -Recurse -File -Filter *.zip | Sort-Object FullName | ForEach-Object {
  $rel = $_.FullName.Substring($root.Length + 1).Replace('\','/')
  $h = (Get-FileHash $_.FullName -Algorithm SHA256).Hash.ToLower()
  "$h  $rel"
}
[IO.File]::WriteAllLines("$root\releases\SHA256SUMS.txt", $lines, [Text.UTF8Encoding]::new($false))
```

- 校验 ZIP 内部 `config.ini` 的 `[General] Version` / `GameVersion` 与源码根目录一致，并记录 ZIP 顶层布局（是否包含子文件夹）。

### Phase 4：更新配置表

上游改了 `config.ini` 后：

```powershell
python tools\gen_config_tables.py
```

脚本读取 7 个配置来源（5 个独立插件配置 + `configs/FufuLauncher-FuFuPlugin` 主插件参考配置 + Valhalla 内嵌配置），覆盖生成 `docs/plugins/*-config.md`。不要手工改生成的表；改上游配置后重新运行。配置节或选项数量变化时，同步更新对应插件文档、README 的总览（如“配置项（N 项）”）与 `catalog.json` 如有必要。

### Phase 5：更新文档与 catalog

按变更范围更新：

1. `README.md`：插件表、版本、哈希、收录范围、目录结构、许可。
2. `docs/plugins/<slug>.md`：版本、提交、功能 / 安装 / 构建变化。
3. `catalog.json`：提交、提交日期、版本、游戏版本、许可、release（tag / published_at / asset / size / sha256 / digest）、`generated_at`、排除仓库。
4. `docs/excluded-repositories.md` 与 `AGENTS.md` §4 / §5：仓库增减、分类变化。
5. 如有新克隆 / 下载结果，保留在 `investigation/tmp` 作证据，不提交。

`catalog.json` 必须保持字段完整；更新时可用现有结构作模板，避免手工漏字段。最小必填项见 §11。

### Phase 6：校验与提交

```powershell
python tools\check_repo.py
python tools\gen_config_tables.py   # 确认生成文件无变化
git status --short
git diff --stat
git diff --check
```

确认：

- `check_repo.py` 输出 `OK`；
- 没有 `.git`、`*.obj`、`*.tlog`、`*.pdb`、`*.log` 等；
- 没有 Token / Cookie / 账号数据；
- 没有把上游源码差异混进 docs-only 提交；
- `releases` 哈希、`SHA256SUMS.txt`、`catalog.json` 三者一致。

> `git diff --check` 可能报告上游源码自带的尾随空格或文件末尾空行（不是本次修改引入）。不要为了消除这些提示去改动上游源码；只需确认新增 / 修改的文档没有新的空白问题。

提交示例：

```powershell
git add -A
git commit -m "chore: refresh ChiyukiKazama plugins snapshot (2026-12-31)"
git push origin main
```

提交风格使用 conventional commit：`chore:`（快照 / 发布物刷新）、`docs:`（文档）、`feat:`（新增插件收录）、`fix:`（错误修复）。不要把无关改动混在同一提交。推送前确认远端仓库为私有；推送后用 API 核对 `private: true`。

## 7. 新增 / 移除插件的规则

- **新增独立插件**：在 `plugins/<Repo>` 收录源码；下载最新 Release；写 `docs/plugins/<slug>.md`；运行生成器；更新 README 表格、`catalog.json`、`AGENTS.md` §4、`docs/excluded-repositories.md`（从排除列表移出）；运行 check。
- **新增内嵌插件**：先判断是否值得抽取；按原相对路径放入 `embedded/<Repo>`，连同必要构建文件、许可、配置模板；在 `docs/plugins/` 写明来源路径与提交，在 README 明确“内嵌”；不要复制整个启动器。
- **移除插件**：仅在上游删除 / 改名为非插件时执行。删除 `plugins/<Repo>`、`releases/<Repo>`、对应文档与配置表；从 catalog 移除；在 `docs/excluded-repositories.md` 记录原因与日期；更新 README 与 AGENTS 当前快照。不要保留过期二进制。
- **修改发布包**：禁止手工改 ZIP；必须重新从上游下载并核对 digest。

## 8. 配置契约

每个插件使用 FufuLauncher / 注入器兼容的 INI：

```ini
[General]
Name = ...
Description = ...
Developer = ...
File = <DLL 文件名>
Version = <版本>
GameVersion = <游戏版本>

[SectionKey]
Name = <显示名>
Description = <说明>
Type = bool | int | float | string | text | key | enum
Value = <默认值>
Options = [{"Value":"1","Label":"..."}]   # enum 可选
OptionsSource = gamepad                     # 由启动器提供选项
```

注意：

- `[General] File` 必须与目录内 DLL 文件名一致；主插件 `FuFuPlugin` 必须为 `FufuLauncher.UnlockerIsland.dll`。
- 保留用户 `Value`；文档中说明新增配置节 / 升级迁移，不要让用户用默认配置覆盖个人设置。
- `Text` / `string` 类型的 `Value` 可能为空；表格显示“（空）”。
- `enum` 的 `Options` 是 JSON；`OptionsSource = gamepad` 由启动器动态填充。
- 主插件 `Description` 的 `M月D号/日构建版本` 形式与 `File` 是 FufuLauncher 配置基准解析依赖，不能随意改。
- 不要修改 `ResinChoices` / 树脂配置键名与位序（本仓库只读快照；如任务要求改上游，先读 FufuLauncher 维护指南）。
- 插件的 DLL 版本资源、`config.ini` 版本与 Release tag 应一致；不一致时在文档中记录差异，不要擅自改版本。

## 9. 构建验证

本仓库**不包含**构建产物；如需验证源码可构建，输出到临时目录，不要提交。默认工具集：

| 插件 | 默认工具集 | 构建入口 | 备注 |
| --- | --- | --- | --- |
| Auto-Pickup-Plugin | v145 | `.\build.ps1` | 需要 VS 2026 C++ 构建工具；输出 `bin\x64\Release\Autopickup.dll` + `dist` |
| Commission-Quick-Claim | v143 | `msbuild CommissionQuickClaim.sln /m /p:Configuration=Release /p:Platform=x64` | 可加 `/p:PlatformToolset=v145`；输出 `bin/x64/Release` |
| Gamepad-Custom-Plugin | v145 | `.\build.ps1` / `publish.ps1` | PowerShell 7、UPX 5.2.0；见 `BUILDING.md` |
| Main-UI-Custom-Plugin | v145 | `.\build.ps1` / `package.ps1` | 输出 `bin/x64/Release/MainUICustomizer.dll` |
| Skill-CD-Display-Plugin | v145 | `.\build.ps1` / `publish.ps1` | 输出 `bin/x64/Release/DisplayCD.dll` |
| FufuLauncher.UnlockerIsland | 主插件 v145；Launcher v143 | `MSBuild FufuLauncher.UnlockerIsland.sln /p:Configuration=Release /p:Platform=x64 /p:PlatformToolset=v143 /m` | 统一覆盖为 v143 在 VS 2022 可用 |
| Genshin-Valhalla MainPlugin | v145 | `MSBuild native/MainPlugin/MainPlugin.vcxproj /p:Configuration=Release /p:Platform=x64 /p:PlatformToolset=v143 /m` | 需要 MASM；本机已验证 v143 构建通过 |

本机当前只有 VS 2022 Build Tools 的 `v143`（MSBuild 17.14）。若上游工程用 v145 且无法切换，不要声称构建成功；在 PR / 提交说明中写明未构建原因。

已验证记录（2026-12-31）：`embedded/Genshin-Valhalla/native/MainPlugin` 在 v143 / Release|x64 下成功生成 `MainPlugin.dll`（仅构建验证，产物未提交）。其它独立插件未在本机重新编译。

## 10. 已知差异与风险

- **Auto-Pickup 无根 LICENSE**：上游只提供 `NOTICE.md`（基于花生插件、MinHook BSD）。不要把它标成 AGPL/MIT；需要再利用时联系原作者。
- **Valhalla 双许可**：仓库根 `LICENSE` 为 MIT，但 `native/LICENSE` 为 AGPL-3.0，源码文件头也是 AGPL-3.0；本仓库只收录原生主插件，按 AGPL-3.0 标注。
- **UnlockerIsland 无独立 config.ini**：配套配置来自 FufuLauncher fork；配置含 `@LauncherVersion@` 占位符。更新主插件时同时核对 FufuLauncher fork 配置是否变化。
- **Commission 无 GameVersion 字段**：不要臆造；以运行时 build / 函数签名校验为准。
- **发布 ZIP 布局不同**：Commission ZIP 含 `CommissionQuickClaim/` 子目录；其它四个插件 ZIP 根目录直接是 DLL + `config.ini`。安装文档不要写错。
- **UnlockerIsland 无 GitHub Release**：不要把旧 `FuFuPlugin.zip` 或自编译 DLL 冒充上游资产。
- **Valhalla MainPlugin 是派生物而非独立仓库**：它与 UnlockerIsland 同名模块有实现差异；不要用其中一个覆盖另一个。
- **Fork 不等于原创**：Istaroth、FufuLauncher 等是 fork；不要把它们描述为 ChiyukiKazama 原创项目。
- **游戏版本兼容性**：当前插件多标注 7.3 / 7.3.0；游戏更新后插件可能失效或封号风险增加，文档不得承诺兼容新版本。
- **私有仓库内容**：即便仓库私有，仍可能被克隆 / 泄漏；不要放入任何敏感信息。

## 11. catalog.json 字段约定

顶层：`schema_version`、`generated_at`、`owner`、`scope`、`enumeration`、`plugins`、`reference_configs`、`releases`、`excluded_repositories`、`notes`。

每个 plugin：

```json
{
  "id": "auto-pickup",
  "display_name": "自动拾取",
  "kind": "standalone | embedded",
  "source_repo": "https://github.com/ChiyukiKazama/<repo>",
  "source_path": "native/MainPlugin",
  "local_path": "plugins/<Repo>",
  "default_branch": "master",
  "commit": "<40 hex>",
  "commit_date": "<ISO 8601>",
  "version": "<版本>",
  "game_version": "7.3",
  "dll": "<文件名>",
  "license": "AGPL-3.0",
  "license_note": "...",
  "config": "<相对路径>",
  "docs": "docs/plugins/<slug>.md",
  "latest_release": {
    "tag": "v...", "name": "...", "published_at": "...", "asset_name": "...",
    "download_url": "...", "digest": "sha256:...",
    "path": "releases/...", "size": 0, "sha256": "..."
  }
}
```

`latest_release` 无发布时为 `null`；`embedded` 条目可增加 `source_attribution`。`releases` 是各 `latest_release` 的汇总，必须与文件实际哈希一致。

## 12. 安全与合规

- 认证：优先 `gh auth` / `GH_TOKEN` 环境变量；不得把 Token 写进文件或提交历史。
- 不运行来路不明的插件或游戏 EXE；本仓库仅包含源码与发布 ZIP，不包含游戏客户端。
- 构建 / 测试插件会向游戏进程注入代码，必须在隔离环境、退出游戏或虚拟机中进行，并遵守游戏条款。
- 发布包为第三方二进制；不在文档中承诺“安全”“无恶意”“不被检测”。
- 遵守 AGPL-3.0 的分发义务；`Auto-Pickup` 无许可证，不从中复制代码。
- 仓库保持私有；未经所有者确认不要公开、fork 为公开仓库或粘贴到 Issue。

## 13. 故障排查

| 现象 | 处理 |
| --- | --- |
| GitHub API 403 / rate limit | 用已认证请求（`gh api` / Token）；不要循环匿名请求 |
| 下载 ZIP 超时 / 0 字节 | 删除残留文件后重试；优先用 Release asset 的 API 下载 URL；检查是否有残留进程占用文件 |
| `Get-FileHash` 与 digest 不一致 | 不要提交该文件；重新下载并核对 `size`、`digest` |
| `check_repo.py` 报 broken link | 检查相对路径与目标文件是否存在；新增文档后同步 README / catalog |
| 配置表过期 | 运行 `python tools/gen_config_tables.py`，不要手改生成表 |
| `robocopy` 退出码 1–7 | 属成功复制；`>7` 才是错误 |
| MSBuild v145 找不到 | 使用 VS 2022 的 v143 覆盖（`/p:PlatformToolset=v143`）；若源工程需要 v145，记录未构建 |
| Git 凭据弹窗 | 设置 `GIT_TERMINAL_PROMPT=0` / `GCM_INTERACTIVE=never`；不要强制交互或泄露 Token |
| `git push` 认证失败 | 检查 GCM 凭据 / Token 权限（需要 `repo` scope 才能访问私有仓库）；不要把 Token 写入 remote URL |

## 14. 快速核对命令

```powershell
# 1) 自检
python tools\check_repo.py

# 2) 配置表重新生成并确认无变化
python tools\gen_config_tables.py
git status --short

# 3) 发布包哈希逐条核对
Get-Content releases\SHA256SUMS.txt | ForEach-Object {
  $hash, $path = $_ -split '  ', 2
  $actual = (Get-FileHash -LiteralPath $path -Algorithm SHA256).Hash.ToLower()
  '{0}  {1}' -f ($(if ($actual -eq $hash) { 'OK' } else { 'MISMATCH' })), $path
}

# 4) 检查禁止内容
Get-ChildItem -Recurse -File -Force | Where-Object { $_.Name -match '\.(obj|tlog|recipe|lastbuildstate|pdb|log)$' -or $_.FullName -match '\\(x64|bin|obj|dist|\.vs)\\' } | Select-Object FullName
Get-ChildItem -Recurse -File -Force | Select-String -Pattern 'gh[pousr]_[A-Za-z0-9]{20,}|github_pat_[A-Za-z0-9_]{20,}' -List | Select-Object Path

# 5) 确认私有仓库（需要认证）
gh repo view tangyuan9325/ChiyukiKazama-Plugins --json name,isPrivate,url
```

## 15. 上游仓库清单（枚举于 2026-12-31，共 17 个）

| 仓库 | Fork | 分类 | 处理 |
| --- | --- | --- | --- |
| Auto-Pickup-Plugin | 否 | 独立插件 | 已收录 |
| Commission-Quick-Claim | 否 | 独立插件 | 已收录 |
| FufuLauncher.UnlockerIsland | 否 | 独立插件（主插件） | 已收录 |
| Gamepad-Custom-Plugin | 否 | 独立插件 | 已收录 |
| Main-UI-Custom-Plugin | 否 | 独立插件 | 已收录 |
| Skill-CD-Display-Plugin | 否 | 独立插件 | 已收录 |
| Genshin-Valhalla | 否 | 启动器（内嵌 MainPlugin） | 启动器不收录；主插件抽取到 `embedded/` |
| FufuLauncher | 是 | 启动器 fork | 不收录；`FuFuPlugin/config.ini` 作参考配置 |
| Better-PetitPlanet | 否 | 其他游戏启动器 | 不收录 |
| Istaroth | 是 | 剧情对话工具 | 不收录 |
| Osmium | 是 | 远程项目 fork | 不收录 |
| QQ-agent | 是 | 机器人 fork | 不收录 |
| Bilibili-Evolved | 是 | 用户脚本 fork | 不收录 |
| codex-auth-helper | 是 | 助手 fork | 不收录 |
| Text-Sentiment-Tagger-Based-on-Qwen-Chat-Model | 否 | Demo | 不收录 |
| Realistic-Street-Corner-Scene-Made-by-Astra | 否 | 场景 Demo | 不收录 |
| Low-Poly-Shrine-Miniature-Made-by-Astra | 否 | 模型 Demo | 不收录 |

## 16. 记录与证据

- 上游枚举结果、原始 Release JSON、下载的 ZIP 与构建日志保留在外层工作目录的 `investigation/tmp/`（不提交到本仓库）。
- 每次更新在 commit message 中写明快照日期；必要时在 `README.md` 的“收录日期”同步更新。
- 发现上游仓库改名 / 删除 / 转私有：在 `docs/excluded-repositories.md` 记录日期与处理；不可访问的仓库不要凭空补内容。
