#include "stdio.h"

#include <sys/syscall.h>

__attribute__((naked)) void _start() {
    asm volatile (
        "xor %ebp, %ebp\n"
        "mov (%rsp), %rdi\n"
        "lea 8(%rsp), %rsi\n"
        "and $-16, %rsp\n"
        "call main\n"
        "mov %rax, %rdi\n"
        "call exit"
    );
}


__attribute__((noreturn)) void exit(int status) {
    asm volatile (
        "syscall"
        :
        : "a" (__NR_exit), "D" (status)
        : "rcx", "r11", "memory"
    );
}


int main() {
    custom_printf("Hello, world!\n");
    custom_printf("256: %d\n", 256);

    return 0;
}
