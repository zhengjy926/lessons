# 0004 — 第 3 课已授：Target 与 Modern CMake；传递依赖是本课核心

第 3 课《Target 与 Modern CMake》交付并验证：target 概念（add_library/add_executable）、现代 vs 老式（target_* 局部化 vs 全局 include_directories）、PUBLIC/PRIVATE/INTERFACE 三种可见性、传递依赖。用户新增偏好：**用 C 知识迁移学习 CMake**，已落盘 `reference/03-用C的眼睛看CMake.html`（${}=#define 替换、target=自包含对象、函数=作用域等类比，及 3 个"类比会骗你"的坑）。

**Evidence**：`labs/0003` 在本机跑通——`app` 仅 `target_link_libraries(app PRIVATE math_util)` 一行，未配任何 include 路径即成功 `#include "math_util.h"` 并输出 `41 + 1 = 42`，实证传递依赖。课程含"PUBLIC→PRIVATE 破坏实验"（预期 app 报找不到头文件），待用户动手确认。

**Implications**：
- 第 3 课实验展示的就是嵌入式工程里"库 + 应用"的标准拆分方式，是第 6 课交叉编译时"把驱动封装成库"的基础。
- 用户偏好 C 类比教学，后续课程（函数/宏、条件、工具链）继续用该迁移地图锚定概念。
- 下一课：子目录与组织（add_subdirectory、function/macro 复用）。
