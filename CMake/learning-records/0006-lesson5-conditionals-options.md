# 0006 — 第 5 课已授：条件与选项；"配置期 vs 生成期"是本课分水岭，#cmakedefine 名字一致性是真实踩坑

第 5 课《条件与选项》交付并验证：if() 分支、configure_file/#cmakedefine 生成配置头、生成器表达式 $<>（配置期 vs 生成期）、CMakePresets.json 预设与 inherits 继承。实验 labs/0005 双向验证：`--preset default` → extra ON / ver 2.0.0（预设覆盖默认 1.2.0）；`--preset min` → extra OFF；缓存记录 APP_VERSION=2.0.0、ENABLE_EXTRA=OFF。

**Evidence**：验证时踩到真实坑——`#cmakedefine EXTRA_ENABLED` 与 option 名 `ENABLE_EXTRA` 不一致，导致开关明明 ON 却生成 `/* [[undef]] */`（extra: OFF）。已修复并作为课程"宏名必须与变量名一致"的现场案例（含"故意改错名字复现"任务）。预设 schema version 6 在 CMake 4.4.1 验证可用。

**Implications**：
- "配置期 ${} vs 生成期 $<>" 的分水岭已建立，是理解后续一切 CMake 进阶行为（含交叉编译里 per-config 选项）的地基。
- configure_file 生成 config.h 是嵌入式工程标配，第 6 课交叉编译会沿用该模式（版本头、链接脚本选择）。
- 主线下一步：第 6 课嵌入式交叉编译（工具链文件、CMAKE_TOOLCHAIN_FILE、链接脚本、烧录目标），用 clang --target=arm-none-eabi。
