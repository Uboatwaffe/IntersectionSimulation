#include <stdio.h>
#include <stdlib.h>
#include "small_print.c"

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
        printf("Not enought memory for last shown index print.c");
        exit(1);
    }

    for (int i = 0; i < lanes; i++) {
        last_shown[i] = 99999;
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
        printf("Not enought memory for last shown index print.c");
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
static void print_intersection_horizontal(struct CAR cars[], int num_cars, int top, int lanes) {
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
static void print_intersection_vertical(struct CAR cars[], int num_cars, int top, int lanes) {
    top ? intersection_vertical_top(cars, num_cars, lanes) : intersection_vertical_bottom(cars, num_cars, lanes);
}

static void display_signal(int signal) {
    char *direction;
    switch (signal) {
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
    printf("Currently going: %s", direction);
}

static void sort_cars(struct CAR cars[], int num_cars, struct CAR* carsUp[], struct CAR* carsDown[], struct CAR* carsLeft[], struct CAR* carsRight[]) {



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
static void print_intersection(const struct CAR cars[], int carsCount, int lanes) {
    int up = 0, down = 0, left = 0, right = 0;

    for (int i = 0; i < carsCount; i++) {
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

    for (int i = 0; i < carsCount; i++) {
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


static void print_intersection_mid_phase(const struct CAR cars[], int carsCount, int lanes, int command) {
    int up = 0, down = 0, left = 0, right = 0;

    for (int i = 0; i < carsCount; i++) {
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
    int upFirst = 1, downFirst = 1, leftFirst = 1, rightFirst = 1;

    for (int i = 0; i < carsCount; i++) {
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

    struct CAR* carsUpUpdated = malloc( (up * sizeof(struct CAR)));
    struct CAR* carsDownUpdated = malloc( (up * sizeof(struct CAR)));
    struct CAR* carsLeftUpdated = malloc( (up * sizeof(struct CAR)));
    struct CAR* carsRightUpdated = malloc( (up * sizeof(struct CAR)));

    int indexUP = 0;
    int indexDOWN = 0;
    int indexLEFT = 0;
    int indexRIGHT = 0;

    int deleted = 0;

    if (direction == DIRECTION_UP) {
        for (int i = 0; i < lanes; i++) {
            deleted = 0;
            for (int j = 0; j < carsCount; j++) {
                if (cars[j].lane == i && !deleted && cars[j].direction == DIRECTION_UP) {
                    deleted = 1;
                } else if (cars[j].lane == i && cars[j].direction == DIRECTION_UP) {
                    carsUpUpdated[indexUP++] = cars[j];
                }
            }
        }

        for (int i = 0; i < carsCount; i++) {
            if (cars[i].direction == DIRECTION_DOWN) {
                carsDownUpdated[indexDOWN++] = cars[i];
            }
        }

        for (int i = 0; i < carsCount; i++) {
            if (cars[i].direction == DIRECTION_LEFT) {
                carsLeftUpdated[indexLEFT++] = cars[i];
            }
        }

        for (int i = 0; i < carsCount; i++) {
            if (cars[i].direction == DIRECTION_RIGHT) {
                carsRightUpdated[indexRIGHT++] = cars[i];
            }
        }
    } else if (direction == DIRECTION_DOWN) {

        for (int i = 0; i < lanes; i++) {
            deleted = 0;
            for (int j = 0; j < carsCount; j++) {
                if (cars[j].lane == i && !deleted && cars[j].direction == DIRECTION_DOWN) {
                    deleted = 1;
                } else if (cars[j].lane == i && cars[j].direction == DIRECTION_DOWN) {
                    carsDownUpdated[indexDOWN++] = cars[j];
                }
            }
        }

        for (int i = 0; i < carsCount; i++) {
            if (cars[i].direction == DIRECTION_UP) {
                carsUpUpdated[indexUP++] = cars[i];
            }
        }

        for (int i = 0; i < carsCount; i++) {
            if (cars[i].direction == DIRECTION_LEFT) {
                carsLeftUpdated[indexLEFT++] = cars[i];
            }
        }

        for (int i = 0; i < carsCount; i++) {
            if (cars[i].direction == DIRECTION_RIGHT) {
                carsRightUpdated[indexRIGHT++] = cars[i];
            }
        }
    } else if (direction == DIRECTION_LEFT) {
        for (int i = 0; i < lanes; i++) {
            deleted = 0;
            for (int j = 0; j < carsCount; j++) {
                if (cars[j].lane == i && !deleted && cars[j].direction == DIRECTION_LEFT) {
                    deleted = 1;
                } else if (cars[j].lane == i && cars[j].direction == DIRECTION_LEFT) {
                    carsLeftUpdated[indexLEFT++] = cars[j];
                }
            }
        }

        for (int i = 0; i < carsCount; i++) {
            if (cars[i].direction == DIRECTION_UP) {
                carsUpUpdated[indexUP++] = cars[i];
            }
        }

        for (int i = 0; i < carsCount; i++) {
            if (cars[i].direction == DIRECTION_DOWN) {
                carsDownUpdated[indexDOWN++] = cars[i];
            }
        }

        for (int i = 0; i < carsCount; i++) {
            if (cars[i].direction == DIRECTION_RIGHT) {
                carsRightUpdated[indexRIGHT++] = cars[i];
            }
        }
    } else if (direction == DIRECTION_RIGHT) {
        for (int i = 0; i < lanes; i++) {
            deleted = 0;
            for (int j = 0; j < carsCount; j++) {
                if (cars[j].lane == i && !deleted && cars[j].direction == DIRECTION_RIGHT) {
                    deleted = 1;
                } else if (cars[j].lane == i && cars[j].direction == DIRECTION_RIGHT) {
                    carsRightUpdated[indexRIGHT++] = cars[j];
                }
            }
        }

        for (int i = 0; i < carsCount; i++) {
            if (cars[i].direction == DIRECTION_UP) {
                carsUpUpdated[indexUP++] = cars[i];
            }
        }

        for (int i = 0; i < carsCount; i++) {
            if (cars[i].direction == DIRECTION_LEFT) {
                carsLeftUpdated[indexLEFT++] = cars[i];
            }
        }

        for (int i = 0; i < carsCount; i++) {
            if (cars[i].direction == DIRECTION_DOWN) {
                carsDownUpdated[indexDOWN++] = cars[i];
            }
        }
    }



    print_intersection_vertical(carsUpUpdated, indexUP, TRUE, lanes);
    print_intersection_horizontal(carsRightUpdated, indexRIGHT, TRUE, lanes);
    print_intersection_horizontal(carsLeftUpdated, indexLEFT, FALSE, lanes);
    print_horizontal_line_curb(lanes);
    print_intersection_vertical(carsDownUpdated, indexDOWN, FALSE,lanes);
}

