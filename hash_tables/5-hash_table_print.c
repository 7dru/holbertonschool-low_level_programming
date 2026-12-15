#include <stdio.h>
#include "hash_tables.h"

/**
 * hash_table_print - prints a hash table
 * @ht: hash table
 */
void hash_table_print(const hash_table_t *ht)
{
	unsigned long int i;
	hash_node_t *t;
	int f = 0;

	if (!ht)
		return;
	printf("{");
	for (i = 0; i < ht->size; i++)
		for (t = ht->array[i]; t; t = t->next)
		{
			if (f)
				printf(", ");
			printf("'%s': '%s'", t->key, t->value);
			f = 1;
		}
	printf("}\n");
}
