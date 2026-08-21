/* labs/0005/helper.c — 第 5 课（ELF 解剖）演示：被 app.c 引用的"提供方" */
int g_shared = 5;          /* 已初始化全局变量 → 进 .data，GLOBAL 符号 */
static int s_priv;         /* static 全局 → 只在本文件可见，LOCAL 符号 */

int helper(int x)
{
    return x * g_shared;
}
