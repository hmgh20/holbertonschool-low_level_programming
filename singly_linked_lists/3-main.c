
#include <stdio.h>
#include <stdlib.h>
#include "lists.h"

/**
 * main - tests add_node_end
 *
 * Return: Always 0
 */
int main(void)
{
	list_t *head = NULL;
	list_t *temp;

	add_node_end(&head, "Anne");
	add_node_end(&head, "Colton");
	add_node_end(&head, "Corbin");
	add_node_end(&head, "Daniel");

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

