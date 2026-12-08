#include "main.h"
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdarg.h>

/**
* _printf - produces output according to a format
* @format: a character string
* Return: number of characters printed
*/

int print_char(char c)
{
	return (write(1, &c, 1));
}

int print_string (char *str)
{
	int len;
	if (str == NULL)
	{
		str = "(null)";
	}
	len = 0;
	while (str[len] != '\0')
	{
		print_char(str[len]);
		len++;
	}
	return (len);
}

int print_digit(long num, int base)
{
	int count;
	char *symbols;
	
	symbols = "0123456789abcdef";
	if (num < 0)
		{
			write(1, "-", 1);
			return(print_digit(-num, base) + 1);
		}
	else if (num < base)
		return(print_char(symbols[num]));
	else
	{
		count = print_digit(num / base, base);
		return(count + print_digit(num % base, base));
	}
}


int print_format(char specifier, va_list args)
{
	int i;

	i = 0;
	if (specifier == 'c')
	{
		i += print_char(va_arg(args, int));
	}
	else if (specifier == 's')
	{
		i += print_string(va_arg(args, char *));
	}
	else if (specifier == 'd' || specifier == 'i')
	{
		i += print_digit((long)(va_arg(args, int)), 10);
	}
	else
	{
		i += write(1, &specifier, 1);
	}
	return (i);
}

int _printf(const char *format, ...)
{
	va_list args;
	int i;
	int count;

	if (format == NULL)
	{
		return (-1);
	}
	va_start(args, format);

	i = 0;
	count = 0;
	while (format != NULL && format[i] != '\0')
	{
		if (format[i] == '%')
		{
			if (format[i + 1] == '\0')
			{
				va_end(args);
				return (-1);
			}
			count += print_format(format[i + 1], args);
			i += 2;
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
