# 编译过程底层（嵌入式视角）Resources

> 原则：只用高可信的一手/权威资料。每条都注明"何时该用它"。已经核实可访问的链接标记 ✅，其余为权威但未逐一核验的经典资源。

## Knowledge

### 官方文档（一手资料）
- ✅ [GCC Manual — Options Controlling the Kind of Output](https://gcc.gnu.org/onlinedocs/gcc/Overall-Options.html)
  四阶段模型（预处理→编译→汇编→链接）的权威定义；`-E`/`-S`/`-c` 各阶段停止点；`-v` 打印每个阶段实际执行的子命令。**第一课必读**。
- ✅ [GCC Internals Manual](https://gcc.gnu.org/onlinedocs/gccint/)
  编译器内部黑盒：第 9 章 Passes and Files（编译器执行流水线）、第 12 章 GIMPLE、第 14 章 SSA 优化、第 15 章 RTL、第 18 章 Machine Descriptions（后端如何为 ARM 生成指令）。**深入"编译"阶段时用**。
- [GCC Manual — Options for Debugging Your Program](https://gcc.gnu.org/onlinedocs/gcc/Debugging-Options.html)
  `-fdump-tree-*` / `-fdump-rtl-*` 等 dump 选项，让编译器把中间表示吐出来给你看。**"看到"优化过程时用**。
- [Arm Compiler for Embedded User Guide](https://developer.arm.com/documentation/100748)
  armclang / armlink / fromelf 用户指南。`fromelf` 是 ARM 侧查看 ELF、符号、反汇编、生成 bin/hex 的工具。**Keil 工具链实战时用**。
- [Procedure Call Standard for the Arm Architecture (AAPCS)](https://developer.arm.com/documentation/ihi0042)
  函数参数/返回值如何通过寄存器传递（r0-r3、LR、SP）——读懂 ARM 汇编栈帧的基础。
- [ELF for the Arm Architecture](https://developer.arm.com/documentation/ihi0044)
  ARM 目标的 ELF 规范，section/符号/重定位的 ARM 约定。

### 书籍
- 《程序员的自我修养——链接、装载与库》俞甲子 等
  你已在读。第 2 章"编译和链接"、第 3 章"目标文件里有什么"（ELF 结构）、第 4 章"静态链接"。中文、以 x86/Linux GCC 为主线，是 GCC 系概念的地图。
- [Computer Systems: A Programmer's Perspective (CSAPP)](https://csapp.cs.cmu.edu/)
  第 3 章（汇编）与第 7 章（链接）是权威入门。用 x86-64 讲，概念通用。

### 文章 / 工具
- ✅ [Compiler Explorer (godbolt.org)](https://godbolt.org/)
  交互式 C→汇编，实时切换编译器与优化级别。**学习优化差异的最佳工具**。
- [Eli Bendersky — The ELF format 系列](https://eli.thegreenplace.net/tag/elf)
  ELF 结构、符号表、重定位的清晰讲解。
- [Azeria Labs — ARM Assembly Tutorials](https://azeria-labs.com/)
  读懂 ARM/Thumb 汇编的极好教材，配套练习。
- [LLVM / Clang 文档](https://clang.llvm.org/)
  clang 命令行、`--target` 交叉编译、LLVM IR 说明（你的 armclang 同属 LLVM 系）。

## Wisdom (Communities)
- [r/embedded](https://www.reddit.com/r/embedded/) — 嵌入式工程实践讨论，工具链/优化问题可发帖验证
- [Arm Community](https://community.arm.com/) — Arm 官方社区，armclang/armlink 问题有官方工程师出没
- [ST Community](https://community.st.com/) — STM32 开发者社区，Cortex-M 相关
- 本地：暂无指定。**注意：用户尚未表示是否愿意加入社区，先记录，勿主动强推。**

## Gaps
- 当前机器无 `arm-none-eabi-gcc` 二进制：GCC 系流程用 MinGW gcc 学习，概念向 ARM 迁移时用 clang 交叉编译验证。
- armclang 许可证（`ARMLMD_LICENSE_FILE`）未配置：本轮用原生 clang（同为 LLVM 系）代替，结果可迁移。
- 高质量的中文编译原理进阶资源较少，主要依赖英文一手资料 + 中文书籍。
