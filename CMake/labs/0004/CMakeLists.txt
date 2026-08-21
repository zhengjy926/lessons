cmake_minimum_required(VERSION 3.16)
project(org C)

# 布尔缓存开关（option = 一个 BOOL 缓存变量，第 5 课细讲）
option(ENABLE_WARNINGS "开启编译器警告" ON)

# 可复用函数：创建"应用"可执行文件 target
# 在根目录定义，之后 add_subdirectory 的子目录都能用它（父定义的函数子可见）
# 用法：make_app(名字 源文件...)
function(make_app NAME)
  add_executable(${NAME} ${ARGN})          # ${ARGN} = 除 NAME 外的所有参数（源文件）
  if(ENABLE_WARNINGS)
    target_compile_options(${NAME} PRIVATE -Wall -Wextra)
  endif()
endfunction()

add_subdirectory(math_util)
add_subdirectory(app)
