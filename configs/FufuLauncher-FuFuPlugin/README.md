# 参考配置：FufuLauncher / FuFuPlugin

本目录保存从 `ChiyukiKazama/FufuLauncher`（FufuLauncher 的 fork）当前 `master` 提取的 `FufuLauncher/Plugins/FuFuPlugin/config.ini`。

- 来源：<https://github.com/ChiyukiKazama/FufuLauncher/blob/master/FufuLauncher/Plugins/FuFuPlugin/config.ini>
- 来源提交：`1f9e009bb0bd1e3134a608728b40019f5f5742fa`（2026-12-21）
- 文件 blob SHA：`96efc0484f759b4fca94eec062921d806eea116e`
- 用途：`FufuLauncher.UnlockerIsland` 主插件的配套配置；上游 UnlockerIsland 仓库本身不含 `config.ini`。

配置中的 `@LauncherVersion@` 会在 FufuLauncher 构建时替换为启动器版本。`[General]` 的 `File` 必须为 `FufuLauncher.UnlockerIsland.dll`；`Description` 需保留 `M月D号/日构建版本` 形式，供启动器解析构建日期。

此文件只作参考，不会自动同步；更新主插件或 FufuLauncher fork 后请重新核对。
