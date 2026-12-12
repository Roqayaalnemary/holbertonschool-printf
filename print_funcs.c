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

