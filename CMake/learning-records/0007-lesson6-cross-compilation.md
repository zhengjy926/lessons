# 0007 — 第 6 课已授：嵌入式交叉编译；三大工具链坑全部实证，主线闭环

第 6 课《嵌入式交叉编译》交付并验证：工具链文件（CMAKE_SYSTEM_NAME=Generic、CMAKE_C_COMPILER_TARGET、CMAKE_TRY_COMPILE_TARGET_TYPE=STATIC_LIBRARY、CMAKE_ASM_FLAGS、CMAKE_MAKE_PROGRAM）、裸机三件套（startup.s/linker.ld/main.c）、target_compile_options 用 $<COMPILE_LANGUAGE:C> 生成器表达式、target_link_options（-fuse-ld=lld -T linker.ld）、POST_BUILD objcopy 出 bin、CMakePresets arm 一键构建。

**Evidence（三个坑在本机实证并修复）**：
1. 交叉模式找不到 ninja → CMAKE_MAKE_PROGRAM（命令行/preset 传）
2. ASM 不吃 CMAKE_C_COMPILER_TARGET → startup.s 报 "invalid instruction" → 加 CMAKE_ASM_FLAGS "--target=arm-none-eabi -mcpu=cortex-m4 -mthumb"
3. 裸机配置期试链接失败 → CMAKE_TRY_COMPILE_TARGET_TYPE=STATIC_LIBRARY

**补充（用户追问后修订）**：课程原记 3 坑，经对账修正为 4 坑 + 1 小坑，并诚实区分"当场踩到"与"预防性"：当场踩到的是 ninja 缺失、ASM target、PowerShell 引号丢扩展名（`Could not find toolchain file`）；预防性的是 TRY_COMPILE（一开头就加了）。另补 `target_compile_options` 会把 C 专属选项传给 ASM 产生 unused 警告的说明（修法：$<COMPILE_LANGUAGE:C> 生成器表达式）。

产物验证：`firmware` ELF = EXEC/ARM，入口 0x8000051；.isr_vector@0x08000000(Flash)、.bss@0x20000000(RAM)；firmware.bin=224B。`cmake --preset arm` 一键跑通。

**Implications**：
- **MISSION 核心闭环达成**：能用 CMake 管理嵌入式交叉编译（工具链文件、链接脚本、烧录目标），桌面/嵌入式切换 = 带不带工具链文件。
- 工具链三大坑是交叉编译入门必修，已固化进课程与术语表。
- 下一课：依赖与 find_package（把 STM32 驱动/第三方库接入工程的方式）。
