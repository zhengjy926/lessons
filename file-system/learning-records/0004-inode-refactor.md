# 0004 — 第 4 课交付：inode 重构（连续 → 索引，碎片）

第 4 课《inode 重构：让文件散着放》已交付。用户理解：连续分配的三个坑（不能增长 / 找不到连续块 / 孤块碎片）→ 把"数据块列表"从目录项分离进 `struct mfs_inode`，目录项瘦身为 `name -> inode 号`；`alloc_blocks` 不再要求连续。**核心演示**：删除 b.txt 留孤块后，big.txt 用 inode 1 分配到不连续的 `blocks 5 7`（块 6 被 c.txt 占），第 3 课连续分配在这里必失败。

**Evidence**：`labs/0004` 编译运行通过，输出与上述一致（a=inode0/blk4、b=inode1/blk5、c=inode2/blk6 → 删 b → big=inode1/blk5,7 → 读回 32 字节正确）。编写时踩到并修复两个真实 bug，已作为教学点写入课程：① `in.in_use` 未置 1 导致 inode 永远复用 0 号；② `read_inode_data` 不限制读取长度导致越界写（改成带 `want` 上限）。

**Implications**：
- inode 表固定 24 个、`blocks[8]` 直接索引——真实系统用间接索引扩展，留给第 7 课对照 FAT/LittleFS 时展开。
- "inode 复用"（b.txt 删后 big.txt 拿到 inode 1）已验证，可作为后续讲解 inode 位图/回收的素材。
- 下一课：文件 API（`open/read/write/close` + offset），对应 POSIX 与 Zephyr `fs_*`。
