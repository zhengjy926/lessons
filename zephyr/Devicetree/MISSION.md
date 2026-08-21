# Mission: Devicetree（Zephyr 工程视角）

## Why
我在做 Zephyr 产品工程（STM32F407 / `zdyz_f407`），但板级 `.dts` 和 `*.overlay` 对我像天书——改引脚、开外设像碰运气。我要把 Devicetree 从“看不懂的硬件魔法”变成“能读懂 F407 板描述、能写 `.dts` 新增外设”的工具，好让板级硬件描述跟应用、驱动对得上。

## Success looks like
- 能读懂一块 F407 相关板级 `.dts`（含 `#include` 进来的 SoC `.dtsi`）在描述什么硬件
- 能区分 Devicetree 与 Kconfig 各自管什么，知道改硬件该动 DT、裁软件该动 Kconfig
- 能写 `.dts` / `.overlay` 新增或启用常见外设节点（GPIO / UART / I2C / SPI 等），并知道要用 `status`、`compatible`、引脚相关属性
- 遇到“外设没起来 / 引脚不对”时，能先查合并后的 `zephyr.dts` 与节点是否 `okay`，再查 Kconfig

## Constraints
- DTS 完全零基础；有 C 基础；Kconfig / West 课程在进行或已入门
- 教学风格：**先原理后实操、概念讲解为主、配图示**；每课短、可快速完成
- 中文讲解，技术术语保留英文
- 环境：Windows；本机 Zephyr 工作区 `D:\Zephyr\zephyrproject`；应用工程 `E:\zephyr_projects\zdyz_f407`

## Out of scope
- 不追 Linux 内核完整 DT 生态 / dt-schema 工具链（Zephyr 用自己的 YAML bindings）
- 不深入自己写驱动 C 代码的全部细节（bindings ↔ 驱动闭环会讲概念，实现另开课）
- 不把本课程变成完整产品工程搭建——West、Kconfig 由其它工作区覆盖
