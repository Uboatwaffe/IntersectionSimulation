#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "small_print.c"


/**
 * This function draws the top of the intersection
 * @param cars - array of cars that are placed on the top
 * @param num_cars - number of cars
 * @param lanes - how many lanes there are
 * TODO: add an array[lanes] of CAR that will be displayed as oncoming traffic
 */
static void intersection_vertical_top(struct CAR cars[], int num_cars, int lanes) {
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


    for (int i = 0; i < CARS_SHOWN; i++) {

        print_spacing();
        printf("%c", VERTICAL_CURB);

        for (int lane = 0; lane < lanes; lane++) {
            int cars_in_current_lane = 0;

            for (int j = 0; j < num_cars; j++) {
                if (cars[j].lane == lane) {
                    cars_in_current_lane += 1;
                }
            }

            if (cars_in_current_lane < CARS_SHOWN - lines_shown) {
                print_empty_car();

            } else {
                if (!done) {
                    for (int k = 0; k < cars_in_current_lane - CARS_SHOWN; k++) {
                        for (int j = num_cars - 1; j >= 0; j--) {
                            if (cars[j].lane == lane && last_shown[lane] > j) {
                                last_shown[lane] = j;
                                break;
                            }
                        }
                    }
                }

                for (int k = num_cars - 1; k >= 0; k--) {
                    //printf("%d", last_shown[lane]);
                    if (cars[k].lane == lane && k < last_shown[lane]) {
                        last_shown[lane] = k;
                        printf("%c%s%c", ' ', cars[k].car, ' ');
                        break;
                    }
                }
            }

            if (lane < lanes - 1) {
                printf("%c", VERTICAL_LINE);
            }
        }
        printf("%c", VERTICAL_CURB);

        for (int lane = 0; lane < lanes; lane++) {
            print_empty_car();

            if (lane < lanes - 1) {
                printf("%c", VERTICAL_LINE);

            }
        }


        lines_shown += 1;
        done = TRUE;
        printf("%c", VERTICAL_CURB);
        printf("%c", '\n');

    }
}


/**
 * This function draws the bottom of the intersection
 * @param cars - cars that are queuing
 * @param num_cars - amount of cars waiting
 * @param lanes - amount of lanes to be generated
 * TODO: add an array[lanes] of CAR to display oncoming traffic
 */
static void intersection_vertical_bottom(struct CAR cars[], int num_cars, int lanes) {
    int lines_shown = 0;
    int* last_shown = malloc(sizeof(int) * lanes);

    if (last_shown == NULL) {
        printf("Not enough memory for last shown index print.c");
        exit(1);
    }

    for (int i = 0; i < lanes; i++) {
        last_shown[i] = -1;
    }



    for (int i = 0; i < CARS_SHOWN; i++) {

        print_spacing();
        printf("%c", VERTICAL_CURB);


        for (int lane = 0; lane < lanes; lane++) {
            print_empty_car();

            if (lane < lanes - 1) {
                printf("%c", VERTICAL_LINE);

            }
        }

        printf("%c", VERTICAL_CURB);

        for (int lane = 0; lane < lanes; lane++) {
            int cars_in_current_lane = 0;

            for (int j = 0; j < num_cars; j++) {
                if (cars[j].lane == lane) {
                    cars_in_current_lane += 1;
                }
            }

            if (lines_shown >= cars_in_current_lane) {
                print_empty_car();
            } else {
                for (int k = 0; k < num_cars; k++) {
                    if (cars[k].lane == lane && k > last_shown[lane]) {
                        last_shown[lane] = k;
                        printf("%c%s%c", ' ', cars[k].car, ' ');
                        break;
                    }
                }
            }

            if (lane < lanes - 1) {
                printf("%c", VERTICAL_LINE);
            }
        }
        lines_shown += 1;



        printf("%c", VERTICAL_CURB);
        printf("%c", '\n');

    }
}


/**
 * This function draws the top of the sides of intersection
 * Cars are shown on the right
 * @param cars - queuing cars
 * @param num_cars - amount of cars waiting
 * @param lanes - amount of lanes to be generated
 * TODO: add an array[lanes] of CAR that displays oncoming traffic
 */
static void print_intersection_horizontal_top(struct CAR cars[], int num_cars, int lanes) {
    int* lanes_spacings = malloc(sizeof(int) * lanes);
    int already_shown = 0;

    if (lanes > 0 && lanes_spacings == NULL) {
        printf("Not enough memory for determining which lanes are occupied (print.c) -> print_intersection_horizontal()\n");
        exit(1);
    }

    for (int i = 0; i < lanes; i++) {
        lanes_spacings[i] = 0;
    }

    for (int i = 0; i < num_cars; i++) {
        for (int j = 0; j < lanes; j++) {
            if (cars[i].lane == j) {
                lanes_spacings[j] += 1;
            }
        }
    }


struct CAR demo_car;
    char demo_car_graphic[6];
    // prints the horizontal curb
    print_horizontal_line_curb(lanes);


    for (int i = 0; i < lanes; i++) {
        already_shown = 0;
        print_spacing();
        print_intersection_empty(lanes);

        for (int j = 0; j < num_cars; j++) {
            if (cars[j].lane == i && already_shown < CARS_SHOWN) {
                already_shown += 1;
                printf("%c%s%c", ' ', cars[j].car, ' ');
            }
        }

        printf("%c", '\n');

        if (i < lanes - 1) {
            print_horizontal_line_separator(lanes);
        }
    }

}


/**
 * This function draws the bottom of the sides of the intersection
 * Cars are shown on the left
 * @param cars - queuing cars
 * @param num_cars - amount of cars waiting
 * @param lanes - amount of lanes to be generated
 * TODO: add an array[lanes] of CAR to display oncoming traffic
 */
static void print_intersection_horizontal_bottom(struct CAR cars[], int num_cars, int lanes) {
    int* lanes_spacings = malloc(sizeof(int) * lanes);
    int* last_shown = malloc(sizeof(int) * lanes);
    int already_shown = 0;
    int done = FALSE;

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
        last_shown[i] = 99999;
    }

    for (int i = 0; i < num_cars; i++) {
        for (int j = 0; j < lanes; j++) {
            if (cars[i].lane == j) {
                lanes_spacings[j] += 1;
            }
        }
    }



    // prints the horizontal curb
    print_horizontal_line_curb(lanes);


    for (int lane = 0; lane < lanes; lane++) {
        already_shown = 0;

        for (int k = 0; k < CARS_SHOWN - lanes_spacings[lane]; k++) {
            print_empty_car();
        }

        int cars_in_current_lane = 0;

        for (int j = 0; j < num_cars; j++) {
            if (cars[j].lane == lane) {
                cars_in_current_lane += 1;
            }
        }

        if (!done) {
            for (int k = 0; k < cars_in_current_lane - CARS_SHOWN; k++) {
                for (int j = num_cars - 1; j >= 0; j--) {
                    if (cars[j].lane == lane && last_shown[lane] > j) {
                        last_shown[lane] = j;
                        break;
                    }
                }
            }
        }


        for (int j = num_cars - 1; j >= 0; j--) {
            if (cars[j].lane == lane && j < last_shown[lane]) {
                already_shown += 1;
                printf("%c%s%c", ' ', cars[j].car, ' ');
            }
        }

        printf("%c", '\n');
        if (lane < lanes - 1) {
            print_horizontal_line_separator(lanes);
        }
    }
}


/**
 * This function decides whether to paint the top or the bottom of the sides of the intersection
 * @param cars - queuing cars
 * @param num_cars - amount of cars waiting
 * @param top - if TRUE calls the (...)_horizontal_top function, if not calls the (...)_horizontal_bottom function
 * @param lanes - amount of lanes to be generated
 * TODO: add an array[lanes] of CAR to display oncoming traffic
 */
void print_intersection_horizontal(struct CAR cars[], int num_cars, int top, int lanes) {
    top ? print_intersection_horizontal_top(cars, num_cars, lanes) : print_intersection_horizontal_bottom(cars, num_cars, lanes);
}


/**
 * This function decides whether to paint the top or the bottom of the intersection
 * @param cars - queuing cars
 * @param num_cars - amount of cars waiting
 * @param top - if TRUE calls the (...)_vertical_top function, if not calls the (...)_vertical_bottom function
 * @param lanes - amount of lanes to be generated
 * TODO: add an array[lanes] of CAR to display oncoming traffic
 */
void print_intersection_vertical(struct CAR cars[], int num_cars, int top, int lanes) {
    top ? intersection_vertical_top(cars, num_cars, lanes) : intersection_vertical_bottom(cars, num_cars, lanes);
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
 */
static void print_intersection(const struct CAR cars[], const int *carsCount, int lanes) {
    int up = 0, down = 0, left = 0, right = 0;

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

    max_queue_right(ADD, right);
    max_queue_left(ADD, left);
    max_queue_bottom(ADD, down);
    max_queue_top(ADD, up);

    struct CAR* carsUp = malloc( up * sizeof(struct CAR) );
    struct CAR* carsDown = malloc( down * sizeof(struct CAR) );
    struct CAR* carsLeft = malloc( left * sizeof(struct CAR) );
    struct CAR* carsRight = malloc( right * sizeof(struct CAR) );

    if (carsUp == NULL && up > 0) {
        printf("Dont have memory for top cars (main.c) -> print_intersection()\n");
        exit(1);
    } else if (left > 0 && carsLeft == NULL ) {
        printf("Dont have memory for left cars (main.c) -> print_intersection()\n");
        exit(1);
    } else if (right > 0 && carsRight == NULL) {
        printf("Dont have memory for right cars (main.c) -> print_intersection()\n");
        exit(1);
    } else if (down > 0 && carsDown == NULL) {
        printf("Dont have memory for down cars (main.c) -> print_intersection()\n");
        exit(1);
    }

    int upI = 0, downI = 0, leftI = 0, rightI = 0;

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


    print_intersection_vertical(carsUp, up, TRUE, lanes);
    print_intersection_horizontal(carsRight, right, TRUE, lanes);
    print_intersection_horizontal(carsLeft, left, FALSE, lanes);
    print_horizontal_line_curb(lanes);
    print_intersection_vertical(carsDown, down, FALSE,lanes);
}



/**
 * This function prints the intersection mid-phase, that is it deletes
 * the cars and shows them moving through the intersection
 * @param cars - array of cars at the intersection
 * @param carsCount - pointer to amount of cars in the array/intersection
 * @param lanes - how many lanes to draw
 * @param command - which directions are currently going through the intersection
 * TODO: display the cars going through the intersection
 */
static void print_intersection_mid_phase(struct CAR cars[], int *carsCount, int lanes, int command) {
    int up = 0, down = 0, left = 0, right = 0;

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

    struct CAR* carsUp = malloc( up * sizeof(struct CAR) );
    struct CAR* carsDown = malloc( down * sizeof(struct CAR) );
    struct CAR* carsLeft = malloc( left * sizeof(struct CAR) );
    struct CAR* carsRight = malloc( right * sizeof(struct CAR) );

    if (carsUp == NULL && up > 0) {
        printf("Dont have memory for top cars (main.c) -> print_intersection()\n");
        exit(1);
    } else if (left > 0 && carsLeft == NULL ) {
        printf("Dont have memory for left cars (main.c) -> print_intersection()\n");
        exit(1);
    } else if (right > 0 && carsRight == NULL) {
        printf("Dont have memory for right cars (main.c) -> print_intersection()\n");
        exit(1);
    } else if (down > 0 && carsDown == NULL) {
        printf("Dont have memory for down cars (main.c) -> print_intersection()\n");
        exit(1);
    }

    int upI = 0, downI = 0, leftI = 0, rightI = 0;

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

    int direction = command;

    int indexUP = up;
    int indexDOWN = down;
    int indexLEFT = left;
    int indexRIGHT = right;


    if (direction == DIRECTION_UP || direction == DIRECTION_DOWN) {
        indexUP = remove_first_cars(carsUp, up, DIRECTION_UP, lanes);
        indexDOWN = remove_first_cars(carsDown, down, DIRECTION_DOWN, lanes);
    }
    else if (direction == DIRECTION_LEFT || direction == DIRECTION_RIGHT) {
        indexLEFT = remove_first_cars(carsLeft, left, DIRECTION_LEFT, lanes);
        indexRIGHT = remove_first_cars(carsRight, right, DIRECTION_RIGHT, lanes);
    }

    add_car_top(ADD, up - indexUP);
    add_car_bottom(ADD, down - indexDOWN);
    add_car_left(ADD, left - indexLEFT);
    add_car_right(ADD, right - indexRIGHT);

    *carsCount = update_main_array(cars, *carsCount, indexUP, indexDOWN, indexLEFT, indexRIGHT, carsUp, carsDown, carsLeft, carsRight);


    print_intersection_vertical(carsUp, indexUP, TRUE, lanes);
    print_intersection_horizontal(carsRight, indexRIGHT, TRUE, lanes);
    print_intersection_horizontal(carsLeft, indexLEFT, FALSE, lanes);
    print_horizontal_line_curb(lanes);
    print_intersection_vertical(carsDown, indexDOWN, FALSE,lanes);
}


/**
 * This function generates a car inside specified bounds
 * @param cars an array to which the car will be added
 * @param carsCount amount of cars in the array
 * @param top probability of the car spawning on the top
 * @param down probability of the car spawning on the bottom
 * @param left probability of the car spawning on the left
 * @param right probability of the car spawning on the right
 * @param LANES amount of lanes that this simulation has (car can have a lane [0,LANES-1])
 */
void generate_car(struct CAR cars[], int *carsCount, int top, int down, int left, int right, int LANES) {
    struct CAR demo_car;
    char demo_car_graphic[6];

    int i = *carsCount;

    int direction_random = rand() % 100;

    if (direction_random < top) {
        demo_car.direction = DIRECTION_UP;
    } else if (direction_random < top + down) {
        demo_car.direction = DIRECTION_DOWN;
    } else if (direction_random < top + down + left) {
        demo_car.direction = DIRECTION_LEFT;
    } else if (direction_random < top + down + left + right) {
        demo_car.direction = DIRECTION_RIGHT;
    } else {
        demo_car.direction = 0;
    }

    demo_car.lane = rand() % LANES;
    demo_car.start = time(NULL);

    if ( i < 10) {
        demo_car_graphic[1] = 'o';
        demo_car_graphic[2] = (char) ((int) '0' + i);
        demo_car_graphic[3] = 'o';
    } else if ( i < 100) {
        demo_car_graphic[1] = (char) ((int) '0' + (i / 10));
        demo_car_graphic[2] = '-';
        demo_car_graphic[3] = (char) ((int) '0' + (i % 10));
    } else if ( i < 1000) {
        demo_car_graphic[1] = (char) ((int) '0' + (i / 100));
        demo_car_graphic[2] = (char) ((int) '0' + ((i / 10)) % 10);
        demo_car_graphic[3] = (char) ((int) '0' + (i % 10));
    }
    demo_car_graphic[0] = '[';
    demo_car_graphic[4] = ']';
    strcpy(demo_car.car, demo_car_graphic);

    cars[i] = demo_car;
    (*carsCount)++;
}


/**
 * This function sets the game parameters based on the user inputs
 * @param stop_every_iteration flag that stops the simulation every change of signal
 * @param seed seed for the random number generator
 * @param top probability of a car spawning on the top
 * @param down probability of the car spawning on the bottom
 * @param left probability of the car spawning on the left
 * @param right probability of the car spawning on the right
 */
void get_user_decisions(int *stop_every_iteration, int *seed, int *top, int *down, int *left, int *right) {
    char response;

    system("clear");
    printf("Do you want to run the program manually? [y/n] ");
    scanf(" %c", &response);

    if (response == 'y' || response == 'Y') {
        *stop_every_iteration = TRUE;
    }

    printf("Do you want to input your own random seed? [y/n] ");
    scanf(" %c", &response);

    if (response == 'y' || response == 'Y') {
        printf("Input your seed number: ");
        scanf(" %d", seed);
        srand(*seed);
    } else {
        srand(time(NULL));
    }

    printf("Do you want to input your own direction probability? [y/n] ");
    scanf(" %c", &response);

    int correct = FALSE;

    if (response == 'y' || response == 'Y') {

        while (!correct) {
            printf("Top: ");
            scanf(" %d", top);
            printf("Down: ");
            scanf(" %d", down);
            printf("Left: ");
            scanf(" %d", left);
            printf("Right: ");
            scanf(" %d", right);

            if (*top + *down + *left + *right > 100 ) {
                system("clear");
                correct = FALSE;
                printf("The probabilities you have entered exceed 100%%!\nPlease try again\n");
            } else {
                correct = TRUE;
            }
        }
    }
}

/**
 * This function lets the user decide what to do (its called when he stops the simulation)
 * @param manual flag that indicates whether the program was exited by a human or not
 * @param stop_every_iteration flag that stops the simulation every change of signal
 * @param stop flag that stops the program momentarily
 * @return FALSE if the user decides to exit the program, if not then TRUE
 */
int stop_options(int *manual, int *stop_every_iteration, int *stop) {
    char response;

    printf("\n\nYou have stopped the program, what do you want to do?\n");
    printf("\ts - save the simulation\n\te - exit the program\n\tr - resume\n\tm - control the program manually\n");

    scanf(" %c", &response);
    if (response == 's' || response == 'S') {
        // saving logic
    } else if (response == 'e' || response == 'E') {
        *manual = TRUE;
        return FALSE;
    } else if (response == 'r' || response == 'R') {
        *stop_every_iteration = FALSE;
        *stop = FALSE;
        *manual = FALSE;
    } else if (response == 'm' || response == 'M') {
        *stop_every_iteration = TRUE;
        *stop = FALSE;
    } else {
        exit(2);
    }
    return TRUE;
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
        } else {
            *stop_every_iteration = FALSE;
            *manual = FALSE;
        }
    }
    return TRUE;
}


/**
 * This function prints the whole screen, its a wrapper of a few functions
 * @param cars an array of every car
 * @param carsCount pointer to amount of cars in this simulation
 * @param LANES amount of lanes in this simulation
 * @param INTERVAL delay in seconds between new paining
 * @param CARS_PER_INTERVAL amount of cars that go through the intersection per every signal
 * @param command UP & DOWN or LEFT & RIGHT (which directions are permitted to go)
 * @param mid_phase flag that tells the program whether to paint everything as it is or do the animation
 */
void print_whole_screen(struct CAR cars[], int *carsCount, int LANES, int INTERVAL, int CARS_PER_INTERVAL, int command, int mid_phase) {
    system("clear");

    if (mid_phase == TRUE) {
        print_intersection_mid_phase(cars, carsCount, LANES, command);
    } else {
        print_intersection(cars, carsCount, LANES);
    }
    printf("\n");
    display_signal(command);
    printf("\n");
    print_small_statistics(*carsCount, INTERVAL, CARS_PER_INTERVAL);
}