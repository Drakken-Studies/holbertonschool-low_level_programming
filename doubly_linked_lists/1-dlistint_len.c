#include "lists.h"

/**
 * dlistint_len - Counts the nodes in a doubly linked list
 * @h: Pointer to the first node of the list
 *
 * Return: Number of nodes in the list
 */
size_t dlistint_len(const dlistint_t *h)
{
	size_t hops;

	hops = 0;
	while (h != NULL)
	{
		hops++;
		h = h->next;
	}
	return (hops);
}
