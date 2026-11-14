#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>
#include "print.c"

/**
 * Amount of lanes that the program shall paint
 */
#define LANES 2

/**
 * The amount of delay in s between every new paint
 */
#define INTERVAL 2

/**
 * Amount of cars that are permitted to cross the intersection during a direction change
 */
#define CARS_PER_INTERVAL 2

/**
 * Amount of cars that are generated on the beginning of the simulation
 */
#define MAX_CARS_ON_START 25

/**
 * Maximal amount of cars that are permitted to exist in the simulation at a single time
 */
#define MAX_CARS 1000

/**
 * Amount of cars generated every second interval
 */
#define MAX_GENERATED_CARS 2



/**
 * This field tells the while-loop whether to continue or not
 * volatile - tells the compiler to always check the value in here and not optimise access
 * sig_atomic_t - an integer type that is safe to access even if asynchrous signals occur
 */
volatile sig_atomic_t stop = FALSE;


/**
 * This function stops the simulation
 */
void stop_simulation() {
    stop = TRUE;
}


/**
 * This function is the main function
 * @return 0 if everything went correct, 1 if malloc hadn't given the necessary memory, 2 if there is user error
 */
int main(void) {
    signal(SIGINT, stop_simulation);

    int command = DIRECTION_UP;
    int stop_every_iteration = FALSE;
    char response;
    int carsCount = 0;
    int manual = FALSE;


    system("clear");
    printf("Do you want to run the program manually? [y/n] ");
    scanf(" %c", &response);

    if (response == 'y' || response == 'Y') {
        stop_every_iteration = TRUE;
    }

    printf("Do you want to input your own random seed? [y/n] ");
    scanf(" %c", &response);

    if (response == 'y' || response == 'Y') {
        int seed;
        printf("Input your seed number: ");
        scanf(" %d", &seed);
        srand(seed);
    } else {
        srand(time(NULL));
    }

    printf("Do you want to input your own direction probability? [y/n] ");
    scanf(" %c", &response);

    int top = 25, down = 25, left = 25, right = 25;
    int correct = FALSE;

    if (response == 'y' || response == 'Y') {

        while (!correct) {
            printf("Top: ");
            scanf(" %d", &top);
            printf("Down: ");
            scanf(" %d", &down);
            printf("Left: ");
            scanf(" %d", &left);
            printf("Right: ");
            scanf(" %d", &right);

            if (top + down + left + right > 100 ) {
                system("clear");
                correct = FALSE;
                printf("The probabilities you have entered exceed 100%%!\nPlease try again\n");
            } else {
                correct = TRUE;
            }
        }
    }

    struct CAR cars[MAX_CARS];





    for (int i = 0; i < MAX_CARS_ON_START; i++) {
        generate_car(cars, &carsCount, top, down, left, right, LANES);
    }

    int i = 0;

    while (carsCount > 0) {

        if (i == 1) {
            for (int j = 0; j < MAX_GENERATED_CARS; j++) {
                generate_car(cars, &carsCount, top, down, left, right, LANES);
            }
        }

        if (stop == TRUE) {
            printf("\n\nYou have stopped the program, what do you want to do?\n");
            printf("\ts - save the simulation\n\te - exit the program\n\tr - resume\n\tm - control the program manually\n");

            scanf(" %c", &response);
            if (response == 's' || response == 'S') {
                // saving logic
            } else if (response == 'e' || response == 'E') {
                manual = TRUE;
                break;
            } else if (response == 'r' || response == 'R') {
                stop_every_iteration = FALSE;
                stop = FALSE;
                manual = FALSE;
            } else if (response == 'm' || response == 'M') {
                stop_every_iteration = TRUE;
                stop = FALSE;
            } else {
                exit(2);
            }

        }

        if (stop_every_iteration == TRUE) {
            printf("\n");
            printf("Do you want to continue? [y/n] ");
            scanf(" %c", &response);
            printf("\n");

            if (response == 'n' || response == 'N') {
                break;
            }
        }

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
        print_small_statistics(carsCount, INTERVAL, CARS_PER_INTERVAL);


        sleep(INTERVAL);

        for (int j = 0; j < CARS_PER_INTERVAL && !stop; j++) {
            system("clear");

            print_intersection_mid_phase(cars, &carsCount, LANES, command);
            printf("\n");
            display_signal(command);
            printf("\n");
            print_small_statistics(carsCount, INTERVAL, CARS_PER_INTERVAL);


            sleep(INTERVAL);
        }

        i++;
        i %= 2;
    }

    system("clear");


    print_statistics(manual, top, down, left, right);

    return 0;
}