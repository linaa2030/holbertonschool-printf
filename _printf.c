#include "main.h"
#include <stdarg.h>
#include <unistd.h>

/**
 * print_char - Prints one character.
 * @c: Character to print.
 *
 * Return: 1 on success, -1 on failure.
 */
static int print_char(char c)
{
	return (write(1, &c, 1) == 1 ? 1 : -1);
}

/**
 * print_string - Prints a string.
 * @str: String to print.
 *
 * Return: Number of characters printed.
 */
static int print_string(const char *str)
{
	int count = 0;

	if (str == NULL)
		str = "(null)";

	while (*str)
	{
		if (print_char(*str++) == -1)
			return (-1);
		count++;
	}
	return (count);
}

/**
 * print_number - Prints a signed integer.
 * @value: Integer to print.
 *
 * Return: Number of characters printed.
 */
static int print_number(int value)
{
	unsigned int n = (unsigned int)value;
	char digits[32];
	int i = 0, count = 0;

	if (value < 0)
	{
		if (print_char('-') == -1)
			return (-1);
		count++;
		n = 0u - n;
	}

	do {
		digits[i++] = '0' + n % 10;
		n /= 10;
	} while (n != 0);

	while (i > 0)
	{
		if (print_char(digits[--i]) == -1)
			return (-1);
		count++;
	}

	return (count);
}

/**
 * print_format - Handles conversion specifiers.
 * @c: Conversion character.
 * @args: Variable arguments.
 *
 * Return: Number of characters printed.
 */
static int print_format(char c, va_list *args)
{
	switch (c)
	{
	case 'd':
	case 'i':
		return (print_number(va_arg(*args, int)));
	case 'c':
		return (print_char((char)va_arg(*args, int)));
	case 's':
		return (print_string(va_arg(*args, char *)));
	case '%':
		return (print_char('%'));
	default:
		if (print_char('%') == -1 || print_char(c) == -1)
			return (-1);
		return (2);
	}
}

/**
 * _printf - Prints formatted output.
 * @format: Format string.
 *
 * Return: Number of characters printed, or -1 on failure.
 */
int _printf(const char *format, ...)
{
	va_list args;
	int count = 0, result;

	if (format == NULL)
		return (-1);

	va_start(args, format);
	while (*format)
	{
		if (*format == '%')
		{
			format++;
			if (*format == '\0')
				result = -1;
			else
				result = print_format(*format, &args);
		}
		else
			result = print_char(*format);

		if (result == -1)
		{
			va_end(args);
			return (-1);
		}
		count += result;
		format++;
	}
	va_end(args);
	return (count);
}
