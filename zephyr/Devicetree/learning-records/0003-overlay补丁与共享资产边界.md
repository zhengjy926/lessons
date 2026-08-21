# 学习记录：overlay 应用补丁与「板文件是共享资产」的思维

用户在第 5 课掌握了 overlay 的完整工作流，并在自己真实工程（zdyz_f407）上落地。

- **阶段**：已能读懂板 dts（第 3 课）和查引脚（第 4 课），现在可以写应用级 overlay 启用 SoC 已有外设，使命中的「USART2 上位机」进入可落地状态。
- **核心技能**：
  - 理解「板 dts = 共享资产，overlay = 应用专属补丁」的边界，知道何时改板文件、何时写 overlay
  - 掌握合并顺序：SoC dtsi → 板 dts → overlay，overlay 优先级最高
  - 掌握自动发现规则：`boards/<board>.overlay` > `socs/<soc>.overlay` > `app.overlay` > `-DDTC_OVERLAY_FILE`
  - 会用 `&label { ... }` 覆盖已有节点，只写要改的属性
  - 通过故意写错标签（undefined label）建立对构建报错的第一反应
- **已知局限**：
  - 新增 SoC 里没有的节点（外接芯片）涉及 binding 匹配，尚未学习
  - `socs/` overlay 与多板、板版本 rev overlay 规则未深究（单板项目用不到）
  - EXTRA_DTC_OVERLAY_FILE 的叠加优先级只在参考文档中提及，未实操
- **用户工程事实记录**：`E:\zephyr_projects\zdyz_f407` 的板 dts 中 USART1 已用 PB6/PB7（非默认 PA9/PA10）、LED 为 PF9/PF10 ACTIVE_LOW、model 名遗留为 black_f407zg_pro；应用在 `app\` 子目录（跑马灯 blinky），overlay 应放 `app\boards\zdyz_f407.overlay`。
- **下一课方向**：bindings——`compatible` 如何匹配 YAML binding，为「新增 SoC 里没有的外设节点」补齐最后一块拼图。
