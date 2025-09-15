#ifndef _LIST_H
#define _LIST_H

#include <stdlib.h>

typedef struct {
	void *arr;
	size_t size;
	size_t cap;
	size_t len;
} list;

void list_new(list*, size_t);
void list_new_from_cap(list*, size_t, size_t);
void list_destroy(list*);

int list_add(list*, const void*);
int list_remove_at(list*, size_t);
void *list_get(const list*, size_t);
void list_clear(list*);

#endif
