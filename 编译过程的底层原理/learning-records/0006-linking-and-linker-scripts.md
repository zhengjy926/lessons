# 0006 — 链接与链接脚本已教授；主线六课完成

第 6 课交付链接器四件事：**符号解析**、**section 合并**、**按 .ld 定址**、**填重定位**。用 `labs/0006` 真实最小 STM32 工程（`startup.s` + `main.c` + `stm32_min.ld`）展示了：向量表落 Flash 开头（内容 `0x20005000` 初始 SP + `0x08000019` 复位向量含 Thumb 位）、`.text`/`.bss` 布局、map 文件（`-Wl,-Map`）、`--gc-sections` 减体积（48→20 字节）。

**Evidence**：真实 `app.elf` 的 `llvm-readelf -S/-x` 输出、`app.map` 内容、`gc-no.elf` vs `gc-yes.elf` 的 `llvm-nm`/`llvm-size` 对比均嵌入课程。待用户完成 `labs/0006` 动手任务（重跑 + 对照真实工程 .ld/startup）后确认。

**Implications**：**MISSION 主线目标已全部达成**（看中间产物/读 ELF/解释 -O 差异/读 .ld 与 map/定位优化 bug）。用户具备完整能力，后续可选进阶：LTO、objcopy 出 bin/hex、动态链接对照。真实 STM32 工程的 .ld + map 是用户的"毕业实践场"。
