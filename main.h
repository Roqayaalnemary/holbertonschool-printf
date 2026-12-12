
#ifndef MAIN_H
#define MAIN_H

#include <stdarg.h>
#include <stddef.h>

int _printf(const char *format, ...);
int print_string(char *str);
int print_char(char c);
int print_number(int n);
int handle_format(va_list *args, char specifier);
int handle_percent(va_list *args, char c);

#endif /* MAIN_H */

