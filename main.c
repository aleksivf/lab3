#include "building.h"
#include "deque.h"
#include "generator.h"
#include "sort.h"
#include "io.h"
#include "cli.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

static void free_deque(deque_t *d) {
    deque_destroy(d);
}

int main(int argc, char *argv[]) {
    Cli cli;
    if (!cli_parse(argc, argv, &cli)) {
        fputs("Usage: -g N | -s | -P [-a] [-t A|D] [-f field] [-i in] [-o out]\n", stderr);
        return 1;
    }

    if (cli.input_file != NULL) {
        if (freopen(cli.input_file, "r", stdin) == NULL) {
            fputs("Cannot open input file\n", stderr);
            return 1;
        }
    }
    if (cli.output_file != NULL) {
        if (freopen(cli.output_file, "w", stdout) == NULL) {
            fputs("Cannot open output file\n", stderr);
            return 1;
        }
    }

    deque_t *d = deque_create();
    if (d == NULL) return 1;

    if (cli.generate) {
        srand((unsigned)time(NULL));
        bool ok = cli.ai ? generate_ai_data(d, cli.generate_count)
                         : generate_data(d, cli.generate_count);
        if (!ok) {
            deque_destroy(d);
            return 1;
        }
    } else if (cli.sort || cli.print) {
        if (!io_read_csv(d)) {
            deque_destroy(d);
            return 1;
        }
    }

    if (cli.sort) {
        compare_func_t cmp = get_comparator(cli.field, cli.order == ORDER_DESC);
        if (!gnome_sort(d, cmp)) {
            deque_destroy(d);
            return 1;
        }
    }

    bool out_ok;
    if (cli.print) out_ok = io_print_table(d);
    else out_ok = io_write_csv(d);

    deque_destroy(d);
    return out_ok ? 0 : 1;
}