
#include <stdio.h>
#include "lists.h"

/**
 * main - tests the list_len function
 *
 * Return: Always 0
 */
int main(void)
{
	list_t second = {"World", 5, NULL};
	list_t first = {"Hello", 5, NULL};
	size_t n;

	first.next = &second;

	n = list_len(&first);
	printf("-> %lu elements\n", (unsigned long)n);

	return (0);
}

