#include <stdio.h>
#include <stdlib.h>
#include "small_print.c"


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

static void print_intersection_horizontal(struct CAR cars[], int num_cars, int top, int lanes) {
    top ? print_intersection_horizontal_top(cars, num_cars, lanes) : print_intersection_horizontal_bottom(cars, num_cars, lanes);
}

static void print_intersection_vertical(struct CAR cars[], int num_cars, int top, int lanes) {
    top ? intersection_vertical_top(cars, num_cars, lanes) : intersection_vertical_bottom(cars, num_cars, lanes);
}