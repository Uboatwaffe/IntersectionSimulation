//
// Created by freitag on 11/15/26.
//

#ifndef SYMULACJASKRZYZOWANIA_FUNCTIONS_H
#define SYMULACJASKRZYZOWANIA_FUNCTIONS_H


#include <time.h>
#include <signal.h>



/**
 * Struct that has the data of specific car
 */
struct CAR {
    /**
     * This field represents the direction this car is going
     */
    int direction;

    /**
     * This field represents the lane this car is in
     */
    int lane;

    /**
     * This field stores the time when this car was created
     * It is used to calculate how long each car waited
     */
    time_t start;

    /**
     * This field stores the ASCII drawing of this car:
     * [o1o] - id from range 0-9
     * [1-1] - id from range 10-99
     * [111] - id from range 100-999
     */
    char car[6];
};


/**
 * This function prints an empty space that is as long as ASCII representation of the car
 */
void print_empty_car(void);

/**
 * This function prints the spacing from the left side of the screen
 * Its length is equal to length of left/right direction
 */
void print_spacing(void);


/**
 * This function prints the horizontal curb, its used to distinguish where each direction starts/ends
 * Its length is equal to length of left/right direction
 */
void print_horizontal_curb(void);


/**
 * This function prints the horizontal separator, its used to separate the lanes of direction
 * Its length is equal to length of left/right direction
 */
void print_horizontal_separator(void);

/**
 * This function prints empty space long as (cars width + 2 spaces) times amount of lanes
 * @param lanes amount of lanes in the current simulation
 */
void print_intersection_empty(int lanes, int line, int command);


/**
 * This function prints wraps few function, it prints a whole line of curbs interrupted by empty space
 * @param lanes amount of lanes in the current simulation
 */
void print_horizontal_line_curb(int lanes, int command);


/**
 * This function prints wraps few function, it prints a whole line of separators interrupted by empty space
 * @param lanes amount of lanes in the current simulation
 */
void print_horizontal_line_separator(int lanes, int command);


/**
 * This function prints out which direction are now permitted to cross the intersection
 * @param signal represents the direction from which the traffic will flow
 */
void display_signal(int signal);


/**
 * This function removes every first car in each lane
 * Its used to delete cars that have left the queue
 * @param cars array of every car travelling in one direction
 * @param carsCount amount of cars in this queue
 * @param direction (redundant) direction which will be modified
 * @param lanes amount of lanes in the simulation
 * @return new size of cars array
 */
int remove_first_cars(struct CAR cars[], int carsCount, int direction, int lanes);


/**
 * This function gets every first car from every lane
 * @param cars array of cars coming from one direction
 * @param first_cars array in which the extracted cars will be
 * @param carsCount amount of cars coming in original array
 * @param direction (redundant) code to tell the program at which cars to look at
 * @param lanes amount of lanes in the simulation
 * @return amount of initialized cars in the first_cars array
 */
int get_first_cars(const struct CAR cars[], struct CAR first_cars[], int carsCount, int direction, int lanes);


/**
 * This function updates the main array
 * @param cars main array of every car
 * @param oldCount original size of main array
 * @param up size of array of cars that are on the top
 * @param down size of array of cars that are on the bottom
 * @param left size of array of cars thet are on the left
 * @param right size of array of cars that are on the right
 * @param carsUp array of cars that are on the top
 * @param carsDown array of cars that are on the bottom
 * @param carsLeft array of cars that are on the left
 * @param carsRight array of cars that are on the right
 * @return new size of the main array
 */
int update_main_array(struct CAR cars[], int oldCount, int up, int down, int left, int right, struct CAR carsUp[], struct CAR carsDown[], struct CAR carsLeft[], struct CAR carsRight[]);


/**
 * This function prints small info during the simulation
 * @param carsCount amount of the cars in the simulation
 * @param interval current delay between showing new drawing
 * @param cars_per_interval amount of cars that are permitted to cross the intersection during each direction change
 */
void print_small_statistics(int carsCount, int interval, int cars_per_interval);


/**
 * This function generates a car inside specified bounds
 * @param cars an array to which the car will be added
 * @param carsCount amount of cars in the array
 * @param top probability of the car spawning on the top
 * @param down probability of the car spawning on the bottom
 * @param left probability of the car spawning on the left
 * @param right probability of the car spawning on the right
 */
void generate_car(struct CAR cars[], int *carsCount, int top, int down, int left, int right, int max);


/**
 * This function sets the game parameters based on the user inputs
 * @param stop_every_iteration flag that stops the simulation every change of signal
 * @param seed seed for the random number generator
 * @param top probability of a car spawning on the top
 * @param down probability of the car spawning on the bottom
 * @param left probability of the car spawning on the left
 * @param right probability of the car spawning on the right
 */
void get_user_decisions(int *stop_every_iteration, int *seed, int *top, int *down, int *left, int *right);


/**
 * This function lets the user decide what to do (its called when he stops the simulation)
 * @param manual flag that indicates whether the program was exited by a human or not
 * @param stop_every_iteration flag that stops the simulation every change of signal
 * @param stop flag that stops the program momentarily
 * @return FALSE if the user decides to exit the program, if not then TRUE
 */
int stop_options(struct CAR cars[], int *manual, int *stop_every_iteration, volatile sig_atomic_t *stop, int num_cars, int seed, int top, int bottom, int left, int right);


void ask_to_load_from_file(int *from_file);

#endif //SYMULACJASKRZYZOWANIA_FUNCTIONS_H
