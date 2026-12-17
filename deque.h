#pragma once

#include "building.h"
#include <stdbool.h>
#include <stddef.h>

typedef struct Node node_t;
typedef struct Deque deque_t;

deque_t *deque_create(void);
void deque_destroy(deque_t *d);
void deque_clear(deque_t *d);

size_t deque_size(const deque_t *d);

bool deque_push_front(deque_t *d, Building *b);
bool deque_push_back(deque_t *d, Building *b);
bool deque_pop_front(deque_t *d);
bool deque_pop_back(deque_t *d);

Building *deque_front(const deque_t *d);
Building *deque_back(const deque_t *d);

node_t *deque_begin(const deque_t *d);
node_t *deque_end(const deque_t *d);
node_t *deque_next(const node_t *n);
node_t *deque_prev(const node_t *n);
Building *deque_building(const node_t *n);

node_t *deque_get(const deque_t *d, size_t index);

bool deque_insert(deque_t *d, Building *b, size_t index);
bool deque_remove(deque_t *d, size_t index);
bool deque_swap(node_t *a, node_t *b);

deque_t *deque_from_array(Building **arr, size_t size);
Building **deque_to_array(const deque_t *d);