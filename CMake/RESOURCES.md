# CMake Resources

> 原则：只用高可信的一手/权威资料。每条注明"何时该用它"。已核验可访问的标记 ✅，其余为权威但待后续核验的经典资源。

## Knowledge

### 官方一手资料（最高优先级）
- ✅ [CMake 官方 Tutorial（Step 0–11）](https://cmake.org/cmake/help/latest/guide/tutorial/index.html)
  Kitware 官方逐步教程：从最小工程到 testing、install、find_package。**每课的"精读推荐"首选这里**，与本课程主线几乎一一对应。
- ✅ [Mastering CMake（官方电子书）](https://cmake.org/cmake/help/book/mastering-cmake/)
  Kitware 官方出版的系统参考书，涵盖缓存、模块、安装、测试、打包，**含 "Cross Compiling With CMake" 章节**（嵌入式交叉编译时必读）。
- ✅ [CMake 官方文档首页](https://cmake.org/cmake/help/latest/index.html)
  命令、变量、属性、模块的完整参考。**查具体命令语法时用**（如 `cmake-commands`、`cmake-variables`、`cmake-properties`）。
- [CMake 命令参考（cmake-commands）](https://cmake.org/cmake/help/latest/manual/cmake-commands.7.html)
  所有 CMake 命令的权威定义。

### 书籍 / 长文
- [Professional CMake: A Practical Guide — Craig Scott](https://crascit.com/professional-cmake/)
  社区公认的现代 CMake 圣经级参考，作者是 CMake 维护者/活跃贡献者。**系统进阶时用**。
- [Effective Modern CMake — GitHub gist（mbinna）](https://gist.github.com/mbinna/c61dbb39bca0e4fb7d1f73b0d66a0fd1)
  "现代 CMake"最佳实践的浓缩清单（target 优先、不要全局变量等）。**写工程前快速对齐习惯时用**。

### 文章 / 工具
- [CMake 官方博客（Kitware）](https://www.kitware.com/blog/)
  CMake 新特性、最佳实践、发布说明。**关注版本变化（本机 4.4.1）时用**。
- [CLion / JetBrains CMake 文档](https://www.jetbrains.com/help/clion/cmake.html)
  清晰的 CMake 入门与 IDE 集成讲解（第三方，质量高）。

## Wisdom (Communities)
- [CMake Discourse](https://discourse.cmake.org/)
  CMake 官方论坛，维护者会直接回复。**任何"为什么 CMake 报这个错"的疑难可发帖**。
- [Stack Overflow · cmake 标签](https://stackoverflow.com/questions/tagged/cmake)
  大量实战问答，先搜再问。
- [r/cmake](https://www.reddit.com/r/cmake/)
  社区讨论、最佳实践。
- 嵌入式对照：r/embedded（工具链/烧录类问题）。**注意：用户尚未表示是否愿意加入社区，先记录，勿主动强推。**

## Gaps
- armclang 不可用（许可证未配置）：嵌入式交叉编译练习用原生 clang `--target=arm-none-eabi` 代替，概念可迁移。
- 高质量中文 CMake 系统教程稀缺，主要依赖官方英文文档 + 中文讲解。
- `CMakePresets.json` 是较新能力，官方教程覆盖有限，需结合博客与源码示例补充。
