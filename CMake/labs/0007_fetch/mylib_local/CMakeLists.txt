cmake_minimum_required(VERSION 3.16)
project(mylib_local C)

# 一个可被"拉取"的依赖：head-only 库，自带 CMakeLists.txt
add_library(mylib_local INTERFACE)
target_include_directories(mylib_local INTERFACE include)
