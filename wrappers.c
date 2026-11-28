#include <stdio.h>
#include <stdlib.h>
#include "functions.h"
#include "statistics.h"
#include "defines.c"


/**
 * This function draws the top of the intersection
 * @param cars - array of cars that are placed on the top
 * @param num_cars - number of cars
 * @param lanes - how many lanes there are
 * @param oncomingCars - array of cars that come from the opposite direction
 * @param skip flag that tells the function to skip every first car in each lane
 */
static void intersection_vertical_top(const CAR cars[], const int num_cars, const int lanes, CAR oncomingCars[], const int skip) {
    int lines_shown = 0;
    int* last_shown = malloc(sizeof(int) * lanes);
    int done = FALSE;

    if (last_shown == NULL) {
        printf("Not enough memory for last shown index print.c");
        exit(1);
    }

    for (int i = 0; i < lanes; i++) {
        last_shown[i] = num_cars + 1;
    }

    printf("\n");


    for (int i = 0; i < CARS_SHOWN; i++) {

        print_spacing();
        printf("%c", VERTICAL_CURB);

        for (int lane = 0; lane < lanes; lane++) {
            int cars_in_current_lane = 0;

            // Counts how many cars are in this lane
            for (int j = 0; j < num_cars; j++) {
                if (cars[j].lane == lane) {
                    cars_in_current_lane += 1;
                }
            }

            // If the program wants to show more spaces than there are cars in this lane prints an empty car
            if (cars_in_current_lane < CARS_SHOWN - lines_shown) {
                print_empty_car();

            } else {
                if (!done) {
                    for (int k = 0; k < cars_in_current_lane - (CARS_SHOWN + skip); k++) {

                        // Iterates over the array from the back and prints the first car that matches the lane
                        for (int j = num_cars - 1; j >= 0; j--) {
                            if (cars[j].lane == lane && last_shown[lane] > j) {
                                // Remembers which index was last shown in this lane as to not display the same car more than once
                                last_shown[lane] = j;
                                break;
                            }
                        }
                    }
                }

                int skipping = FALSE;

                if (skip == TRUE && cars_in_current_lane - 1 < CARS_SHOWN - lines_shown) {
                    print_empty_car();
                    skipping = TRUE;
                }

                if (skipping == FALSE) {
                    for (int k = num_cars - 1; k >= 0; k--) {
                        // prints the cars
                        if (cars[k].lane == lane && k < last_shown[lane]) {
                            last_shown[lane] = k;
                            printf("%c%s%c", ' ', cars[k].car, ' ');
                            break;
                        }
                    }
                }
            }

            if (lane < lanes - 1) {
                printf("%c", VERTICAL_LINE);
            }
        }
        printf("%c", VERTICAL_CURB);

        // Displays empty spaces in the opposite direction (excluding the last/first place)
        if (i != CARS_SHOWN - 1) {
            for (int lane = 0; lane < lanes; lane++) {
                print_empty_car();

                if (lane < lanes - 1) {
                    printf("%c", VERTICAL_LINE);
                }
            }
        } else if (oncomingCars != NULL){ // If there are oncoming cars prints them, if not prints an empty car
            for (int lane = 0; lane < lanes; lane++) {
                if (oncomingCars[lane].start != 0) {
                    printf("%c%s%c", ' ', oncomingCars[lane].car, ' ');
                } else {
                    print_empty_car();
                }

                if (lane < lanes - 1) {
                    printf("%c", VERTICAL_LINE);
                }
            }
        } else { // Backup that prints only empty cars in case there is malicious data
            for (int lane = 0; lane < lanes; lane++) {
                print_empty_car();

                if (lane < lanes - 1) {
                    printf("%c", VERTICAL_LINE);
                }
            }
        }



        lines_shown += 1;
        done = TRUE;
        printf("%c", VERTICAL_CURB);
        printf("%c", '\n');

    }
    free(last_shown);
}


/**
 * This function draws the bottom of the intersection
 * @param cars - cars that are queuing
 * @param num_cars - amount of cars waiting
 * @param lanes - amount of lanes to be generated
 * @param oncomingCars - array of cars that come from opposite direction
 * @param skip flag that tells the function to skip every first car in each lane
 */
static void intersection_vertical_bottom(const CAR cars[], const int num_cars, const int lanes, CAR oncomingCars[], const int skip) {
    int lines_shown = 0;
    int done = FALSE;
    int* last_shown = malloc(sizeof(int) * lanes);

    if (last_shown == NULL) {
        printf("Not enough memory for last shown index print.c");
        exit(1);
    }

    for (int i = 0; i < lanes; i++) {
        last_shown[i] = -1;
    }

    int skipped = TRUE;

    if (skip == TRUE) {
        skipped = FALSE;
    }

    for (int i = 0; i < CARS_SHOWN; i++) {

        print_spacing();
        printf("%c", VERTICAL_CURB);

        if (i != 0) { // Prints empty cars provided this isn't the first line of this component
            for (int lane = 0; lane < lanes; lane++) {
                print_empty_car();

                if (lane < lanes - 1) {
                    printf("%c", VERTICAL_LINE);
                }
            }
        } else if (oncomingCars != NULL){ // Prints the oncoming cars in their lanes, if some are missing it prints an empty car
            for (int lane = 0; lane < lanes; lane++) {
                if (oncomingCars[lane].start != 0) {
                    printf("%c%s%c", ' ', oncomingCars[lane].car, ' ');
                } else {
                    print_empty_car();
                }

                if (lane < lanes - 1) {
                    printf("%c", VERTICAL_LINE);
                }
            }
        } else { // Backup that prints only empty cars in case of malicious data
            for (int lane = 0; lane < lanes; lane++) {
                print_empty_car();


                if (lane < lanes - 1) {
                    printf("%c", VERTICAL_LINE);
                }
            }
        }

        printf("%c", VERTICAL_CURB);



        for (int lane = 0; lane < lanes; lane++) {
            if (skip == TRUE && done == FALSE) {
                skipped = FALSE;
            }

            int cars_in_current_lane = 0;

            // Counts cars in the current lane
            for (int j = 0; j < num_cars; j++) {
                if (cars[j].lane == lane) {
                    cars_in_current_lane += 1;
                }
            }

            if (skip == TRUE) {
                cars_in_current_lane -= 1;
            }

            if (lines_shown >= cars_in_current_lane) { // If the simulation wants to show more lines than there are cars prints an empty car
                print_empty_car();
            } else { // Prints the cars occupying current lane
                for (int k = 0; k < num_cars; k++) {
                    if (cars[k].lane == lane && k > last_shown[lane]) {
                        if (skipped == TRUE) {
                            last_shown[lane] = k;
                            printf("%c%s%c", ' ', cars[k].car, ' ');
                            break;
                        } else {
                            skipped = TRUE;
                        }
                    }
                }
            }

            if (lane < lanes - 1) {
                printf("%c", VERTICAL_LINE);
            }
        }
        lines_shown += 1;
        done = TRUE;


        printf("%c", VERTICAL_CURB);
        printf("%c", '\n');

    }
    free(last_shown);
}


/**
 * This function draws the top of the sides of intersection
 * Cars are shown on the right
 * @param cars - queuing cars
 * @param num_cars - amount of cars waiting
 * @param lanes - amount of lanes to be generated
 * @param oncomingCars - array of cars coming from opposite direction
 * @param num_oncoming - amount of cars coming from opposite direction
 * @param command - signal that determines which directions are permitted to cross
 * @param lines flag that tells whether to paint visual cues as to where traffic goes
 * @param mid flag that indicates that this is a mid-phase paint
 * @param skip flag that tells the program to skip every first car in each lane
 */
static void print_intersection_horizontal_top(const CAR cars[], const int num_cars, const int lanes, CAR oncomingCars[], const int num_oncoming, const int command, const int lines, const int mid, const int skip) {
    int* lanes_spacings = malloc(sizeof(int) * lanes);
    int already_shown = 0;
    int skipped = FALSE;

    if (lanes > 0 && lanes_spacings == NULL) {
        printf("Not enough memory for determining which lanes are occupied (print.c) -> print_intersection_horizontal()\n");
        exit(1);
    }

    for (int i = 0; i < lanes; i++) {
        lanes_spacings[i] = 0;
    }

    // Counts how many cars there are in each lane
    for (int i = 0; i < num_cars; i++) {
        for (int j = 0; j < lanes; j++) {
            if (cars[i].lane == j) {
                lanes_spacings[j] += 1;
            }
        }
    }

    print_horizontal_line_curb(lanes, command);

    for (int i = 0; i < lanes; i++) {
        already_shown = 0;
        skipped = FALSE;

        // Fills up the lane with empty cars so the further prints will align with other elements
        for (int j = 0; j < CARS_SHOWN - 1; j++) {
            print_empty_car();
        }

        // If there is an oncoming car in this lane prints it, if not prints empty car
        if (num_oncoming > 0 && mid == FALSE) {
            if (oncomingCars[i].start == 0) {
                print_empty_car();
            } else {
                printf("%c%s%c", ' ', oncomingCars[i].car, ' ');
            }
        } else {
            print_empty_car();
        }

        if (mid == FALSE) {
            print_intersection_empty(lanes, lines, command);
        } else {
            if (command == DIRECTION_RIGHT || command == DIRECTION_LEFT) {
                print_intersection_with_car_right_and_up(command, oncomingCars, i);
            } else {
                print_intersection_with_car_right_and_up(command, oncomingCars, i);

            }
        }

        if (skip == TRUE && (command == DIRECTION_LEFT || command == DIRECTION_RIGHT)) {
            // Iterates through the array and if the car matches the current lane prints it
            for (int j = 0; j < num_cars; j++) {
                if (cars[j].lane == i && already_shown < CARS_SHOWN) {
                    if (skipped == TRUE) {
                        already_shown += 1;
                        printf("%c%s%c", ' ', cars[j].car, ' ');
                    }
                    skipped = TRUE;
                }
            }
        } else {
            // Iterates through the array and if the car matches the current lane prints it
            for (int j = 0; j < num_cars; j++) {
                if (cars[j].lane == i && already_shown < CARS_SHOWN) {
                    already_shown += 1;
                    printf("%c%s%c", ' ', cars[j].car, ' ');
                }
            }
        }

        printf("%c", '\n');

        if (i < lanes - 1) {
            print_horizontal_line_separator(lanes, command);
        }
    }
    free(lanes_spacings);
}


/**
 * This function draws the bottom of the sides of the intersection
 * Cars are shown on the left
 * @param cars - queuing cars
 * @param num_cars - amount of cars waiting
 * @param lanes - amount of lanes to be generated
 * @param oncomingCars - array of cars coming from opposite direction
 * @param num_oncoming - amount of cars coming from opposite direction
 * @param command - signal that determines which directions are permitted to cross
 * @param lines flag that tells the function whether to print visual cues as to where the traffic goes
 * @param mid flag that indicates that it is mid-phase paint
 * @param skip flag that tells the function to skip every first car in each lane
 */
static void print_intersection_horizontal_bottom(const CAR cars[], const int num_cars, const int lanes, CAR oncomingCars[], const int num_oncoming, const int command, const int lines, const int mid, const int skip) {
    int* lanes_spacings = malloc(sizeof(int) * lanes);
    int* last_shown = malloc(sizeof(int) * lanes);
    int already_shown = 0;

    if (lanes > 0 && lanes_spacings == NULL) {
        printf("Not enough memory for determining which lanes are occupied (print.c) -> print_intersection_horizontal()\n");
        exit(1);
    }

    if (last_shown == NULL && lanes > 0) {
        printf("Not enough memory for counting what index was shown last (print.c)");
        exit(1);
    }


    for (int i = 0; i < lanes; i++) {
        lanes_spacings[i] = 0;
        last_shown[i] = MAX_CARS+1;
    }

    // Counts how many cars there are in each lane
    for (int i = 0; i < num_cars; i++) {
        for (int j = 0; j < lanes; j++) {
            if (cars[i].lane == j) {
                lanes_spacings[j] += 1;
            }
        }
    }

    // prints the horizontal curb
    print_horizontal_line_curb(lanes, command);

    for (int lane = 0; lane < lanes; lane++) {
        already_shown = 0;

        // Prints correct amount of empty cars so further prints align with other elements
        for (int k = 0; k < CARS_SHOWN - lanes_spacings[lane]; k++) {
            print_empty_car();
            already_shown += 1;
        }

        const int cars_in_current_lane = lanes_spacings[lane];
        int skipping = 0;

        if (skip == TRUE && (command == DIRECTION_RIGHT || command == DIRECTION_LEFT)) {
            skipping = 1;
        }


        // Skips over cars that are 'out of bound' (more cars than shown spaces)
        for (int k = 0; k < cars_in_current_lane - (CARS_SHOWN + skipping); k++) {
            for (int j = num_cars - 1; j >= 0; j--) {
                if (cars[j].lane == lane && last_shown[lane] > j) {
                    last_shown[lane] = j;
                    break;
                }
            }
        }

        // TODO: down sometimes bugs (doesnt display empty car) in middle phase
        if (skip == TRUE && cars_in_current_lane <= CARS_SHOWN - already_shown && (command == DIRECTION_RIGHT || command == DIRECTION_LEFT) && already_shown < CARS_SHOWN - 1) {

            already_shown += 1;
            print_empty_car();
        }

        // Prints the cars in this lane
        for (int j = num_cars - 1; j >= 0; j--) {
            if (cars[j].lane == lane && j < last_shown[lane] && already_shown < CARS_SHOWN) {
                printf("%c%s%c", ' ', cars[j].car, ' ');
                already_shown += 1;
                //printf("%d", already_shown);
            }
        }


        if (mid == FALSE) {
            print_intersection_empty(lanes, lines, command);
        } else {
            if (command == DIRECTION_LEFT || command == DIRECTION_RIGHT) {
                print_intersection_with_car_left_and_down(command, oncomingCars, lane);
            } else {
                print_intersection_with_car_left_and_down(command, oncomingCars, lane);
            }
        }

        if (num_oncoming > 0 && mid == FALSE) { // if there are none oncoming cars in this lane prints empty car, if not prints it
            if (oncomingCars[lane].start == 0) {
                print_empty_car();
            } else {
                printf("%c%s%c", ' ', oncomingCars[lane].car, ' ');
            }
        } else {
            print_empty_car();
        }

        printf("%c", '\n');

        if (lane < lanes - 1) {
            print_horizontal_line_separator(lanes, command);
        }
    }
    free(last_shown);
    free(lanes_spacings);
}


/**
 * This function decides whether to paint the top or the bottom of the sides of the intersection
 * @param cars - queuing cars
 * @param num_cars - amount of cars waiting
 * @param top - if TRUE calls the (...)_horizontal_top function, if not calls the (...)_horizontal_bottom function
 * @param lanes - amount of lanes to be generated
 * @param carsOncoming an array of oncoming cars
 * @param num_oncoming - amount of cars coming from opposite direction
 * @param command - signal that determines which directions are permitted to cross
 * @param lines flag that tells the function whether to print visual cues as to where the traffic goes
 * @param mid flag that indicates that it is mid-phase paint
 * @param skip flag that tells the function to skip every first car in each lane
 */
void print_intersection_horizontal(const CAR cars[], const int num_cars, const int top, const int lanes, CAR carsOncoming[], const int num_oncoming, const int command, const int lines, const int mid, const int skip) {
    top ? print_intersection_horizontal_top(cars, num_cars, lanes, carsOncoming, num_oncoming, command, lines, mid, skip) : print_intersection_horizontal_bottom(cars, num_cars, lanes, carsOncoming, num_oncoming, command ,lines, mid, skip);
}


/**
 * This function decides whether to paint the top or the bottom of the intersection
 * @param cars - queuing cars
 * @param num_cars - amount of cars waiting
 * @param top - if TRUE calls the (...)_vertical_top function, if not calls the (...)_vertical_bottom function
 * @param lanes - amount of lanes to be generated
 * @param oncomingCars - array of cars coming from opposite direction
 * @param skip flag that tells the function to skip every first car in each lane
 */
void print_intersection_vertical(const CAR cars[], const int num_cars, const int top, const int lanes, CAR oncomingCars[], const int skip) {
    top ? intersection_vertical_top(cars, num_cars, lanes, oncomingCars, skip) : intersection_vertical_bottom(cars, num_cars, lanes, oncomingCars, skip);
}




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
static void print_intersection(const CAR cars[], const int *carsCount, const int lanes, const int command) {
    int up = 0, down = 0, left = 0, right = 0;

    // counts how many cars are coming from each direction
    for (int i = 0; i < *carsCount; i++) {
        switch (cars[i].direction) {
            case DIRECTION_UP:
                up += 1;
                break;
            case DIRECTION_DOWN:
                down += 1;
                break;
            case DIRECTION_LEFT:
                left += 1;
                break;
            case DIRECTION_RIGHT:
                right += 1;
                break;
            default:
                break;
        }
    }

    // Updates the statistics
    max_queue_right(ADD, right);
    max_queue_left(ADD, left);
    max_queue_bottom(ADD, down);
    max_queue_top(ADD, up);

    CAR* carsUp = malloc( up * sizeof(CAR) );
    CAR* carsDown = malloc( down * sizeof(CAR) );
    CAR* carsLeft = malloc( left * sizeof(CAR) );
    CAR* carsRight = malloc( right * sizeof(CAR) );

    if (carsUp == NULL && up > 0) {
        printf("Dont have memory for top cars (main.c) -> print_intersection()\n");
        exit(1);
    }
    if (left > 0 && carsLeft == NULL ) {
        printf("Dont have memory for left cars (main.c) -> print_intersection()\n");
        exit(1);
    }
    if (right > 0 && carsRight == NULL) {
        printf("Dont have memory for right cars (main.c) -> print_intersection()\n");
        exit(1);
    }
    if (down > 0 && carsDown == NULL) {
        printf("Dont have memory for down cars (main.c) -> print_intersection()\n");
        exit(1);
    }

    int upI = 0, downI = 0, leftI = 0, rightI = 0;

    // Populates the arrays with cars
    for (int i = 0; i < *carsCount; i++) {
        switch (cars[i].direction) {
            case DIRECTION_UP:
                carsUp[upI++] = cars[i];
                break;
            case DIRECTION_DOWN:
                carsDown[downI++] = cars[i];
                break;
            case DIRECTION_LEFT:
                carsLeft[leftI++] = cars[i];
                break;
            case DIRECTION_RIGHT:
                carsRight[rightI++] = cars[i];
                break;
            default:
                break;
        }
    }

    print_intersection_vertical(carsUp, up, TRUE, lanes, NULL, FALSE);
    print_intersection_horizontal(carsRight, right, TRUE, lanes, NULL, 0, command, FALSE, FALSE, FALSE);
    print_intersection_horizontal(carsLeft, left, FALSE, lanes, NULL, 0, command, FALSE, FALSE, FALSE);
    print_horizontal_line_curb(lanes, command);
    print_intersection_vertical(carsDown, down, FALSE,lanes, NULL, FALSE);

    free(carsUp);
    free(carsDown);
    free(carsLeft);
    free(carsRight);
}


/**
 * This function prints the intersection late-phase, that is it deletes
 * the cars and shows them moving through the intersection
 * @param cars - array of cars at the intersection
 * @param carsCount - pointer to amount of cars in the array/intersection
 * @param lanes - how many lanes to draw
 * @param command - which directions are currently going through the intersection
 */
static void print_intersection_mid_phase(CAR cars[], int *carsCount, const int lanes, const int command) {
    int up = 0, down = 0, left = 0, right = 0;

    // counts how many cars are coming from each direction
    for (int i = 0; i < *carsCount; i++) {
        switch (cars[i].direction) {
            case DIRECTION_UP:
                up += 1;
                break;
            case DIRECTION_DOWN:
                down += 1;
                break;
            case DIRECTION_LEFT:
                left += 1;
                break;
            case DIRECTION_RIGHT:
                right += 1;
                break;
            default:
                break;
        }
    }

    // TODO: extract this into function
    CAR* carsUp = malloc( up * sizeof(CAR) );
    CAR* carsDown = malloc( down * sizeof(CAR) );
    CAR* carsLeft = malloc( left * sizeof(CAR) );
    CAR* carsRight = malloc( right * sizeof(CAR) );

    if (carsUp == NULL && up > 0) {
        printf("Dont have memory for top cars (main.c) -> print_intersection()\n");
        exit(1);
    }
    if (left > 0 && carsLeft == NULL ) {
        printf("Dont have memory for left cars (main.c) -> print_intersection()\n");
        exit(1);
    }
    if (right > 0 && carsRight == NULL) {
        printf("Dont have memory for right cars (main.c) -> print_intersection()\n");
        exit(1);
    }
    if (down > 0 && carsDown == NULL) {
        printf("Dont have memory for down cars (main.c) -> print_intersection()\n");
        exit(1);
    }

    int upI = 0, downI = 0, leftI = 0, rightI = 0;

    // Populates the arrays with cars
    for (int i = 0; i < *carsCount; i++) {
        switch (cars[i].direction) {
            case DIRECTION_UP:
                carsUp[upI++] = cars[i];
                break;
            case DIRECTION_DOWN:
                carsDown[downI++] = cars[i];
                break;
            case DIRECTION_LEFT:
                carsLeft[leftI++] = cars[i];
                break;
            case DIRECTION_RIGHT:
                carsRight[rightI++] = cars[i];
                break;
            default:
                break;
        }
    }

    const int direction = command;

    int indexUP = up;
    int indexDOWN = down;
    int indexLEFT = left;
    int indexRIGHT = right;

    // Array containing oncoming cars
    CAR* carsFirst = calloc(lanes, sizeof(CAR));
    CAR* carsSecond = calloc(lanes, sizeof(CAR));

    int num_carsFirst = 0, num_carsSecond = 0;

    if (carsFirst == NULL || carsSecond == NULL) {
        printf("Memory allocation failed\n");
        exit(1);
    }


    if (direction == DIRECTION_UP || direction == DIRECTION_DOWN) {
        num_carsFirst = get_first_cars(carsUp, carsFirst, up, lanes);
        num_carsSecond = get_first_cars(carsDown, carsSecond, down, lanes);
    }

    else if (direction == DIRECTION_LEFT || direction == DIRECTION_RIGHT) {
        num_carsFirst = get_first_cars(carsRight, carsFirst, right, lanes);
        num_carsSecond = get_first_cars(carsLeft, carsSecond, left,  lanes);
    }


    // Updates the statistics
    add_car_top(ADD, up - indexUP);
    add_car_bottom(ADD, down - indexDOWN);
    add_car_left(ADD, left - indexLEFT);
    add_car_right(ADD, right - indexRIGHT);

    // Updates the main array
    *carsCount = update_main_array(cars, *carsCount, indexUP, indexDOWN, indexLEFT, indexRIGHT, carsUp, carsDown, carsLeft, carsRight);

    if (direction == DIRECTION_UP || direction == DIRECTION_DOWN) {
        print_intersection_vertical(carsUp, indexUP, TRUE, lanes, NULL, TRUE);
        print_intersection_horizontal(carsRight, indexRIGHT, TRUE, lanes, carsFirst, num_carsFirst, command, TRUE, TRUE, TRUE);
        print_intersection_horizontal(carsLeft, indexLEFT, FALSE, lanes, carsSecond, num_carsSecond, command, TRUE, TRUE, TRUE);
        print_horizontal_line_curb(lanes, command);
        print_intersection_vertical(carsDown, indexDOWN, FALSE, lanes, NULL, TRUE);
    } else {
        print_intersection_vertical(carsUp, indexUP, TRUE, lanes, NULL, FALSE);
        print_intersection_horizontal(carsRight, indexRIGHT, TRUE, lanes, carsFirst, num_carsFirst, command, TRUE, TRUE, TRUE);
        print_intersection_horizontal(carsLeft, indexLEFT, FALSE, lanes, carsSecond, num_carsSecond, command, TRUE, TRUE, TRUE);
        print_horizontal_line_curb(lanes, command);
        print_intersection_vertical(carsDown, indexDOWN, FALSE, lanes, NULL, FALSE);
    }

    free(carsFirst);
    free(carsSecond);
    free(carsUp);
    free(carsDown);
    free(carsLeft);
    free(carsRight);
}



/**
 * This function prints the intersection mid-phase, that is it deletes
 * the cars and shows them moving through the intersection
 * @param cars - array of cars at the intersection
 * @param carsCount - pointer to amount of cars in the array/intersection
 * @param lanes - how many lanes to draw
 * @param command - which directions are currently going through the intersection
 */
static void print_intersection_late_phase(CAR cars[], int *carsCount, const int lanes, const int command) {
    int up = 0, down = 0, left = 0, right = 0;

    // counts how many cars are coming from each direction
    for (int i = 0; i < *carsCount; i++) {
        switch (cars[i].direction) {
            case DIRECTION_UP:
                up += 1;
                break;
            case DIRECTION_DOWN:
                down += 1;
                break;
            case DIRECTION_LEFT:
                left += 1;
                break;
            case DIRECTION_RIGHT:
                right += 1;
                break;
            default:
                break;
        }
    }

    CAR* carsUp = malloc( up * sizeof(CAR) );
    CAR* carsDown = malloc( down * sizeof(CAR) );
    CAR* carsLeft = malloc( left * sizeof(CAR) );
    CAR* carsRight = malloc( right * sizeof(CAR) );

    if (carsUp == NULL && up > 0) {
        printf("Dont have memory for top cars (main.c) -> print_intersection()\n");
        exit(1);
    }
    if (left > 0 && carsLeft == NULL ) {
        printf("Dont have memory for left cars (main.c) -> print_intersection()\n");
        exit(1);
    }
    if (right > 0 && carsRight == NULL) {
        printf("Dont have memory for right cars (main.c) -> print_intersection()\n");
        exit(1);
    }
    if (down > 0 && carsDown == NULL) {
        printf("Dont have memory for down cars (main.c) -> print_intersection()\n");
        exit(1);
    }

    int upI = 0, downI = 0, leftI = 0, rightI = 0;

    // Populates the arrays with cars
    for (int i = 0; i < *carsCount; i++) {
        switch (cars[i].direction) {
            case DIRECTION_UP:
                carsUp[upI++] = cars[i];
                break;
            case DIRECTION_DOWN:
                carsDown[downI++] = cars[i];
                break;
            case DIRECTION_LEFT:
                carsLeft[leftI++] = cars[i];
                break;
            case DIRECTION_RIGHT:
                carsRight[rightI++] = cars[i];
                break;
            default:
                break;
        }
    }

    const int direction = command;

    int indexUP = up;
    int indexDOWN = down;
    int indexLEFT = left;
    int indexRIGHT = right;

    // Array containing oncoming cars
    CAR* carsFirst = calloc(lanes, sizeof(CAR));
    CAR* carsSecond = calloc(lanes, sizeof(CAR));

    int num_carsFirst = 0, num_carsSecond = 0;

    if (carsFirst == NULL || carsSecond == NULL) {
        printf("Memory allocation failed\n");
        exit(1);
    }


    if (direction == DIRECTION_UP || direction == DIRECTION_DOWN) {
        num_carsFirst = get_first_cars(carsUp, carsFirst, up, lanes);
        num_carsSecond = get_first_cars(carsDown, carsSecond, down, lanes);
        indexUP = remove_first_cars(carsUp, up, DIRECTION_UP, lanes);
        indexDOWN = remove_first_cars(carsDown, down, DIRECTION_DOWN, lanes);
    }

    else if (direction == DIRECTION_LEFT || direction == DIRECTION_RIGHT) {
        num_carsFirst = get_first_cars(carsRight, carsFirst, right, lanes);
        num_carsSecond = get_first_cars(carsLeft, carsSecond, left,  lanes);
        indexLEFT = remove_first_cars(carsLeft, left, DIRECTION_LEFT, lanes);
        indexRIGHT = remove_first_cars(carsRight, right, DIRECTION_RIGHT, lanes);
    }

    // Updates the statistics
    add_car_top(ADD, up - indexUP);
    add_car_bottom(ADD, down - indexDOWN);
    add_car_left(ADD, left - indexLEFT);
    add_car_right(ADD, right - indexRIGHT);

    // Updates the main array
    *carsCount = update_main_array(cars, *carsCount, indexUP, indexDOWN, indexLEFT, indexRIGHT, carsUp, carsDown, carsLeft, carsRight);

    if (direction == DIRECTION_UP || direction == DIRECTION_DOWN) {
        print_intersection_vertical(carsUp, indexUP, TRUE, lanes, carsSecond, FALSE);
        print_intersection_horizontal(carsRight, indexRIGHT, TRUE, lanes, NULL, 0, command, TRUE, FALSE, FALSE);
        print_intersection_horizontal(carsLeft, indexLEFT, FALSE, lanes, NULL, 0, command, TRUE, FALSE, FALSE);
        print_horizontal_line_curb(lanes, command);
        print_intersection_vertical(carsDown, indexDOWN, FALSE, lanes, carsFirst, FALSE);
    } else {
        print_intersection_vertical(carsUp, indexUP, TRUE, lanes, NULL, FALSE);
        print_intersection_horizontal(carsRight, indexRIGHT, TRUE, lanes, carsFirst, num_carsFirst, command, TRUE, FALSE, FALSE);
        print_intersection_horizontal(carsLeft, indexLEFT, FALSE, lanes, carsSecond, num_carsSecond, command, TRUE, FALSE, FALSE);
        print_horizontal_line_curb(lanes, command);
        print_intersection_vertical(carsDown, indexDOWN, FALSE, lanes, NULL, FALSE);
    }

    free(carsFirst);
    free(carsSecond);
    free(carsUp);
    free(carsDown);
    free(carsLeft);
    free(carsRight);
}




/**
 * This function lets the user decide what to do when the requested stop happens
 * @param stop_every_iteration flag that stops the simulation every change of signal
 * @param manual flag that indicates whether the program was exited by a human or not
 * @return FALSE if the user decides to exit the simulation, if not then TRUE
 */
int short_stop_options(int *stop_every_iteration, int *manual) {
    char response;

    printf("\n");
    printf("Do you want to continue manually? [y/n] ");
    scanf(" %c", &response);
    printf("\n");

    if (response == 'n' || response == 'N') {
        printf("\nDo you want to switch to automatic simulation? [y/n] ");
        scanf(" %c", &response);

        if (response == 'n' || response == 'N') {
            return FALSE;
        }
        *stop_every_iteration = FALSE;
        *manual = FALSE;
    }
    return TRUE;
}


/**
 * This function prints the whole screen, its a wrapper of a few functions
 * @param cars an array of every car
 * @param carsCount pointer to amount of cars in this simulation
 * @param command UP & DOWN or LEFT & RIGHT (which directions are permitted to go)
 * @param mid_phase flag that tells the program whether to paint everything as it is or do the animation
 */
void print_whole_screen(struct CAR cars[], int *carsCount, const int command, const int mid_phase, const int current_interval, const int info, const int late_phase) {
    system("clear");

    if (mid_phase == TRUE) {
        print_intersection_mid_phase(cars, carsCount, LANES, command);
    } else if (late_phase == TRUE) {
        print_intersection_late_phase(cars, carsCount, LANES, command);
    } else {
        print_intersection(cars, carsCount, LANES, command);

    }
    printf("\n");
    display_signal(command);
    printf("\n");
    if (!info) {
        print_small_statistics(*carsCount, INTERVAL, CARS_PER_INTERVAL, current_interval);
    } else {
        char *direction;
        switch (command) {
            case DIRECTION_UP:
                direction = "UP";
                break;
            case DIRECTION_DOWN:
                direction = "DOWN";
                break;
            case DIRECTION_LEFT:
                direction = "LEFT";
                break;
            case DIRECTION_RIGHT:
                direction = "RIGHT";
                break;
            default:
                direction = "NONE";
        }
        print_spacing();
        printf("There is a privileged car coming from: %s\n", direction);
    }
}