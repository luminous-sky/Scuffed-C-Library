#include "stdio.h"

#include <sys/syscall.h>
#include <unistd.h>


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
