#pragma once

#include <stdbool.h>

#define MAX_STR_LEN 64

typedef enum {
    HOUSE_PANEL,
    HOUSE_BRICK,
    HOUSE_MONOLITHIC
} HouseType;

typedef struct {
    char developer_name[MAX_STR_LEN];
    char district_name[MAX_STR_LEN];
    HouseType type;
    int year;
    bool has_elevator;
    bool has_chute;
    int apartments_count;
    int floors_count;
    double avg_area;
} Building;

typedef enum {
    FIELD_DEVELOPER,
    FIELD_DISTRICT,
    FIELD_TYPE,
    FIELD_YEAR,
    FIELD_ELEVATOR,
    FIELD_CHUTE,
    FIELD_APARTMENTS,
    FIELD_FLOORS,
    FIELD_AREA
} SortField;

typedef int (*compare_func_t)(const Building *, const Building *);

int cmp_developer_asc(const Building *a, const Building *b);
int cmp_district_asc(const Building *a, const Building *b);
int cmp_type_asc(const Building *a, const Building *b);
int cmp_year_asc(const Building *a, const Building *b);              // возрастание - ascending
int cmp_elevator_asc(const Building *a, const Building *b);
int cmp_chute_asc(const Building *a, const Building *b);
int cmp_apartments_asc(const Building *a, const Building *b);
int cmp_floors_asc(const Building *a, const Building *b);
int cmp_area_asc(const Building *a, const Building *b);

int cmp_developer_desc(const Building *a, const Building *b);
int cmp_district_desc(const Building *a, const Building *b);
int cmp_type_desc(const Building *a, const Building *b);
int cmp_year_desc(const Building *a, const Building *b);
int cmp_elevator_desc(const Building *a, const Building *b);         // убывание - descending
int cmp_chute_desc(const Building *a, const Building *b);
int cmp_apartments_desc(const Building *a, const Building *b);
int cmp_floors_desc(const Building *a, const Building *b);
int cmp_area_desc(const Building *a, const Building *b);

compare_func_t get_comparator(SortField field, bool desc);