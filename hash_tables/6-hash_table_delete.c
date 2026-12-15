#include "hash_tables.h"

/**
 * hash_table_delete - deletes a hash table
 * @ht: hash table
 */
void hash_table_delete(hash_table_t *ht)
{
	unsigned long int i;
	hash_node_t *n, *t;

	if (!ht)
		return;
	for (i = 0; i < ht->size; i++)
	{
		n = ht->array[i];
		while (n)
		{
			t = n->next;
			free(n->key);
			free(n->value);
			free(n);
			n = t;
		}
	}
	free(ht->array);
	free(ht);
}
