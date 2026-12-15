#include <stdlib.h>
#include <string.h>
#include "store.h"

/**
 * store_init - initializes store
 * @st: store
 */
void store_init(store_t *st)
{
	if (st)
		st->head = NULL;
}

/**
 * store_add - adds session to store
 * @st: store
 * @s: session
 * Return: 1 on success, 0 on failure
 */
int store_add(store_t *st, session_t *s)
{
	node_t *n, *c;

	if (!st || !s || !s->id)
	{
		session_destroy(s);
		return (0);
	}
	for (c = st->head; c; c = c->next)
	{
		if (c->sess == s)
			return (0);
		if (c->sess && c->sess->id && strcmp(c->sess->id, s->id) == 0)
		{
			session_destroy(s);
			return (0);
		}
	}
	n = malloc(sizeof(*n));
	if (!n)
	{
		session_destroy(s);
		return (0);
	}
	n->sess = s;
	n->next = st->head;
	st->head = n;
	return (1);
}

/**
 * store_get - gets session by id
 * @st: store
 * @id: session id
 * Return: session or NULL
 */
session_t *store_get(store_t *st, const char *id)
{
	node_t *c;

	if (!st || !id)
		return (NULL);
	for (c = st->head; c; c = c->next)
		if (c->sess && c->sess->id && strcmp(c->sess->id, id) == 0)
			return (c->sess);
	return (NULL);
}

/**
 * store_delete - deletes session by id
 * @st: store
 * @id: session id
 * @out: optional output pointer
 * Return: 1 if deleted, 0 otherwise
 */
int store_delete(store_t *st, const char *id, session_t **out)
{
	node_t *c, *p = NULL;

	if (out)
		*out = NULL;
	if (!st || !id)
		return (0);
	for (c = st->head; c; p = c, c = c->next)
		if (c->sess && c->sess->id && strcmp(c->sess->id, id) == 0)
		{
			if (p)
				p->next = c->next;
			else
				st->head = c->next;
			if (out)
				*out = c->sess;
			else
				session_destroy(c->sess);
			free(c);
			return (1);
		}
	return (0);
}

/**
 * store_destroy - frees entire store
 * @st: store
 */
void store_destroy(store_t *st)
{
	node_t *c, *nx;

	if (!st)
		return;
	for (c = st->head; c; c = nx)
	{
		nx = c->next;
		session_destroy(c->sess);
		free(c);
	}
	st->head = NULL;
}
