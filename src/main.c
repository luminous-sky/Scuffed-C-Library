#include "stdio.h"

int main() {
    custom_printf("Hello, world!\n");
    custom_printf("256: %d\n", 256);

    char c = custom_getchar();
    custom_printf("%d\n", c);

    custom_printf("Input: ");

    char buf[256] = {"\0"};
    custom_fgets(buf, 256, stdin);

    custom_printf("Output: %s\n", buf);

    return 0;
}
