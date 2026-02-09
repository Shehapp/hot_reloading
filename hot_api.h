#ifndef __HOT_API_H__
#define __HOT_API_H__
#include <stdbool.h>
#include <stdio.h>

#define PRINT_IN_GREEN(...) do { printf("\033[32m"); printf(__VA_ARGS__); printf("\033[0m"); } while(0)
#define PRINT_IN_RED(...) do { printf("\033[31m"); printf(__VA_ARGS__); printf("\033[0m"); } while(0)

typedef void (*fun_callback) (void);

bool register_function_callback(fun_callback callback);

#endif /* __HOT_API_H__ */