# 调用根目录定义的函数创建 target，自动获得 -Wall -Wextra（若 ENABLE_WARNINGS=ON）
make_app(app main.c)
target_link_libraries(app PRIVATE math_util)
