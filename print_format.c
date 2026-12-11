#include "main.h"
#include <stdarg.h>
#include <unistd.h>
#include <stdlib.h>
/**
 * print_format - checks the conversion specifier
 * @specifier: a conversion character
 * @args: variadic argument list
 * Return: number of characters printed
 */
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

