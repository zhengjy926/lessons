#include <stdio.h>
#include "mylib.h"   /* 头文件在 third_party/ 里，靠 MyLib::MyLib 传递进来 */

int main(void) {
    printf("double(21) = %d\n", mylib_double(21));
    return 0;
}
