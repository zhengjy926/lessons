# 子目录自己的 CMakeLists.txt：演示"目录作用域"
message(STATUS "[sub] 能看到父目录的 ROOT_VAR = ${ROOT_VAR}")   # → 向下继承，能看到

set(SUB_VAR "来自子目录")
set(PUSHED "推到父目录" PARENT_SCOPE)   # 想往上传递必须 PARENT_SCOPE
