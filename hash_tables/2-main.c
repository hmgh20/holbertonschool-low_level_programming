
#include <stdlib.h>
#include <stdio.h>
#include "hash_tables.h"

/**
 * main - tests key_index
 *
 * Return: Always EXIT_SUCCESS
 */
int main(void)
{
	char *s;
	unsigned long int size = 1024;

	s = "cisfun";
	printf("%lu\n", hash_djb2((unsigned char *)s));
	printf("%lu\n", key_index((unsigned char *)s, size));

	s = "Don't forget to tweet today";
	printf("%lu\n", hash_djb2((unsigned char *)s));
	printf("%lu\n", key_index((unsigned char *)s, size));

	s = "98";
	printf("%lu\n", hash_djb2((unsigned char *)s));
	printf("%lu\n", key_index((unsigned char *)s, size));

	return (EXIT_SUCCESS);
}

