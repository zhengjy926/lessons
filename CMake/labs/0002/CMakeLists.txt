cmake_minimum_required(VERSION 3.16)
project(variables C)

set(APP_NAME "demo")
set(MY_NAME "world")

# ========== 1. 普通变量 + 静态解引用 ==========
# ${A} 在"读到这一行时"就被替换成当时的值，不是最后执行时
set(A "hello")
set(B "${A} world")     # ← 读这行时 A 还是 "hello"
set(A "changed")
message(STATUS "B = ${B}")          # → B = hello world
message(STATUS "A = ${A}")          # → A = changed

# ========== 2. 一切皆字符串 ==========
set(SOURCES main.c)
message(STATUS "SOURCES = ${SOURCES}")

# ========== 3. 缓存变量（跨配置期保留在 CMakeCache.txt）==========
set(BUILD_MODE "debug" CACHE STRING "构建模式 debug/release")
message(STATUS "BUILD_MODE = ${BUILD_MODE}")

if(BUILD_MODE STREQUAL "release")
  message(STATUS "→ 发布模式（占位：以后会加优化选项）")
else()
  message(STATUS "→ 非发布模式")
endif()

# ========== 4. 函数作用域 ==========
function(make_greeting OUT_VAR)
  set(${OUT_VAR} "你好，${MY_NAME}！" PARENT_SCOPE)   # 写到父作用域
endfunction()

make_greeting(GREETING)
message(STATUS "GREETING = ${GREETING}")     # → 有值（PARENT_SCOPE 传出来）

function(try_leak)
  set(LEAKED "函数内变量")
endfunction()
try_leak()
message(STATUS "LEAKED = '${LEAKED}'")       # → 空（函数内变量不泄漏）

# ========== 5. 目录作用域 ==========
set(ROOT_VAR "来自根目录")
message(STATUS "[root] ROOT_VAR = ${ROOT_VAR}")
add_subdirectory(sub)
message(STATUS "[root] SUB_VAR = '${SUB_VAR}'")   # → 空（子目录变量不往上冒）
message(STATUS "[root] PUSHED = '${PUSHED}'")     # → 有值（子目录用 PARENT_SCOPE 推上来的）

add_executable(${APP_NAME} main.c)
