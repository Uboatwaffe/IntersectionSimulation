#include <stdio.h>

#define TRUE 1
#define FALSE 0

#define CARS_SHOWN 3
#define CARS_STRING_SIZE 7

#define VERTICAL_CURB 'I'
#define VERTICAL_LINE 'I'

#define HORIZONTAL_CURB '-'

#define INTERSECTION_SIZE ((CARS_STRING_SIZE * 2) + 3)

struct CAR {
    int direction;
    char car[5];
};

static void print_spacing(void) {
    // prints the spacing from the left side of the screen
    for (int j = 0; j < CARS_SHOWN * CARS_STRING_SIZE; j++) {
        printf("%c", ' ');
    }
}

static void print_horizontal_curb(void) {
    for (int i = 0; i < CARS_SHOWN * CARS_STRING_SIZE; i++) {
        printf("%c", HORIZONTAL_CURB);
    }
}

static void print_intersection_empty(void) {
    for (int i = 0; i < INTERSECTION_SIZE; i++) {
        printf("%c", ' ');
    }
}

static void print_horizontal_line(void) {
    print_horizontal_curb();
    print_intersection_empty();
    print_horizontal_curb();
    printf("%c", '\n');
}


/*
 * @param cars - array with the cars (only the top ones)
 * @param num_cars - number of cars in this array
 * @param top - 1=drawn for the top of the intersection ; 0=drawn for the bottom of the intersection
 */
static void print_intersection_vertical(struct CAR cars[], int num_cars, int top) {

    if (top == TRUE) {
        // Prints the empty spots on the top of the board
        for (int i = 0; i < CARS_SHOWN - num_cars; i++) {

            print_spacing();

            printf("%c", VERTICAL_CURB);

            // puts spaces in the place of a car
            for (int j = 0; j < CARS_STRING_SIZE; j++) {
                printf("%c", ' ');
            }

            printf("%c", VERTICAL_LINE);

            // puts spaces in the right lane
            // TODO: be able to display oncoming traffic here
            for (int j = 0; j < CARS_STRING_SIZE; j++) {
                printf("%c", ' ');
            }

            printf("%c", VERTICAL_CURB);
            printf("%c", '\n');
        }
    }

    // prints the queuing cars
    for (int i = 0; i < CARS_SHOWN && i < num_cars; i++) {

        // prints the spacing
        print_spacing();

        // prints the car
        printf("%c", VERTICAL_CURB);

        if (top == TRUE) {
            printf("%c%s%c", ' ', cars[i].car, ' ');

            printf("%c", VERTICAL_LINE);

            // prints the other side of the road
            // TODO: be able to display oncoming traffic
            for (int j = 0; j < CARS_STRING_SIZE; j++) {
                printf("%c", ' ');
            }
        } else {
            // prints the other side of the road
            // TODO: be able to display oncoming traffic
            for (int j = 0; j < CARS_STRING_SIZE; j++) {
                printf("%c", ' ');
            }

            printf("%c", VERTICAL_LINE);

            printf("%c%s%c", ' ', cars[i].car, ' ');

        }

        // prints the right curb
        printf("%c", VERTICAL_CURB);
        printf("%c", '\n');
    }

    if (top == FALSE) {
        // Prints the empty spots on the top of the board
        for (int i = 0; i < CARS_SHOWN - num_cars; i++) {

            print_spacing();

            printf("%c", VERTICAL_CURB);

            // puts spaces in the place of a car
            for (int j = 0; j < CARS_STRING_SIZE; j++) {
                printf("%c", ' ');
            }

            printf("%c", VERTICAL_LINE);

            // puts spaces in the right lane
            // TODO: be able to display oncoming traffic here
            for (int j = 0; j < CARS_STRING_SIZE; j++) {
                printf("%c", ' ');
            }

            printf("%c", VERTICAL_CURB);
            printf("%c", '\n');
        }
    }

}

static void print_intersection_horizontal(struct CAR cars[], int num_cars, int top) {
    // prints the horizontal curb
    print_horizontal_line();

    if (top == TRUE) {

        print_spacing();
        print_intersection_empty();

        // prints the cars
        for (int i = 0; i < CARS_SHOWN && i < num_cars; i++) {
            printf("%c%s%c", ' ', cars[i].car, ' ');
        }

        // printing empty space
        for (int i = 0; i < CARS_SHOWN - num_cars; i++) {
            for (int j = 0; j < CARS_STRING_SIZE; j++) {
                printf("%c", ' ');
            }
        }

        printf("%c", '\n');
    } else {


        // printing empty space
        for (int i = 0; i < CARS_SHOWN - num_cars; i++) {
            for (int j = 0; j < CARS_STRING_SIZE; j++) {
                printf("%c", ' ');
            }
        }

        // prints the cars
        for (int i = 0; i < CARS_SHOWN && i < num_cars; i++) {
            printf("%c%s%c", ' ', cars[i].car, ' ');
        }

        print_intersection_empty();
        print_spacing();

        printf("%c", '\n');
    }
}