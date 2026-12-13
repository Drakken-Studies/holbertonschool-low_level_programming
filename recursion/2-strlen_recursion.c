#include "main.h"

/**
 * _strlen_recursion - Returns the length of a string recursively.
 * @s: Pointer to the string.
 *
 * Return: Length of the string.
 */
int _strlen_recursion(char *s)
{
	int i;

	i = 0;
	if (*s != '\0')
	{
		i++;
		_strlen_recusrion(++s);
	}
	return (i);
}
