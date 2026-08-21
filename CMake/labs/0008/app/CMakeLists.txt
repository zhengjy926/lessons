add_executable(app main.c)
# BUG 1: 缺少 target_link_libraries(app PRIVATE utils)
# → app 没链接 utils，PUBLIC include 不传递，编译找不到 utils.h
