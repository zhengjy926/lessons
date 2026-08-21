# NOTES — Devicetree 教学工作区

## 用户偏好（2026-08-03）
- 身份：DTS 完全小白；有 C 基础；Kconfig / West 已有或在学
- 动机（使命）：读懂 F407 板 `.dts`；会写 `.dts` 新增各种外设（见 MISSION.md）
- 痛点自述：看不懂板级 `.dts` / `*.overlay`，改引脚、开外设像碰运气
- 教学风格：**先原理后实操、概念讲解为主、配图示**；每课要短、可快速完成
- 语言：中文讲解，技术术语保留英文
- 环境：Windows；`D:\Zephyr\zephyrproject`；`E:\zephyr_projects\zdyz_f407`

## 授课提醒
- 先讲「硬件说明书 vs 软件开关」（DT vs Kconfig），再落节点语法
- 用户已有 Kconfig 心理模型——每课主动对照，避免两套配置搅在一起
- 动手任务宜轻量：读本机板级 `.dts` / 构建产物 `zephyr.dts` 优先于一上来写完整 SoC
- 「新增外设」要拆成：SoC 里已有节点 → 板级启用/配引脚 → overlay 应用层改；不要一上来教用户重写整个 SoC
- 引用锚点：Scope and purpose + DT vs Kconfig + Input/output + Syntax
- 用户板外设清单（教学举例）：USART1 调试 + USART2 上位机 + I2C1 + SPI1 + 两颗 LED；板 dts 写硬件，defconfig 宜薄，prj.conf 按需做加法
- 第 2 课重点：节点/路径/label + compatible/status；aliases/chosen 只作识别，第 3 课再贴板文件读
- 第 3 课：板 dts 五段读法（include / chosen / leds / aliases / &外设）；教学骨架对齐用户移植笔记（USART1 PA9/PA10）；下一课 pinctrl
- 用户有 `自定义STM32F407ZG板与hello_world移植笔记.md`，可作读文件素材
- 第 4 课：pinctrl 解密——查引脚三步法（确认外设→搜 pinctrl dtsi→核对原理图）；解剖 STM32_PINMUX 三参数；强调与 gpios 属性的本质区别；常配 AF 速查表作为参考文档；下一课 .overlay 文件
- 第 5 课：overlay 应用补丁——不动板文件改硬件；自动发现规则（boards/<board>.overlay 优先、app.overlay 兜底、-DDTC_OVERLAY_FILE 显式）；实战素材用用户真实工程 E:\zephyr_projects\zdyz_f407（USART2 上位机口 PA2/PA3）；发现用户板 dts 的 usart1 用的是 PB6/PB7（非 PA9/PA10），model 名仍是 black_f407zg_pro；下一课 bindings
- 用户真实工程线索：板 dts 在 `E:\zephyr_projects\zdyz_f407\boards\zdyz\zdyz_f407\zdyz_f407.dts`，应用在 `app\`（CMakeLists/prj.conf/src/main.c 跑马灯），overlay 应放 `app\boards\zdyz_f407.overlay`；USART1 已用 PB6/PB7、LED 为 PF9/PF10 ACTIVE_LOW
- 第 6 课：bindings——compatible 的「锁芯」；三步工作（匹配→校验→生成宏）；解剖 gpio-leds.yaml（child-binding）与 st,stm32-usart.yaml（include 机制）；属性类型速查；搜索路径（dts/bindings 子目录）；新增外接芯片四件套（节点+binding+驱动+Kconfig）；下一课排错实战（使命第 4 条成功标准收尾）
- 第 7 课（主线收尾）：排错实战四步法——先判流水线段（合并/校验/运行），再查 zephyr.dts → .config → 运行时日志 → devicetree_generated.h；症状决策表；课程总地图对照使命 4 条成功标准；预告二选一：A 综合实战（外设清单全配齐）/ B 驱动侧 DT_* 宏入门
- 第 8 课（用户选 B）：驱动侧——C 代码怎么看见设备树；DT_* 宏编译期展开（devicetree_generated.h）；命名规则（-/,/@ → _）；节点定位四件套（DT_ALIAS/DT_NODELABEL/DT_CHOSEN/DT_PATH）；DT_PROP 家族；拆解 GPIO_DT_SPEC_GET → struct gpio_dt_spec（对照 blinky）；驱动侧 DT_DRV_COMPAT + DT_INST_*；下一课综合实战
- 用户已弃用 zdyz_f407 工程（2026-08-04 明确指示不再参考），后续课程避免引用该工程；用户另一个活跃工程线索在移植笔记（D:\Zephyr\myapps\my_hello_app / black_f407zg_pro）
