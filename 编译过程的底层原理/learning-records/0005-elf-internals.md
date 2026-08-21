# 0005 — ELF 目标文件结构已教授

第 5 课交付了 ELF 目标文件解剖：ELF 头（魔数/类/端序/REL）、节头表（目录）、`.text`/`.bss`(NOBITS)/`.symtab`/`.strtab`/`.rel.text` 逐字段、符号表 LOCAL vs GLOBAL 与段内偏移、字符串表、UND 未定义符号与跨文件重定位。用 `labs/0005` 双文件例子展示了 `app.o` 里的 `UND helper/g_shared` 及 `R_ARM_THM_CALL`/`MOVW/MOVT` 重定位，和第 1 课 `main.o` 的真实字节级数据。

**Evidence**：真实 `llvm-readelf -h/-S/-s/-r/-x/-p` 输出嵌入课程（含 .text 机器码 hex dump、.strtab 内容、UND 符号表）。待用户完成 `labs/0005` 动手任务（手动链接两 .o 看重定位消失）后确认。

**Implications**：第 6 课（链接脚本与 map）可直接承接"链接器如何还账"——符号解析、section 合并、按 .ld 定址、--gc-sections；用户已能读懂 undefined reference 报错根源与 map 文件来源。
