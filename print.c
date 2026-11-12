#include <stdio.h>
#include <stdlib.h>
#include "small_print.c"


static void print_intersection_vertical_2(struct CAR cars[], int num_cars, int top, int lanes) {
    int lines_shown = 0;
    int* last_shown = malloc(sizeof(int) * lanes);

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

                for (int k = num_cars - 1; k >= 0; k--) {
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
        lines_shown += 1;
        printf("%c", VERTICAL_CURB);
        printf("%c", '\n');
    }
}

/*
 * @param cars - array with the cars (only the top ones)
 * @param num_cars - number of cars in this array
 * @param top - 1=drawn for the top of the intersection ; 0=drawn for the bottom of the intersection

static void print_intersection_vertical(struct CAR cars[], int num_cars, int top, int lanes) {
    int* cars_in_lanes = malloc(sizeof(int) * lanes);
    int lanes_shown = 0;
    int index = 0;

    // TODO: make an array for each lane that tracks the indexes that are yet to be used


    if (lanes > 0 && cars_in_lanes == NULL) {
        printf("There was a problem allocating memory for different lines in vertical (print.c) -> print_intersection_vertical()\n");
        exit(1);
    }

    for (int i = 0; i < lanes; i++) {
        cars_in_lanes[i] = 0;
    }

    // counting how many cars are in each lane to determine how many spacings to add
    for (int i = 0; i < num_cars; i++) {
        for (int j = 0; j < lanes; j++) {
            if (cars[i].lane == j) {
                cars_in_lanes[j] += 1;
            }
        }
    }


    if (top == TRUE) {
        // Prints the empty spots on the top of the board
        for (int i = 0; i < CARS_SHOWN - num_cars; i++) {

            print_spacing();

            printf("%c", VERTICAL_CURB);


            for (int k = 0; k < lanes; k++) {
                // puts spaces in the place of a car
                print_empty_car();
                if (k < lanes - 1) {
                    printf("%c", VERTICAL_LINE);
                }
            }

            printf("%c", VERTICAL_CURB);


            for (int k = 0; k < lanes; k++) {
                // puts spaces in the right lane
                // TODO: be able to display oncoming traffic here
                print_empty_car();

                if (k < lanes - 1) {
                    printf("%c", VERTICAL_LINE);
                }
            }

            printf("%c", VERTICAL_CURB);
            printf("%c", '\n');
            lanes_shown += 1;
        }
    }

    // prints the queuing cars
    for (int i = 0; i < CARS_SHOWN && i < num_cars; i++) {

        // prints the spacing
        print_spacing();

        // prints the car
        printf("%c", VERTICAL_CURB);

        if (top == TRUE) {

            for (int j = 0; j < lanes; j++) {

                if (CARS_SHOWN - lanes_shown > cars_in_lanes[j] ) {

                    print_empty_car();

                } else if (cars_in_lanes[j] > 0) {

                    for (int k = 0; k < num_cars; k++) {
                        if (cars[k].lane == j && k > index) {
                            index = k;
                            printf("%c%s%c", ' ', cars[k].car, ' ');
                            break;
                        }
                    }

                    cars_in_lanes[j] -= 1;
                }

                if (j < lanes - 1) {
                    printf("%c", VERTICAL_LINE);
                }
            }

            printf("%c", VERTICAL_CURB);

            for (int j = 0; j < lanes; j++) {
                // prints the other side of the road
                // TODO: be able to display oncoming traffic
                print_empty_car();

                if (j < lanes - 1) {
                    printf("%c", VERTICAL_LINE);
                }
            }

        } else {

            for (int j = 0; j < lanes; j++) {
                print_empty_car();
                if (j < lanes - 1) {
                    printf("%c", VERTICAL_LINE);
                }
            }
            printf("%c", VERTICAL_CURB);

            for (int j = 0; j < lanes; j++) {
                if (cars_in_lanes[j] > 0) {
                    printf("%c%s%c", ' ', cars[index++].car, ' ');
                    cars_in_lanes[j] -= 1;
                } else {
                    print_empty_car();
                }

                if (j < lanes - 1) {
                    printf("%c", VERTICAL_LINE);
                }
            }


            // TODO: be able to display oncoming traffic
        }

        // prints the right curb
        printf("%c", VERTICAL_CURB);
        printf("%c", '\n');
        lanes_shown += 1;
    }

    if (top == FALSE) {
        // Prints the empty spots on the top of the board
        for (int i = 0; i < CARS_SHOWN - num_cars; i++) {

            print_spacing();

            printf("%c", VERTICAL_CURB);


            for (int k = 0; k < lanes; k++) {
                print_empty_car();
                if (k < lanes - 1) {
                    printf("%c", VERTICAL_LINE);
                }
            }

            printf("%c", VERTICAL_CURB);


            for (int k = 0; k < lanes; k++) {
                // puts spaces in the right lane
                // TODO: be able to display oncoming traffic here
                print_empty_car();

                if (k < lanes - 1) {
                    printf("%c", VERTICAL_LINE);
                }
            }

            printf("%c", VERTICAL_CURB);
            printf("%c", '\n');
        }

    }


}
*/


static void print_intersection_horizontal(struct CAR cars[], int num_cars, int top, int lanes) {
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

    if (top == TRUE) {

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
    } else {
        for (int i = 0; i < lanes; i++) {
            int already_shown = 0;

            for (int k = 0; k < CARS_SHOWN - lanes_spacings[i]; k++) {
                print_empty_car();
            }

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
}