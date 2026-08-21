# gpio-keys binding 属性深挖

对话追问已并入第 2 课 §3/§5/§6 与参考 02：

- `polling-mode` 不写 → boolean false → 中断模式
- `debounce-interval-ms` 默认 30；中断=消抖等待，轮询=轮询周期（非仅 polling 有用）
- `zephyr,code` 在 yaml 未 required，但 `input_gpio_keys` 有 BUILD_ASSERT；走 Input 必须写
- 中断/轮询混用：拆两个 `gpio-keys` 父节点，不能按子键混用
- `include: base.yaml` → `dts/bindings/base/base.yaml`；`wuc-device.yaml` → `dts/bindings/wuc/wuc-device.yaml`
