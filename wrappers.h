//
// Created by freitag on 11/15/26.
//

#ifndef SYMULACJASKRZYZOWANIA_WRAPPERS_H
#define SYMULACJASKRZYZOWANIA_WRAPPERS_H

#include "functions.h"



/**
 * This function draws the top of the intersection
 * @param cars - array of cars that are placed on the top
 * @param num_cars - number of cars
 * @param lanes - how many lanes there are
 * @param oncomingCars - array of cars that come from the opposite direction
 */
static void intersection_vertical_top(struct CAR cars[], int num_cars, int lanes, struct CAR oncomingCars[]);


/**
 * This function draws the bottom of the intersection
 * @param cars - cars that are queuing
 * @param num_cars - amount of cars waiting
 * @param lanes - amount of lanes to be generated
 * @param oncomingCars - array of cars that come from opposite direction
 */
static void intersection_vertical_bottom(struct CAR cars[], int num_cars, int lanes, struct CAR oncomingCars[]);


/**
 * This function draws the top of the sides of intersection
 * Cars are shown on the right
 * @param cars - queuing cars
 * @param num_cars - amount of cars waiting
 * @param lanes - amount of lanes to be generated
 * @param oncomingCars - array of cars coming from opposite direction
 * @param num_oncoming - amount of cars coming from opposite direction
 * @param command - signal that determines which directions are permitted to cross
 */
static void print_intersection_horizontal_top(struct CAR cars[], int num_cars, int lanes, struct CAR oncomingCars[], int num_oncoming, int command);


/**
 * This function prints the intersection mid-phase, that is it deletes
 * the cars and shows them moving through the intersection
 * @param cars - array of cars at the intersection
 * @param carsCount - pointer to amount of cars in the array/intersection
 * @param lanes - how many lanes to draw
 * @param command - which directions are currently going through the intersection
 */
static void print_intersection_mid_phase(CAR cars[], int *carsCount, int lanes, int command);

/**
 * This function draws the bottom of the sides of the intersection
 * Cars are shown on the left
 * @param cars - queuing cars
 * @param num_cars - amount of cars waiting
 * @param lanes - amount of lanes to be generated
 * @param oncomingCars - array of cars coming from opposite direction
 * @param num_oncoming - amount of cars coming from opposite direction
 * @param command - signal that determines which directions are permitted to cross
 */
static void print_intersection_horizontal_bottom(struct CAR cars[], int num_cars, int lanes, struct CAR oncomingCars[], int num_oncoming, int command);


/**
 * This function decides whether to paint the top or the bottom of the sides of the intersection
 * @param cars - queuing cars
 * @param num_cars - amount of cars waiting
 * @param top - if TRUE calls the (...)_horizontal_top function, if not calls the (...)_horizontal_bottom function
 * @param lanes - amount of lanes to be generated
 * @param carsOncoming an array of oncoming cars
 * @param num_oncoming - amount of cars coming from opposite direction
 * @param command - signal that determines which directions are permitted to cross
 */
void print_intersection_horizontal(struct CAR cars[], int num_cars, int top, int lanes, struct CAR carsOncoming[], int num_oncoming, int command);


/**
 * This function decides whether to paint the top or the bottom of the intersection
 * @param cars - queuing cars
 * @param num_cars - amount of cars waiting
 * @param top - if TRUE calls the (...)_vertical_top function, if not calls the (...)_vertical_bottom function
 * @param lanes - amount of lanes to be generated
 * @param oncomingCars - array of cars coming from opposite direction
 */
void print_intersection_vertical(struct CAR cars[], int num_cars, int top, int lanes, struct CAR oncomingCars[]);

/*
*           I [o#o] :       I
*           I [o#o] :       I
 *          I [o#o] :       I
 *  -------                  -----------
 *                           [o#o]
 *  -------                  -----------
 *    [o#o]
 *  -------                  -----------
*          I       : [o#o] I
 *         I       : [o#o] I
 *         I       : [o#o] I
 */
/**
 * This function sorts the cars by direction they are coming from and calls the corresponding functions for them
 * @param cars - every car in the intersection
 * @param carsCount - amount fo cars in the intersection
 * @param lanes - amount of lanes to be generated
 * @param command - signal that tells the simulation which directions are allowed to cross
 */
static void print_intersection(const struct CAR cars[], const int *carsCount, int lanes, int command);


/**
 * This function prints the intersection mid-phase, that is it deletes
 * the cars and shows them moving through the intersection
 * @param cars - array of cars at the intersection
 * @param carsCount - pointer to amount of cars in the array/intersection
 * @param lanes - how many lanes to draw
 * @param command - which directions are currently going through the intersection
 */
static void print_intersection_late_phase(struct CAR cars[], int *carsCount, int lanes, int command);



/**
 * This function lets the user decide what to do when the requested stop happens
 * @param stop_every_iteration flag that stops the simulation every change of signal
 * @param manual flag that indicates whether the program was exited by a human or not
 * @return FALSE if the user decides to exit the simulation, if not then TRUE
 */
int short_stop_options(int *stop_every_iteration, int *manual);


/**
 * This function prints the whole screen, its a wrapper of a few functions
 * @param cars an array of every car
 * @param carsCount pointer to amount of cars in this simulation
 * @param command UP & DOWN or LEFT & RIGHT (which directions are permitted to go)
 * @param mid_phase flag that tells the program whether to paint everything as it is or do the animation
 * @param current_interval information about how many intervals there have been
 * @param phase current phase of simulation
 */
void print_whole_screen(struct CAR cars[], int *carsCount, int command, int mid_phase, int current_interval, int phase, int late_phase);

#endif //SYMULACJASKRZYZOWANIA_WRAPPERS_H
