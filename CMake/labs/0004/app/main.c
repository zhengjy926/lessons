#include <stdio.h>
#include "math_util.h"

int main(void) {
    int unused_thing = 7;   /* 故意的：开启 -Wall 时会被警告 */
    printf("org: %d\n", add_one(41));
    return 0;
}
