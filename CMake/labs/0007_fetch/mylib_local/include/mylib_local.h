#ifndef MYLIB_LOCAL_H
#define MYLIB_LOCAL_H

/* 被 FetchContent 拉取的依赖库（演示用本地 git 仓库模拟远程） */
static inline int ml_triple(int x) {
    return x * 3;
}

#endif
