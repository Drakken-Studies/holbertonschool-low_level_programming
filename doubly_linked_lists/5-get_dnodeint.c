#include "lists.h"

/**
 * get_dnodeint_at_index - Gets a node at a specified index
 * @head: Pointer to the first node of the list
 * @index: Index of the requested node
 *
 * Return: Address of the requested node, or NULL if it does not exist
 */
dlistint_t *get_dnodeint_at_index(dlistint_t *head, unsigned int index)
{
	unsigned int i;

	i = 0;
	while (head != NULL)
	{
		if (i == index)

		{
			return (head);
		}
		else
		{
			i++;
			head = head->next;
		}
	}
	return (NULL);
}
