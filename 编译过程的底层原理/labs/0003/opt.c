/* labs/0003/opt.c — 第 3 课（优化器）演示文件
   刻意设计的代码，分别触发多种优化：
   - scale():  v*4  →  强度削减（乘法换移位）
   - compute(): dead 变量是死代码，可被消除
   - main():   全常量实参 → 内联 + 常量传播后可能整个折叠 */
int scale(int v)
{
    return v * 4;          /* 乘法 → 后端变成左移 <<2 */
}

int compute(int a, int b)
{
    int c = a + b;         /* 可被常量传播 */
    int dead = a * 999;    /* 从未被使用：死代码 */
    (void)dead;
    return scale(c) + 1;
}

int main(void)
{
    return compute(10, 20);  /* 实参全是常量 */
}
