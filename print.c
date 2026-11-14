#include <stdio.h>
#include <stdlib.h>
#include "small_print.c"
#include "statistics.c"

/*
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


/*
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


/*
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


/*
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


/*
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


/*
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

static void display_signal(int signal) {
    char *direction;
    switch (signal) {
        case DIRECTION_UP:
        case DIRECTION_DOWN:
            direction = "UP and DOWN";
            break;
        case DIRECTION_LEFT:
        case DIRECTION_RIGHT:
            direction = "LEFT and RIGHT";
            break;
        default:
            direction = "NONE";
    }

    print_spacing();
    printf("Currently going: %s", direction);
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
/*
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

int remove_first_cars(struct CAR cars[], int carsCount, int direction, int lanes) {
    int *deleted = calloc(lanes, sizeof(int));

    if (deleted == NULL && lanes > 0) {
        printf("Memory allocation error\n");
        exit(1);
    }

    int newCount = 0;

    for (int i = 0; i < carsCount; i++) {
        int lane = cars[i].lane;

        if (cars[i].direction == direction && lane >= 0 && lane < lanes && !deleted[lane]) {
            deleted[lane] = 1;

            switch (direction) {
                case DIRECTION_UP:
                    calculate_average_wait_top(ADD, time(NULL) - cars[i].start);
                    break;
                case DIRECTION_DOWN:
                    calculate_average_wait_bottom(ADD, time(NULL) - cars[i].start);
                    break;
                case DIRECTION_LEFT:
                    calculate_average_wait_left(ADD, time(NULL) - cars[i].start);
                    break;
                case DIRECTION_RIGHT:
                    calculate_average_wait_right(ADD, time(NULL) - cars[i].start);
                    break;
                default:
                    break;
            }


            } else {
                cars[newCount++] = cars[i];
            }
    }

    free(deleted);

    return newCount;
}


static int calculate_how_many_actual_cars_are_there(const struct CAR cars[], int carsCount) {
    int total = 0;
    for (int i = 0; i < carsCount; i++) {
        cars[i].start > time(NULL) ? total++ : total;
    }
    return total;
}


static int update_main_array(struct CAR cars[], int oldCount, int up, int down, int left, int right, struct CAR carsUp[], struct CAR carsDown[], struct CAR carsLeft[], struct CAR carsRight[]) {
    int total = 0;

    for (int i = 0; i < up; i++)
        cars[total++] = carsUp[i];

    for (int i = 0; i < down; i++)
        cars[total++] = carsDown[i];

    for (int i = 0; i < left; i++)
        cars[total++] = carsLeft[i];

    for (int i = 0; i < right; i++)
        cars[total++] = carsRight[i];

    for (int i = total; i < oldCount; i++) {
        cars[i] = (struct CAR){0};
    }

    return total;
}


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

void print_small_statistics(int carsCount, int interval, int cars_per_interval) {
    print_spacing();
    printf("Amount of cars in the intersection: %d\n", carsCount);
    print_spacing();
    printf("Current interval: %ds\n", interval);
    print_spacing();
    printf("Amount of cars that are coming through the intersection per interval: %d\n", cars_per_interval);
}

