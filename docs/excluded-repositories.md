# 未收录为独立插件的仓库

以下为 ChiyukiKazama 账号在 2026-12-31 的全部公开仓库中，未被作为“独立插件仓库”收录的仓库。判断依据：仓库是否为《原神》插件 DLL / 插件工程，而非启动器、工具、脚本或其它项目。

| 仓库 | Fork | 性质 | 处理 |
| --- | --- | --- | --- |
| [Genshin-Valhalla](https://github.com/ChiyukiKazama/Genshin-Valhalla) | 否 | Windows x64 原神启动器，预装主插件 | 启动器本身不收录；其内嵌主插件抽取到 `embedded/Genshin-Valhalla` |
| [FufuLauncher](https://github.com/ChiyukiKazama/FufuLauncher) | 是 | FufuLauncher 启动器 fork | 不收录启动器；其 `FuFuPlugin/config.ini` 作为主插件参考配置收在 `configs/FufuLauncher-FuFuPlugin/` |
| [Better-PetitPlanet](https://github.com/ChiyukiKazama/Better-PetitPlanet) | 否 | 《星布谷地》轻量启动器（C#） | 不收录，非原神插件 |
| [Istaroth](https://github.com/ChiyukiKazama/Istaroth) | 是 | 原神剧情对话工具（fork 自 Purfeather/Istaroth；ChiyukiKazama 贡献国际服适配） | 不收录，非插件 Dll 项目 |
| [Osmium](https://github.com/ChiyukiKazama/Osmium) | 是 | OsmiumRemote 远程项目 fork | 不收录，非插件 |
| [QQ-agent](https://github.com/ChiyukiKazama/QQ-agent) | 是 | QQ 机器人 / JS 项目 fork | 不收录 |
| [Bilibili-Evolved](https://github.com/ChiyukiKazama/Bilibili-Evolved) | 是 | 哔哩哔哩增强脚本 fork | 不收录 |
| [codex-auth-helper](https://github.com/ChiyukiKazama/codex-auth-helper) | 是 | Codex 登录助手 fork | 不收录 |
| [Text-Sentiment-Tagger-Based-on-Qwen-Chat-Model](https://github.com/ChiyukiKazama/Text-Sentiment-Tagger-Based-on-Qwen-Chat-Model) | 否 | 文本情感标注 demo（Python） | 不收录 |
| [Realistic-Street-Corner-Scene-Made-by-Astra](https://github.com/ChiyukiKazama/Realistic-Street-Corner-Scene-Made-by-Astra) | 否 | 场景 / 演示项目（JavaScript） | 不收录 |
| [Low-Poly-Shrine-Miniature-Made-by-Astra](https://github.com/ChiyukiKazama/Low-Poly-Shrine-Miniature-Made-by-Astra) | 否 | 低多边形神社模型项目（JavaScript） | 不收录 |

## 说明

- 收录范围随上游变化；重新调研时先重新枚举 `https://api.github.com/users/ChiyukiKazama/repos`，再按同样规则判断。
- `Genshin-Valhalla` 内的 `native/Launcher.dll` 是注入器而非插件，未单独抽取；`native/MainPlugin` 才是插件。
- 如果上游仓库改为插件项目，或其 fork 中出现独立插件，需要按 `AGENTS.md` 的收录流程更新本表与 `catalog.json`。
