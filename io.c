#include "io.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const char *type_to_str(HouseType t) {
    if (t == HOUSE_PANEL) return "PANEL";
    if (t == HOUSE_BRICK) return "BRICK";
    if (t == HOUSE_MONOLITHIC) return "MONOLITH";
    return "UNKNOWN";
}

static bool parse_type(const char *s, HouseType *out) {
    if (strcmp(s, "PANEL") == 0 || strcmp(s, "0") == 0) { *out = HOUSE_PANEL; return true; }
    if (strcmp(s, "BRICK") == 0 || strcmp(s, "1") == 0) { *out = HOUSE_BRICK; return true; }
    if (strcmp(s, "MONOLITH") == 0 || strcmp(s, "2") == 0) { *out = HOUSE_MONOLITHIC; return true; }
    if (strcmp(s, "MONOLITHIC") == 0) { *out = HOUSE_MONOLITHIC; return true; }
    return false;
}

bool io_write_csv(const deque_t *d) {
    if (d == NULL) return false;

    if (puts("Developer,District,Type,Year,Elevator,Chute,Apartments,Floors,Average area") == EOF)
        return false;

    node_t *n = deque_begin(d);
    while (n != NULL) {
        Building *b = deque_building(n);
        if (printf("%s,%s,%d,%d,%d,%d,%d,%d,%.2f\n",
                   b->developer_name, b->district_name, (int)b->type, b->year,
                   (int)b->has_elevator, (int)b->has_chute,
                   b->apartments_count, b->floors_count, b->avg_area) < 0)
            return false;
        n = deque_next(n);
    }
    return true;
}

bool io_read_csv(deque_t *d) {
    if (d == NULL) return false;

    char line[512];
    if (fgets(line, sizeof(line), stdin) == NULL) return false;
    if (strncmp(line, "Developer,District,Type,Year,Elevator,Chute,Apartments,Floors,Average area", 76) != 0)
        return false;

    while (fgets(line, sizeof(line), stdin) != NULL) {
        if (line[0] == '\n' || line[0] == '\r') continue;

        char dev[MAX_STR_LEN], dist[MAX_STR_LEN], type_str[32];
        int year, elev, chute, apts, floors;
        double area;

        if (sscanf(line, "%63[^,],%63[^,],%31[^,],%d,%d,%d,%d,%d,%lf",
                   dev, dist, type_str, &year, &elev, &chute, &apts, &floors, &area) != 9)
            return false;

        HouseType type;
        if (!parse_type(type_str, &type)) return false;

        Building *b = malloc(sizeof(*b));
        if (b == NULL) return false;

        strcpy(b->developer_name, dev);
        strcpy(b->district_name, dist);
        b->type = type;
        b->year = year;
        b->has_elevator = elev != 0;
        b->has_chute = chute != 0;
        b->apartments_count = apts;
        b->floors_count = floors;
        b->avg_area = area;

        if (!deque_push_back(d, b)) {
            free(b);
            return false;
        }
    }
    return ferror(stdin) == 0;
}

bool io_print_table(const deque_t *d) {
    if (d == NULL) return false;

    if (printf("%-20s %-20s %-10s %-6s %-8s %-8s %-10s %-7s %-12s\n",
               "Developer", "District", "Type", "Year",
               "Elevator", "Chute", "Apartments", "Floors", "Average area") < 0)
        return false;

    node_t *n = deque_begin(d);
    while (n != NULL) {
        Building *b = deque_building(n);
        if (printf("%-20s %-20s %-10s %-6d %-8s %-8s %-10d %-7d %-12.2f\n",
                   b->developer_name, b->district_name, type_to_str(b->type),
                   b->year, b->has_elevator ? "YES" : "NO",
                   b->has_chute ? "YES" : "NO",
                   b->apartments_count, b->floors_count, b->avg_area) < 0)
            return false;
        n = deque_next(n);
    }
    return true;
}