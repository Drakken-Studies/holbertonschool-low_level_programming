#include "hash_tables.h"

/**
 * hash_table_print - Prints all elements of a hash table
 * @ht: Pointer to the hash table
 *
 * Return: Nothing
 */
void hash_table_print(const hash_table_t *ht)
{
	hash_node_t *temp;
	unsigned long int i;
	int printed;

	if (ht == NULL)
		return;
	i = 0;
	printed = 0;
	printf("{");
	while (i < ht->size)
	{
		temp = ht->array[i];
		while (temp != NULL)
		{
			if (printed == 1)
			{
				printf(", ");
			}
			printf("'%s': '%s'", temp->key, temp->value);
			printed = 1;
			temp = temp->next;
		}
		i++;
	}
	printf("}\n");
}
