#include "main.h"
#include <unistd.h>
#include <stdlib.h>
#include <stdarg.h>
/**
 * _printf - produces output according to a format
 * @format: a character string
 * Return: number of characters printed
 */

int _printf(const char *format, ...)
{
	va_list args;
	int i = 0;
	int count = 0;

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
			if (format[i + 1] == 'c' ||
			    format[i + 1] == 's' ||
			    format[i + 1] == 'd' ||
			    format[i + 1] == 'i' ||
			    format[i + 1] == '%')
			{
				count += print_format(format[i + 1], args);
				i += 2;
			}
			else
			{
				count += write(1, &format[i], 1);
				i++;
			}
		}
		else
		{
			count += write(1, &format[i], 1);
			i++;
		}
	}
	va_end(args);
	return (count);
}
