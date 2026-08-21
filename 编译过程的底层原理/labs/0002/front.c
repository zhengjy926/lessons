/* labs/0002/front.c — 第 2 课（编译器前端）专用演示文件
   刻意不 #include 任何头文件，让 token / AST / LLVM IR 都短而清晰 */
typedef unsigned int u32;

u32 compute(u32 raw)
{
    return raw * 3 + 1;
}
