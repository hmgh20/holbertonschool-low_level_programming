
#include <stdio.h>
#include <stdarg.h>
#include "variadic_functions.h"

/**
 * print_all - Prints arguments according to their format.
 * @format: String containing argument type specifiers.
 *
 * Return: Nothing.
 */
void print_all(const char * const format, ...)
{
	va_list args;
	unsigned int i = 0, j;
	char *str, *sep = "";
	char *types = "cifs";

	va_start(args, format);

	while (format != NULL && format[i] != '\0')
	{
		j = 0;

		while (types[j] != '\0' && types[j] != format[i])
			j++;

		if (types[j] != '\0')
		{
			printf("%s", sep);

			switch (format[i])
			{
				case 'c':
					printf("%c", va_arg(args, int));
					break;
				case 'i':
					printf("%d", va_arg(args, int));
					break;
				case 'f':
					printf("%f", va_arg(args, double));
					break;
				case 's':
					str = va_arg(args, char *);
					if (str == NULL)
						str = "(nil)";
					printf("%s", str);
					break;
			}
			sep = ", ";
		}
		i++;
	}

	va_end(args);
	printf("\n");
}

