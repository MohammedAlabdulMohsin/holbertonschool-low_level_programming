#include <stdlib.h>
#include <string.h>
#include "session.h"

static char *dup_cstr(const char *src)
{
	size_t len;
	char *dst;

	if (!src)
		return NULL;

	len = strlen(src) + 1;
	dst = (char *)malloc(len);
	if (!dst)
		return NULL;

	memcpy(dst, src, len);
	return dst;
}

session_t *session_create(const char *id, unsigned int uid,
	const unsigned char *data, size_t data_len)
{
	session_t *s;

	if (!id)
		return NULL;

	s = (session_t *)malloc(sizeof(*s));
	if (!s)
		return NULL;

	s->id = NULL;
	s->uid = uid;
	s->data = NULL;
	s->data_len = 0;

	s->id = dup_cstr(id);
	if (!s->id) {
		free(s);
		return NULL;
	}

	if (data_len > 0) {
		if (!data) {
			free(s->id);
			free(s);
			return NULL;
		}

		s->data = (unsigned char *)malloc(data_len);
		if (!s->data) {
			free(s->id);
			free(s);
			return NULL;
		}

		memcpy(s->data, data, data_len);
		s->data_len = data_len;
	}

	return s;
}

int session_set_data(session_t *s, const unsigned char *data, size_t data_len)
{
	unsigned char *fresh;

	if (!s)
		return 0;

	if (data_len == 0) {
		free(s->data);
		s->data = NULL;
		s->data_len = 0;
		return 1;
	}

	if (!data)
		return 0;

	fresh = (unsigned char *)malloc(data_len);
	if (!fresh)
		return 0;

	memcpy(fresh, data, data_len);
	free(s->data);
	s->data = fresh;
	s->data_len = data_len;
	return 1;
}

void session_destroy(session_t *s)
{
	if (!s)
		return;

	free(s->id);
	s->id = NULL;

	free(s->data);
	s->data = NULL;
	s->data_len = 0;

	free(s);
}
