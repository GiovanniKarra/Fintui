#ifndef _LIST_H
#define _LIST_H

#include <stdlib.h>

typedef struct {
	void *arr;
	size_t size;
	size_t cap;
	size_t len;
} list_t;

void list_new(list_t*, size_t);
void list_new_from_cap(list_t*, size_t, size_t);
void list_destroy(list_t*);

int list_add(list_t*, const void*);
int list_remove_at(list_t*, size_t);
void *list_get(const list_t*, size_t);
void list_clear(list_t*);

#endif
