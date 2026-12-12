#include <stdio.h>
#include "hash_tables.h"

/**
 * hash_table_print - Prints a hash table in Python dictionary format
 * @ht: Hash table to print
 */
void hash_table_print(const hash_table_t *ht)
{
	unsigned long int i;
	hash_node_t *current;
	int printed_any;

	if (ht == NULL || ht->array == NULL)
		return;

	printed_any = 0;
	putchar('{');
	for (i = 0; i < ht->size; i++)
	{
		current = ht->array[i];
		while (current != NULL)
		{
			if (printed_any)
				printf(", ");
			printf("'%s': '%s'", current->key, current->value);
			printed_any = 1;
			current = current->next;
		}
	}
	printf("}\n");
}
