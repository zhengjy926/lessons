# 文件系统 Resources

## Knowledge

### 原理地基（OSTEP —— 免费开源操作系统教材，权威、通俗、配图）
- [OSTEP · Ch.37 Hard Disk Drives](https://pages.cs.wisc.edu/~remzi/OSTEP/disk.pdf)
  真实磁盘为什么按"块/扇区"读写：CHS、寻道、扇区与块。第 1 课"为什么必须按块读写"的权威出处。
- [OSTEP · Ch.39 Files and Directories](https://pages.cs.wisc.edu/~remzi/OSTEP/file-intro.pdf)
  文件与目录的抽象：持久存储为什么需要"文件"。第 3 课（第一个文件）的地基。
- [OSTEP · Ch.40 File System Implementation](https://pages.cs.wisc.edu/~remzi/OSTEP/file-implementation.pdf)
  inode、数据块、分配策略、目录、超级块的完整讲解。第 4 课（inode 重构）核心精读。
- [OSTEP · Ch.42 FSCK and Journaling](https://pages.cs.wisc.edu/~remzi/OSTEP/file-journaling.pdf)
  崩溃一致性问题：为什么掉电会坏文件、fsck 和日志怎么修。第 6 课（掉电一致性）核心。
- [OSTEP · Ch.44 Flash-based SSDs](https://pages.cs.wisc.edu/~remzi/OSTEP/ssd.pdf)
  Flash 物理：页/擦除块、磨损、FTL。第 2 课（Flash 物理层）精读首选。

### 嵌入式存储（一手来源）
- [LittleFS（README）](https://github.com/littlefs-project/littlefs)
  掉电安全 + 磨损均衡的嵌入式文件系统，官方定位与设计概览。第 6~7 课对照精读。
- [LittleFS · DESIGN.md](https://github.com/littlefs-project/littlefs/blob/master/DESIGN.md)
  小日志 + copy-on-write 的深入设计笔记。第 6~7 课把 mfs 对照到真实系统的首选深读。
- [FatFs（ChaN 官网）](http://elm-chan.org/fsw/ff/00index_e.html)
  FAT 的轻量 C 实现，SD 卡兼容 PC 的标准选择。第 6 课与 LittleFS 对照。
- [Zephyr · File System 文档](https://docs.zephyrproject.org/latest/services/storage/file_system/index.html)
  Zephyr `fs_*` API、挂载、LittleFS 接线。第 7 课动手依据。
- [Zephyr 样例 · samples/subsys/fs/littlefs](https://github.com/zephyrproject-rtos/zephyr/tree/main/samples/subsys/fs/littlefs)
  Zephyr 里挂载 LittleFS 的最小样例（`FS_LITTLEFS_DECLARE_DEFAULT_CONFIG` + `fs_mount`）。第 7 课实战素材。
- [Zephyr 样例 · samples/subsys/fs/fs_sample](https://github.com/zephyrproject-rtos/zephyr/tree/main/samples/subsys/fs/fs_sample)
  SD 卡 + FAT 的样例（`FS_FATFS` + `fs_mount`）。第 7~8 课实战素材。

## Gaps

- 中文、**从零手写迷你文件系统**、按"代码演进"讲解的系统教程稀缺——本工作区自建（`mfs`，第 1~6 课）。
- 官方文档对"嵌入式怎么选型（FATFS vs LittleFS）"没有给决策表；第 6 课用 mfs 的零件对照补。

## Wisdom (Communities)

- [Zephyr Discord](https://zephyrproject.org/community/)
  官方 Discord。用于：Zephyr 里 `fs_mount` 失败、LittleFS 分区 / flash_area 对不上。
- [littlefs 讨论区（GitHub Discussions）](https://github.com/littlefs-project/littlefs/discussions)
  嵌入式文件系统问题的高质量问答地。
- [r/embedded (Reddit)](https://www.reddit.com/r/embedded/)
  嵌入式存储 / FATFS / LittleFS 的工程经验交流。用户偏好原则优先；若用户不想加社区，尊重其选择。
