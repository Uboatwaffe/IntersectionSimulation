#include <signal.h>
#include <stdlib.h>
#include <unistd.h>
#include "wrappers.h"
#include "statistics.h"
#include "file.h"
#include "defines.c"
#include "functions.h"

/**
 * This program in its 15/16pt version has been finished on 28/11/2026
 * I have completed all tasks that required and non-required
 * From the bonus tasks I have completed privileged cars
 * @author Maciej Piątek
 */



/**
 * This field tells the while-loop whether to continue or not
 * volatile - tells the compiler to always check the value in here and not optimise access
 * sig_atomic_t - an integer type that is safe to access even if asynchronous signals occur
 */
volatile static sig_atomic_t stop = FALSE;


/**
 * This function stops the simulation and reinstates the listener
 */
static void stop_simulation() {
    stop = TRUE;
    signal(SIGINT, stop_simulation);
}


/**
 * This function is the main function
 * @return 0 if everything went correct, 1 if malloc hadn't given the necessary memory, 2 if there is user error
 */
int main(void) {
    int command = DIRECTION_UP;
    int stop_every_iteration = FALSE;
    int carsCount = MAX_CARS_ON_START;
    int manual = FALSE;
    int seed = 0;
    int top = 25, down = 25, left = 25, right = 25;
    int i = 0;
    int from_file = FALSE;
    int max = 0;
    int k = 0;
    int info;
    int full_phase = 0;
    CAR cars[MAX_CARS];

    // This captures Ctrl+C
    signal(SIGINT, stop_simulation);

    ask_to_load_from_file(&from_file);

    if (from_file == TRUE) {
        load_from_file(cars, &carsCount, &seed, &stop_every_iteration, &top, &down, &left, &right);
    } else {
        get_user_decisions(&stop_every_iteration, &seed, &top, &down, &left, &right);

        for (int j = 0; j < carsCount; j++) {
            generate_car(cars, &k, top, down, left, right, max);
            max++;
        }
    }

    // Generates XXXXX in closed lanes
    for (int j = 0; j < CARS_SHOWN + 1; j++) show_closed_lanes(cars, &carsCount);

    while (carsCount - count_sign_cars(cars, carsCount) > 0) {
        full_phase = 0;

        // Generates specified amount of cars every second cycle
        if (i == 1) {
            for (int j = 0; j < MAX_GENERATED_CARS; j++) {
                generate_car(cars, &carsCount, top, down, left, right, max);
                max++;
                max %= MAX_CARS;
            }
        }

        // Logic that handles user stoppage
        if (stop == TRUE) {
            if (stop_options(cars, &manual, &stop_every_iteration, &stop, carsCount, seed, top, down, left, right) == FALSE) {
                break;
            }
        }else if (stop_every_iteration == TRUE) {
            if (short_stop_options(&stop_every_iteration, &manual) == FALSE) {
                break;
            }
        }


        // Simple signal change
        command = get_direction(cars, carsCount, i, &info);

        // Prints the intersection with nothing happening
        print_whole_screen(cars, &carsCount, command, FALSE ,0, info, FALSE);
        sleep(INTERVAL);


        int changed_command = command;

        // Prints the intersection with the cars passing through
        for (int j = 0;(info == TRUE || j < CARS_PER_INTERVAL ) && !stop && changed_command == command; j++) {
            changed_command = get_direction(cars, carsCount, i, &info);

            if (command != changed_command) {
                changed_command = command;
                break;
            }

            full_phase++;

            print_whole_screen(cars, &carsCount, command, TRUE, j + 1, info, FALSE);
            sleep(INTERVAL);
            print_whole_screen(cars, &carsCount, command, FALSE, j + 1, info, TRUE);
            sleep(INTERVAL);
        }

        // prevents locking direction when forced due to privileged car
        full_phase >= CARS_PER_INTERVAL ? i++ : i;

        i %= 2;
    }

    system("clear");
    print_statistics(manual, top, down, left, right);

    return 0;
}