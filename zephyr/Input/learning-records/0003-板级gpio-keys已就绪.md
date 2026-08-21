# 板级 gpio-keys 已进合并树

用户已在 my_stm32f407zg.dts 写入四键（含 input-event-codes.h、PULL 与 ACTIVE 标志）；合并产物 zephyr.dts 可见 gpio_keys 与 zephyr,code。aliases 使用 key0–key3（非 sw0）。下一课聚焦应用侧 CONFIG_INPUT + INPUT_CALLBACK_DEFINE 打日志闭环。
