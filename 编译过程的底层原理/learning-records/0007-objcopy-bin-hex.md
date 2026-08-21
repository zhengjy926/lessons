# 0007 — 从 ELF 到烧录文件（objcopy/bin/hex）已教授

第 7 课（主线扩展）交付了链接之后、烧录之前的最后一步：`objcopy` 把 ELF 转成 bin/hex。用 `labs/0006/app.elf` 真实对比：`elf` 132008 字节 vs `bin` 54 字节；bin 前 8 字节正是向量表；完整解读 Intel HEX 每行（长度/地址/类型 00-04-05-01/数据/校验和）并手算校验和；说明 `.bss`（NOBITS）与元数据不进 bin；给出 Keil 的 `fromelf --bin/--i32` 对照。

**Evidence**：真实 `llvm-objcopy -O binary/-O ihex` 输出嵌入课程（bin 字节、完整 hex 文本、校验和计算）。`fromelf` 因本机无许可证（Q9555E）不可用，以命令对照说明替代。待用户完成动手任务（重跑 + --gap-fill/-j 实验）后确认。

**Implications**：**主线扩展为 7 课**，从 `.c` 一路走到 Flash 烧录镜像，MISSION 的"优化嵌入式构建"闭环补全（体积对比、bin/hex 选择）。后续可选：LTO、OTA 差分包、bin 反汇编校验。
