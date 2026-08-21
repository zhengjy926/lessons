# Mission: West（Zephyr 工作区与日常命令）

## Why
我在做 Zephyr 产品工程（STM32F407 / `zdyz_f407`，目标形态接近官方 example-application）：应用、自定义板、树外驱动要和 Zephyr 主树、HAL 等依赖锁在一起。空着的 `west.yml`、该不该再拉一份 Zephyr、怎么 `import` 只拉需要的模块——这些曾经卡住过我。日常开发里还要熟练用 `west build`、`west flash` 等命令完成编译烧录闭环。我要把 west 从“神秘工具”变成“能写清单、能解释 `west update`、也能独立完成构建与烧录”的日常工作流。

## Success looks like
- 能解释 west 工作区：`topdir` / `.west` / manifest 仓库 / projects 各自角色
- 能读懂并手写一份 T2 风格 `west.yml`：`remotes`、`projects`、`self`、`revision`、`import`（含 `name-allowlist`）
- 能正确执行 `west init` / `west update` / `west list`，并判断何时该复用已有工作区、何时该新建
- 能对照官方 example-application 的 `west.yml`，说明每一段在控制什么
- 能独立完成日常闭环：`west build`（含 `-b` / `-d` / `-p` 等常用选项）→ `west flash` → 必要时 `west debug` / `west attach`
- 能按需使用辅助命令：`west boards`、`west config`、`west zephyr-export`，并解释它们各自解决什么问题

## Constraints
- 有 C 基础；已搭过 Zephyr 环境（本机 `D:\Zephyr\zephyrproject`）；Kconfig 课程在进行中
- 教学风格：**先原理后实操、概念讲解为主、配图示**；每课要短、可快速完成
- 中文讲解，技术术语保留英文
- 环境：Windows + West + Zephyr SDK；目标板 STM32F407

## Out of scope
- 不深入 west 内部 Python API / 自己写 west extension（用到再查）
- 不追 NCS / 其它厂商 SDK 的完整发行清单（只在对照时提及）
- 不把本课程变成“完整产品工程搭建”——板级、DTS、Kconfig 由其它工作区覆盖
- 不深入各厂商 runner / OpenOCD / J-Link 底层细节（只讲 west 如何调用与常见选项）
