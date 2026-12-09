
#include <stdlib.h>
#include <stdio.h>
#include "hash_tables.h"

/**
 * main - tests hash_table_create
 *
 * Return: Always EXIT_SUCCESS
 */
int main(void)
{
	hash_table_t *ht;

	ht = hash_table_create(1024);

	if (ht == NULL)
		return (EXIT_FAILURE);

	printf("%p\n", (void *)ht);

	free(ht->array);
	free(ht);

	return (EXIT_SUCCESS);
}

