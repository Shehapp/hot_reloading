#ifndef __COMMAND__
#define __COMMAND__
#include <stdio.h>

typedef void (*command_callback) (void);

typedef struct
{
    command_callback callback;
    const char *name;
    const char *descr;
} command;

#endif /*COMMAND*/