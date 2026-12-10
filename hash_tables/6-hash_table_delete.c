#include "hash_tables.h"

/**
 * hash_table_delete - Deletes a hash table and frees its memory
 * @ht: Pointer to the hash table
 *
 * Return: Nothing
 */
void hash_table_delete(hash_table_t *ht)
{
	hash_node_t *temp, *next;
	unsigned long int i;

	if (ht == NULL)
		return;
	i = 0;
	while (i < ht->size)
	{
		temp = ht->array[i];
		while (temp != NULL)
		{
			next = temp->next;
			free(temp->key);
			free(temp->value);
			free(temp);
			temp = next;
		}
		i++;
	}
	free(ht->array);
	free(ht);
}
