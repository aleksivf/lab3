#include "sort.h"

static size_t partition(deque_t *d, size_t low, size_t high, compare_func_t compare) {
    size_t mid = low + (high - low) / 2;
    Building *pivot = deque_building(deque_get(d, mid));

    deque_swap(deque_get(d, mid), deque_get(d, high));

    size_t i = low;
    for (size_t j = low; j < high; j++) {
        Building *cur = deque_building(deque_get(d, j));
        if (compare(cur, pivot) < 0) {
            deque_swap(deque_get(d, i), deque_get(d, j));
            i++;
        }
    }
    deque_swap(deque_get(d, i), deque_get(d, high));
    return i;
}

static void quick_sort_range(deque_t *d, size_t low, size_t high, compare_func_t compare) {
    if (low >= high) return;

    size_t pivot = partition(d, low, high, compare);
    if (pivot > 0) quick_sort_range(d, low, pivot - 1, compare);
    quick_sort_range(d, pivot + 1, high, compare);
}

bool gnome_sort(deque_t *d, compare_func_t compare) {
    if (d == NULL || compare == NULL) return false;

    size_t size = deque_size(d);
    if (size < 2) return true;

    size_t i = 1;
    while (i < size) {
        Building *cur = deque_building(deque_get(d, i));
        Building *prev = deque_building(deque_get(d, i - 1));

        if (compare(prev, cur) <= 0) {
            i++;
        } else {
            deque_swap(deque_get(d, i), deque_get(d, i - 1));
            if (i > 1) i--;
            else i++;
        }
    }
    return true;
}

bool quick_sort(deque_t *d, compare_func_t compare) {
    if (d == NULL || compare == NULL) return false;

    size_t size = deque_size(d);
    if (size < 2) return true;

    quick_sort_range(d, 0, size - 1, compare);
    return true;
}