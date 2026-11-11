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
static void print_intersection(const struct CAR cars[], int carsCount) {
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


    print_intersection_vertical(carsUp, up, TRUE);
    print_intersection_horizontal(carsRight, right, TRUE);
    print_intersection_horizontal(carsLeft, left, FALSE);
    print_horizontal_line();
    print_intersection_vertical(carsDown, down, FALSE);
}

int main(void) {
    struct CAR car1;
    struct CAR car2;
    struct CAR car3;
    struct CAR car4;
    struct CAR car5;

    car1.direction = DIRECTION_UP;
    strcpy(car1.car, "[o#o]");

    car2.direction = DIRECTION_DOWN;
    strcpy(car2.car, "[o#o]");

    car3.direction = DIRECTION_LEFT;
    strcpy(car3.car, "[o#o]");

    car4.direction = DIRECTION_RIGHT;
    strcpy(car4.car, "[o#o]");

    car5.direction = DIRECTION_UP;
    strcpy(car5.car, "[o#o]");

    struct CAR cars[5] = {car1, car2, car3, car4, car5};

    print_intersection(cars, 5);

    return 0;
}
