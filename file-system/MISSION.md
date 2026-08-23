# Mission: 文件系统（从零手写迷你文件系统）

## Why
我在做嵌入式产品工程（STM32F407，裸机/HAL + Zephyr），但"把数据落到存储上"（SD 卡日志、Flash 掉电保存配置）对我来说还是黑盒。我要用"在 PC 上模拟一块磁盘、从零手写一个迷你文件系统"的方式，把文件系统从"调 API 碰运气"变成"自己一行行写出来过、知道每行代码为什么存在"的能力，最终能看懂并用对 FATFS / LittleFS / Zephyr `fs_*` API。

## Success looks like
- 能在 PC 上用 C 从零写出一个可运行的迷你文件系统（`mfs`），并讲清每一层的设计思想
- 能解释 **块设备 / 文件系统 / 文件 API** 三层关系，以及"一个文件如何被拆成块存下来"（分配策略）
- 知道 Flash 的物理约束（不可原地覆盖、擦除块、磨损、掉电）为什么催生了 LittleFS 这类设计
- 能把 `mfs` 的每个零件对应到 FATFS 的 FAT 表、LittleFS 的 COW、Zephyr 的 `fs_*` API
- 能在 Zephyr 里用 `fs_*` API 挂载 LittleFS，做日志 / 配置存储

## Constraints
- 文件系统完全零基础；有 C 基础
- 教学风格：**更偏原理 + 通俗易懂 + 一步一步看代码演进**（遇问题 → 想设计 → 改一小段代码 → 跑起来验证）
- 中文讲解，技术术语保留英文；代码中的字符串/输出用英文，注释可用中文
- 平台：先在 PC 上跑模拟磁盘（迭代快），再落到 STM32 裸机 + Zephyr
- 环境：Windows；MinGW gcc 8.1.0 / LLVM clang 22.1.0 可编译 C

## Out of scope
- 不追 Linux 完整 VFS / ext4 细节（概念会用到，细节不深入）
- 不做 PC 端文件系统（NTFS / exFAT）逆向
- 不写商业级文件系统（`mfs` 只求讲清原理）
