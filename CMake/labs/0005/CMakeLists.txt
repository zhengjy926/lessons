cmake_minimum_required(VERSION 3.16)
project(configured C)

# --- 可配置项（缓存变量 + option，回顾第 2/4 课）---
set(APP_VERSION "1.2.0" CACHE STRING "应用版本号")
option(ENABLE_EXTRA "启用扩展功能" ON)

# --- configure_file：把模板里 @VAR@ 替换成变量值，生成 config.h ---
# 发生在【配置期】；生成的 config.h 在构建目录里
configure_file(include/config.h.in ${CMAKE_CURRENT_BINARY_DIR}/config.h)

add_executable(configured src/main.c)

# 让 main.c 能找到【生成的】config.h（它在构建目录，不在源码目录）
target_include_directories(configured PRIVATE ${CMAKE_CURRENT_BINARY_DIR})

# 生成器表达式 $<> ：在【生成期】才求值，比 ${} 更晚
# APP_TARGET_FILE 的值要到"生成 build.ninja"时才填入（那时才知道目标文件名）
target_compile_definitions(configured PRIVATE
    APP_VERSION_STR="${APP_VERSION}"
    APP_TARGET_FILE="$<TARGET_FILE_NAME:configured>"
)
