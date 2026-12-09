
#include <stdlib.h>
#include <stdio.h>
#include "lists.h"

/**
 * main - tests sum_dlistint
 *
 * Return: Always 0
 */
int main(void)
{
	dlistint_t *head = NULL;
	int sum;

	add_dnodeint_end(&head, 0);
	add_dnodeint_end(&head, 1);
	add_dnodeint_end(&head, 2);
	add_dnodeint_end(&head, 3);
	add_dnodeint_end(&head, 4);
	add_dnodeint_end(&head, 98);
	add_dnodeint_end(&head, 402);
	add_dnodeint_end(&head, 1024);

	sum = sum_dlistint(head);
	printf("sum = %d\n", sum);

	free_dlistint(head);
	head = NULL;

	return (0);
}

