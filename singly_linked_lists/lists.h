#ifndef LISTS_H
#define LISTS_H
#include <stddef.h>

/**
 * struct list_s - singly linked list
 * @str: string - (malloc'ed string)
 * @len: length of the string
 * @next: points to the next node
 *
 * Description: singly linked list node structure
 */
typedef struct list_s
{
	char *str;
	unsigned int len;
	struct list_s *next;
} list_t;

/**
 * print_list - a function that prints all the elements of a list_t list.
 *
 * @h: pointer to head.
 *
 * Return: number of node hops.
 */

size_t print_list(const list_t *h);

/**
 * _putchar - function that prints a character to stdout.
 *
 * @c: given character.
 *
 * Return: 0 on successful run.
 */

int _putchar(char c);

#endif
