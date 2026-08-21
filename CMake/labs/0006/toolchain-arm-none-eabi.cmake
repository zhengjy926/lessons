# 交叉编译工具链：clang → ARM Cortex-M 裸机
# 通过 -DCMAKE_TOOLCHAIN_FILE=... 传入，在 project() 之前生效

set(CMAKE_SYSTEM_NAME Generic)             # 裸机：没有操作系统（别按 Linux/Windows 处理）
set(CMAKE_SYSTEM_PROCESSOR armv7-m)        # 目标处理器

set(CMAKE_C_COMPILER clang)                # 编译器用 clang（PATH 里的 LLVM clang）
set(CMAKE_C_COMPILER_TARGET arm-none-eabi) # clang 的 --target：交叉编译到 ARM 裸机
set(CMAKE_ASM_COMPILER clang)              # 汇编（startup.s）也用 clang

# 注意：CMAKE_C_COMPILER_TARGET 只对 C/C++ 生效，对 ASM 不生效，
# 所以汇编要显式给 --target + 芯片/指令集选项
set(CMAKE_ASM_FLAGS "--target=arm-none-eabi -mcpu=cortex-m4 -mthumb" CACHE STRING "" FORCE)

# 裸机没有可运行环境：把 CMake 的"试编译"改成静态库，
# 否则 CMake 会在配置期尝试链接一个可执行测试程序而失败
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)

# 工具（objcopy）显式指定，CMake 才不会去系统里乱找
set(CMAKE_OBJCOPY llvm-objcopy)

# 交叉编译模式下 CMake 不再搜宿主 PATH，所以宿主机工具（ninja）也要显式点名
set(CMAKE_MAKE_PROGRAM "C:/Users/zjy11/AppData/Local/Microsoft/WinGet/Links/ninja.exe" CACHE FILEPATH "" FORCE)
