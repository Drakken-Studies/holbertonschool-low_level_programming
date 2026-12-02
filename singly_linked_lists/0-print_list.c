#include "list.h"
#include <stflib.h>

/**
 * print_list - prints all the nodes of a linked list
 * @h: pointer to the first node of the list
 *
 * Return: the number of nodes in the list
 *
 */

size_t print_list(const list_t *h)
{
	if (h->str == NULL)
	{
		printf("[0] (nil)");
		return (NULL);
	}

	while (h != NULL)
	{


}
