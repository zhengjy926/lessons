# NOTES.md — 教学便签

## 用户偏好
- 语言：中文（技术术语保留英文原词）
- 嵌入式软件工程师，工具链：Keil/Arm Compiler（armclang）+ LLVM clang + MinGW gcc；已掌握预处理、静态链接、CMake、ARMv7-M
- 每课要短、可快速完成；喜欢动手实操（真实命令），不要纯理论
- Windows 环境（有 WSL Ubuntu）；shell 是 PowerShell 5.1

## 环境事实（已验证）
- `clang`：`D:\DevTools\LLVM\bin\clang.exe`，可用 `--target=arm-none-eabi -mcpu=cortex-m4 -mthumb -c` 产出真 `elf32-littlearm`（无许可证）
- `gcc`（MinGW）：`D:\Program Files (x86)\mingw64\bin\gcc.exe`
- `armclang`：`D:\Arm\ArmCompilerforEmbedded6.24\bin\`，但**许可证未配置**（`ARMLMD_LICENSE_FILE` 未设），当前不可用
- WSL：Ubuntu 可用

## 工作区约定
- 课程 HTML 在 `lessons/`（编号 `NNNN-名字.html`）
- 参考文档在 `reference/`（编译流水线地图、术语表）
- 可复用组件在 `assets/`（样式 `course.css`、测验 `quiz.js`）
- 动手练习的示例代码在 `labs/NNNN/`（课程编号对齐）
- 学习记录在 `learning-records/`
