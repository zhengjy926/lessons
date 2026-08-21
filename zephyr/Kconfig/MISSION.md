# Mission: Kconfig 配置系统（Zephyr 工程视角）

## Why
我在做 Zephyr 开发（STM32F407 工程），但一直看不懂、也写不对工程里的配置：`prj.conf`、板级 `_defconfig`、`Kconfig` 文件、`CONFIG_XXX=y` 这些对我像魔法。之前 `zdyz_f407` 工程就因把 `prj.conf` 写成了 `pri.conf`、Kconfig 文件为空而编译不过。我要把 Kconfig 从"看不懂的魔法"变成"我能读、能写、能排错"的配置系统——最终能独立把 Zephyr 工程配置正确，并为自己写的模块 / 板级添加配置项。

## Success looks like
- 能解释 Zephyr 配置流水线：Kconfig 文件 + `prj.conf`/`_defconfig` → `.config` → `autoconf.h` → C 代码 `#ifdef`
- 能读懂任意一个 `CONFIG_XXX` 是怎么来的：在哪定义、默认值多少、依赖什么、被谁改了
- 能用 `prj.conf` / `defconfig` / 命令行 / `menuconfig` 正确设置配置项
- 能为自己写的模块或板级写 Kconfig 文件：类型、默认值、依赖、菜单组织
- 遇到"配置没生效 / 符号被隐藏"能自己定位根因

## Constraints
- 有 C 语言基础，但构建 / 配置系统陌生（Kconfig 零基础起步）
- 教学风格：**先原理后实操、概念讲解为主、配图示**；每课要短、可快速完成
- 中文讲解，技术术语保留英文
- 学的是 Zephyr 用的 Kconfig（与 Linux 内核同源的语言），但不追 Linux 内核本身
- 环境：Windows + Zephyr SDK，STM32F407 目标板

## Out of scope
- 不深入 Linux 内核源码里 Kconfig 的组织细节
- 不深入 Yocto / Buildroot 等其它使用 Kconfig 的构建系统
- 不追 Kconfig 宏语言（`$(...)`）等冷门特性（用到再查）
- Devicetree（DTS）是 Zephyr 配置的另一半，但本课程聚焦 Kconfig，仅作对照提及
