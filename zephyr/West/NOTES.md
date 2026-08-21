# NOTES — West 教学工作区

## 用户偏好（承接 Kconfig / 工程搭建会话）
- 教学风格：**先原理后实操、概念讲解为主、配图示**；每课短、可快速完成
- 语言：中文讲解，技术术语保留英文
- 动手任务宜轻量：读清单 / 对照官方样例优先于立刻再拉一整份 Zephyr
- 环境：Windows；已有完整工作区 `D:\Zephyr\zephyrproject`（约 Zephyr 4.4.99）；应用工程在 `E:\zephyr_projects\zdyz_f407`

## 已知工程脉络（教学素材）
- 曾把应用仓 `west.yml` 留空，并在“是否再拉一份 Zephyr”上犹豫——最终选择复用本机工作区 + `BOARD_ROOT` / `ZEPHYR_EXTRA_MODULES`
- 目标形态接近官方 example-application（T2：应用当 manifest）
- 知识库已有 example-application 目录结构条目（含 `west.yml` 一句话职责）

## 授课提醒
- 先讲“购物清单 / 多仓锁定”心理模型，再落 YAML 字段
- 必须区分：**west project** ≠ **Zephyr module**（官方反复强调）
- T1（zephyr 是 manifest）vs T2（应用是 manifest）要尽早讲清——否则用户会重复初始化 / 双份源码
- 引用锚点：Basics + Manifests + Workspaces 三页 + example-application `west.yml`
- 使命已扩展日常命令（见 LR-0002）：清单课之后安排 `west build` → `west flash` 闭环；runner 细节保持浅层
