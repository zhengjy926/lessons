# 0003 — 优化器（中端）已教授

第 3 课交付了优化器的核心模型：**-O 级别 = 预打包的 pass 组合**；用 `labs/0003/opt.c` 的 `-O0` vs `-O2` 真实 IR 对比展示了 4 种优化接力（常量折叠/传播 → DCE → 冗余存取消除 → 内联 + 强度削减），最终 `main` 折叠为 `ret i32 121`；并建立了两个嵌入式关键认知：**优化器假设无 UB**（有符号溢出等会引发"优化 bug"）、**volatile 访问不可删/合并/重排**。

**Evidence**：真实工具链输出嵌入课程：`-O2` IR（`shl`、无 alloca、`ret 121`）、`-O2` ARM 汇编（`movs r0, #121`、`lsls r0,#2`）、`-Rpass=inline` 优化报告（cost/threshold 内联决策）。待用户完成 `labs/0003` 动手任务后确认。

**Implications**：第 4 课（后端）可从"`movs r0, #121` 的 r0 哪来"切入 AAPCS/寄存器分配；用户已理解 UB/volatile 红线，后续讲链接脚本与 map 时可自然衔接 --gc-sections、-Os 的体积优化；`-Rpass` 已建立为排障工具。
