/* labs/0005/app.c — 第 5 课（ELF 解剖）演示：引用别的文件符号的"使用方"
   编译成 app.o 后，符号表里会有 UND（未定义）的 helper 和 g_shared，
   重定位表里会有对应的"欠账"条目。 */
extern int g_shared;       /* 来自 helper.c */
int helper(int);           /* 来自 helper.c */

int app_main(int v)
{
    return helper(v) + g_shared;
}
