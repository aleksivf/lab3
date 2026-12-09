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
