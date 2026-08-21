# 自定义 find_package 查找模块：FindMyLib.cmake
# find_package(MyLib) 会执行本文件（模块模式）。
# 任务：找到 mylib 的位置，并提供一个 IMPORTED target 给工程用（第 3 课 target 思维）。

# find_path：在候选路径里找 mylib.h，找到后路径存入 MYLIB_INCLUDE_DIR
find_path(MYLIB_INCLUDE_DIR mylib.h
    PATHS ${CMAKE_CURRENT_LIST_DIR}/../third_party/mylib/include
)

# 找不到就明确报错（REQUIRED 的语义）
if(NOT MYLIB_INCLUDE_DIR)
    message(FATAL_ERROR "MyLib: 找不到 mylib.h，请检查 third_party/mylib 路径")
endif()

# 现代做法：提供一个 IMPORTED INTERFACE target（名字 MyLib::MyLib）
# 这样消费方只需 target_link_libraries(xxx MyLib::MyLib)，include 路径自动传递
if(NOT TARGET MyLib::MyLib)
    add_library(MyLib::MyLib INTERFACE IMPORTED)
    set_target_properties(MyLib::MyLib PROPERTIES
        INTERFACE_INCLUDE_DIRECTORIES "${MYLIB_INCLUDE_DIR}"
    )
endif()

# find_package 约定的"结果变量"：找到即 TRUE（供 REQUIRED 判断）
set(MyLib_FOUND TRUE)
