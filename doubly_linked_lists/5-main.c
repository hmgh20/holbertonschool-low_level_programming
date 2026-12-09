
#include <stdlib.h>
#include <stdio.h>
#include "lists.h"

/**
 * main - tests get_dnodeint_at_index
 *
 * Return: Always 0
 */
int main(void)
{
	dlistint_t *head = NULL;
	dlistint_t *node;

	add_dnodeint_end(&head, 0);
	add_dnodeint_end(&head, 1);
	add_dnodeint_end(&head, 2);
	add_dnodeint_end(&head, 3);
	add_dnodeint_end(&head, 4);
	add_dnodeint_end(&head, 98);
	add_dnodeint_end(&head, 402);
	add_dnodeint_end(&head, 1024);

	print_dlistint(head);

	node = get_dnodeint_at_index(head, 5);
	if (node != NULL)
		printf("%d\n", node->n);

	free_dlistint(head);
	head = NULL;

	return (0);
}

