
#include <stdlib.h>
#include "lists.h"

/**
 * main - tests add_dnodeint
 *
 * Return: Always 0
 */
int main(void)
{
	dlistint_t *head = NULL;
	dlistint_t *temp;

	add_dnodeint(&head, 0);
	add_dnodeint(&head, 1);
	add_dnodeint(&head, 2);
	add_dnodeint(&head, 3);
	add_dnodeint(&head, 4);
	add_dnodeint(&head, 98);
	add_dnodeint(&head, 402);
	add_dnodeint(&head, 1024);

	print_dlistint(head);

	while (head != NULL)
	{
		temp = head;
		head = head->next;
		free(temp);
	}

	return (0);
}

