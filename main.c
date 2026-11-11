#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "print.c"

#define DIRECTION_LEFT (-1)
#define DIRECTION_RIGHT (-2)
#define DIRECTION_UP (-3)
#define DIRECTION_DOWN (-4)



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
    struct CAR car3;
    struct CAR car4;

    car1.direction = DIRECTION_UP;
    strcpy(car1.car, "[o#o]");

    car2.direction = DIRECTION_DOWN;
    strcpy(car2.car, "[o#o]");

    car3.direction = DIRECTION_LEFT;
    strcpy(car3.car, "[o#o]");

    car4.direction = DIRECTION_RIGHT;
    strcpy(car4.car, "[o#o]");

    struct CAR cars[4] = {car1, car2, car3, car4};

    print_crossing(cars);

    return 0;
}
