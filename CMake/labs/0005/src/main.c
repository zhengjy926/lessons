#include <stdio.h>
#include "config.h"   /* 这个头是 CMake 生成的！ */

int main(void) {
    printf("app name : %s\n", APP_NAME);
    printf("app ver  : %s\n", APP_VERSION);
#ifdef ENABLE_EXTRA
    printf("extra    : ON\n");
#else
    printf("extra    : OFF\n");
#endif
    printf("file     : %s\n", APP_TARGET_FILE);   /* 生成期才填好的值 */
    return 0;
}
