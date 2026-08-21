# 学习记录：pinctrl 两段式架构与查引脚三步法

用户在第 4 课掌握了 pinctrl 的核心工作流。

- **阶段**：已完成 DT vs Kconfig（第 1 课）、节点/路径/compatible/status（第 2 课）、板 dts 读法（第 3 课），现在可以独立查找和更换引脚配置。
- **核心技能**：
  - 理解「SoC dtsi 基座 + pinctrl dtsi 菜单」两段式架构
  - 掌握查引脚三步法：确认外设标签 → 搜 pinctrl dtsi → 核对原理图
  - 能读 STM32_PINMUX 三参数（端口、引脚号、AF 编号）
  - 能区分 gpios（GPIO 模式）和 pinctrl-0（复用模式），一只脚二选一
  - 理解 pinctrl-names 多状态：default / sleep / 自定义
- **已知局限**：
  - pinctrl dtsi 中的 AF 编号靠查文件或手册，暂无捷径
  - 暂不涉及动态 pinctrl（运行时改状态）、不涉及自己写驱动 C 代码里的 pinctrl API
  - `/omit-if-no-ref/` 的含义已讲但未实操验证
- **下一课方向**：.overlay 文件——不修改板 dts 的「非侵入式」覆盖方式，日常开发最常用
