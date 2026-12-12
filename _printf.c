#include "main.h"

/**
 * handle_format - handles a format specifier
 * @args: pointer to arguments list
 * @specifier: format specifier
 *
 * Return: number of characters printed, -1 on error, -2 if unknown
 */
int handle_format(va_list *args, char specifier)
{
	char c;
	char *str;

	if (specifier == 'c')
	{
		c = (char)va_arg(*args, int);
		return (print_char(c));
	}
	if (specifier == 's')
	{
		str = va_arg(*args, char *);
		return (print_string(str));
	}
	if (specifier == '%')
		return (print_char('%'));
	if (specifier == 'd' || specifier == 'i')
		return (print_number(va_arg(*args, int)));

	return (-2);
}

/**
 * handle_percent - handles a percent directive
 * @args: pointer to arguments list
 * @c: character after the percent sign
 *
 * Return: number of characters printed, or -1
 */
int handle_percent(va_list *args, char c)
{
	int printed, total;

	printed = handle_format(args, c);
	if (printed != -2)
		return (printed);
	printed = print_char('%');
	if (printed == -1)
		return (-1);
	total = printed;
	printed = print_char(c);
	if (printed == -1)
		return (-1);
	return (total + printed);
}

/**
 * _printf - produces output according to a format
 * @format: character string containing the format
 *
 * Return: number of characters printed, or -1
 */
int _printf(const char *format, ...)
{
	va_list args;
	int i = 0, count = 0, printed;

	if (format == NULL)
		return (-1);
	va_start(args, format);
	while (format[i] != '\0')
	{
		if (format[i] == '%')
		{
			if (format[i + 1] == '\0')
			{
				va_end(args);
				return (-1);
			}
			printed = handle_percent(&args, format[i + 1]);
			i++;
		}
		else
			printed = print_char(format[i]);
		if (printed == -1)
		{
			va_end(args);
			return (-1);
		}
		count += printed;
		i++;
	}
	va_end(args);
	return (count);
}
