#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "print.c"

#define INTERVAL 2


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

    sleep(INTERVAL);

    system("clear");
}

/*
 * IDEA:
 * 1a pokazuje skrzyżowanie
 *
 * pętla {
 *      2a zmiana syganłu
 *
 *      pętla {
 *          3a pokazuje środek skrzyżowania dla jednej lini samochodów
 *             boki skrzyżownia zaktualizowane bo bez pierwszych samochodów
 *          3b powtarzam tak długo jak w ustawieniach
 *      }
 *
 *      2b powtarzam aż do przerwania
 * }
 *
 * 1b wyświetlam statystyki
 *  KONIEC
 */

int main(void) {

    // TODO: generate the cars position randomly
    struct CAR car1;
    struct CAR car2;
    struct CAR car3;
    struct CAR car4;
    struct CAR car5;
    struct CAR car6;
    struct CAR car7;
    struct CAR car8;
    struct CAR car9;
    struct CAR car10;
    struct CAR car11;
    struct CAR car12;

    car1.direction = DIRECTION_DOWN;
    car1.lane = 0;
    strcpy(car1.car, "[o1o]");

    car2.direction = DIRECTION_DOWN;
    car2.lane = 0;
    strcpy(car2.car, "[o2o]");

    car3.direction = DIRECTION_DOWN;
    car3.lane = 1;
    strcpy(car3.car, "[o3o]");

    car4.direction = DIRECTION_DOWN;
    car4.lane = 0;
    strcpy(car4.car, "[o4o]");

    car5.direction = DIRECTION_DOWN;
    car5.lane = 1;
    strcpy(car5.car, "[o5o]");

    car6.direction = DIRECTION_RIGHT;
    car6.lane = 1;
    strcpy(car6.car, "[o6o]");

    car7.direction = DIRECTION_LEFT;
    car7.lane = 1;
    strcpy(car7.car, "[o7o]");

    car8.direction = DIRECTION_RIGHT;
    car8.lane = 0;
    strcpy(car8.car, "[o8o]");

    car9.direction = DIRECTION_LEFT;
    car9.lane = 1;
    strcpy(car9.car, "[o9o]");


    struct CAR cars[] = {car1, car2, car3, car4, car5};

    print_intersection(cars, sizeof(cars) / sizeof(cars[0]), 2);

    return 0;
}
