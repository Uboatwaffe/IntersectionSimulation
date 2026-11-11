#include <stdio.h>
#include <string.h>
#include "print.c"

#define TRUE 1
#define FALSE 0

#define DIRECTION_LEFT (-1)
#define DIRECTION_RIGHT (-2)
#define DIRECTION_UP (-3)
#define DIRECTION_DOWN (-4)



struct CAR {
    int direction;
    char car[5];
};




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

        for (int i = 0; i < CARS_SHOWN * CARS_STRING_SIZE; i++) {
            printf("%c", ' ');
        }

        for (int i = 0; i < INTERSECTION_SIZE; i++) {
            printf("%c", ' ');
        }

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

        for (int i = 0; i < INTERSECTION_SIZE; i++) {
            printf("%c", ' ');
        }

        for (int i = 0; i < CARS_SHOWN * CARS_STRING_SIZE; i++) {
            printf("%c", ' ');
        }

        printf("%c", '\n');
    }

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
static void print_crossing(const struct CAR cars[]) {
    print_intersection_vertical(cars, 2, TRUE);
    print_intersection_horizontal(cars, 2, TRUE);
    print_intersection_horizontal(cars, 2, FALSE);
    print_horizontal_line();
    print_intersection_vertical(cars, 2, FALSE);

}

int main(void) {
    struct CAR car1;
    struct CAR car2;

    car1.direction = DIRECTION_UP;
    strcpy(car1.car, "[o#o]");

    car2.direction = DIRECTION_UP;
    strcpy(car2.car, "[o#o]");

    struct CAR cars[2] = {car1, car2};

    print_crossing(cars);

    return 0;
}
