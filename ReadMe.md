# my_printf

A lightweight custom implementation of `printf` in C.

## Overview

`my_printf` writes formatted output to `stdout` using a format string and variadic arguments (`stdarg.h`).
It supports a focused subset of standard `printf` conversion specifiers for educational purposes.

## Supported Format Specifiers

- `%c` — single character
- `%s` — string
- `%d` — signed decimal integer
- `%u` — unsigned decimal integer
- `%o` — unsigned octal integer
- `%x` — unsigned hexadecimal integer
- `%p` — pointer (hexadecimal with `0x` prefix)

## Project Structure

- [ReadMe.md](ReadMe.md)
- [my_printf/my_prinf.c](my_printf/my_prinf.c)
- [my_printf/Makefile](my_printf/Makefile)

## Build

From the repository root:

```bash
cd my_printf
make
```

This produces the executable `my_prinf` (or `my_prinf.exe` on Windows, depending on toolchain behavior).

## Run

```bash
cd my_printf
make run
```

## Clean

```bash
cd my_printf
make clean   # remove object files
make fclean  # remove object files + executable
make re      # full rebuild
```

## Example

```c
my_printf("Hello %s\n", "World!");
my_printf("Value: %d, Hex: %x, Ptr: %p\n", 42, 42, ptr);
```

## Author

Rimgaudas Jurkaitis
