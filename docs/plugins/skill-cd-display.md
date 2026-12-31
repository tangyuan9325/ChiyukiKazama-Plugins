# DisplayCD（显示全队技能 CD）

上游仓库：<https://github.com/ChiyukiKazama/Skill-CD-Display-Plugin> · 收录提交：`9528a5e81fff5843fdcd596eab442bd0830999be`（2026-12-27） · 最新发布：`v1.2.0`

## 概览

| 项目 | 值 |
| --- | --- |
| 插件显示名 | 显示全队技能CD |
| 插件文件 | `DisplayCD.dll` |
| 版本 | 1.2.0 |
| 游戏版本 | 7.3（仅支持已验证的国服、国际服 7.3.0 构建） |
| 语言 / 工具集 | C++ / MSVC v145 |
| 许可证 | AGPL-3.0 |
| 收录源码 | [`plugins/Skill-CD-Display-Plugin`](../../plugins/Skill-CD-Display-Plugin) |
| 收录发布包 | [`releases/Skill-CD-Display-Plugin/DisplayCD-1.2.0.zip`](../../releases/Skill-CD-Display-Plugin/DisplayCD-1.2.0.zip) |
| 发布包 SHA-256 | `001c4d9a31a57ab6c14c452feacad05ab2d1532379135a57d35d284e0aae90a7` |

## 功能

- 在原生队伍 HUD 中显示前台、后台队员的元素战技冷却、元素爆发冷却和爆发充能进度。
- 按一位小数向上取整显示冷却数字；战技充能次数使用原生菱形提示；爆发充能用原生元素填充与暗色圆底。
- 可始终显示元素爆发剪影、控制前台角色显示、就绪提示与多种外观参数。
- 前台角色满能且 Q 冷却结束时，在当前队员原生爆发按钮上触发满能图标、光环与特效。
- 根据进程名、PE 时间戳和映像大小选择对应入口及字段布局；校验所有原生入口后才安装 Hook。
- PE 版本头或任一必需函数入口不匹配时停止初始化，并写入 DLL 同目录的 `DisplayCD.log`。
- 无需安装主插件，可独立使用。

## 安装与更新

将 `DisplayCD.dll` 与 `config.ini` 解压到同一插件子目录（例如 `Plugins/DisplayCD/`），或把发布 ZIP 导入注入器。更新前备份原配置；保留旧配置时核对 `[General]` 的版本信息，并从新版配置复制缺少的配置节。直接保存或替换 `config.ini` 后，工作线程会收到文件变更通知并重新读取。

## 配置项（13 项）

完整配置表见 [`docs/plugins/skill-cd-display-config.md`](skill-cd-display-config.md)。

## 构建与打包

需要 Windows x64、Visual Studio 2026 C++ v145、Windows SDK 与 PowerShell 7；MinHook 源码随项目提供：

```powershell
.\build.ps1
.\publish.ps1
```

也可直接打开 `DisplayCD.sln` 构建 `Release/x64`。DLL 位于 `bin/x64/Release/`，中间文件位于 `obj/`；重建只自动更新未经修改的默认配置。打包始终使用仓库根目录配置，并核对 DLL 版本；成品 `dist/DisplayCD-<版本号>.zip` 顶层只含 `DisplayCD.dll` 与 `config.ini`。

## 许可证与来源

AGPL-3.0，见 [`LICENSE`](../../plugins/Skill-CD-Display-Plugin/LICENSE)。`NOTICE.md` 说明 DisplayCD 抽取自 `FufuLauncher.UnlockerIsland` 的 `feature/displayCD` 分支，并保留 MinHook 的 BSD 许可与来源记录。
