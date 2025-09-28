#pragma once
#include "enclave_test_u.h"
#include "app/process/Process.h"
#define printf(_FORMATE, ...) printf_test(_FORMATE, ##__VA_ARGS__)

extern char g_print_buf[];
void printf_test(const char* format, ...);
