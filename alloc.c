#define _DEFAULT_SOURCE
#include <stdio.h>
#include <unistd.h>

struct box {
    size_t size;
    int is_free;
    struct box *next;
};

struct box *first = NULL, *last = NULL;

void *my_malloc(size_t size) {
    for (struct box *b = first; b != NULL; b = b->next) {
        if (b->is_free && b->size >= size) {
            b->is_free = 0;
            return b + 1;
        }
    }

    struct box *b = sbrk(sizeof(struct box) + size);
    if (b == (void *)-1) return NULL;

    b->size = size;
    b->is_free = 0;
    b->next = NULL;

    if (first == NULL) first = b;
    else last->next = b;
    last = b;

    return b + 1;
}

void my_free(void *p) {
    if (p == NULL) return;
    struct box *b = (struct box *)p - 1;
    b->is_free = 1;
}

int main(void) {
    void *a = my_malloc(100);
    my_free(a);
    void *c = my_malloc(50);
    printf("first: %p\nsecond: %p\n", a, c);
} 

