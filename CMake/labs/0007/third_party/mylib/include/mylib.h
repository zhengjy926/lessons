#ifndef MYLIB_H
#define MYLIB_H

/* 模拟"第三方库"：纯头文件实现（嵌入式里很多 SDK/驱动就是这样提供的） */
static inline int mylib_double(int x) {
    return x * 2;
}

#endif
