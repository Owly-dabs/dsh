# Darryl's Shell (dsh)
This is an elementary implementation of a shell for my personal learning. Feel free to come along for the journey!

## Learning points (version 1):
1. What are `stdin`, `stdout`, `stderr`?
**standard input**, **standard output** and **standard error** respectively. These are usually called I/O Streams, but are essentially files (at least, in the Unix-sense of the word) that the program reads or writes from. They exist so that the program can simply read or write bytes from a file wihout having to worrying if its reading from a keyboard or writing to a shell, etc.

2. What does `malloc` and `realloc` do? Why is this different from initializing a variable?
From man7:
```c
void *malloc(size_t size);
void *realloc(void *_Nullable p, size_t size);
void free(void *_Nullable p);
```
`malloc` allocates `size` bytes and returns a pointer to the allocated memory. The memory is allocated from the heap in the process context, aka the dynamic memory, during runtime. The lifetime of this newly allocated memory is not fixed and must be `free`-ed explicitly by the programmer at runtime. 

In comparison, local variables, such as variables initialized within a function, have memory automatically allocated from the stack in the process context. However, if these variables are declared `static` or are initialized in the global scope, then they will reside in the static memory portion of the process context. The static memory is allocated when the program starts and shares the program lifetime. On the other hand, the stack storage is automatic, being created and destroyed on function calls.

`realloc` returns a pointer to a newly allocated memory with the new `size`. The contents of the new object will be the same as the old object until min(size_old, size_new).

3. What does fork and exec do?

## To implement:
* history
* print directory
