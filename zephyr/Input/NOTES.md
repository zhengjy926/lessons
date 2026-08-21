# NOTES — Input 教学工作区

## 用户偏好（2026-08-06）
- 身份：Input 完全零基础；已学过 Devicetree / Kconfig / West；有 C 基础
- 动机：板子有 GPIO 按键 + 触摸按键；要理解事件从硬件到应用的完整路径
- 近期目标：DT 描述按键 → 应用回调打日志 → 联动输出 / 设备过滤
- 教学风格：**原理与实操同步**；课程可以长一点（相对其它工作区）
- 语言：中文讲解，技术术语保留英文
- 环境：Windows；`D:\Zephyr\zephyrproject`；板 `D:\Zephyr\my_app\boards\my\f407`；应用 `D:\Zephyr\my_app\app`

## 板级硬件清单（2026-08-06 用户确认；路径 2026-08-07 校正）
| 名称 | 引脚 | 有效电平 / 备注 |
|------|------|-----------------|
| led0 | PF9 | dts：`gpio-leds`，ACTIVE_LOW；alias `led0` |
| led1 | PF10 | 同上；alias `led1` |
| key0 (K0) | PE4 | 低有效；alias `sw0`；code KEY_0 |
| key1 (K1) | PE3 | 低有效；alias `sw1`；code KEY_1 |
| key2 (K2) | PE2 | 低有效；alias `sw2`；code KEY_2 |
| key3 (K_UP) | PA0 | 高有效；alias `sw3`；code KEY_3 |
| buzzer | PF8 | `gpio-buzzer` ACTIVE_HIGH；alias `buzzer0`；输出，不进 Input |
| 电容触摸 | PA5 | 第 5 课起讲「汇入总线」模型；芯片选型仍 Gaps |

综合示例策略：四键 + 双 LED + 蜂鸣器联动；触摸先占模型位。

## 授课提醒
- 对照官方相近板 `boards/others/black_f407zg_pro`（同为 F407ZG、LED 同在 PF9/PF10；按键脚不同）
- 用户已有 DT 心理模型——主动对照「gpio-leds vs gpio-keys」
- 官方示例锚点：`samples/basic/button`、`samples/subsys/input/input_dump`
- 第 2 课：板级 `gpio-keys` 已就绪；aliases 现为 `sw0`–`sw3`
- 第 3 课：头文件必须是 `zephyr/input/input.h`
- 第 4 课：`evt->sync` vs MODE_SYNCHRONOUS；longpress/double-tap；key0→A/X、key1→C
- 第 5 课：应用已有 `NULL` 回调联动 LED/蜂鸣器；收口为只订伪设备 + 触摸汇入模型；工程路径以 `my_app`/`f407` 为准
- 弃用工程：不要再引用已废弃的 `zdyz_f407` / 旧路径 `my_hello_app`、`my_stm32f407zg`
