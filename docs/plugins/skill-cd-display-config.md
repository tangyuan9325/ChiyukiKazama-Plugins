<!-- 本表由 config.ini 生成：plugins/Skill-CD-Display-Plugin/config.ini -->

| 配置节 | 显示名 | 类型 | 默认值 | 说明 |
| --- | --- | --- | --- | --- |
| ShowElementalSkillCD | 显示元素战技CD | bool | 1 | — |
| ShowElementalBurstCD | 显示元素爆发CD | bool | 1 | — |
| ShowChargeIndicators | 显示战技充能次数 | bool | 1 | — |
| ShowElementalBurstEnergy | 显示元素爆发充能 | bool | 1 | — |
| AlwaysShowElementalBurstIcon | 始终显示元素爆发剪影 | bool | 0 | 充能或冷却时也显示技能剪影，冷却期间剪影变淡 |
| ShowOnFieldCharacter | 显示前台角色 | bool | 1 | 开启时前台角色沿用全队设置，关闭后隐藏前台角色的冷却、充能次数、充能进度、剪影和就绪提示 |
| BurstBackdropAlpha | 爆发充能底色不透明度 | float | 0.10 | 0～1，0 隐藏充能圆盘的黑色底图 |
| BurstFullRingCoolingAlpha | 爆发充能达标时冷却环不透明度 | float | 0.50 | 0～1，能量已够但仍在冷却时，设置元素色外环的不透明度 |
| BurstIconCoolingAlpha | 爆发冷却时剪影不透明度 | float | 0.25 | 0～1，乘以原生图标不透明度 |
| CooldownTextAlpha | 冷却数字不透明度 | float | 1 | 0～1，0 隐藏数字，1 完全不透明 |
| CooldownTextScale | 冷却数字缩放 | float | 1 | 0.25～2.5，1 为原始大小，仅缩放 E 和 Q 的冷却数字 |
| CooldownRingLift | 冷却亮弧提亮幅度 | float | 0.25 | 0～1，0 沿用原色，1 提亮至纯白 |
| CooldownTrackAlpha | 冷却暗弧不透明度 | float | 0.79 | 0～1，影响已过冷却弧段和充能未满时的底环 |
