#include "building.h"
#include <string.h>

int cmp_developer_asc(const Building *a, const Building *b) {
    return strcmp(a->developer_name, b->developer_name);
}

int cmp_district_asc(const Building *a, const Building *b) {
    return strcmp(a->district_name, b->district_name);
}

int cmp_type_asc(const Building *a, const Building *b) {
    return (int)a->type - (int)b->type;
}

int cmp_year_asc(const Building *a, const Building *b) {
    return a->year - b->year;
}

int cmp_elevator_asc(const Building *a, const Building *b) {
    return (int)a->has_elevator - (int)b->has_elevator;
}

int cmp_chute_asc(const Building *a, const Building *b) {
    return (int)a->has_chute - (int)b->has_chute;
}

int cmp_apartments_asc(const Building *a, const Building *b) {
    return a->apartments_count - b->apartments_count;
}

int cmp_floors_asc(const Building *a, const Building *b) {
    return a->floors_count - b->floors_count;
}

int cmp_area_asc(const Building *a, const Building *b) {
    if (a->avg_area < b->avg_area) return -1;
    if (a->avg_area > b->avg_area) return 1;
    return 0;
}

int cmp_developer_desc(const Building *a, const Building *b) { return cmp_developer_asc(b, a); }
int cmp_district_desc(const Building *a, const Building *b) { return cmp_district_asc(b, a); }
int cmp_type_desc(const Building *a, const Building *b) { return cmp_type_asc(b, a); }
int cmp_year_desc(const Building *a, const Building *b) { return cmp_year_asc(b, a); }
int cmp_elevator_desc(const Building *a, const Building *b) { return cmp_elevator_asc(b, a); }
int cmp_chute_desc(const Building *a, const Building *b) { return cmp_chute_asc(b, a); }
int cmp_apartments_desc(const Building *a, const Building *b) { return cmp_apartments_asc(b, a); }
int cmp_floors_desc(const Building *a, const Building *b) { return cmp_floors_asc(b, a); }
int cmp_area_desc(const Building *a, const Building *b) { return cmp_area_asc(b, a); }

compare_func_t get_comparator(SortField field, bool desc) {
    if (desc) {
        switch (field) {
            case FIELD_DEVELOPER:  return cmp_developer_desc;
            case FIELD_DISTRICT:   return cmp_district_desc;
            case FIELD_TYPE:       return cmp_type_desc;
            case FIELD_YEAR:       return cmp_year_desc;
            case FIELD_ELEVATOR:   return cmp_elevator_desc;
            case FIELD_CHUTE:      return cmp_chute_desc;
            case FIELD_APARTMENTS: return cmp_apartments_desc;
            case FIELD_FLOORS:     return cmp_floors_desc;
            case FIELD_AREA:       return cmp_area_desc;
        }
    } else {
        switch (field) {
            case FIELD_DEVELOPER:  return cmp_developer_asc;
            case FIELD_DISTRICT:   return cmp_district_asc;
            case FIELD_TYPE:       return cmp_type_asc;
            case FIELD_YEAR:       return cmp_year_asc;
            case FIELD_ELEVATOR:   return cmp_elevator_asc;
            case FIELD_CHUTE:      return cmp_chute_asc;
            case FIELD_APARTMENTS: return cmp_apartments_asc;
            case FIELD_FLOORS:     return cmp_floors_asc;
            case FIELD_AREA:       return cmp_area_asc;
        }
    }
    return NULL;
}