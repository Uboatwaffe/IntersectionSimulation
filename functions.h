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
     * This field is a flag indicating whether a car enforces change of current direction signal
     */
    int privileged;

    int sign;

    /**
     * This field stores the ASCII drawing of this car:
     * [o1o] - id from range 0-9
     * [1-1] - id from range 10-99
     * [111] - id from range 100-999
     */
    char car[6];
};

typedef struct CAR CAR;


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
 * @param line flag that tells the function whether to paint the visual help or not
 * @param command variables that tells the program which directions are permitted to go
 */
void print_intersection_empty(int lanes, int line, int command);


/**
 * This function prints wraps few function, it prints a whole line of curbs interrupted by empty space
 * @param command variables that tells the program which directions are permitted to go
 * @param lanes amount of lanes in the current simulation
 */
void print_horizontal_line_curb(int lanes, int command);


/**
 * This function prints wraps few function, it prints a whole line of separators interrupted by empty space
 * @param lanes amount of lanes in the current simulation
 * @param command variables that tells the program which directions are permitted to go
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
int remove_first_cars(CAR cars[], int carsCount, int direction, int lanes);


/**
 * This function gets every first car from every lane from specified direction
 * @param cars an array of cars waiting in the queue
 * @param first_cars an array of first cars from each lane
 * @param carsCount amount of cars in the original array
 * @param lanes amount of lanes in the simulation
 * @return
 */
int get_first_cars(const CAR cars[], CAR first_cars[], int carsCount, int lanes);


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
int update_main_array(CAR cars[], int oldCount, int up, int down, int left, int right, const CAR carsUp[], const CAR carsDown[], const CAR carsLeft[], const CAR carsRight[]);


/**
 * This function prints small info during the simulation
 * @param carsCount amount of the cars in the simulation
 * @param interval current delay between showing new drawing
 * @param cars_per_interval amount of cars that are permitted to cross the intersection during each direction change
 * @param current_interval number of the current interval
 */
void print_small_statistics(int carsCount, int interval, int cars_per_interval, int current_interval);


/**
 * This function generates a car inside specified bounds
 * @param cars an array to which the car will be added
 * @param carsCount amount of cars in the array
 * @param top probability of the car spawning on the top
 * @param down probability of the car spawning on the bottom
 * @param left probability of the car spawning on the left
 * @param right probability of the car spawning on the right
 * @param max id of the car to be created
 */
void generate_car(CAR cars[], int *carsCount, int top, int down, int left, int right, int max);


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
 * @param cars array that contains every car in the simulation
 * @param manual flag that indicates whether the program was exited by a human or not
 * @param stop_every_iteration flag that stops the simulation every change of signal
 * @param stop flag that stops the program momentarily
 * @param num_cars amount of cars in the simulation
 * @param seed chosen seed
 * @param top probability of a car spawning from the top
 * @param bottom probability of a car spawning from the bottom
 * @param left probability of a car spawning from the left
 * @param right probability of a car spawning from the right
 * @return FALSE if the user decides to exit the program, if not then TRUE
 */
int stop_options(CAR cars[], int *manual, int *stop_every_iteration, volatile sig_atomic_t *stop, int num_cars, int seed, int top, int bottom, int left, int right);


/**
 * This function asks the user whether he wants to load the data from file, handles response
 * @param from_file flag that is passed back to the caller to inform about the user decision
 */
void ask_to_load_from_file(int *from_file);


/**
 * This function prints the upper half of the intersection populated with cars
 * @param command current permitted directions
 * @param cars an array of cars
 * @param lane current lane
 */
void print_intersection_with_car_right_and_up(int command, CAR cars[], int lane);


/**
 * This function prints the lower half of the intersection populated with cars
 * @param command current permitted directions
 * @param cars an array of cars
 * @param lane current lane
 */
void print_intersection_with_car_left_and_down(int command, CAR cars[], int lane);

/**
 * This function decides which directions are now permitted to proceed through the intersection
 * @param cars an array of every car in the simulation
 * @param numCars amount of cars in 'cars' array
 * @param phase current phase
 * @param info parameter that returns info whether this direction is forced
 * @return direction signal
 */
int get_direction(const CAR cars[], int numCars, int phase, int *info);


/**
 * This function return a populated array containing cars from specified direction
 * @param cars original array of cars
 * @param carsCount amount of cars in the original array
 * @param direction direction from which we populate
 * @param index amount of cars in the new array
 * @return array of cars from specified direction
 */
CAR* populate_array(const CAR cars[], int carsCount, int direction, int* index);

/**
 * This function prints puts cars with the graphic XXXXX in the closed lanes
 * @param cars an array of every car
 * @param carsCount amount of cars in the simulation
 */
void show_closed_lanes(CAR cars[], int *carsCount);

/**
 * This function counts how many ghosts cars there are
 * @param cars an array of every car
 * @param carsCount amount of cars in the simulation
 * @return amount of XXXXX cars
 */
int count_sign_cars(CAR cars[], int carsCount);

/**
 * This function how many closed lanes there are from the specified direction
 * @param direction direction which is to be checked
 * @return amount of closed lanes
 */
int count_ghost_lanes(int direction);

#endif //SYMULACJASKRZYZOWANIA_FUNCTIONS_H
