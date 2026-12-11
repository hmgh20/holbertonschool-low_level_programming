
#include <stdlib.h>
#include <stdio.h>
#include "hash_tables.h"

/**
 * main - tests hash_table_print
 *
 * Return: Always EXIT_SUCCESS
 */
int main(void)
{
	hash_table_t *ht;

	ht = hash_table_create(1024);
	if (ht == NULL)
		return (EXIT_FAILURE);

	hash_table_print(ht);

	hash_table_set(ht, "c", "fun");
	hash_table_set(ht, "python", "awesome");
	hash_table_set(ht, "Bob", "and Kris love asm");
	hash_table_set(ht, "N", "queens");
	hash_table_set(ht, "Asterix", "Obelix");
	hash_table_set(ht, "Betty", "Cool");
	hash_table_set(ht, "98", "Battery Street");

	hash_table_print(ht);
	hash_table_print(NULL);

	return (EXIT_SUCCESS);
}

