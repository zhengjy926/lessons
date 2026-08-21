# Devicetree Resources

## Knowledge

- [Zephyr Docs · Scope and purpose](https://docs.zephyrproject.org/latest/build/dts/intro-scope-purpose.html)
  Devicetree 是什么、Zephyr 用它描述什么；构建流水线总览。第 1 课地基。
- [Zephyr Docs · Devicetree versus Kconfig](https://docs.zephyrproject.org/latest/build/dts/dt-vs-kconfig.html)
  官方对「硬件 / 启动配置」vs「软件裁剪」的权威分工。和 Kconfig 课程对照时必读。
- [Zephyr Docs · Input and output files](https://docs.zephyrproject.org/latest/build/dts/intro-input-output.html)
  `.dts` / `.dtsi` / `.overlay` / bindings（`.yaml`）输入，以及 `zephyr.dts`、`devicetree_generated.h` 输出。排错时查。
- [Zephyr Docs · Syntax and structure](https://docs.zephyrproject.org/latest/build/dts/intro-syntax-structure.html)
  节点、属性、`compatible`、`status`、label / alias / chosen。读板级 `.dts` 时的语法锚点。
- [Zephyr Docs · Devicetree HOWTOs](https://docs.zephyrproject.org/latest/build/dts/howtos.html)
  找 binding、设 overlay、看生成头文件等实操步骤。动手改板时用。
- [Zephyr Docs · Introduction to Devicetree Bindings](https://docs.zephyrproject.org/latest/build/dts/bindings-intro.html)
  `compatible` 如何匹配 YAML binding、binding 放哪。写新外设节点前必读。
- [Interrupt · Practical Zephyr — Devicetree basics](https://interrupt.memfault.com/blog/practical_zephyr_dt)
  高质量第三方长文：从空到写出 DTS 的直觉补全。官方偏干时用来建立手感。
- [Devicetree Specification](https://www.devicetree.org/specifications/)
  平台无关规范（语法与标准属性）。遇到规范级细节再翻，不必从头通读。

## Gaps

- 官方文档对「STM32F407 板级文件在仓库里怎么层层 `#include`」没有单独教程；第 3 课用板 dts 读法地图 + 本机/`zdyz_f407`/移植笔记对照补。

## Wisdom (Communities)

- [Zephyr Discord](https://zephyrproject.org/community/)
  官方 Discord。用于：DT 节点写了但设备没起来、`compatible` / binding 对不上。
- [Zephyr GitHub Discussions](https://github.com/zephyrproject-rtos/zephyr/discussions)
  异步问答，可检索。适合不赶时间的深挖。
