#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>


#include "print.c"

#define LANES 2
#define INTERVAL 2
#define CARS_PER_INTERVAL 1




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

    car1.direction = DIRECTION_DOWN;
    car1.lane = 0;
    car1.start = time(NULL);
    strcpy(car1.car, "[o1o]");

    car2.direction = DIRECTION_DOWN;
    car2.lane = 0;
    car2.start = time(NULL);
    strcpy(car2.car, "[o2o]");

    car3.direction = DIRECTION_UP;
    car3.lane = 1;
    car3.start = time(NULL);
    strcpy(car3.car, "[o3o]");

    car4.direction = DIRECTION_UP;
    car4.lane = 0;
    car4.start = time(NULL);
    strcpy(car4.car, "[o4o]");

    car5.direction = DIRECTION_UP;
    car5.lane = 1;
    car5.start = time(NULL);
    strcpy(car5.car, "[o5o]");

    car6.direction = DIRECTION_RIGHT;
    car6.lane = 0;
    car6.start = time(NULL);
    strcpy(car6.car, "[o6o]");

    car7.direction = DIRECTION_RIGHT;
    car7.lane = 0;
    car7.start = time(NULL);
    strcpy(car7.car, "[o7o]");

    car8.direction = DIRECTION_LEFT;
    car8.lane = 0;
    car8.start = time(NULL);
    strcpy(car8.car, "[o8o]");

    car9.direction = DIRECTION_DOWN;
    car9.lane = 0;
    car9.start = time(NULL);
    strcpy(car9.car, "[o9o]");


    struct CAR cars[9] = {car1, car2, car3, car4, car5, car6, car7, car8, car9};

    int carsCount = sizeof(cars) / sizeof(cars[0]);
    int i = 0;
    int command = DIRECTION_UP;

    char response;

    system("clear");
    printf("Do you want to run the program manually? [y/n] ");
    scanf(" %c", &response);

    if (response == 'y' || response == 'Y') {

        while (response != 'n' && response != 'N') {


            switch (i) {
                case 0:
                    command = DIRECTION_UP;
                    break;
                case 1:
                    command = DIRECTION_LEFT;
                    break;
            }

            system("clear");

            print_intersection(cars, &carsCount, LANES);
            printf("\n");
            display_signal(command);
            printf("\n");
            print_spacing();
            printf("Amount of cars in the intersection: %d", carsCount);
            printf("\n");


            sleep(INTERVAL);

            for (int j = 0; j < CARS_PER_INTERVAL; j++) {
                system("clear");

                print_intersection_mid_phase(cars, &carsCount, LANES, command);
                printf("\n");
                display_signal(command);
                printf("\n");
                print_spacing();
                printf("Amount of cars in the intersection: %d", carsCount);
                printf("\n");


                sleep(INTERVAL);
            }

            printf("\n");
            printf("Do you want to continue? [y/n] ");
            scanf(" %c", &response);
            printf("\n");


            i++;
            i %= 2;
        }
        system("clear");
        print_statistics(TRUE);

    } else {
        while (carsCount > 0) {

            switch (i) {
                case 0:
                    command = DIRECTION_UP;
                    break;
                case 1:
                    command = DIRECTION_LEFT;
                    break;
            }

            system("clear");

            print_intersection(cars, &carsCount, LANES);
            printf("\n");
            display_signal(command);
            printf("\n");
            print_spacing();
            printf("Amount of cars in the intersection: %d", carsCount);
            printf("\n");


            sleep(INTERVAL);

            for (int j = 0; j < CARS_PER_INTERVAL; j++) {
                system("clear");

                print_intersection_mid_phase(cars, &carsCount, LANES, command);
                printf("\n");
                display_signal(command);
                printf("\n");
                print_spacing();
                printf("Amount of cars in the intersection: %d", carsCount);
                printf("\n");

                sleep(INTERVAL);
            }

            i++;
            i %= 2;
        }

        system("clear");


        print_statistics(FALSE);
    }






    return 0;
}
