# Input 子系统 Resources

## Knowledge

- [Zephyr Docs · Input](https://docs.zephyrproject.org/latest/services/input/index.html)
  官方总览：`input_event`、驱动侧 `input_report*`、应用侧 `INPUT_CALLBACK_DEFINE`、同步/线程模式、通用驱动列表（含 `gpio-keys`）。第 1 课主读物。
- [Zephyr API · Input interface](https://docs.zephyrproject.org/latest/doxygen/html/group__input__interface.html)
  `struct input_event`、`input_report_key`、`INPUT_CALLBACK_DEFINE` 参数语义。写回调时查。
- [Binding · gpio-keys](https://docs.zephyrproject.org/latest/build/dts/api/bindings/input/gpio-keys.html)
  DT 如何描述一组 GPIO 按键：`gpios`、`zephyr,code`、消抖 `debounce-interval-ms`、`polling-mode`。写板级节点时必读。本机对照：`dts/bindings/input/gpio-keys.yaml`（`include` 拉入 `base/base.yaml`、`wuc/wuc-device.yaml`）。
- [Sample · Button](https://docs.zephyrproject.org/latest/samples/basic/button/README.html)
  官方按键示例：板需有能产生 KEY 事件的节点（通常 `gpio-keys`）；应用用 Input API 打印按压。对照 `samples/basic/button/src/main.c`。
- [Sample · Input dump](https://docs.zephyrproject.org/latest/samples/subsys/input/input_dump/README.html)
  打开 `CONFIG_INPUT` + `CONFIG_INPUT_EVENT_DUMP` 打印全部输入事件；验证「硬件 → 子系统」时最快的探针。
- [Source · input_gpio_keys.c](https://github.com/zephyrproject-rtos/zephyr/blob/main/drivers/input/input_gpio_keys.c)
  `gpio-keys` 驱动实现：DT 子节点 → GPIO 配置 → 消抖 → `input_report_key`。深入驱动路径时读。
- [Header · input-event-codes.h](https://github.com/zephyrproject-rtos/zephyr/blob/main/include/zephyr/dt-bindings/input/input-event-codes.h)
  `INPUT_KEY_*` / `INPUT_EV_*` 等事件码定义；DT 里 `zephyr,code` 与回调里 `evt->code` 的共同词典。
- [Binding · zephyr,input-longpress](https://docs.zephyrproject.org/latest/build/dts/api/bindings/input/zephyr%2Cinput-longpress.html)
  伪设备：听原始键码，产出 short-codes / long-codes；含示例事件时间线。第 4 课主读物之一。
- [Binding · zephyr,input-double-tap](https://docs.zephyrproject.org/latest/build/dts/api/bindings/input/zephyr%2Cinput-double-tap.html)
  伪设备：窗口内两次按下产出 double-tap-codes；无 short-codes。第 4 课对照。
- [Source · input_longpress.c](https://github.com/zephyrproject-rtos/zephyr/blob/main/subsys/input/input_longpress.c) /
  [input_double_tap.c](https://github.com/zephyrproject-rtos/zephyr/blob/main/subsys/input/input_double_tap.c)
  定时器与 `input_report_key` 再抛逻辑；深入「伪设备如何叠在总线上」时读。
- [Article: Handling Button Press, Longpress, and Double-Tap — Golioth](https://blog.golioth.io/handling-button-press-longpress-and-double-tap-with-the-zephyr-input-subsystem/)
  用伪设备指针做 `INPUT_CALLBACK_DEFINE` 设备过滤的完整范例。第 5 课主读物之一。
- [Zephyr Docs · Buzzer](https://docs.zephyrproject.org/latest/hardware/peripherals/buzzer.html)
  `buzzer_beep` / `buzzer_stop`；`gpio-buzzer` 与 PWM 后端差别。按键联动蜂鸣时查。本机对照：`dts/bindings/buzzer/gpio-buzzer.yaml`、`include/zephyr/drivers/buzzer.h`。
- [Sample · Blinky](https://docs.zephyrproject.org/latest/samples/basic/blinky/README.html) /
  [GPIO](https://docs.zephyrproject.org/latest/hardware/peripherals/gpio.html)
  输出侧 `gpio_dt_spec` / LED 习惯用法；与 Input 正交。用户工程走 LED API（`led_on_dt`）亦可。

## Gaps

- 触摸按键 PA5：电容触摸前端驱动选型待硬件细节（数字触点 vs I2C/专用控制器）确认后再补；汇入总线模型已在第 5 课讲清。

## Related board (对照用)

- [Source · black_f407zg_pro.dts](https://github.com/zephyrproject-rtos/zephyr/blob/main/boards/others/black_f407zg_pro/black_f407zg_pro.dts)
  同系列 F407ZG：LED 同在 PF9/PF10；含 `gpio-keys` 与 PA0 `GPIO_ACTIVE_HIGH` 写法。抄结构、填用户自己的 PE4/PE3/PE2/PA0。

## Wisdom (Communities)

- [Zephyr Discord](https://zephyrproject.org/community/)
  官方社区。用于：按键无事件、消抖异常、`zephyr,code` 与回调对不上。
- [Zephyr GitHub Discussions](https://github.com/zephyrproject-rtos/zephyr/discussions)
  异步深挖；可检索历史 Input / gpio-keys 问题。
