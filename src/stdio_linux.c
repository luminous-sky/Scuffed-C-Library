#include "stdio.h"
#include "stdio_linux.h"

#include <sys/syscall.h>
#include <unistd.h>
#include <stdarg.h>

#include "num_to_str.h"

// Exported variables
CUSTOM_FILE stdinStack = {STDIN_FILENO};
CUSTOM_FILE *custom_stdin = &stdinStack;

CUSTOM_FILE stdoutStack = {STDOUT_FILENO};
CUSTOM_FILE *custom_stdout = &stdoutStack;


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

const char *write_printf_token(const char *token, va_list args) {
    // Token should start with a '%' character
    token++;

    int offset = 0;
    char buf[32];

    switch (*token) {
        // int format
        case 'd': {
            int arg = va_arg(args, int);
            int len = custom_itoa(arg, buf);
            custom_write(STDOUT_FILENO, buf, len);

            offset = 1;
            break;
        }

        // float format
        case 'f': {
            double arg = va_arg(args, double);
            int len = custom_ftoa(arg, buf);
            custom_write(STDOUT_FILENO, buf, len);

            offset = 1;
            break;
        }

        // char format
        case 'c': {
            char arg = (char) va_arg(args, int);
            custom_write(STDOUT_FILENO, &arg, 1);
            
            offset = 1;
            break;
        }

        // string format
        case 's': {
            const char *arg = va_arg(args, const char *);
            int len = custom_strlen(arg);
            custom_write(STDOUT_FILENO, arg, len);

            offset = 1;
            break;
        }
    }

    return (token + offset);
}

void custom_printf(const char *str, ...) {
    va_list args = {};
    va_start(args, str);

    const char *cur = str;
    const char *token = str;

    while (*cur) {
        token = next_printf_token(cur);

        custom_write(STDOUT_FILENO, cur, token-cur);
        if (*token == '\0') break;

        token = write_printf_token(token, args);
        cur = token;
    };

    va_end(args);
}


long custom_read(int fd, const char *buf, int len) {
    long result;

    asm volatile (
        "syscall"
        : "=a" (result)
        : "a" (__NR_read), "D" (fd), "S" (buf), "d" (len)
        : "rcx", "r11", "memory"
    );

    return result;
}

void flush_buffer(int fd) {
    char buf[1] = {'\0'};

    do {
        custom_read(fd, buf, 1);
    } while (buf[0] != '\0' && buf[0] != '\n');
}

char custom_getchar() {
    char buf[1] = {'\0'};
    custom_read(STDIN_FILENO, buf, 1);

    // Clear additional input
    if (buf[0] != '\0' && buf[0] != '\n') {
        flush_buffer(STDIN_FILENO);
    }

    return buf[0];
}

char *custom_fgets(char *buf, int size, CUSTOM_FILE *stream) {
    if (stream -> fd < 0) return NULL;

    int read = custom_read(stream -> fd, buf, size-1);

    // Clear additional input
    if (buf[read-1] != '\n' && buf[read-1] != '\0') {
        flush_buffer(stream -> fd);
    }
    buf[read-1] = '\0';

    return buf;
}

const char *read_scanf_token(const char *token, va_list args) {
    // Token should start with a '%' character
    token++;

    // On an invalid character, offset is set to -1 to stop scanf parsing
    int offset = 0;

    switch (*token) {
        // int format
        case 'd': {
            int *arg = va_arg(args, int *);

            int sign = 1;
            unsigned int res = 0;

            char buf = '\0';
            custom_read(STDIN_FILENO, &buf, 1);
            
            // Initial sign
            if (buf == '-') {
                sign = -1;
                custom_read(STDIN_FILENO, &buf, 1);
            } else if (buf == '+') {
                custom_read(STDIN_FILENO, &buf, 1);
            }

            while (buf != '\n' && buf != '\0') {
                if (buf < '0' || buf > '9') {
                    offset = -1;
                    break;
                }

                res *= 10;
                res += (buf - '0');
                *arg = sign * ((int) res);

                custom_read(STDIN_FILENO, &buf, 1);
            }

            if (offset >= 0) offset = 1;
            break;
        }
        
        // float format
        case 'f': {
            float *arg = va_arg(args, float*);

            int sign = 1;
            double intPart = 0.0;
            double floatPart = 0.0;

            float res = 0.0;

            char buf = '\0';
            custom_read(STDIN_FILENO, &buf, 1);

            // Initial sign
            if (buf == '-') {
                sign = -1;
                custom_read(STDIN_FILENO, &buf, 1);
            } else if (buf == '+') {
                custom_read(STDIN_FILENO, &buf, 1);
            }

            int decimalSeen = 0;
            while (buf != '\n' && buf != ' ' && buf != '\0') {
                if (buf < '0' || buf > '9') {
                    if (buf == '.') {
                        decimalSeen = 1;
                    } else {
                        offset = -1;
                    }

                    break;
                }

                if (intPart <= FLOAT_MAX / 10) {
                    intPart *= 10;
                    intPart += (buf - '0');
                }

                custom_read(STDIN_FILENO, &buf, 1);
            }

            if (decimalSeen) {
                custom_read(STDIN_FILENO, &buf, 1);

                double multiplier = 0.1;

                // Get as much precision as possible
                while (multiplier > 0.0) {
                    if (buf == '\n' || buf == ' ' || buf == '\0') break;

                    if (buf < '0' || buf > '9') {
                        offset = -1;
                        break;
                    }

                    floatPart += (buf - '0') * multiplier;
                    multiplier /= 10;

                    custom_read(STDIN_FILENO, &buf, 1);
                }
            }

            
            res = sign * ((float) (intPart + floatPart));
            *arg = res;

            if (offset >= 0) offset = 1;
            break;
        }
    }

    // On failure, return NULL
    if (offset < 0) return NULL;

    // Return the start of the next string
    return (token + offset);
}

void custom_scanf(const char *str, ...) {
    va_list args = {};
    va_start(args, str);

    const char *token = str;

    while (*token) {
        token = next_printf_token(token);
        if (*token == '\0') break;

        token = read_scanf_token(token, args);
        if (token == NULL) {
            flush_buffer(STDIN_FILENO);
            break;
        }
    };

    va_end(args);
}
