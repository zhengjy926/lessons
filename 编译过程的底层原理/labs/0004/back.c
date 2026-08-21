/* labs/0004/back.c — 第 4 课（后端：从 IR 到 ARM 指令）演示文件
   - add5():  5 个参数 → AAPCS：前 4 个走 r0-r3，第 5 个走栈
   - caller(): 调用其他函数 → 栈帧要保存 lr；局部变量 → 寄存器分配
   - fact_tail(): 尾递归 → 尾调用优化，递归变循环 */
int add5(int a, int b, int c, int d, int e)
{
    return a + b + c + d + e;
}

int caller(int x)
{
    int local = x * 2;                     /* 局部变量：寄存器分配对象 */
    return add5(local, 1, 2, 3, 4) + local;
}

unsigned int fact_tail(unsigned int n, unsigned int acc)
{
    if (n == 0)
        return acc;
    return fact_tail(n - 1, acc * n);      /* 尾调用：结果直接返回 */
}
