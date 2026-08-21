# 0008 — 第 7 课已授：依赖与 find_package；三种接入方式全验证（含离线 FetchContent）

第 7 课《依赖与 find_package》交付并验证：三种接入方式——add_subdirectory（vendor 源码）、find_package（模块模式 + 自定义 FindMyLib.cmake + IMPORTED target MyLib::MyLib）、FetchContent（配置期 git 拉取）。均在本机跑通：labs/0007 consumer → `double(21)=42`；labs/0007_fetch 用本地 git 仓库（离线可复现）演示，`triple(14)=42`，源码落在 build/_deps/mylib_local-src/。

**Evidence**：find_package 模块模式、REQUIRED 语义、IMPORTED target 均实证；FetchContent 用 `git init -b main` 本地仓库替代远程 URL（机制一致，规避外网依赖）。环境：git 可用（D:\DevTools\Git），github 443 可达（真实远程 FetchContent 也可行）。

**Implications**：
- 用户已能读懂真实工程里的 find_package/FetchContent；第 8 课（阅读/维护已有工程）将把 7 课串起来，专治缓存/作用域/未连接目标等真实坑。
- 嵌入式场景常用 add_subdirectory（vendor SDK/驱动）+ FetchContent（CI 拉依赖）；find_package 配置模式与 install(EXPORT) 相关，留待需要安装/发布时再深入。
- 主线 8 课即将收官，可对照 MISSION 的 "Success looks like" 逐条验收。
