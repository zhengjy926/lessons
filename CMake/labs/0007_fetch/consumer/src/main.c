#include <stdio.h>
#include "mylib_local.h"   /* 这个头是 FetchContent 从"仓库"里拉下来的 */

int main(void) {
    printf("triple(14) = %d\n", ml_triple(14));
    return 0;
}
