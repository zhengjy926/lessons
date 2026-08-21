# 交叉编译工具链：clang → STM32F407 (Cortex-M4F) 裸机
set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_SYSTEM_PROCESSOR cortex-m4)

set(CMAKE_C_COMPILER clang)
set(CMAKE_C_COMPILER_TARGET arm-none-eabi)
set(CMAKE_ASM_COMPILER clang)

set(CMAKE_ASM_FLAGS "--target=arm-none-eabi -mcpu=cortex-m4 -mthumb" CACHE STRING "" FORCE)

set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)

set(CMAKE_OBJCOPY llvm-objcopy)

set(CMAKE_MAKE_PROGRAM "C:/Users/zjy11/AppData/Local/Microsoft/WinGet/Links/ninja.exe" CACHE FILEPATH "" FORCE)
