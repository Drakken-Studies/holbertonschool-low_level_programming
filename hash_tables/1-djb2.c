#include "hash_tables.h"

/**
 * hash_djb2 - Generates a hash using the djb2 algorithm
 * @str: String to generate a hash from
 *
 * Return: Generated hash value
 */
unsigned long int hash_djb2(const unsigned char *str)
{
	unsigned long int hash;
	int c;

	hash = 5381;
	while (*str != '\0')
	{
		c = *str;
		hash = (hash * 33) + c;
		str++;
	}
	return (hash);
}
