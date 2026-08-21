# 0002 — Ninja 把命令拆成"规则模板 + 构建语句"，完整命令不在 build.ninja

用户完成第 1 课实验时主动发现：搜索 `build/build.ninja` 找不到完整编译命令。真相是 Ninja 的拆分：**命令模板（rule）** 在 `build/CMakeFiles/rules.ninja`（build.ninja 顶部 `include` 引入，用 `$FLAGS/$out/$in` 等占位符），**每个文件的具体信息**（源码路径、FLAGS、DEP_FILE）在 build.ninja 的构建语句里；两者拼起来才是真实执行的命令（本机为 `clang.exe ... -o CMakeFiles/hello.dir/main.c.obj -c F:/note/CMake/labs/0001/main.c`）。

**Evidence**：用户实际打开 build.ninja 搜索未果并发问；已用真实 `rules.ninja` 内容解释；课程与概念地图已修正（给出 `ninja -t commands` / `cmake --build build --verbose` 两种查看完整命令的方法）。

**Implications**：
- "生成物看不懂就去问谁生成它 / 用 `-t commands` / `--verbose`" 成为排查构建脚本的既定手段。
- 该拆分为后续做 Ninja 生成器、交叉编译时阅读生成脚本埋下基础（rule 里可看到真实编译器与参数）。
- 用户探索型提问 + 直接看生成物验证的习惯很好，后续课程多安排"打开生成物找答案"的任务。
