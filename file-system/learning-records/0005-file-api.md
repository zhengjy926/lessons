# 0005 — 第 5 课交付：文件 API（open/read/write/lseek/close + offset）

第 5 课《文件 API：open / read / write / close 与偏移》已交付。用户理解了：fd = inode + offset + flags，offset 是"一次打开"的属性而非文件的属性；`mfs_read` 读完 offset 前进、`mfs_lseek` 随机访问、`mfs_write` 遇块不够现场分配使文件增长。fd 表是运行时内存状态、不落盘（与真实 OS 一致）。本课接口与 Zephyr `fs_open/fs_read/fs_write/fs_lseek/fs_close` 一一对应。

**Evidence**：`labs/0005` 编译运行通过：顺序读（read1 0123456789 → read2 ABCDEFGHIJ）、lseek 回 0、双 fd 独立偏移（fd0@4 → 4567、fd1@20 → KLMN）、追加 -tail（36→41 字节）、5000 字节跨块追加（41→5041 字节，blocks 4→4 5，第 5 块在 write 中现场分配）。

**Implications**：
- "write 现场分配新块使文件增长"是第 4 课 inode 重构的直接回报，已验证。
- 双 fd 独立 offset 是"为什么 offset 属于会话而非文件"的实证，可复用于讲解 POSIX 行为。
- 下一课：掉电一致性（模拟写一半断电 → 日志/COW），直接通向 LittleFS 设计动机；对应 OSTEP ch42。
