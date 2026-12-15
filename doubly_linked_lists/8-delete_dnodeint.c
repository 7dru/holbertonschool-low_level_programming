#include <stdlib.h>
#include "lists.h"

/**
 * delete_dnodeint_at_index - deletes node at index
 * @head: double pointer to head
 * @index: index of node
 *
 * Return: 1 on success, -1 on failure
 */
int delete_dnodeint_at_index(dlistint_t **head, unsigned int index)
{
	dlistint_t *t;
	unsigned int i = 0;

	if (!head || !*head)
		return (-1);
	t = *head;
	if (index == 0)
	{
		*head = t->next;
		if (*head)
			(*head)->prev = NULL;
		free(t);
		return (1);
	}
	while (t && i++ < index)
		t = t->next;
	if (!t)
		return (-1);
	t->prev->next = t->next;
	if (t->next)
		t->next->prev = t->prev;
	free(t);
	return (1);
}
