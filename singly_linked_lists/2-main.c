
#include <stdio.h>
#include <stdlib.h>
#include "lists.h"

/**
 * main - tests add_node
 *
 * Return: Always 0
 */
int main(void)
{
	list_t *head;
	list_t *temp;

	head = NULL;

	add_node(&head, "Alexandro");
	add_node(&head, "Asaia");
	add_node(&head, "Augustin");
	add_node(&head, "Bennett");

	print_list(head);

	while (head != NULL)
	{
		temp = head;
		head = head->next;
		free(temp->str);
		free(temp);
	}

	return (0);
}

