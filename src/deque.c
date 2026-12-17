#include "deque.h"
#include <stdlib.h>

struct Node {
    Building *building;
    node_t *prev;
    node_t *next;
};

struct Deque {
    node_t *head;
    node_t *tail;
    size_t size;
};

static node_t *new_node(Building *b) {
    node_t *n = malloc(sizeof(*n));
    if (n == NULL) return NULL;
    n->building = b;
    n->prev = NULL;
    n->next = NULL;
    return n;
}

deque_t *deque_create(void) {
    deque_t *d = malloc(sizeof(*d));
    if (d == NULL) return NULL;
    d->head = NULL;
    d->tail = NULL;
    d->size = 0;
    return d;
}

void deque_clear(deque_t *d) {
    if (d == NULL) return;
    node_t *n = d->head;
    while (n != NULL) {
        node_t *next = n->next;
        free(n->building);
        free(n);
        n = next;
    }
    d->head = NULL;
    d->tail = NULL;
    d->size = 0;
}

void deque_destroy(deque_t *d) {
    if (d == NULL) return;
    deque_clear(d);
    free(d);
}

size_t deque_size(const deque_t *d) {
    if (d == NULL) return 0;
    return d->size;
}

bool deque_push_front(deque_t *d, Building *b) {
    if (d == NULL || b == NULL) return false;
    node_t *n = new_node(b);
    if (n == NULL) return false;
    if (d->head == NULL) {
        d->head = d->tail = n;
    } else {
        n->next = d->head;
        d->head->prev = n;
        d->head = n;
    }
    d->size++;
    return true;
}

bool deque_push_back(deque_t *d, Building *b) {
    if (d == NULL || b == NULL) return false;
    node_t *n = new_node(b);
    if (n == NULL) return false;
    if (d->tail == NULL) {
        d->head = d->tail = n;
    } else {
        n->prev = d->tail;
        d->tail->next = n;
        d->tail = n;
    }
    d->size++;
    return true;
}

bool deque_pop_front(deque_t *d) {
    if (d == NULL || d->head == NULL) return false;
    node_t *n = d->head;
    d->head = n->next;
    if (d->head != NULL) d->head->prev = NULL;
    else d->tail = NULL;
    free(n->building);
    free(n);
    d->size--;
    return true;
}

bool deque_pop_back(deque_t *d) {
    if (d == NULL || d->tail == NULL) return false;
    node_t *n = d->tail;
    d->tail = n->prev;
    if (d->tail != NULL) d->tail->next = NULL;
    else d->head = NULL;
    free(n->building);
    free(n);
    d->size--;
    return true;
}

Building *deque_front(const deque_t *d) {
    if (d == NULL || d->head == NULL) return NULL;
    return d->head->building;
}

Building *deque_back(const deque_t *d) {
    if (d == NULL || d->tail == NULL) return NULL;
    return d->tail->building;
}

node_t *deque_begin(const deque_t *d) {
    if (d == NULL) return NULL;
    return d->head;
}

node_t *deque_end(const deque_t *d) {
    if (d == NULL) return NULL;
    return d->tail;
}

node_t *deque_next(const node_t *n) {
    if (n == NULL) return NULL;
    return n->next;
}

node_t *deque_prev(const node_t *n) {
    if (n == NULL) return NULL;
    return n->prev;
}

Building *deque_building(const node_t *n) {
    if (n == NULL) return NULL;
    return n->building;
}

node_t *deque_get(const deque_t *d, size_t index) {
    if (d == NULL || index >= d->size) return NULL;
    node_t *n = d->head;
    for (size_t i = 0; i < index; i++) n = n->next;
    return n;
}

bool deque_insert(deque_t *d, Building *b, size_t index) {
    if (d == NULL || b == NULL || index > d->size) return false;
    if (index == 0) return deque_push_front(d, b);
    if (index == d->size) return deque_push_back(d, b);

    node_t *cur = deque_get(d, index);
    node_t *n = new_node(b);
    if (n == NULL) return false;

    n->next = cur;
    n->prev = cur->prev;
    cur->prev->next = n;
    cur->prev = n;
    d->size++;
    return true;
}

bool deque_remove(deque_t *d, size_t index) {
    if (d == NULL || index >= d->size) return false;
    if (index == 0) return deque_pop_front(d);
    if (index == d->size - 1) return deque_pop_back(d);

    node_t *n = deque_get(d, index);
    n->prev->next = n->next;
    n->next->prev = n->prev;
    free(n->building);
    free(n);
    d->size--;
    return true;
}

bool deque_swap(node_t *a, node_t *b) {
    if (a == NULL || b == NULL) return false;
    Building *tmp = a->building;
    a->building = b->building;
    b->building = tmp;
    return true;
}

deque_t *deque_from_array(Building **arr, size_t size) {
    if (arr == NULL && size > 0) return NULL;
    deque_t *d = deque_create();
    if (d == NULL) return NULL;
    for (size_t i = 0; i < size; i++) {
        if (!deque_push_back(d, arr[i])) {
            deque_destroy(d);
            return NULL;
        }
    }
    return d;
}

Building **deque_to_array(const deque_t *d) {
    if (d == NULL || d->size == 0) return NULL;
    Building **arr = malloc(d->size * sizeof(*arr));
    if (arr == NULL) return NULL;
    node_t *n = d->head;
    for (size_t i = 0; i < d->size; i++) {
        arr[i] = n->building;
        n = n->next;
    }
    return arr;
}