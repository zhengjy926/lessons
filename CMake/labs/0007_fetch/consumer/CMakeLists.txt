cmake_minimum_required(VERSION 3.16)
project(fetch_consumer C)

include(FetchContent)

# 声明"要从哪个 git 仓库拉取"
# 真实项目这里写 GitHub 地址，如 GIT_REPOSITORY https://github.com/xxx/lib.git
# 演示用本地 git 仓库（离线段），机制完全一致
FetchContent_Declare(
    mylib_local
    GIT_REPOSITORY ${CMAKE_CURRENT_SOURCE_DIR}/../mylib_local
    GIT_TAG main
)

# 拉取 + 在配置期把它 add_subdirectory 进来（依赖自带 CMakeLists.txt）
FetchContent_MakeAvailable(mylib_local)

add_executable(fetch_consumer src/main.c)
target_link_libraries(fetch_consumer PRIVATE mylib_local)
