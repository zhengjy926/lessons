add_executable(app main.c)
target_link_libraries(app PRIVATE math_util)   # 关键：只写这一行，include 路径自动来
