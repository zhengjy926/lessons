# Kconfig Resources

## Knowledge

- [Zephyr Docs · Configuration System (Kconfig)](https://docs.zephyrproject.org/latest/build/kconfig/index.html)
  权威总览。讲清"配置选项（符号）定义在 Kconfig 文件、输出到 autoconf.h、可分组进菜单"。所有课程的地基，优先读这一页。
- [Zephyr Docs · Setting Kconfig configuration values](https://docs.zephyrproject.org/latest/build/kconfig/setting.html)
  本使命最核心的一页：可见 / 不可见符号、`prj.conf` / `_defconfig` / `Kconfig.defconfig` 的合并顺序与优先级、`.config` 与 `autoconf.h`。第 5 课的主料。
- [Zephyr Docs · Kconfig - Tips and Best Practices](https://docs.zephyrproject.org/latest/build/kconfig/tips.html)
  最佳实践：什么该放进 Kconfig、`select` 的坑、`depends on` vs `select`、`menuconfig` 符号、风格简写、常见误解。
- [Linux Kernel Docs · kconfig-language](https://www.kernel.org/doc/html/latest/kbuild/kconfig-language.html)
  Kconfig 语言本身的权威规范：`config`/`menu`/`choice`/`if`/`source`、各属性、表达式语法。Zephyr 官方文档也指向它。需要查语法细节时用它。
- [Zephyr Docs · Interactive Kconfig interfaces (menuconfig / guiconfig)](https://docs.zephyrproject.org/latest/build/kconfig/menuconfig.html)
  交互式配置界面操作：`west build -t menuconfig` / `guiconfig`，跳转查找符号、排查"为什么隐藏"。
- [Zephyr Docs · Tracing Kconfig symbol values](https://docs.zephyrproject.org/latest/build/kconfig/tracing.html)
  追踪符号值的来源：谁设了默认、谁的 `select` 把它拉起来。
- [Kconfiglib (kconfiglib.py 顶部 docstring)](https://github.com/zephyrproject-rtos/Kconfiglib/blob/main/kconfiglib.py)
  Zephyr 实际用的 Kconfig 实现。docstring 讲了符号值如何计算的细节（进阶，碰到疑难再读）。
- [Zephyr Docs · Kconfig search page](https://docs.zephyrproject.org/latest/kconfig.html)
  全量 `CONFIG_XXX` 检索页。写 `prj.conf` 时查"这个选项到底叫什么"很方便。

## Gaps

- 官方文档权威但对 Kconfig 新手偏干。尚未找到高质量、面向"Zephyr 初学者"的第三方概念讲解图文。课程里用自己的图（配置流水线、符号可见性）补足，后续如找到好资源再补充。

## Wisdom (Communities)

- [Zephyr Discord](https://zephyrproject.org/community/)
  官方 Discord，有 Kconfig / help 频道，Zephyr 开发者常驻。用于：具体配置问题排错。
- [Zephyr GitHub Discussions](https://github.com/zephyrproject-rtos/zephyr/discussions)
  异步问答，问题可被检索，适合不赶时间的深挖。
- 中文社区：面包板社区 Zephyr 版块等（质量参差，谨慎采信，优先以上官方渠道）。
