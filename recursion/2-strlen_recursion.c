#include "main.h"

/**
 *
 *
 *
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
