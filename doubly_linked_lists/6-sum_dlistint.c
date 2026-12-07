#include "lists.h"

/**
 * sum_dlistint - Calculates the sum of all nodes in a doubly linked list
 * @head: Pointer to the first node of the list
 *
 * Return: Sum of all integers, or 0 if the list is empty
 */
int sum_dlistint(dlistint_t *head)
{
	int sum;

	sum = 0;
	while (head != NULL)
	{
		sum += head->n;
		head = head->next;
	}
	return (sum);
}
