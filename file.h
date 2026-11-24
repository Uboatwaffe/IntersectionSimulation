//
// Created by freitag on 11/18/26.
//

#ifndef SYMULACJASKRZYZOWANIA_FILE_H
#define SYMULACJASKRZYZOWANIA_FILE_H
#include "functions.h"


/**
 * This function saves info about the simulation to the file
 * @param cars an array of every car
 * @param num_cars amount of cars in the array
 * @param stop_every_iteration flag whether the simulation was run in manual mode
 * @param seed current seed
 * @param top probability of a car spawning from the top
 * @param down probability of a car spawning from the bottom
 * @param left probability of a car spawning from the left
 * @param right probability of a car spawning from the right
 * @return TRUE if successful, if not then FALSE
 */
void load_from_file(struct CAR cars[], int *num_cars, int* seed, int* stop_every_iteration, int* top, int* down, int* left, int* right);

/**
 * This function loads the saved data from specified file
 * @param cars an array of cars in this simulation
 * @param num_cars amount of cars that are in this simulation
 * @param seed chosen seed (0 if random)
 * @param mode flag that tells the program to stop every interval
 * @param top_prob probability of a car spawning on the top
 * @param bottom_prob probability of a car spawning on the bottom
 * @param left_prob probability of a car spawning on the left
 * @param right_prob probability of a car spawning on the right
 */
int save_to_file(struct CAR cars[], int num_cars, int seed, char mode, int top_prob, int bottom_prob, int left_prob, int right_prob);

#endif //SYMULACJASKRZYZOWANIA_FILE_H
