# NOTES.md — 教学便签

## 用户画像
- 嵌入式软件工程师；**纯 CMake 小白**（另一工作区"编译过程的底层原理"误标"已有 CMake 基础"，已在本区纠正）
- 已掌握：C 语言、编译原理（预处理/编译/汇编/链接、会手动 gcc/clang 命令）、ARMv7-M 架构（Thumb-2、向量表、MPU）
- 教学风格：**先原理后实操**；中文讲解 + 英文术语；每课要短、可快速完成；喜欢真实命令动手验证

## 环境事实（已验证 2026-08-01）
- `cmake` 4.4.1 ✅（很新：注意 CMake 4.x 已移除对 <3.5 的兼容，policy 行为有变化）
- `ninja` 1.13.2 ✅（Windows 下首选 generator，快且干净）
- `gcc`（MinGW-W64）8.1.0 ✅ `D:\Program Files (x86)\mingw64\bin\gcc.exe`
- `clang`（LLVM）✅ 可用 `--target=arm-none-eabi -mcpu=cortex-m4 -mthumb` 交叉编译产出真 ARM ELF
- `armclang`（Keil 工具链）：存在但**许可证未配置**，不可用 → 嵌入式练习用原生 clang 代替
- WSL Ubuntu 可用（若需 Linux 侧对照）

## 工作区约定
- 课程 HTML 在 `lessons/`（编号 `NNNN-名字.html`），每课一个自我含的 HTML
- 参考文档在 `reference/`（概念地图、术语表）
- 可复用组件在 `assets/`（样式 `course.css`、测验 `quiz.js`）
- 动手实验的示例工程在 `labs/NNNN/`（编号对齐课程）
- 学习记录在 `learning-records/`
- `MISSION.md` 是课程方向罗盘；`RESOURCES.md` 是权威资料库

## 教学路线（草案，随进度修订）
1. ✅ 构建系统的世界观：CMake 是什么、两阶段模型（配置/构建）、最小工程（原理先行）
2. ✅ 变量与作用域：`set()`、`${}` 静态解引用、普通变量/缓存变量、`message()`、函数/目录作用域与 `PARENT_SCOPE`
3. ✅ Target 与 Modern CMake：`add_library/add_executable`、`target_*`、传递依赖、`PUBLIC/PRIVATE/INTERFACE`
4. ✅ 子目录与组织：`add_subdirectory`、根目录=组装者、`function/macro` 复用、`option()` 开关
5. ✅ 条件与选项：`if()` 分支、`configure_file`/`#cmakedefine` 生成配置头、生成器表达式 `$<>`、`CMakePresets.json` 预设与继承
6. ✅ 嵌入式交叉编译：工具链文件（`CMAKE_SYSTEM_NAME`/`C_COMPILER_TARGET`/`TRY_COMPILE`）、`-DCMAKE_TOOLCHAIN_FILE`、链接脚本、`POST_BUILD` objcopy 出 bin、arm 预设一键构建
7. ✅ 依赖与 `find_package`：三种接入方式（add_subdirectory / find_package 模块+配置模式 / FetchContent）、IMPORTED target、`REQUIRED` 语义
8. ✅ 阅读/维护已有工程：读工程路线图、排雷工具箱、五类坑诊断表、labs/0008 三段式排雷（配置错→编译错→成功）
9. ✅ （扩展）真实 STM32 工程化：CubeMX 结构、CMSIS 结构体寄存器、启动序列（FPU/SystemInit）、bin+hex 双输出、芯片参数集中、列表进生成器表达式之坑
10. ✅ （扩展）HAL 库接入【真实 ST HAL】：vendor 三个官方仓库（CMSIS Core / cmsis_device_f4 / stm32f4xx_hal_driver）、conf.h 模块开关、ST 官方启动+__libc_init_array 桩、链接脚本 _sdata 命名；集成六大坑全部实证
11. （可选扩展）FreeRTOS 接入 / OpenOCD 烧录调试 / FetchContent 拉真实 Cube 库 / install-export
