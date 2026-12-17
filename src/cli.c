#include "cli.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static bool parse_size(const char *s, size_t *out) {
    if (s == NULL || s[0] == '\0') return false;
    size_t v = 0;
    for (size_t i = 0; s[i] != '\0'; i++) {
        if (s[i] < '0' || s[i] > '9') return false;
        v = v * 10 + (s[i] - '0');
    }
    *out = v;
    return true;
}

static bool parse_field(const char *s, SortField *out) {
    if (strcmp(s, "developer") == 0) { *out = FIELD_DEVELOPER; return true; }
    if (strcmp(s, "district") == 0)  { *out = FIELD_DISTRICT;  return true; }
    if (strcmp(s, "type") == 0)      { *out = FIELD_TYPE;      return true; }
    if (strcmp(s, "year") == 0)      { *out = FIELD_YEAR;      return true; }
    if (strcmp(s, "elevator") == 0)  { *out = FIELD_ELEVATOR;  return true; }
    if (strcmp(s, "chute") == 0)     { *out = FIELD_CHUTE;     return true; }
    if (strcmp(s, "apartments") == 0){ *out = FIELD_APARTMENTS;return true; }
    if (strcmp(s, "floors") == 0)    { *out = FIELD_FLOORS;    return true; }
    if (strcmp(s, "area") == 0)      { *out = FIELD_AREA;      return true; }
    return false;
}

bool cli_parse(int argc, char *argv[], Cli *cli) {
    if (cli == NULL || argv == NULL || argc < 2) return false;

    cli->generate = false;
    cli->generate_count = 0;
    cli->sort = false;
    cli->order = ORDER_ASC;
    cli->field = FIELD_YEAR;
    cli->print = false;
    cli->ai = false;
    cli->input_file = NULL;
    cli->output_file = NULL;

    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-g") == 0 || strcmp(argv[i], "--generate") == 0) {
            if (i + 1 >= argc || !parse_size(argv[i + 1], &cli->generate_count)) return false;
            cli->generate = true;
            i++;
        }
        else if (strcmp(argv[i], "-a") == 0 || strcmp(argv[i], "--ai") == 0) {
            cli->ai = true;
        }
        else if (strcmp(argv[i], "-s") == 0 || strcmp(argv[i], "--sort") == 0) {
            cli->sort = true;
        }
        else if (strcmp(argv[i], "-P") == 0 || strcmp(argv[i], "--print") == 0) {
            cli->print = true;
        }
        else if (strcmp(argv[i], "-t") == 0 || strcmp(argv[i], "--type") == 0) {
            if (i + 1 >= argc) return false;
            if (strcmp(argv[i + 1], "D") == 0 || strcmp(argv[i + 1], "desc") == 0) cli->order = ORDER_DESC;
            else if (strcmp(argv[i + 1], "A") == 0 || strcmp(argv[i + 1], "asc") == 0) cli->order = ORDER_ASC;
            else return false;
            i++;
        }
        else if (strcmp(argv[i], "-f") == 0 || strcmp(argv[i], "--field") == 0) {
            if (i + 1 >= argc || !parse_field(argv[i + 1], &cli->field)) return false;
            i++;
        }
        else if (strcmp(argv[i], "-i") == 0 || strcmp(argv[i], "--in") == 0) {
            if (i + 1 >= argc) return false;
            cli->input_file = argv[i + 1];
            i++;
        }
        else if (strcmp(argv[i], "-o") == 0 || strcmp(argv[i], "--out") == 0) {
            if (i + 1 >= argc) return false;
            cli->output_file = argv[i + 1];
            i++;
        }
        else {
            return false;
        }
    }

    if (!cli->generate && !cli->sort && !cli->print) return false;
    return true;
}