//
// Created by freitag on 11/18/26.
//
#include <stdio.h>
#include "functions.h"
#include "defines.c"

struct GAME {
    struct CAR cars[MAX_CARS];
    int num_cars;
    int seed;
    int manual;
    int top_prob;
    int bottom_prob;
    int left_prob;
    int right_prob;
};

struct GAME create_save_object(int num_cars, int seed, int manual, int top_prob, int bottom_prob, int left_prob,
                                int right_prob) {
    struct GAME object;

    object.num_cars = num_cars;
    object.seed = seed;
    object.manual = manual;
    object.top_prob = top_prob;
    object.bottom_prob = bottom_prob;
    object.left_prob = left_prob;
    object.right_prob = right_prob;

    return object;
}



int save_to_file(struct GAME game) {
    FILE *file = fopen(FILE_PATH, "w");

    if (file == NULL) {
        return FALSE;
    }

    /*
    fprintf(file, "%d\n", game.num_cars);
    fprintf(file, "%d\n", game.seed);
    fprintf(file, "%c\n", game.manual);
    fprintf(file, "%d\n", game.top_prob);
    fprintf(file, "%d\n", game.bottom_prob);
    fprintf(file, "%d\n", game.left_prob);
    fprintf(file, "%d\n", game.right_prob);

    fclose(file);
    */
    return TRUE;
}