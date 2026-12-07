#include "hash_tables.h"

/**
 * key_index - Calculates the array index for a given key
 * @key: Key to generate an index for
 * @size: Size of the hash table array
 *
 * Return: Index at which the key/value pair should be stored
 */
unsigned long int key_index(const unsigned char *key, unsigned long int size)
{
	unsigned long int hash;

	hash = (hash_djb2(key) % size);
	return (hash);
}
