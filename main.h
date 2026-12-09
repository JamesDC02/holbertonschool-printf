#ifndef MAIN_H
#define MAIN_H

#include <stdarg.h>
#include <stdlib.h>
#include <unistd.h>

int _printf(const char *format, ...);
int print_char(char c);
int print_string (char *str);
int print_format(char specifier, va_list args);
int print_digit(long num, int base);

#endif /* MAIN_H */
