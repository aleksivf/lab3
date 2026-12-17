#pragma once

#include "deque.h"
#include <stdbool.h>

bool io_write_csv(const deque_t *d);
bool io_read_csv(deque_t *d);
bool io_print_table(const deque_t *d);