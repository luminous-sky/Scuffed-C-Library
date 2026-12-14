#include "stdio.h"

int main() {
    custom_printf("Hello, world!\n");
    custom_printf("256: %d\n", 256);
    custom_printf("2.718281: %f\n", 2.7182818);

    custom_printf("Character Input: ");
    char c = custom_getchar();
    custom_printf("%d\n", c);


    custom_printf("Input: ");

    char buf[256] = {"\0"};
    custom_fgets(buf, 256, custom_stdin);

    custom_printf("Output: %s\n", buf);


    int num = 0;
    custom_printf("Number Input: ");
    custom_scanf("%d", &num);
    custom_printf("Number Output: %d\n", num);

    float decimal = 0.0;
    custom_printf("Decimal/Float Input: ");
    custom_scanf("%f", &decimal);
    custom_printf("%f\n", decimal);

    return 0;
}
