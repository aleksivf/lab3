#include "generator.h"
#include "io.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define AI_FILE "ollama_output.csv"
#define AI_MODEL "qwen2.5:3b"
#define AI_CMD_SIZE 4096

static const char *developers[] = {
    "PIK", "Samolyot", "Donstroy", "LSR", "MR Group", "A101"
};

static const char *districts[] = {
    "Khamovniki", "Arbat", "Sokol", "Presnensky",
    "Ramenki", "Mitino", "Yasenevo", "Nagatinsky Zaton"
};

static const HouseType types[] = {
    HOUSE_PANEL, HOUSE_BRICK, HOUSE_MONOLITHIC
};

static int rand_range(int min, int max) {
    return min + rand() % (max - min + 1);
}

Building *generate_building(void) {
    Building *b = malloc(sizeof(*b));
    if (b == NULL) return NULL;

    const char *dev = developers[rand_range(0, 5)];
    const char *dist = districts[rand_range(0, 7)];
    HouseType type = types[rand_range(0, 2)];

    int floors;
    if (type == HOUSE_PANEL) floors = rand_range(5, 17);
    else if (type == HOUSE_BRICK) floors = rand_range(3, 12);
    else floors = rand_range(5, 30);

    int year = rand_range(1960, 2026);

    bool has_elevator = floors > 5 ? true : (rand_range(0, 1) == 1);

    bool has_chute;
    int chance = rand_range(0, 99);
    if (year < 1990) has_chute = chance < 80;
    else if (year <= 2009) has_chute = chance < 50;
    else has_chute = chance < 15;

    int apartments = rand_range(2, 4) * floors * rand_range(1, 6);

    double avg_area = rand_range(2000, 15000) / 100.0;

    strcpy(b->developer_name, dev);
    strcpy(b->district_name, dist);
    b->type = type;
    b->year = year;
    b->has_elevator = has_elevator;
    b->has_chute = has_chute;
    b->apartments_count = apartments;
    b->floors_count = floors;
    b->avg_area = avg_area;

    return b;
}

bool generate_data(deque_t *d, size_t count) {
    if (d == NULL) return false;

    for (size_t i = 0; i < count; i++) {
        Building *b = generate_building();
        if (b == NULL) return false;
        if (!deque_push_back(d, b)) {
            free(b);
            return false;
        }
    }
    return true;
}

bool generate_ai_data(deque_t *d, size_t count) {
    return generate_ai_data_with_runner(d, count, system);
}

bool generate_ai_data_with_runner(deque_t *d, size_t count, int (*run)(const char *)) {
    if (d == NULL || run == NULL) return false;
    if (count == 0) return true;

    char cmd[AI_CMD_SIZE];
    snprintf(cmd, sizeof(cmd),
             "ollama run %s 'Wygeneruj dokładnie %zu budynków mieszkalnych w Moskwie w formacie CSV. "
             "Zwróć tylko CSV. Nagłówek: Developer,District,Type,Year,Elevator,Chute,"
             "Apartments,Floors,Average area\n"
             "Używaj tylko prawdziwych moskiewskich deweloperów: PIK, Samolyot, Donstroy, LSR, MR Group, A101. "
             "Używaj tylko prawdziwych moskiewskich dzielnic: Khamovniki, Arbat, Sokol, Presnensky, Ramenki, Mitino, Yasenevo. "
             "Type: 0 panel, 1 brick, 2 monolith. Year: 1960-2026. "
             "Elevator i chute: 0 lub 1. Floors: 3-30. "
             "Apartments: floors razy 2-4 razy 1-6 klatek. "
             "Area: 20-150 z dwoma miejscami po przecinku. Bez pustych linii. Bez dodatkowego tekstu.' > %s",
             AI_MODEL, count, AI_FILE);

    if (run(cmd) != 0) {
        remove(AI_FILE);
        return false;
    }

    deque_t *tmp = deque_create();
    if (tmp == NULL) {
        remove(AI_FILE);
        return false;
    }

    if (freopen(AI_FILE, "r", stdin) == NULL) {
        deque_destroy(tmp);
        remove(AI_FILE);
        return false;
    }

    bool ok = io_read_csv(tmp);
    remove(AI_FILE);

    if (!ok || deque_size(tmp) != count) {
        deque_destroy(tmp);
        return false;
    }

    while (deque_size(tmp) > 0) {
        Building *b = deque_building(deque_begin(tmp));
        Building *copy = malloc(sizeof(*copy));
        if (copy == NULL) {
            deque_destroy(tmp);
            return false;
        }
        *copy = *b;
        deque_pop_front(tmp);
        if (!deque_push_back(d, copy)) {
            free(copy);
            deque_destroy(tmp);
            return false;
        }
    }

    deque_destroy(tmp);
    return true;
}