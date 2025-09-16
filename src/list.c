#include "list.h"
#include <string.h>
#include <stdlib.h>
#include <stdio.h>


void list_new_from_cap(list_t *output, size_t cap, size_t elemsize) {
	output->len = 0;
	output->cap = cap;
	output->size = elemsize;
	output->arr = realloc(output->arr, output->cap*output->size);
}

void list_new(list_t *output, size_t elemsize) {
	list_new_from_cap(output, 8, elemsize);
}

void list_destroy(list_t *output) {
	free(output->arr);
}

int check_cap(list_t *l) {
	int status = 0;
	if (l->len == l->cap) {
		l->cap *= 2;
		l->arr = realloc(l->arr, l->cap*l->size);
		status = l->arr == NULL? -1: 1;
	}
	else if (l->len < l->cap/4) {
		l->cap /= 2;
		l->arr = realloc(l->arr, l->cap*l->size);
		status = l->arr == NULL? -1: 2;
	}
	return status;
}

int list_add(list_t *l, const void *elem) {
	int err = check_cap(l);
	if (err == -1) return -1;

	void *new_spot = l->arr + l->len*l->size;
	memcpy(new_spot, elem, l->size);
	l->len += 1;

	return 0;
}

int list_remove_at(list_t *l, size_t index) {
	if (index >= l->len) return -1;

	void *spot = list_get(l, index);
	if (index != l->len - 1) {
		memcpy(spot, spot+l->size, l->size*(l->len-index-1));
	}
	l->len -= 1;
	check_cap(l);

	return 0;
}

void *list_get(const list_t *l, size_t index) {
	if (index >= l->len) return NULL;
	void *elem = l->arr + index*l->size;
	return elem;
}

void list_clear(list_t *l) {
	list_new(l, l->size);
}


void print_debug(list_t *l, const char *s) {
	printf("%s\n", s);
	printf("[");
	for (int i = 0; i < l->len; i++) {
		int *elem = list_get(l, i);
		printf(" %d ", *elem);
	}
	printf("]\n");
}

void test_list() {
	list_t l;
	list_new(&l, sizeof(int));

	print_debug(&l, "at first");
	int elem = 5;
	list_add(&l, &elem);
	print_debug(&l, "added one item");
	for (int i = 6; i < 11; i++) {
		elem = i;
		list_add(&l, &elem);
	}
	print_debug(&l, "added multiple");
	list_remove_at(&l, 100);
	list_remove_at(&l, 2);
	list_remove_at(&l, 2);
	list_remove_at(&l, 3);
	print_debug(&l, "removed multiple");
	list_remove_at(&l, 0);
	list_remove_at(&l, 0);
	list_remove_at(&l, 0);
	print_debug(&l, "removed all");
}
