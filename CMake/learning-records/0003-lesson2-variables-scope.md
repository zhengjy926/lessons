# 0003 — 第 2 课已授：变量与作用域；"未定义变量→空字符串"是教学彩蛋

第 2 课《变量与作用域》交付并验证：CMakeLists.txt 是配置期执行的脚本；`set()`/`${}` 静态解引用/`message()`；普通 vs 缓存变量（`-D` 覆盖 + `CMakeCache.txt` 持久化）；函数与目录作用域 + `PARENT_SCOPE`。课程实验 `labs/0002` 全部输出已在本机跑通核验。

**Evidence**：实验验证时恰好发现一个真实的坑——漏写 `set(MY_NAME "world")` 导致函数里 `${MY_NAME}` 解引用成空，`GREETING` 打出"你好，！"。已修复并用它作为课程"未定义变量→空字符串且不报错"的现场案例（含"删掉该行再配置"的复现任务）。缓存行为已验证：`-DBUILD_MODE=release` 后 `CMakeCache.txt` 出现 `BUILD_MODE:STRING=release`。

**Implications**：
- 用户对"静态解引用"和"作用域"两个认知拐点已获完整讲解，待其完成动手任务后确认掌握深度。
- 后续第 3 课（Target 与 Modern CMake）将把思维从"变量"升级到"目标"，是工程可复用的关键转折。
- 本机 CMake 4.4.1 对 `set(... CACHE)`/`-D`/`PARENT_SCOPE` 行为均符合官方文档。
