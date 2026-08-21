# 0010 — 第 9 课（扩展）已授：真实 STM32 工程化；CMSIS 寄存器地址与启动序列全部反汇编实证

第 9 课《真实 STM32 工程化》交付并验证：CubeMX 结构（Core/Drivers/startup/linker）、精简版 CMSIS 设备头（GPIO/RCC/FLASH 结构体 + 基址宏，布局与 F4 手册一致）、完整启动序列（FPU 使能→栈→.data→.bss→SystemInit→main，弱符号处理器）、bin+hex 双输出、芯片参数集中。以 STM32F407（Cortex-M4F）为例。

**Evidence（全部反汇编实证）**：
- main 的 movw/movt 拼出 RCC->AHB1ENR=0x40023830（偏移 0x30 正确）、GPIOA=0x40020000、ODR=0x40020014、delay(100000)=0x186A0。
- ELF EXEC/ARM、向量表 @0x08000000（0x188 字节=16+82 入口）、bin 首 8 字节=栈顶 0x2001C000 + Reset 0x08000199、hex 首行扩展地址记录 0x0800。
- **当场踩到新坑**：列表变量进生成器表达式 `$<$<COMPILE_LANGUAGE:C>:${CHIP_FLAGS}>` 被压成一个参数（`-mcpu=` 吞整串）→ 修法：编译选项内联成单字符串，链接选项用列表。已写入课程与术语表。

**Implications**：
- 精简版 CMSIS 头可被真实 STM32 工程替换（结构相同、全版更大），为后续 HAL/FreeRTOS 接入铺路。
- 用户已具备"读懂/复现 CubeMX 级工程 + 用反汇编自证地址正确"的能力，排错可直抵寄存器级。
- 下一可选扩展：HAL 库接入 / FreeRTOS / OpenOCD 烧录调试目标。
