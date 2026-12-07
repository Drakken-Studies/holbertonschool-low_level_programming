#include "lists.h"

/**
 * print_dlistint - Prints all elements of a doubly linked list
 * @h: Pointer to the first node of the list
 *
 * Return: Number of nodes in the list
 */
size_t print_dlistint(const dlistint_t *h)
{
	size_t hops;

	hops = 0;
	while (h != NULL)
	{
		printf("%d\n", h->n);
		hops++;
		h = h->next;
	}
	return (hops);
}
