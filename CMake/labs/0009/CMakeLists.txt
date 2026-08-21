cmake_minimum_required(VERSION 3.16)
project(stm32_f407 C ASM)

# 芯片参数（列表，用于链接）
set(CHIP_FLAGS -mcpu=cortex-m4 -mthumb -mfpu=fpv4-sp-d16 -mfloat-abi=hard)

# 固件 target：启动 + 系统初始化 + 应用
add_executable(firmware
    startup/startup_stm32f407xx.s
    Core/Src/main.c
    Core/Src/system_stm32f4xx.c
)

target_include_directories(firmware PRIVATE Core/Inc)

# 编译：C 专属选项内联成单字符串（列表放进 $<> 会被压成一个参数——这是坑）
target_compile_options(firmware PRIVATE
    $<$<COMPILE_LANGUAGE:C>:-mcpu=cortex-m4 -mthumb -mfpu=fpv4-sp-d16 -mfloat-abi=hard -ffreestanding -nostdlib>)

target_link_options(firmware PRIVATE
    ${CHIP_FLAGS} -nostdlib -fuse-ld=lld
    -T ${CMAKE_CURRENT_SOURCE_DIR}/linker/STM32F407VGTx_FLASH.ld)

# 烧录文件双输出：.bin（纯数据，偏移烧录用）+ .hex（带地址，ST-Link 常用）
add_custom_command(TARGET firmware POST_BUILD
    COMMAND ${CMAKE_OBJCOPY} -O binary $<TARGET_FILE:firmware> ${CMAKE_CURRENT_BINARY_DIR}/firmware.bin
    COMMAND ${CMAKE_OBJCOPY} -O ihex   $<TARGET_FILE:firmware> ${CMAKE_CURRENT_BINARY_DIR}/firmware.hex
    COMMENT "生成 firmware.bin / firmware.hex"
)
