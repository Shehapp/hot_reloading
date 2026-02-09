#include "hot_api.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#define ass assert


#if 0
void unused_if_you_know_you_know()
{
    abort();
}
#endif

void start()
{
    PRINT_IN_GREEN("So can we start ?\n");
}

void print_69()
{
    PRINT_IN_GREEN("I'm printin' 69, are you there by any chance ?\n");
}

void end()
{
    PRINT_IN_GREEN("Did you ?\n");
}

__attribute__((constructor))
void one_more_hour()
{
    PRINT_IN_GREEN("I'm gettin' loaded...\n");
    ass(register_function_callback(start));
    ass(register_function_callback(print_69));
    ass(register_function_callback(end));
}
