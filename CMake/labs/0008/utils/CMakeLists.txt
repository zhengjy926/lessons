add_library(utils STATIC)                          # BUG 2: 空库，漏了 src/utils.c（配置期报 No SOURCES）
target_include_directories(utils PUBLIC include)   # 这个是对的（PUBLIC）
