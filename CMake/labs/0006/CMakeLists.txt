cmake_minimum_required(VERSION 3.16)
project(firmware C ASM)

# 固件：Cortex-M4 裸机可执行文件（无操作系统、无标准库）
add_executable(firmware
    startup.s      # 向量表 + Reset_Handler（裸机入口）
    src/main.c
)

# 编译：Cortex-M4 + Thumb；裸机不需要标准库启动代码
# $<$<COMPILE_LANGUAGE:C>:...> 生成器表达式：这些选项只给 C 源文件，不污染 ASM
target_compile_options(firmware PRIVATE
    $<$<COMPILE_LANGUAGE:C>:-mcpu=cortex-m4 -mthumb -ffreestanding -nostdlib>
)

# 链接：用 clang 驱动 lld，按 linker.ld 的布局把代码/数据放到 Flash/RAM
target_link_options(firmware PRIVATE
    -nostdlib
    -fuse-ld=lld
    -T ${CMAKE_CURRENT_SOURCE_DIR}/linker.ld
)

# 烧录文件：构建后自动 objcopy 出 .bin（回顾编译原理课 0007）
add_custom_command(TARGET firmware POST_BUILD
    COMMAND ${CMAKE_OBJCOPY} -O binary $<TARGET_FILE:firmware> ${CMAKE_CURRENT_BINARY_DIR}/firmware.bin
    COMMENT "生成 firmware.bin"
)
