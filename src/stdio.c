#include "stdio.h"

#include <sys/syscall.h>
#include <unistd.h>
#include <stdarg.h>


int custom_strlen(const char *str) {
    const char *cur = str;
    while (*cur) cur++;

    return (cur - str);
}


long custom_write(int fd, const char *str, int len) {
    long result;

    asm volatile (
        "syscall"
        : "=a" (result)
        : "a" (__NR_write), "D" (fd), "S" (str), "d" (len)
        : "rcx", "r11", "memory"
    );

    return result;
}

void custom_puts(const char *str) {
    custom_write(STDOUT_FILENO, str, custom_strlen(str));
    custom_write(STDOUT_FILENO, "\n", 1);
}


const char *next_printf_token(const char *str) {
    while (*str && *str != '%') str++;
    return str;
}

void custom_printf(const char *str, ...) {
    const char *cur = str;
    const char *token = str;

    while (*cur) {
        token = next_printf_token(cur);

        custom_write(STDOUT_FILENO, cur, token-cur);

        if (*token == '\0') break;
        cur = token+1;
    };
}
