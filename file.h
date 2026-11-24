//
// Created by freitag on 11/18/26.
//

#ifndef SYMULACJASKRZYZOWANIA_FILE_H
#define SYMULACJASKRZYZOWANIA_FILE_H
#include "defines.c"
#include "functions.h"


void load_from_file(struct CAR cars[], int *num_cars, int* seed, int* stop_every_iteration, int* top, int* down, int* left, int* right);

int save_to_file(struct CAR cars[], int num_cars, int seed, char mode, int top_prob, int bottom_prob, int left_prob, int right_prob);

#endif //SYMULACJASKRZYZOWANIA_FILE_H
