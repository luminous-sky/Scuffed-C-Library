#include "stdio.h"

#include <unistd.h>


int custom_strlen(const char *str) {
    const char *cur = str;
    while (*cur) cur++;

    return (cur - str);
}

void custom_puts(const char *str) {
    write(STDOUT_FILENO, str, custom_strlen(str));
    write(STDOUT_FILENO, "\n", 1);
}
