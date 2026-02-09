

Let's assume we have a dynamic array, and there's a var store a pointer to an element in this array.

### What happens if we call `realloc()` and there isn't enough memory to extend in the same place?

The kernel will:
1. Search for another space that can fit the new size
2. Copy the old data into the new place
3. **Free the old memory**

**What happens if the variable holding a pointer to this array gets dereferenced?** 

### The Same Problem Applies to Function Pointers

When we load a dynamic library (DLL), the library registers some functions. If we then unload it and load it again, the function pointers may become invalid.

## Probably The Solution

**Save an index, not a pointer.**

- In the dynamic array case: save an index, and it will correctly reference the element in the new array (in case of `realloc`).
- In the function pointer case: save an index into a function table rather than a raw function pointer.

## Reproducing the Issue

Actually, it's hard to make this segfault because when reloading the library, it often gets loaded at the same address, so the old and new function pointers match. However, we can tweak it to reproduce the problem:

1. Comment out `g_callback_manager.current_index = 0;` in `unload_plugin()` in `main.c`
2. Compile the project
3. Load the library
4. Unload the library
5. In `plugin.c`, change `#if 0` to `#if 1` to add the new function `unused_if_you_know_you_know()`

When the library is loaded again, it starts at the old address. The old (not cleared) callbacks now point to this new function, so it will call this function and abort.