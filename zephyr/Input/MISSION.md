# Mission: Input 子系统（Zephyr 工程视角）

## Why
我的板子上有 GPIO 按键，也有触摸按键。我要深入理解 Zephyr 里输入事件如何从硬件走到应用，而不是在应用里自己轮询 GPIO。先打通 GPIO 按键这条路径，再把同一套事件模型迁移到触摸等其它输入源。

## Success looks like
- 能画出并解释完整事件流：GPIO 电平变化 → `gpio-keys` 驱动（含消抖）→ `input_report_key` → `input_event` → 应用回调
- 能在板级 Devicetree（或 overlay）里用 `gpio-keys` + `zephyr,code` 描述按键
- 能在应用里用 `INPUT_CALLBACK_DEFINE` 收到事件，并用日志打印 `type` / `code` / `value`
- 能说出 `CONFIG_INPUT` 与 DT 各自管什么；知道同步模式 vs 线程队列模式的差别
- 能解释 `input_event.sync`（本批是否报齐）与 `INPUT_MODE_SYNCHRONOUS`（回调执行上下文）不是同一概念
- 能用 DT 伪设备（`zephyr,input-longpress` / `input-double-tap`）把原始键码映射为短按/长按/双击语义码
- 能用 `INPUT_CALLBACK_DEFINE` 的设备指针只订阅伪设备（或某一组 keys），避免 `NULL` 订阅下「原始码 + 映射码」双触发；能在回调里联动 LED / 蜂鸣器
- 能说明触摸按键与 GPIO 按键如何汇入同一套 Input 事件模型（`input_report_key` + 按 `dev`/`code` 过滤）

## Constraints
- 输入子系统零基础；已有 C、Devicetree（能读/写节点）、Kconfig / West 基础；目标板 STM32F407（自定义板 `f407`）
- 教学风格：**原理与实操同步**；单课可更长，但每课仍要有一个可验证的战利品
- 中文讲解，技术术语保留英文
- 环境：Windows；Zephyr 工作区 `D:\Zephyr\zephyrproject`；板级 `D:\Zephyr\my_app\boards\my\f407`；应用 `D:\Zephyr\my_app\app`

## Out of scope
- 本阶段不深入：USB HID、LVGL 输入桥接、矩阵键盘全套、自己写完整 input 驱动 C 实现细节
- 触摸前端芯片选型与寄存器级驱动细节延后；模型上已纳入「汇入同一总线」
- 不把本课程变成完整产品 UI——以「事件正确到达 + 可验证联动」为准
