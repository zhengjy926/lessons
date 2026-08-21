/* crt_stub.c —— -nostdlib 下补齐 C 运行时需要的桩函数
   真实工程在去掉标准库启动代码时常需要它。 */
void __libc_init_array(void) {
    /* 无 C++ 全局构造器需要跑 */
}
