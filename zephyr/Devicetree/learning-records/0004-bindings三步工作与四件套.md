# 学习记录：bindings 三步工作与新增外设四件套

用户在第 6 课补齐了「新增外设节点」的最后一块拼图：binding 概念闭环。

- **阶段**：读写节点语法（第 2、3 课）、引脚（第 4 课）、overlay（第 5 课）、binding（本课）全部就位；「能写 .dts/.overlay 新增或启用常见外设节点」的使命成功标准已具备全部知识前提。
- **核心技能**：
  - 理解 binding 三步工作：匹配（compatible 一致）→ 校验（required/type/min-max/enum）→ 生成宏（devicetree_generated.h）
  - 能读懂真实 binding：gpio-leds.yaml（child-binding 机制）、st,stm32-usart.yaml + base（include 机制）、ti,tmp112.yaml（sensor 典型）
  - 知道「usart 的 pinctrl-0/pinctrl-names 是 required」这一事实来源，能解释「少写一行不编译」
  - 掌握搜索路径（dts/bindings 子目录）与「no matching binding」报错的第一反应
  - 掌握新增外接芯片四件套：节点 + binding + 驱动 + Kconfig
- **已知局限**：
  - 未动手写自己的 binding（只读实例）；写 binding 的实战可在排错/实操课时补
  - 未深入 DT_* C 宏 API（使命明确：驱动实现另开课）
  - bus 参与匹配（i2c-device.yaml 的 on-bus 规则）只作概念提及
- **下一课方向**：排错实战收尾——外设没起来时按顺序查 zephyr.dts / status / Kconfig / devicetree_generated.h，对应使命第 4 条成功标准。
