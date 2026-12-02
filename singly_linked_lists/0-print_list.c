#include "lists.h"
#include <stdlib.h>
#include <stdio.h>

/**
 * print_list - prints all the nodes of a linked list
 * @h: pointer to the first node of the list
 *
 * Return: the number of nodes in the list
 *
 */

size_t print_list(const list_t *h)
{
	size_t i;

	i = 0;
	while (h != NULL)
	{
		if (h->str == NULL)
		{
			printf("[0] (nil)\n");
		}
		else
		{
			printf("[%u] %s\n", h->len, h->str);
		}
		i++;
		h = h->next;
	}
	return (i);
}
