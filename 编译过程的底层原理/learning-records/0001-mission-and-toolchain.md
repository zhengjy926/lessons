# 0001 — 使命确立与工具链实况

建立了本工作区的使命：作为嵌入式软件工程师，把"编译"从黑盒变为透明工具，目标包括读懂 ELF 目标文件、理解 `-O` 优化差异、读链接脚本与 map 文件，并据此优化嵌入式构建。

**已确立的先验知识**（后续课程不得重复教）：预处理机制、静态链接、CMake 构建、ARMv7-M 架构（Thumb-2、向量表、AAPCS 等）。

**工具链实况**（Evidence：终端实测）：机器上**没有** `arm-none-eabi-gcc`；`armclang`（Arm Compiler 6.24）已安装但 `ARMLMD_LICENSE_FILE` 未配置，当前不可用；**原生 LLVM clang 可交叉编译** `--target=arm-none-eabi -mcpu=cortex-m4 -mthumb -c` 产出真实 `elf32-littlearm` 目标文件，链接用 lld + 链接脚本可产出 ELF 可执行文件；MinGW gcc 与 WSL Ubuntu 可用。

**Implications**：所有课程动手环节用原生 clang 交叉编译 ARM 作为主力（与 armclang 同属 LLVM 系，结果可迁移到 Keil）；GCC 系流程用 MinGW gcc 对照。第一课（四阶段总览）已完成并跑通，验证了完整流水线可复现。
