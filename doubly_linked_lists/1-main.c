
#include <stdio.h>
#include "lists.h"

/**
 * main - tests dlistint_len
 *
 * Return: Always 0
 */
int main(void)
{
	dlistint_t first = {9, NULL, NULL};
	dlistint_t second = {8, NULL, NULL};
	size_t n;

	first.next = &second;
	second.prev = &first;

	n = dlistint_len(&first);
	printf("-> %lu elements\n", (unsigned long)n);

	return (0);
}

