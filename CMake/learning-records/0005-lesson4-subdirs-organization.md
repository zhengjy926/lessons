# 0005 — 第 4 课已授：子目录与组织；target 全局唯一 vs 变量作用域是核心对照

第 4 课《子目录与组织》交付并验证：add_subdirectory 的"目录作用域 + target 全局唯一"对照、根目录=组装者/子目录=内容的组织模式、function/macro 复用（${ARGN}）、option 布尔开关。实验 `labs/0004` 在本机双向验证：`ENABLE_WARNINGS=ON` 时 `make_app` 函数自动给 `app` 加 `-Wall`（`unused_thing` 警告出现）；`-DENABLE_WARNINGS=OFF` 后警告消失，缓存记录 `ENABLE_WARNINGS:BOOL=OFF`。

**Evidence**：本机真实输出证实函数传递选项（warning 来自 app/main.c）、option 被 -D 覆盖并持久化到 CMakeCache.txt。用户已完成第 3 课的破坏实验并恢复 PUBLIC（math_util/CMakeLists.txt 当前为 PUBLIC）。

**Implications**：
- 用户已连续完成第 1–4 课实验，基础牢固；第 5 课（条件/configure_file/生成器表达式/Presets）将补全"工程可配置"能力。
- "target 全局唯一"与"变量有作用域"的对照是阅读任何多目录 CMake 工程的关键，后续维护课会复用。
- 第 4 课的模式（根目录 option + 公共函数 + 子目录）正是第 6 课嵌入式交叉编译工程的骨架雏形。
