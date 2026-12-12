
#include "main.h"
#include <unistd.h>

/**
 * print_string - prints a string
 * @str: string to print
 *
 * Return: number of characters printed, or -1
 */
int print_string(char *str)
{
	int count = 0;

	if (str == NULL)
		str = "(null)";

	while (str[count] != '\0')
	{
		if (write(1, &str[count], 1) == -1)
			return (-1);
		count++;
	}

	return (count);
}

/**
 * print_char - prints a character
 * @c: character to print
 *
 * Return: 1 on success, or -1 on failure
 */
int print_char(char c)
{
	return (write(1, &c, 1) == 1 ? 1 : -1);
}

/**
 * print_number - prints an integer
 * @n: number to print
 *
 * Return: number of characters printed, or -1
 */
int print_number(int n)
{
	char buffer[12];
	unsigned int number;
	int digits = 0;
	int count = 0;
	int printed;

	if (n < 0)
	{
		printed = print_char('-');
		if (printed == -1)
			return (-1);
		count++;
		number = (unsigned int)(-(n + 1)) + 1;
	}
	else
	{
		number = (unsigned int)n;
	}

	do {
		buffer[digits] = (char)('0' + number % 10);
		number /= 10;
		digits++;
	} while (number > 0);

	while (digits > 0)
	{
		digits--;
		printed = print_char(buffer[digits]);
		if (printed == -1)
			return (-1);
		count++;
	}

	return (count);
}

/**
 * handle_format - handles a format specifier
 * @args: arguments list
 * @specifier: format specifier
 *
 * Return: number of characters printed, or -1
 */
int handle_format(va_list args, char specifier)
{
	char c;
	char *str;

	if (specifier == 'c')
	{
		c = (char)va_arg(args, int);
		return (print_char(c));
	}
	if (specifier == 's')
	{
		str = va_arg(args, char *);
		return (print_string(str));
	}
	if (specifier == '%')
		return (print_char('%'));
	if (specifier == 'd' || specifier == 'i')
		return (print_number(va_arg(args, int)));

	return (-2);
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
	int i = 0;
	int count = 0;
	int printed;

	if (format == NULL)
		return (-1);

	va_start(args, format);

	while (format[i] != '\0')
	{
		if (format[i] == '%' && format[i + 1] == '\0')
			break;

		if (format[i] == '%' && format[i + 1] != '\0')
		{
			printed = handle_format(args, format[i + 1]);
			if (printed == -2)
				printed = print_char(format[i + 1]);
			i++;
		}
		else
		{
			printed = print_char(format[i]);
		}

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

