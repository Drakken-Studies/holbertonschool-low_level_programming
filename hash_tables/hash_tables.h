#ifndef HASH_TABLES_H
#define HASH_TABLES_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/**
 * struct hash_node_s - Node of a hash table
 * @key: Unique string key
 * @value: Value corresponding to the key
 * @next: Pointer to the next node in the list
 */
typedef struct hash_node_s
{
	char *key;
	char *value;
	struct hash_node_s *next;
} hash_node_t;

/**
 * struct hash_table_s - Hash table data structure
 * @size: Size of the array
 * @array: Array of pointers to linked list nodes
 */
typedef struct hash_table_s
{
	unsigned long int size;
	hash_node_t **array;
} hash_table_t;

/**
 * hash_table_create - Creates a hash table
 * @size: Size of the hash table array
 *
 * Return: Pointer to the new hash table, or NULL on failure
 */
hash_table_t *hash_table_create(unsigned long int size);

/**
 * hash_djb2 - Generates a hash using the djb2 algorithm
 * @str: String to generate a hash from
 *
 * Return: Generated hash value
 */
unsigned long int hash_djb2(const unsigned char *str);

/**
 * key_index - Calculates the array index for a given key
 * @key: Key to generate an index for
 * @size: Size of the hash table array
 *
 * Return: Index at which the key/value pair should be stored
 */
unsigned long int key_index(const unsigned char *key, unsigned long int size);

/**
 * hash_table_set - Adds or updates an element in a hash table
 * @ht: Pointer to the hash table
 * @key: Key associated with the element
 * @value: Value associated with the key
 *
 * Return: 1 on success, or 0 on failure
 */
int hash_table_set(hash_table_t *ht, const char *key, const char *value);

/**
 * hash_table_get - Retrieves a value associated with a key
 * @ht: Pointer to the hash table
 * @key: Key to search for
 *
 * Return: Value associated with the key, or NULL if not found
 */
char *hash_table_get(const hash_table_t *ht, const char *key);

/**
 * hash_table_print - Prints all elements of a hash table
 * @ht: Pointer to the hash table
 *
 * Return: Nothing
 */
void hash_table_print(const hash_table_t *ht);

/**
 * hash_table_delete - Deletes a hash table and frees its memory
 * @ht: Pointer to the hash table
 *
 * Return: Nothing
 */
void hash_table_delete(hash_table_t *ht);

#endif
