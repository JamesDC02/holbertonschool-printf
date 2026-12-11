#include "main.h"
#include <unistd.h>
#include <stdlib.h>
#include <stdarg.h>
/**
 * print_char - prints a character
 * @c: a character
 * Return: the number of bytes written, or -1 on error
 */

int print_char(char c)
{
	return (write(1, &c, 1));
}

/**
 * print_string - prints a string
 * @str: a character string
 * Return: the number of characters printed
 */

int print_string(char *str)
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

/**
 * print_digit - prints a number in a given base
 * @num: a number
 * @base: the base of the input number
 * Return: the number of characters printed
 */

int print_digit(long num, int base)
{
	int count;
	char *symbols;

	symbols = "0123456789abcdef";
	if (num < 0)
	{
		write(1, "-", 1);
		return (print_digit(-num, base) + 1);
	}
	if (num < base)
		return (print_char(symbols[num]));
	count = print_digit(num / base, base);
	return (count + print_digit(num % base, base));
}

