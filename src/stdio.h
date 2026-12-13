#ifndef CUSTOM_STDIO_H
#define CUSTOM_STDIO_H

typedef struct CUSTOM_FILE {
    int fd;
} CUSTOM_FILE;

extern CUSTOM_FILE *stdin;
extern CUSTOM_FILE *stdout;

void custom_puts(const char *str);
void custom_printf(const char *str, ...);

char custom_getchar();
char *custom_fgets(char *buf, int size, CUSTOM_FILE *stream);

#endif
