
#include <stdlib.h>
#include <stdio.h>
#include "hash_tables.h"

/**
 * main - tests hash_table_set
 *
 * Return: Always EXIT_SUCCESS
 */
int main(void)
{
	hash_table_t *ht;
	unsigned long int index;
	unsigned long int i;
	hash_node_t *node;
	hash_node_t *temp;

	ht = hash_table_create(1024);
	if (ht == NULL)
		return (EXIT_FAILURE);

	hash_table_set(ht, "betty", "cool");
	index = key_index((unsigned char *)"betty", ht->size);

	printf("Key: %s\n", ht->array[index]->key);
	printf("Value: %s\n", ht->array[index]->value);

	hash_table_set(ht, "betty", "awesome");
	printf("Updated value: %s\n", ht->array[index]->value);

	hash_table_set(ht, "hetairas", "first");
	hash_table_set(ht, "mentioner", "second");

	index = key_index((unsigned char *)"hetairas", ht->size);
	node = ht->array[index];

	printf("Collision test:\n");
	while (node != NULL)
	{
		printf("%s: %s\n", node->key, node->value);
		node = node->next;
	}

	for (i = 0; i < ht->size; i++)
	{
		node = ht->array[i];
		while (node != NULL)
		{
			temp = node->next;
			free(node->key);
			free(node->value);
			free(node);
			node = temp;
		}
	}
	free(ht->array);
	free(ht);

	return (EXIT_SUCCESS);
}

