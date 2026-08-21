/* labs/0006/gc.c — --gc-sections 演示：一个"没人调用"的函数 */
int used_func(int x)   { return x + 1; }     /* main 调用 → 应保留 */
int unused_func(int x) { return x * 999; }   /* 没人调用 → 可被删掉 */

int main(void)
{
    return used_func(1);
}
