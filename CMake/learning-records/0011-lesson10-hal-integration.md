# 0011 — 第 10 课已授：接入【真实 ST HAL】（vendor 三个官方仓库）；全部集成坑实证

第 10 课《HAL 库接入》**按用户要求改用真实 ST HAL**（非手写）。流程：vendor 三个官方仓库（STM32CubeF4 的 CMSIS Core、cmsis_device_f4、stm32f4xx_hal_driver）→ 生成真实 conf.h → CMake 组织 HAL 库 target → ST 官方启动/系统初始化 + __libc_init_array 桩 → 构建验证。labs/0010 全部通过。

**Evidence（全部实证 + 反汇编）**：
- 真实文件大小：core_cm4.h 121KB、stm32f4xx.h 12KB、HAL 源 19KB。
- 反汇编：HAL_GPIO_Init=950B（真实 HAL，手写版仅 ~100B）；main 调用链 bl HAL_Init→HAL_GPIO_Init→TogglePin→Delay；HAL_Init 内部再调 HAL_NVIC_SetPriorityGrouping/InitTick/MspInit。
- 模块开关：-DHAL_GPIO_MODULE_ENABLED=OFF → conf.h [[undef]] → main 报 GPIO_InitTypeDef 未定义；ON → 恢复。
- **真实集成六大坑（全部当场踩到）**：① HAL_Driver 是 git submodule（要从独立仓库拿）；② 脚本中文在 PowerShell 5.1 编码问题（改用纯 ASCII）；③ 新版 CMSIS 合并 cmFunc/Instr/Simd（别下不存在的文件）；④ 缺 stm32f4xx_hal_flash_ramfunc.h；⑤ 缺 EXTERNAL_CLOCK_VALUE；⑥ 链接脚本符号命名 _sdata 等（ST 命名 vs __data_start）。

**Implications**：
- 真实 STM32Cube HAL 已可离线构建；用户具备"vendor 真实库 + 排真实集成坑"的完整能力。
- 六坑已固化进课程第 1-5 节与术语表；vendor 脚本可复现。
- 下一可选扩展：FreeRTOS 接入（同类 vendor）/ OpenOCD 烧录调试 / FetchContent 自动拉真实库。

