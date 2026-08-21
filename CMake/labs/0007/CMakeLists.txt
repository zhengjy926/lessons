cmake_minimum_required(VERSION 3.16)
project(consumer C)

# 让 find_package(MyLib) 知道去哪找我们的 FindMyLib.cmake
list(PREPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")

# 查找 MyLib（模块模式）：执行 cmake/FindMyLib.cmake，
# 成功后你会得到一个 imported target：MyLib::MyLib
find_package(MyLib REQUIRED)

add_executable(consumer src/main.c)
# 链接依赖：第 3 课的 target 传递依赖——include 路径自动传递过来
target_link_libraries(consumer PRIVATE MyLib::MyLib)
