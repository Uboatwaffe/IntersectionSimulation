//
// Created by freitag on 11/18/26.
//
#include <stdio.h>
#include <stdlib.h>

#include "functions.h"
#include "defines.c"


/**
 * This function saves info about the simulation to the file
 * @param cars an array of every car
 * @param num_cars amount of cars in the array
 * @param seed current seed
 * @param manual flag whether the simulation was run in manual mode
 * @param top_prob probability of a car spawning from the top
 * @param bottom_prob probability of a car spawning from the bottom
 * @param left_prob probability of a car spawning from the left
 * @param right_prob probability of a car spawning from the right
 * @return TRUE if successful, if not then FALSE
 */
int save_to_file(CAR cars[], const int num_cars, const int seed, const int manual, const int top_prob, const int bottom_prob, const int left_prob, const int right_prob) {
    FILE *file = fopen(FILE_PATH, "w");

    if (file == NULL) {
        return FALSE;
    }

    fprintf(file, "%d\n", num_cars);
    fprintf(file, "%d\n", seed);
    fprintf(file, "%d\n", manual);
    fprintf(file, "%d\n", top_prob);
    fprintf(file, "%d\n", bottom_prob);
    fprintf(file, "%d\n", left_prob);
    fprintf(file, "%d\n", right_prob);

    for (int i = 0; i < num_cars; i++) {
        fprintf(file, "%d\n", cars[i].direction);
        fprintf(file, "%d\n", cars[i].lane);
        fprintf(file, "%ld\n", cars[i].start);
        fprintf(file, "%d\n", cars[i].privileged);
        fprintf(file, "%d\n", cars[i].sign);
        fprintf(file, "%s\n", cars[i].car);
    }

    fclose(file);

    return TRUE;
}

/**
 * Local function that informs the user the data in the file is corrupted
 */
void inform_about_error_in_file() {
    printf("\nThere is an error in the file!");
}


/**
 * This function loads the saved data from specified file
 * @param cars an array of cars in this simulation
 * @param num_cars amount of cars that are in this simulation
 * @param seed chosen seed (0 if random)
 * @param stop_every_iteration flag that tells the program to stop every interval
 * @param top probability of a car spawning on the top
 * @param down probability of a car spawning on the bottom
 * @param left probability of a car spawning on the left
 * @param right probability of a car spawning on the right
 */
void load_from_file(CAR cars[], int *num_cars, int* seed, int* stop_every_iteration, int* top, int* down, int* left, int* right) {
    FILE *file = fopen(FILE_PATH, "r");

    if (file == NULL) {
        exit(2);
    }

    int stop_local, seed_local, top_local, down_local, left_local, right_local, num_local;

    int error = FALSE;

    if (fscanf(file, "%d", &num_local) != 1) {
        error = TRUE;
    }
    if (fscanf(file, "%d", &seed_local) != 1) {
        error = TRUE;
    }
    if (fscanf(file, "%d", &stop_local) != 1) {
        error = TRUE;
    }
    if (fscanf(file, "%d", &top_local) != 1) {
        error = TRUE;
    }
    if (fscanf(file, "%d", &down_local) != 1) {
        error = TRUE;
    }
    if (fscanf(file, "%d", &left_local) != 1) {
        error = TRUE;
    }
    if (fscanf(file, "%d", &right_local) != 1) {
        error = TRUE;
    }



    *num_cars = num_local;

    if (seed_local == 0) {
        *seed = time(NULL);
    } else {
        *seed = seed_local;
    }

    *stop_every_iteration = stop_local;
    *top = top_local;
    *down = down_local;
    *left = left_local;
    *right = right_local;

    for (int i = 0; i < num_local; i++) {
        CAR carTemplate = {0};

        if (fscanf(file, " %d", &carTemplate.direction) != 1) {
            printf("Direction out of bounds!");
            error = TRUE;
            break;
        }
        if (fscanf(file, " %d", &carTemplate.lane) != 1) {
            printf("Lane must be an integer!");
            error = TRUE;
            break;
        }
        if (fscanf(file, " %ld", &carTemplate.start) != 1) {
            printf("Start time must be an integer!");
            error = TRUE;
            break;
        }
        if (fscanf(file, " %d", &carTemplate.privileged) != 1) {
            printf("Privileged flag must be either 0 or a 1!");
            error = TRUE;
            break;
        }
        if (fscanf(file, " %d", &carTemplate.sign) != 1) {
            printf("Sign flag must be either 0 or a 1!");
            error = TRUE;
            break;
        }
        if (fscanf(file, " %6s", carTemplate.car) != 1) {
            error = TRUE;
            break;
        }

        if (carTemplate.lane >= LANES) {
            printf("Lane out of bounds!");
            error = TRUE;
            break;
        }

        cars[i] = carTemplate;
    }


    if (error == TRUE) {
        inform_about_error_in_file();
        exit(2);
    }

    fclose(file);
}