# Task 0: Codebase Confirmation and Global Understanding

## 1. Codebase Confirmation

The codebase analyzed is the custom printf implementation currently available in my `holbertonschool-printf` repository.

It implements a simplified version of the standard C `printf` function.

## 2. Overall Architecture

The project follows a modular architecture consisting of a main formatting function, helper printing functions, and a shared header file.

The `_printf` function processes the format string, identifies conversion specifiers, and delegates printing operations to helper functions.

## 3. Major Components and Responsibilities

### `_printf.c`
Contains the main formatting and processing logic.

- `_printf`: Processes the format string and returns the total number of characters printed.
- `handle_format`: Identifies supported conversion specifiers and dispatches the appropriate printing function.
- `handle_percent`: Handles conversion specifiers following the percent sign and unknown specifiers.

### `print_funcs.c`
Contains the printing helper functions.

- `print_char`: Prints a single character.
- `print_string`: Prints a string and handles NULL strings.
- `print_number`: Prints signed integer values.

### `main.h`
Contains shared function prototypes and required header declarations, including `stdarg.h` for variadic arguments.

### `README.md`
Documents the project description, supported conversion specifiers, compilation command, and usage examples.

## 4. Supported Conversion Specifiers

The implementation currently supports:

- `%c`: Character.
- `%s`: String.
- `%%`: Percent sign.
- `%d`: Signed decimal integer.
- `%i`: Signed integer.

Unknown specifiers are printed with their preceding percent sign.

## 5. Execution Flow

1. The `_printf` function receives a format string and variable arguments.
2. It iterates through the format string character by character.
3. When it encounters `%`, it identifies the following conversion specifier.
4. It calls `handle_format` to process the specifier.
5. The appropriate helper function prints the requested value.
6. The function counts printed characters and returns the total.

## 6. Project Constraints

The current implementation uses:

- C programming language.
- GNU89 compilation standard.
- Variadic arguments through `stdarg.h`.
- `write` for standard output.
- Betty coding style requirements.
- A limited set of five supported conversion specifiers.

The implementation does not currently support field width, precision, flags, pointer conversions, or unsigned integer conversions.

## 7. Error Handling

- A NULL format string returns -1.
- A trailing percent sign returns -1.
- A printing failure returns -1.
- Successful execution returns the number of characters printed.

## 8. Conclusion

The codebase uses a modular design that separates format processing from actual printing operations.

I understand the responsibilities of the main function, helper functions, and header file, as well as the supported conversion specifiers and current implementation limitations.

No source code or header files were modified during this analysis.
