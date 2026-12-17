#pragma once

#include <stdbool.h>
#include <stddef.h>
#include "building.h"

typedef enum {
    ORDER_ASC,
    ORDER_DESC
} SortOrder;

typedef struct {
    bool generate;
    size_t generate_count;
    bool sort;
    SortOrder order;
    SortField field;
    bool print;
    bool ai;
    const char *input_file;
    const char *output_file;
} Cli;

bool cli_parse(int argc, char *argv[], Cli *cli);