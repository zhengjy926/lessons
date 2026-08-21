cmake_minimum_required(VERSION 3.16)
project(stm32_hal_demo C ASM)

set(CHIP_FLAGS -mcpu=cortex-m4 -mthumb -mfpu=fpv4-sp-d16 -mfloat-abi=hard)

# ---- 模块开关：生成真实 HAL 的 stm32f4xx_hal_conf.h（ST 模块选择机制）----
option(HAL_GPIO_MODULE_ENABLED   "HAL GPIO 模块" ON)
option(HAL_CORTEX_MODULE_ENABLED "HAL Cortex 模块" ON)
option(HAL_FLASH_MODULE_ENABLED  "HAL Flash 模块" ON)
option(HAL_RCC_MODULE_ENABLED    "HAL RCC 模块" ON)
option(HAL_PWR_MODULE_ENABLED    "HAL PWR 模块" ON)
option(HAL_EXTI_MODULE_ENABLED   "HAL EXTI 模块" ON)

# ---- configure_file 生成真实 HAL 的 conf.h（模板基于 ST 官方 template）----
configure_file(
    Core/Inc/stm32f4xx_hal_conf.h.in
    ${CMAKE_CURRENT_BINARY_DIR}/stm32f4xx_hal_conf.h
)

# ---- 路径变量（真实 ST 仓库结构）----
set(CMSIS_CORE_INC  Drivers/CMSIS/Core/Include)
set(DEVICE_INC      Drivers/CMSIS/Device/ST/STM32F4xx/Include)
set(DEVICE_SRC      Drivers/CMSIS/Device/ST/STM32F4xx/Source)
set(HAL_INC         Drivers/STM32F4xx_HAL_Driver/Inc)
set(HAL_SRC         Drivers/STM32F4xx_HAL_Driver/Src)

# ---- HAL 库 target：编译【真实 ST HAL】源码（vendor 自官方仓库）----
add_library(stm32_hal STATIC
    ${HAL_SRC}/stm32f4xx_hal.c
    ${HAL_SRC}/stm32f4xx_hal_cortex.c
    ${HAL_SRC}/stm32f4xx_hal_gpio.c
    ${HAL_SRC}/stm32f4xx_hal_rcc.c
    ${HAL_SRC}/stm32f4xx_hal_rcc_ex.c
    ${HAL_SRC}/stm32f4xx_hal_flash.c
    ${HAL_SRC}/stm32f4xx_hal_flash_ex.c
    ${HAL_SRC}/stm32f4xx_hal_pwr.c
    ${HAL_SRC}/stm32f4xx_hal_pwr_ex.c
)
# include 目录 PUBLIC：HAL 头 + Legacy + CMSIS Core + Device + 生成的 conf.h
target_include_directories(stm32_hal PUBLIC
    ${HAL_INC}
    ${HAL_INC}/Legacy
    ${CMSIS_CORE_INC}
    ${DEVICE_INC}
    ${CMAKE_CURRENT_BINARY_DIR}
)
target_compile_definitions(stm32_hal PUBLIC STM32F407xx)   # 真实 stm32f4xx.h 靠它选 stm32f407xx.h
target_compile_options(stm32_hal PRIVATE ${CHIP_FLAGS})

# ---- 固件 target（ST 官方启动 + 系统初始化 + C 运行时桩 + 应用）----
add_executable(firmware
    ${DEVICE_SRC}/Templates/gcc/startup_stm32f407xx.s   # ST 官方启动文件
    ${DEVICE_SRC}/system_stm32f4xx.c                    # ST 官方系统初始化
    Core/Src/crt_stub.c                                 # __libc_init_array 桩（-nostdlib）
    Core/Src/main.c
)
target_include_directories(firmware PRIVATE
    Core/Inc
    ${HAL_INC}
    ${DEVICE_INC}
    ${CMAKE_CURRENT_BINARY_DIR}
)
target_compile_definitions(firmware PRIVATE STM32F407xx)
target_compile_options(firmware PRIVATE
    $<$<COMPILE_LANGUAGE:C>:-mcpu=cortex-m4 -mthumb -mfpu=fpv4-sp-d16 -mfloat-abi=hard -ffreestanding -nostdlib>)
target_link_options(firmware PRIVATE
    ${CHIP_FLAGS} -nostdlib -fuse-ld=lld
    -T ${CMAKE_CURRENT_SOURCE_DIR}/linker/STM32F407VGTx_FLASH.ld)

# 链接真实 HAL 库（PUBLIC 的 include/宏 自动传递）
target_link_libraries(firmware PRIVATE stm32_hal)

# 烧录文件双输出
add_custom_command(TARGET firmware POST_BUILD
    COMMAND ${CMAKE_OBJCOPY} -O binary $<TARGET_FILE:firmware> ${CMAKE_CURRENT_BINARY_DIR}/firmware.bin
    COMMAND ${CMAKE_OBJCOPY} -O ihex   $<TARGET_FILE:firmware> ${CMAKE_CURRENT_BINARY_DIR}/firmware.hex
    COMMENT "generate firmware.bin / firmware.hex"
)
