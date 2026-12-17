#pragma once

#include "deque.h"
#include <stdbool.h>

bool gnome_sort(deque_t *d, compare_func_t compare);
bool quick_sort(deque_t *d, compare_func_t compare);