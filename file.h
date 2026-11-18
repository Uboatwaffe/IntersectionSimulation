//
// Created by freitag on 11/18/26.
//

#ifndef SYMULACJASKRZYZOWANIA_FILE_H
#define SYMULACJASKRZYZOWANIA_FILE_H
#include "defines.c"
#include "functions.h"


struct GAME {
    struct CAR cars[MAX_CARS];
    int num_cars;
    int seed;
    char mode;
    int top_prob;
    int bottom_prob;
    int left_prob;
    int right_prob;
};

struct GAME *create_save_object(int num_cars, int seed, char mode, int top_prob, int bottom_prob, int left_prob,
                                int right_prob);

int save_to_file(struct GAME *game);

#endif //SYMULACJASKRZYZOWANIA_FILE_H
