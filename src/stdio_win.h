#ifndef CUSTOM_STDIO_WIN_H
#define CUSTOM_STDIO_WIN_H

#include <windows.h>

typedef struct CUSTOM_FILE {
    HANDLE handle;

    // This ID is 0 when the HANDLE is not a StdHandle
    DWORD stdHandleId;
} CUSTOM_FILE;

#endif
