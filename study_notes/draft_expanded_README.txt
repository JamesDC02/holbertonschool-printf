<!-- Draft for joint review. File organisation and manual page are proposed final deliverables.
Structural reference: https://docs.github.com/en/repositories/managing-your-repositorys-settings-and-features/customizing-your-repository/about-readmes -->

# _printf()

## Project overview

This is a team project to produce a `_printf()` function similar to the C standard library function `printf()`, as part of Holberton's [S.E.I.P. v2 – Integration Projects (T1)](https://intranet.hbtn.io/projects/2167).

## Tasks

### Task 0:
Write a function that produces output according to a format.

Supported conversion specifiers: `%c`, `%s`, `%%`.

### Task 1:
Handle additional conversion specifiers.

Supported conversion specifiers: `%d`, `%i`.

### Task 2:
Create a man page for the function.

## Development process

### Research and initial design

Since we understood the project's main purpose as printing a format string, we drew on our previous work with `_putchar()` and `print_all()`. In researching possible approaches, we found [this YouTube tutorial](https://www.youtube.com/watch?v=0bHZNXxpUxs) particularly helpful.

In the Variadic Functions project, we used a `switch` statement in `print_all()` to handle four specified argument types. For `_printf()`, we needed to process both literal characters and conversion specifications within the format string. We chose to use helper functions to separate these responsibilities and facilitate potential extensions.

### Applying previous learning

In developing our implementation, we drew on several earlier Holberton projects:

- **Hello, World:** drawing on Holberton's supplied `_putchar()` implementation as a model for our `print_char()` helper, using the authorised `write()` system call.
- **Variables, if, else, while:** using division and modulo to separate digits (`9-times_table.c`) and representing hexadecimal digits (`8-print_base16.c`).
- **Recursion:** extending the division and modulo approach to integers of multiple digits.
- **Variadic Functions:** retrieving arguments according to their types and handling NULL string pointers (`print_all()`).
- **File I/O:** applying our understanding of `write()` and file descriptors to two key functionalities of `_printf()`: producing output on standard output (`stdout`) and returning the number of characters printed.

### Debugging and refinement

We developed a basic working version relatively quickly, but initially encountered a problem with the output repeatedly printing the first character of the format string. With AI assistance and peer discussion, we resolved this by using separate variables for the format string index (`i`) and the number of characters printed (`count`).

Our final sticking point was handling unrecognised conversion specifiers, particularly `%r` in Holberton's example. We ultimately chose to check for supported conversion specifiers within `_printf()` before calling `print_format()`. This introduces some duplication between the two functions but ensures that unrecognised conversion specifiers are printed literally without consuming a variadic argument.

Even after resolving this issue, differences in the behaviour of standard `printf()` on macOS and Linux complicated our testing. On the advice of our TAs, we tested our implementation in the Holberton Sandbox, where it produced the expected output.

### Code organisation

We considered moving our helper functions into a separate source file, initially in connection with Betty's function-length requirements and subsequently for readability and maintainability.

## Project requirements

The implementation follows the Holberton project requirements:

- Compilation on Ubuntu 20.04 LTS using GCC and the GNU89 C standard.
- Compliance with Betty style and documentation conventions.
- No global variables.
- A maximum of five functions per source file.
- Function prototypes in `main.h`, with include guards.

**Authorised functions:** `write()`, `malloc()`, `free()`.

**Authorised macros:** `va_start`, `va_end`, `va_copy`, `va_arg`.

## Implementation and file organisation

The implementation consists of five functions, with their prototypes declared in `main.h`.

| Function | Purpose |
|---|---|
| `_printf()` | Traverses the format string, distinguishes literal characters from conversion specifications, and maintains the total character count. |
| `print_format()` | Selects the appropriate printing operation according to the conversion specifier and retrieves any required variadic argument. |
| `print_char()` | Prints an individual character using `write()`. |
| `print_string()` | Traverses and prints a character string, handling NULL string pointers. |
| `print_digit()` | Uses recursion, integer division and modulo to convert and print an integer in a specified numerical base. |

### Project files (proposed final organisation)

| File | Purpose |
|---|---|
| `main.h` | Header file containing function prototypes and include guards. |
| `_printf.c` | Main function implementation. |
| `helpers.c` | Helper functions used by `_printf()`, including character, string, integer and format handling. |
| `man_3_printf` | Manual page documenting the function's interface and behaviour. |
| `README.md` | Project overview and developer documentation. |
| `test/` | Files used for testing the implementation. |

## Compilation and usage

The Holberton checker compiles the source files using the following command:

```bash
gcc -Wall -Werror -Wextra -pedantic -std=gnu89 -Wno-format *.c
```

For local testing, compile the implementation together with a test file containing a `main()` function.

Include `main.h` in the calling program.

### Examples

```c
_printf("Character: %c\n", 'H');
_printf("String: %s\n", "Hello");
_printf("Integer: %d\n", -42);
_printf("Percent: %%\n");
```

The function writes to standard output and returns the number of characters printed on successful execution.

## Testing

We tested our implementation using the example supplied in the Holberton project instructions, comparing the output and return values of `_printf()` with those of standard `printf()` for supported conversions.

Testing was conducted on macOS, Ubuntu (WSL) and the Holberton Sandbox. Both mandatory programming tasks passed the Holberton checker.

## Limitations

The implementation covers the mandatory programming tasks (Tasks 0 and 1). Additional conversion specifiers, flag characters, field width, precision, length modifiers and output buffering specified in the advanced tasks are outside its current scope.

Unrecognised conversion specifiers are printed literally.

## Documentation

The manual page provides further information on the function's interface, supported conversion specifiers, return values and limitations.

To display the manual page:

```bash
man ./man_3_printf
```

The manual page is modelled on the [Linux printf(3) manual](https://man7.org/linux/man-pages/man3/printf.3.html).

## Authors

- James De Carli
- Shani Tzoref
