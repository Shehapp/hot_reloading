#include <stdio.h>
#include <stdbool.h>
#include "hot_api.h"
#include "command.h"
#include <dlfcn.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <link.h>


//! dynamic linkin' related
const char *LIB_NAME = "libplugin.so";
void *handle = NULL;

//! callbacks for commands
void hello_world();
void load_plugin();
void unload_plugin();
void call_all_callbacks();

//! impl of plugin signature
bool register_function_callback(fun_callback callback);

//! helper
void print_commands_info();

//! commands related
#define COMMANDS_COUNT (int)(sizeof(commands)/sizeof(commands[0]))
command commands[]={
    {.callback = hello_world, .name = "hello_world", .descr = "Print Hello world."},
    {.callback = load_plugin, .name = "load_plugin", .descr = "Dynamically load the plugin lib."},
    {.callback = unload_plugin, .name = "unload_plugin", .descr = "Unload the plugin lib."},
    {.callback = call_all_callbacks, .name = "run_callbacks", .descr = "Call all registered callbacks."},
};

//! register callbacks related
#define MAX_CALLBACKS (1<<16)
typedef struct
{
    fun_callback fun_callbacks[MAX_CALLBACKS];
    int current_index;
} v_table_t;
v_table_t g_v_table = {0};


int main(void)
{
    do
    {
        print_commands_info();
        int command_id;
        scanf("%d", &command_id);
        if(command_id >= 0 && command_id < COMMANDS_COUNT && commands[command_id].callback != NULL)
            commands[command_id].callback();
        else 
            PRINT_IN_RED("NOT EXIST YET\n");
        printf("\n");
    } while (true);
    
    return 0;
}

void hello_world()
{
    PRINT_IN_GREEN("Hello world\n");
}

void load_plugin()
{
    if(handle)
    {
        PRINT_IN_RED("%s is loaded before\n", LIB_NAME);
        return;
    }
    handle = dlopen(LIB_NAME, RTLD_NOW);
    if (!handle)
        fprintf(stderr, "FAILED: %s\n", dlerror());
}

void unload_plugin()
{
    if (!handle)
    {
        PRINT_IN_RED("No library is currently loaded\n");
        return;
    }

    dlclose(handle);
    handle = NULL;

    g_v_table.current_index = 0;

    PRINT_IN_GREEN("%s Unloaded successfully\n", LIB_NAME);
}

void call_all_callbacks()
{
    for(int i = 0; i < g_v_table.current_index; i++)
    {
        g_v_table.fun_callbacks[i]();
    }
}

bool register_function_callback(fun_callback callback)
{
    if (!callback) return false;
    if(MAX_CALLBACKS == g_v_table.current_index)
        return false;
    g_v_table.fun_callbacks[g_v_table.current_index++] = callback;
    return true;
}

void print_commands_info()
{
    for(int i = 0; i < COMMANDS_COUNT; i++)
    {
        printf("Command #id: %d, calls %s that %s\n", i, commands[i].name, commands[i].descr);
    }
    printf("Enter the Command id you want to run: ");
}