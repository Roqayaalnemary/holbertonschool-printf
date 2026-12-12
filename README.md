
# Custom printf

## Description

This project implements a custom version of the `printf` function in C.

The `_printf` function writes output to standard output and returns the number of characters printed.

## Supported Conversion Specifiers

- `%c`: Prints a character.
- `%s`: Prints a string.
- `%%`: Prints the percent sign.
- `%d`: Prints a signed decimal integer.
- `%i`: Prints a signed integer.

## Compilation

```bash
gcc -Wall -Werror -Wextra -pedantic -std=gnu89 -Wno-format *.c
```

## Usage

```c
_printf("Character: %c\n", 'A');
_printf("String: %s\n", "Holberton");
_printf("Percent: %%\n");
_printf("Number: %d\n", 25);
_printf("Integer: %i\n", -10);
```

## Authors

Holberton School Student

