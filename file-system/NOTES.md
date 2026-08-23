# NOTES — 文件系统教学工作区

## 用户偏好（2026-08-11）
- 身份：文件系统完全零基础；有 C 基础；嵌入式（STM32F407 裸机/HAL + Zephyr）
- 动机（使命）：看懂并会用嵌入式存储/日志——SD 卡、Flash、掉电保存配置；会 Zephyr `fs_*` API（见 MISSION.md）
- 教学风格：**更偏原理 + 通俗易懂 + 一步一步看代码演进**：先遇到问题 → 想设计 → 改一小段代码 → 编译运行验证 → 小测验
- 载体：**在 PC 上模拟一块磁盘**（内存数组当硬盘），从零手写迷你文件系统 `mfs`；每课一小步代码演进
- 语言：中文讲解，技术术语保留英文；**代码里的字符串/输出用英文**，**注释可用中文**（2026-08-11 澄清：指的是代码，不是注释）
- 环境：Windows；MinGW gcc 8.1.0 / LLVM clang 22.1.0 可编译 C（PATH 里 clang 在前）

## 授课提醒
- 每课套路：问题 → 设计思想 → 代码演进一小步 → 编译运行验证 → 小测验
- 类比主线：硬盘 = 储物仓库，一块 = 一格货架，文件系统 = 仓库管理员记账
- 第 1 课：块设备抽象（为什么必须按块读写）✅
- 第 2 课：超级块 + 位图 + `mfs_format` ✅（块粒度"咬人"点：16B 结构要补整块；位图释放空洞 = 第 4 课"碎片"引子）
- 第 3 课（已交付 ✅）：目录 + 第一个文件——`struct mfs_dirent`（name/first_block/size/in_use）、根目录块 2、`mfs_create/read/delete/list`；连续分配版最小文件系统跑通。埋伏笔：小文件占整块浪费、`MFS_MAX_FILE_BLOCKS=4` 上限、删除留孤块=碎片
- 第 4 课（已交付 ✅）：inode 重构——`struct mfs_inode`（size/nblocks/blocks[8]）、目录项瘦身 `name->inode`、`alloc_blocks` 不再要求连续；演示 big.txt `blocks 5 7` 不连续分配。真实 bug 教训：in_use 忘了置 1（inode 永远复用 0 号）、read_inode_data 不限制长度越界
- 第 5 课（已交付 ✅）：文件 API——`struct mfs_fd`（inode+offset+flags）、fd 表运行时不落盘；read 后 offset 前进、lseek 随机访问、write 现场分配新块使文件增长；与 Zephyr `fs_open/fs_read/...` 一一对应
- 第 6 课（已交付 ✅）：掉电一致性——坏顺序(先元数据后数据)损坏 / 好顺序(数据先写)漏块 / 日志 write-ahead + recover 回滚(undo) → 原子；布局 v6 块4=日志、data_start=5；`disk_arm_crash`+`power_off` 模拟断电。真实坑：改 inode 副本忘写回 g_itab；断电要让操作立即中止
- 第 7 课（下一课）：把 mfs 零件 ↔ FATFS(FAT表) / LittleFS(COW) / Zephyr `fs_*` 对照；在 Zephyr 里挂载 LittleFS；对应 OSTEP ch42 + LittleFS DESIGN.md
- 第 3 课：目录 + 第一个文件（`mfs_create/read/write/list`），最小文件系统跑通；对应 OSTEP ch39
- 第 4 课：inode 重构——分配策略从连续 → 索引（碎片、文件增长）；对应 FAT 表 / OSTEP ch40
- 第 5 课：文件 API（`open/read/write/close` + 偏移 offset）→ 直接对应 Zephyr `fs_*`
- 第 6 课：掉电一致性（模拟断电 → 日志/COW）→ 对应 LittleFS；对应 OSTEP ch42
- 第 7 课：把 mfs 每个零件对照 FATFS / LittleFS / Zephyr 真实 API（挂载 LittleFS 跑通）
- 第 8 课：实战——日志 / 配置存储落地
- 精读首选：OSTEP（原理）、LittleFS DESIGN.md（嵌入式）、Zephyr 官方 FS 文档
