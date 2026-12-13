#ifndef CUSTOM_STDIO_H
#define CUSTOM_STDIO_H

typedef struct CUSTOM_FILE {
    int fd;
} CUSTOM_FILE;

extern CUSTOM_FILE *custom_stdin;
extern CUSTOM_FILE *custom_stdout;

void custom_puts(const char *str);
void custom_printf(const char *str, ...);

char custom_getchar();
char *custom_fgets(char *buf, int size, CUSTOM_FILE *stream);
void custom_scanf(const char *str, ...);

#endif
