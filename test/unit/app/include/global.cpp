#include <stdarg.h>
#include <stdio.h>
#include <iostream>
#include "global.h"

char g_print_buf[1024];
void printf_test(const char* format, ...) {
    va_list va;
    va_start(va, format);
    int n = vsnprintf(g_print_buf, 1024, format, va);
    va_end(va);
    std::cout << g_print_buf << std::endl;
}