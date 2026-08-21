# West Resources

## Knowledge

- [Zephyr Docs · West Basics](https://docs.zephyrproject.org/latest/develop/west/basics.html)
  topdir、`.west`、manifest 仓库、projects、`west init` / `west update` 的权威入门。第 1 课地基。
- [Zephyr Docs · West Manifests](https://docs.zephyrproject.org/latest/develop/west/manifest.html)
  `west.yml` 完整语法：`remotes` / `projects` / `defaults` / `self` / `version` / `import` / groups。写清单与查字段时用。
- [Zephyr Docs · Workspaces（含拓扑 T1/T2/T3）](https://docs.zephyrproject.org/latest/develop/west/workspaces.html)
  官方支持的工作区拓扑；example-application 属于 T2（应用是 manifest 仓库）。决定“谁当清单主人”时读。
- [example-application · west.yml](https://github.com/zephyrproject-rtos/example-application/blob/main/west.yml)
  产品工程范本：`import` + `name-allowlist` 只拉必要模块。本课程对照样本。
- [Interrupt · Practical Zephyr — West workspaces](https://interrupt.memfault.com/blog/practical_zephyr_west)
  高质量第三方实操长文：从空清单到导入 Zephyr。官方文档偏干时用来补直觉。
- [Zephyr Docs · Building with West](https://docs.zephyrproject.org/latest/develop/west/build-flash-debug.html#building-west-build)
  `west build` 权威说明：`-b` / `-d` / `-p`、CMake 参数、增量与干净构建。日常编译课主源。
- [Zephyr Docs · Flashing & Debugging with West](https://docs.zephyrproject.org/latest/develop/west/build-flash-debug.html#flashing-west-flash)
  `west flash` / `west debug` / `west attach` 与 runner 概念。烧录与调试课主源。
- [Zephyr Docs · Built-in commands](https://docs.zephyrproject.org/latest/develop/west/built-in.html)
  `west init` / `update` / `list` / `config` 等内置命令详解。查工作区管理命令时用。
- [Zephyr Docs · Additional Zephyr extension commands](https://docs.zephyrproject.org/latest/develop/west/zephyr-cmds.html)
  `west boards` 等 Zephyr 扩展命令；与 build/flash 页互补。
- [Zephyr Docs · Configuration（west config）](https://docs.zephyrproject.org/latest/develop/west/config.html)
  `west config` 与 `build.board` 等选项。固化默认板型/构建目录时读。

## Gaps

- 官方文档对“何时复用本机已有 Zephyr、何时再建 T2 工作区”讲得分散；课程里用你的 `zdyz_f407` 场景补决策树。
- Built-in Commands 页偏 API；日常子命令速查仍宜在课程 reference 里压缩一份（build/flash/boards/config）。

## Wisdom (Communities)

- [Zephyr Discord](https://zephyrproject.org/community/)
  官方 Discord。用于：west 报错、清单拓扑取舍。
- [Zephyr GitHub Discussions](https://github.com/zephyrproject-rtos/zephyr/discussions)
  异步问答，可检索。适合不赶时间的深挖。
