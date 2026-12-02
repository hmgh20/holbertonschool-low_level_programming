
#include <stdio.h>
#include <stdlib.h>
#include "lists.h"

int main(void)
{
	list_t second = {"World", 5, NULL};
	list_t first = {"Hello", 5, NULL};
	list_t empty = {NULL, 0, NULL};
	size_t count;

	first.next = &second;

	count = print_list(&first);
	printf("-> %lu elements\n", (unsigned long)count);

	printf("\n");

	empty.next = &second;
	count = print_list(&empty);
	printf("-> %lu elements\n", (unsigned long)count);

	return (0);
}

