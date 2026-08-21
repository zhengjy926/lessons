# 0009 — 第 8 课（收官）已授：排雷 Playbook；主线 8 课完成，MISSION 达成

第 8 课《阅读/维护已有工程》交付并验证：读工程路线图（根→preset/工具链→target 依赖→find_package→验证）、排雷工具箱（cmake -LAH / ninja -t commands / --verbose / message+--trace / 删 build 重建）、五类坑诊断表（配置/编译/链接/缓存/作用域，均附真实报错）。labs/0008 三段式排雷在本机完整验证：**配置错**（`No SOURCES given to target`，空库）→ **编译错**（`utils.h file not found`，app 没链接 utils）→ 修复后 `3 + 4 = 7`。

**Evidence（本课设计过程中的真实发现，全部实证）**：
- 空静态库 `add_library(x STATIC)` 是**配置期**报错（"No SOURCES"），不是链接错。
- "app 没链接 utils" 因 include 只靠链接传递，表现为**编译错**而非链接错（除非手动加了 include 路径，那时才表现为链接错——验证过 `undefined symbol: utils_add`）。
- 这两个"看起来是链接问题、其实是编译/配置问题"的反直觉点，正是排雷课最有价值的教学素材。

**Implications**：
- **MISSION 的 Success looks like 全部达成**：两阶段模型、CMakeLists 每行可解释、嵌入式交叉编译、find_package 依赖、系统性排错。
- 主线 8 课收官。可选扩展（install/export、CPack、真实 STM32 工程化、复杂生成器表达式）待用户按需开启。
- 用户已具备"把 CMake 从黑盒变成可设计/可维护/可排错工具"的完整能力。
