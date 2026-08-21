add_library(math_util STATIC src/math_util.c)          # 静态库 target
target_include_directories(math_util PUBLIC include)   # 头文件路径"公开"，可传递
