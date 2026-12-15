#include <stdlib.h>
#include <string.h>
#include "session.h"

/**
 * session_create - creates a session
 * @id: session id
 * @uid: user id
 * @data: payload
 * @data_len: payload length
 * Return: session pointer or NULL
 */
session_t *session_create(const char *id, unsigned int uid,
			  const unsigned char *data, size_t data_len)
{
	session_t *s;
	size_t n;

	if (!id || (data_len > 0 && !data))
		return (NULL);
	s = malloc(sizeof(*s));
	if (!s)
		return (NULL);
	n = strlen(id) + 1;
	s->id = malloc(n);
	if (!s->id)
	{
		free(s);
		return (NULL);
	}
	memcpy(s->id, id, n);
	s->uid = uid;
	s->data = NULL;
	s->data_len = 0;
	if (data_len > 0)
	{
		s->data = malloc(data_len);
		if (!s->data)
		{
			free(s->id);
			free(s);
			return (NULL);
		}
		memcpy(s->data, data, data_len);
		s->data_len = data_len;
	}
	return (s);
}

/**
 * session_set_data - updates session data
 * @s: session
 * @data: payload
 * @data_len: length
 * Return: 1 on success, 0 on failure
 */
int session_set_data(session_t *s, const unsigned char *data, size_t data_len)
{
	unsigned char *t;

	if (!s || (data_len > 0 && !data))
		return (0);
	if (data_len == 0)
	{
		free(s->data);
		s->data = NULL;
		s->data_len = 0;
		return (1);
	}
	t = realloc(s->data, data_len);
	if (!t)
		return (0);
	s->data = t;
	memcpy(s->data, data, data_len);
	s->data_len = data_len;
	return (1);
}

/**
 * session_destroy - frees a session
 * @s: session
 */
void session_destroy(session_t *s)
{
	if (!s)
		return;
	free(s->id);
	free(s->data);
	free(s);
}
