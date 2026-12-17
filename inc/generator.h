#pragma once

#include "building.h"
#include "deque.h"
#include <stdbool.h>
#include <stddef.h>

Building *generate_building(void);
bool generate_data(deque_t *d, size_t count);

bool generate_ai_data(deque_t *d, size_t count);
bool generate_ai_data_with_runner(deque_t *d, size_t count, int (*run)(const char *));