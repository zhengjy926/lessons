# 0002 — 前端三步模型（词法→语法→IR）已教授

第 2 课交付了编译器前端的三步模型：**词法分析**（token 流）、**语法分析**（AST）、**代码生成**（LLVM IR），并建立了对应工具链：`clang -Xclang -dump-tokens`、`-Xclang -ast-dump`、`-S -emit-llvm`。用同一份 `front.c` 展示了三副面孔，并对比了 `-O0`（alloca/store/load）与 `-O2`（只剩 mul/add/ret）的 IR，埋下"优化器"悬念。

**Evidence**：课程内嵌真实输出（token 种类与位置、AST 中 `*` 嵌套于 `+` 表达优先级、IR 平台无关性：`mul` 到汇编才变 shift+add）。待用户完成 `labs/0002` 动手任务与测验后确认掌握深度。

**Implications**：第 3 课（优化器）可直接用 `-O0` vs `-O2` IR 对比切入；SSA、虚拟寄存器、alloca/load/store 概念已建立，不再重复；用户对"IR 平台无关 / 后端按代价优化"已有铺垫。
