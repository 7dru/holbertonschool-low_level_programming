#include <string.h>
#include "hash_tables.h"

/**
 * hash_table_set - adds element to hash table
 * @ht: hash table
 * @key: key string
 * @value: value string
 *
 * Return: 1 on success, 0 on failure
 */
int hash_table_set(hash_table_t *ht, const char *key, const char *value)
{
	hash_node_t *n, *t;
	char *vc, *kc;
	unsigned long int i;

	if (!ht || !key || !*key || !value)
		return (0);
	i = key_index((const unsigned char *)key, ht->size);
	for (t = ht->array[i]; t; t = t->next)
		if (strcmp(t->key, key) == 0)
		{
			vc = strdup(value);
			if (!vc)
				return (0);
			free(t->value);
			t->value = vc;
			return (1);
		}
	n = malloc(sizeof(hash_node_t));
	kc = strdup(key);
	vc = strdup(value);
	if (!n || !kc || !vc)
	{
		free(n);
		free(kc);
		free(vc);
		return (0);
	}
	n->key = kc;
	n->value = vc;
	n->next = ht->array[i];
	ht->array[i] = n;
	return (1);
}
