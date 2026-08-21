#include <stdio.h>
#include "math_util.h"   /* 没配任何 include 路径，却找得到——这就是传递依赖 */

int main(void) {
    printf("41 + 1 = %d\n", add_one(41));
    return 0;
}
