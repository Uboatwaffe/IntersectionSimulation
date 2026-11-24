#include <signal.h>
#include <stdlib.h>
#include <unistd.h>
#include "wrappers.h"
#include "statistics.h"
#include "file.h"
#include "defines.c"
#include "functions.h"




/**
 * This field tells the while-loop whether to continue or not
 * volatile - tells the compiler to always check the value in here and not optimise access
 * sig_atomic_t - an integer type that is safe to access even if asynchronous signals occur
 */
volatile static sig_atomic_t stop = FALSE;


/**
 * This function stops the simulation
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
    struct CAR cars[MAX_CARS];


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







    while (carsCount > 0) {

        if (i == 1) {
            for (int j = 0; j < MAX_GENERATED_CARS; j++) {
                generate_car(cars, &carsCount, top, down, left, right, max);
                max++;
                max %= MAX_CARS;
            }
        }


        if (stop == TRUE) {
            if (stop_options(cars, &manual, &stop_every_iteration, &stop, carsCount, seed, top, down, left, right) == FALSE) {
                break;
            };
        }

        if (stop_every_iteration == TRUE) {
            if (short_stop_options(&stop_every_iteration, &manual) == FALSE) {
                break;
            };
        }

        if (i == 0) command = DIRECTION_UP;
        else command = DIRECTION_LEFT;

        print_whole_screen(cars, &carsCount, command, FALSE);
        sleep(INTERVAL);

        for (int j = 0; j < CARS_PER_INTERVAL && !stop; j++) {
            print_whole_screen(cars, &carsCount, command, TRUE);

            sleep(INTERVAL);
        }

        i++;
        i %= 2;
    }

    system("clear");
    print_statistics(manual, top, down, left, right);

    return 0;
}