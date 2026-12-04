#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <unistd.h>

#include "statistics.h"
#include "defines.c"
#include "file.h"



/**
 * This function prints an empty space that is as long as ASCII representation of the car
 */
void print_empty_car(void) {
    for (int i = 0; i < CARS_STRING_SIZE; i++) {
        printf("%c", ' ');
    }
}

/**
 * This function prints the spacing from the left side of the screen
 * Its length is equal to length of left/right direction
 */
void print_spacing(void) {
    for (int j = 0; j < CARS_SHOWN; j++) {
        print_empty_car();
    }
}


/**
 * This function prints the horizontal curb, its used to distinguish where each direction starts/ends
 * Its length is equal to length of left/right direction
 */
void print_horizontal_curb(void) {
    for (int i = 0; i < CARS_SHOWN * CARS_STRING_SIZE; i++) {
        printf("%c", HORIZONTAL_CURB);
    }
}


/**
 * This function prints the horizontal separator, its used to separate the lanes of direction
 * Its length is equal to length of left/right direction
 */
void print_horizontal_separator(void) {
    for (int i = 0; i < CARS_SHOWN * CARS_STRING_SIZE; i++) {
        printf("%c", HORIZONTAL_SEPARATOR);
    }
}


/**
 * This function prints empty space long as (cars width + 2 spaces) times amount of lanes
 * @param lanes amount of lanes in the current simulation
 * @param line flag that tells the function whether to paint the visual help or not
 * @param command variables that tells the program which directions are permitted to go
 */
void print_intersection_empty(const int lanes, const int line, const int command) {

    // depending on the current directions that are going displays visual aid
    if (command == DIRECTION_LEFT || command == DIRECTION_RIGHT) {
        for (int i = 0; i < INTERSECTION_SIZE * lanes + 1; i++) {
            if (line) printf("%c", ' ');
            else printf("%c", ' ');
        }
    } else {
        for (int i = 0; i < INTERSECTION_SIZE * lanes + 1; i++) {
            if (i % 8 == 3 || i % 8 == 5) printf("%c", ' ');
            else printf("%c", ' ');
        }
    }
}

/**
 * This function prints the upper half of the intersection populated with cars
 * @param command current permitted directions
 * @param cars an array of cars
 * @param lane current lane
 */
void print_intersection_with_car_right_and_up(int const command, CAR cars[],const int lane) {

    // only supports right direction
    if (command == DIRECTION_RIGHT || command == DIRECTION_LEFT) {
        for (int i = 0; i < (INTERSECTION_SIZE - 1) / 2 * LANES + LANES + 1; i++) {
            printf("%c", ' ');
        }


        if (cars[lane].start != 0 && cars[lane].sign == FALSE) printf("%c%s%c", ' ', cars[lane].car, ' ');
        else {
            for (int i = 0; i < CARS_STRING_SIZE; i++) {
                printf("%c", ' ');
            }
        }


        for (int i = 1; i < LANES; i++) {
            printf("%c", ' ');
            for (int j = 0; j < CARS_STRING_SIZE; j++) {
                printf("%c", ' ');
            }
        }
        printf("%c", ' ');
    } else if (command == DIRECTION_DOWN || command == DIRECTION_UP) {
        printf("%c", ' ');

        for (int i = 0; i < LANES; i++) {
            if (cars[i].start != 0 && lane == LANES - 1 && cars[i].sign == FALSE) printf("%c%s%c", ' ', cars[i].car, ' ');
            else {
                printf("%s", "       ");
            }
            printf("%c", ' ');
        }

        for (int i = 1; i < (INTERSECTION_SIZE - 1) / 2 * LANES + LANES + 1; i++) {
            if (i % 8 == 3 || i % 8 == 5) printf("%c", ' ');
            else printf("%c", ' ');
        }

    }
}

/**
 * This function prints the lower half of the intersection populated with cars
 * @param command current permitted directions
 * @param cars an array of cars
 * @param lane current lane
 */
void print_intersection_with_car_left_and_down(int const command, CAR cars[], int const lane) {
    if (command == DIRECTION_LEFT || command == DIRECTION_RIGHT) {
        printf("%c", ' ');

        for (int i = 1; i < LANES; i++) {
            printf("%c", ' ');
            for (int j = 0; j < CARS_STRING_SIZE; j++) {
                printf("%c", ' ');
            }
        }

        if (cars[lane].start != 0 && cars[lane].sign == FALSE) printf("%c%s%c", ' ', cars[lane].car, ' ');
        else {
            for (int i = 0; i < CARS_STRING_SIZE; i++) {
                printf("%c", ' ');
            }
        }
        
        for (int i = 0; i < (INTERSECTION_SIZE - 2) / 2 * LANES + LANES + 1; i++) {
            printf("%c", ' ');
        }
    } else if (command == DIRECTION_UP || command == DIRECTION_DOWN) {
        printf("%c", ' ');

        for (int i = 1; i < (INTERSECTION_SIZE - 1) / 2 * LANES + LANES + 1; i++) {
            if (i % 8 == 3 || i % 8 == 5) printf("%c", ' ');
            else printf("%c", ' ');
        }

        for (int i = 0; i < LANES; i++) {
            if (cars[i].start != 0 && lane == 0 && cars[i].sign == FALSE) printf("%c%s%c", ' ', cars[i].car, ' ');
            else {
                printf("%s", "       ");
            }
            printf("%c", ' ');
        }
    }
}



/**
 * This function prints wraps few function, it prints a whole line of curbs interrupted by empty space
 * @param command variables that tells the program which directions are permitted to go
 * @param lanes amount of lanes in the current simulation
 */
void print_horizontal_line_curb(const int lanes, const int command) {
    print_horizontal_curb();
    print_intersection_empty(lanes, FALSE, command);
    print_horizontal_curb();
    printf("%c", '\n');
}


/**
 * This function prints wraps few function, it prints a whole line of separators interrupted by empty space
 * @param lanes amount of lanes in the current simulation
 * @param command variables that tells the program which directions are permitted to go
 */
void print_horizontal_line_separator(const int lanes, const int command) {
    print_horizontal_separator();
    print_intersection_empty(lanes, FALSE, command);
    print_horizontal_separator();
    printf("%c", '\n');
}

/**
 * This function prints out which direction are now permitted to cross the intersection
 * @param signal represents the direction from which the traffic will flow
 */
void display_signal(const int signal) {
    char *direction;
    switch (signal) {
        case DIRECTION_UP:
        case DIRECTION_DOWN:
            direction = "UP and DOWN";
            break;
        case DIRECTION_LEFT:
        case DIRECTION_RIGHT:
            direction = "LEFT and RIGHT";
            break;
        default:
            direction = "NONE";
    }

    print_spacing();
    printf("Currently going: %s", direction);
}


/**
 * This function removes every first car in each lane
 * Its used to delete cars that have left the queue
 * @param cars array of every car travelling in one direction
 * @param carsCount amount of cars in this queue
 * @param direction (redundant) direction which will be modified
 * @param lanes amount of lanes in the simulation
 * @return new size of cars array
 */
int remove_first_cars(CAR cars[], const int carsCount, const int direction, const int lanes) {
    int *deleted = calloc(lanes, sizeof(int));

    if (deleted == NULL && lanes > 0) {
        printf("Memory allocation error\n");
        exit(1);
    }

    int newCount = 0;

    for (int i = 0; i < carsCount; i++) {
        const int lane = cars[i].lane;

        if (cars[i].direction == direction && lane >= 0 && lane < lanes && !deleted[lane] && cars[i].sign == FALSE) {
            deleted[lane] = 1;

            switch (direction) {
                case DIRECTION_UP:
                    calculate_average_wait_top(ADD, time(NULL) - cars[i].start);
                    break;
                case DIRECTION_DOWN:
                    calculate_average_wait_bottom(ADD, time(NULL) - cars[i].start);
                    break;
                case DIRECTION_LEFT:
                    calculate_average_wait_left(ADD, time(NULL) - cars[i].start);
                    break;
                case DIRECTION_RIGHT:
                    calculate_average_wait_right(ADD, time(NULL) - cars[i].start);
                    break;
                default:
                    break;
            }


        } else {
            cars[newCount++] = cars[i];
        }
    }
    free(deleted);

    return newCount;
}


/**
 * This function gets every first car from every lane from specified direction
 * @param cars an array of cars waiting in the queue
 * @param first_cars an array of first cars from each lane
 * @param carsCount amount of cars in the original array
 * @param lanes amount of lanes in the simulation
 * @return amount of oncoming cars (not XXXXX)
 */
int get_first_cars(const CAR cars[], CAR first_cars[], const int carsCount, const int lanes) {

    int newCount = 0;
    int found = FALSE;
    time_t youngest = time(NULL);

    for (int lane = 0; lane < lanes; lane++) {
        youngest = time(NULL);

        for (int i = 0; i < carsCount; i++) {
            if (cars[i].lane == lane && cars[i].start < youngest) {
                found = TRUE;
                youngest = cars[i].start;
                first_cars[lane] = cars[i];
            }
        }

        if (found == TRUE) {
            newCount++;
            found = FALSE;
        }
    }
    return lanes;
}


/**
 * This function updates the main array
 * @param cars main array of every car
 * @param oldCount original size of main array
 * @param up size of array of cars that are on the top
 * @param down size of array of cars that are on the bottom
 * @param left size of array of cars thet are on the left
 * @param right size of array of cars that are on the right
 * @param carsUp array of cars that are on the top
 * @param carsDown array of cars that are on the bottom
 * @param carsLeft array of cars that are on the left
 * @param carsRight array of cars that are on the right
 * @return new size of the main array
 */
int update_main_array(CAR cars[], const int oldCount, const int up, const int down, const int left, const int right, const CAR carsUp[], const CAR carsDown[], const CAR carsLeft[], const CAR carsRight[]) {
    int total = 0;

    for (int i = 0; i < up; i++)
        cars[total++] = carsUp[i];

    for (int i = 0; i < down; i++)
        cars[total++] = carsDown[i];

    for (int i = 0; i < left; i++)
        cars[total++] = carsLeft[i];

    for (int i = 0; i < right; i++)
        cars[total++] = carsRight[i];

    for (int i = total; i < oldCount; i++) {
        cars[i] = (CAR){0};
    }

    return total;
}


/**
 * This function prints small info during the simulation
 * @param carsCount amount of the cars in the simulation
 * @param interval current delay between showing new drawing
 * @param cars_per_interval amount of cars that are permitted to cross the intersection during each direction change
 * @param current_interval number of the current interval
 */
void print_small_statistics(const int carsCount, const int interval, const int cars_per_interval, const int current_interval) {
    print_spacing();
    printf("Amount of cars in the intersection: %d\n", carsCount);
    print_spacing();
    printf("Current interval: %ds\n", interval);
    print_spacing();
    printf("Amount of cars that are coming through the intersection per interval: %d\n", cars_per_interval);

    if (current_interval != 0) {
        print_spacing();
        printf("Current phase is %d out of %d\n", current_interval, CARS_PER_INTERVAL);
    }
}

/**
 * This function generates a car inside specified bounds
 * @param cars an array to which the car will be added
 * @param carsCount amount of cars in the array
 * @param top probability of the car spawning on the top
 * @param down probability of the car spawning on the bottom
 * @param left probability of the car spawning on the left
 * @param right probability of the car spawning on the right
 * @param max id of the car to be created
 */
void generate_car(CAR cars[], int *carsCount, const int top, const int down, const int left, const int right, const int max) {
    CAR demo_car;
    char demo_car_graphic[6];

    const int i = max;

    const int direction_random = rand() % 100;

    if (direction_random < top) {
        demo_car.direction = DIRECTION_UP;
    } else if (direction_random < top + down) {
        demo_car.direction = DIRECTION_DOWN;
    } else if (direction_random < top + down + left) {
        demo_car.direction = DIRECTION_LEFT;
    } else if (direction_random < top + down + left + right) {
        demo_car.direction = DIRECTION_RIGHT;
    } else {
        demo_car.direction = 0;
    }

    switch (demo_car.direction) {
        case DIRECTION_UP:
            demo_car.lane = rand() % TOP_LANES;
            break;
        case DIRECTION_DOWN:
            demo_car.lane = rand() % BOTTOM_LANES;
            break;
        case DIRECTION_LEFT:
            demo_car.lane = rand() % LEFT_LANES;
            break;
        case DIRECTION_RIGHT:
            demo_car.lane = rand() % RIGHT_LANES;
            break;
        default: break;
    }

    demo_car.privileged = rand() % 100 == 1 ? TRUE : FALSE;
    demo_car.start = time(NULL);
    demo_car.sign = FALSE;

    if (demo_car.privileged == TRUE) {
        strcpy(demo_car_graphic, "[!!!]");
    } else {
        if ( i < 10) {
            demo_car_graphic[1] = 'o';
            demo_car_graphic[2] = (char) ((int) '0' + i);
            demo_car_graphic[3] = 'o';
        } else if ( i < 100) {
            demo_car_graphic[1] = (char) ((int) '0' + i / 10);
            demo_car_graphic[2] = '-';
            demo_car_graphic[3] = (char) ((int) '0' + i % 10);
        } else if ( i < 1000) {
            demo_car_graphic[1] = (char) ((int) '0' + i / 100);
            demo_car_graphic[2] = (char) ((int) '0' + i / 10 % 10);
            demo_car_graphic[3] = (char) ((int) '0' + i % 10);
        }
        demo_car_graphic[0] = '[';
        demo_car_graphic[4] = ']';
        demo_car_graphic[5] = '\0';
    }
    strcpy(demo_car.car, demo_car_graphic);

    cars[*carsCount] = demo_car;
    (*carsCount)++;
}

/**
 * This function prints puts cars with the graphic XXXXX in the closed lanes
 * @param cars an array of every car
 * @param carsCount amount of cars in the simulation
 */
void show_closed_lanes(CAR cars[], int *carsCount) {
    CAR demo_car;
    char demo_car_graphic[6];

    demo_car.start = time(NULL);
    demo_car.direction = 0;
    demo_car.privileged = FALSE;
    demo_car.sign = TRUE;
    demo_car_graphic[0] = 'X';
    demo_car_graphic[1] = 'X';
    demo_car_graphic[2] = 'X';
    demo_car_graphic[3] = 'X';
    demo_car_graphic[4] = 'X';
    demo_car_graphic[6] = '\0';

    strcpy(demo_car.car, demo_car_graphic);

    for (int i = 0; i < 4; i++) {
        int dir = 0;
        int lanes = LANES;

        switch (i) {
            case 0:
                dir = DIRECTION_UP;
                lanes = TOP_LANES;
                break;
            case 1:
                dir = DIRECTION_DOWN;
                lanes = BOTTOM_LANES;
                break;
            case 2:
                dir = DIRECTION_LEFT;
                lanes = LEFT_LANES;
                break;
            case 3:
                dir = DIRECTION_RIGHT;
                lanes = RIGHT_LANES;
                break;
            default: break;
        }

        for (int j = 0; j < LANES; j++) {
            if (j >= lanes) {
                demo_car.direction = dir;
                demo_car.lane = j;
                cars[*carsCount] = demo_car;
                (*carsCount)++;
            }
        }
    }
}

/**
 * This function counts how many ghosts cars there are
 * @param cars an array of every car
 * @param carsCount amount of cars in the simulation
 * @return amount of XXXXX cars
 */
int count_sign_cars(CAR cars[],const int carsCount) {
    int counter = 0;
    for (int i = 0; i < carsCount; i++) {
        if (cars[i].sign == TRUE) counter++;
    }
    return counter;
}

/**
 * This function how many closed lanes there are from the specified direction
 * @param direction direction which is to be checked
 * @return amount of closed lanes
 */
int count_ghost_lanes(const int direction) {
    int counter = 0;
    int lanes = LANES;

    switch (direction) {
        case DIRECTION_UP:
            lanes = TOP_LANES;
            break;
        case DIRECTION_DOWN:
            lanes = BOTTOM_LANES;
            break;
        case DIRECTION_LEFT:
            lanes = LEFT_LANES;
            break;
        case DIRECTION_RIGHT:
            lanes = RIGHT_LANES;
            break;
        default: break;
    }


    for (int i = 0; i < LANES; i++) {
        if (i >= lanes) {
            counter++;
        }
    }
    return counter;
}


/**
 * This function sets the game parameters based on the user inputs
 * @param stop_every_iteration flag that stops the simulation every change of signal
 * @param seed seed for the random number generator
 * @param top probability of a car spawning on the top
 * @param down probability of the car spawning on the bottom
 * @param left probability of the car spawning on the left
 * @param right probability of the car spawning on the right
 */
void get_user_decisions(int *stop_every_iteration, int *seed, int *top, int *down, int *left, int *right) {
    char response;

    system("clear");
    printf("Do you want to run the program manually? [y/n] ");
    scanf(" %c", &response);

    if (response == 'y' || response == 'Y') {
        *stop_every_iteration = TRUE;
    }

    printf("Do you want to input your own random seed? [y/n] ");
    scanf(" %c", &response);

    if (response == 'y' || response == 'Y') {
        printf("Input your seed number: ");
        scanf(" %d", seed);
        srand(*seed);
    } else {
        srand(time(NULL));
    }

    printf("Do you want to input your own direction probability? [y/n] ");
    scanf(" %c", &response);

    if (response == 'y' || response == 'Y') {
        int correct = FALSE;

        while (!correct) {
            printf("Top: ");
            scanf(" %d", top);
            printf("Down: ");
            scanf(" %d", down);
            printf("Left: ");
            scanf(" %d", left);
            printf("Right: ");
            scanf(" %d", right);

            if (*top + *down + *left + *right > 100 ) {
                system("clear");
                correct = FALSE;
                printf("The probabilities you have entered exceed 100%%!\nPlease try again\n");
            } else {
                correct = TRUE;
            }
        }
    }
}

/**
 * This function lets the user decide what to do (its called when he stops the simulation)
 * @param cars array that contains every car in the simulation
 * @param manual flag that indicates whether the program was exited by a human or not
 * @param stop_every_iteration flag that stops the simulation every change of signal
 * @param stop flag that stops the program momentarily
 * @param num_cars amount of cars in the simulation
 * @param seed chosen seed
 * @param top probability of a car spawning from the top
 * @param bottom probability of a car spawning from the bottom
 * @param left probability of a car spawning from the left
 * @param right probability of a car spawning from the right
 * @return FALSE if the user decides to exit the program, if not then TRUE
 */
int stop_options(CAR cars[], int *manual, int *stop_every_iteration, volatile sig_atomic_t *stop, const int num_cars, const int seed, const int top, const int bottom, const int left, const int right) {
    char response;

    printf("\n\nYou have stopped the program, what do you want to do?\n");
    printf("\ts - save the simulation\n\te - exit the program\n\tr - resume\n\tm - control the program manually\n");

    scanf(" %c", &response);
    if (response == 's' || response == 'S') {
        if (!save_to_file(cars, num_cars, seed, *manual, top, bottom, left, right)) {
            system("clear");
            printf("Saving to the file was interrupted!\n");
            sleep(INTERVAL);
            exit(2);
        }
        *stop = FALSE;
        *stop_every_iteration = FALSE;
    } else if (response == 'e' || response == 'E') {
        *manual = TRUE;
        return FALSE;
    } else if (response == 'r' || response == 'R') {
        *stop_every_iteration = FALSE;
        *stop = FALSE;
        *manual = FALSE;
    } else if (response == 'm' || response == 'M') {
        *stop_every_iteration = TRUE;
        *stop = FALSE;
    } else {
        exit(2);
    }
    return TRUE;
}

/**
 * This function asks the user whether he wants to load the data from file, handles response
 * @param from_file flag that is passed back to the caller to inform about the user decision
 */
void ask_to_load_from_file(int *from_file) {
    char response;
    printf("Do you want to load from file? [y/n] ");
    scanf(" %c", &response);

    if (response == 'y' || response == 'Y') {
        *from_file = TRUE;
    } else {
        *from_file = FALSE;
    }
}

/**
 * This function decides which directions are now permitted to proceed through the intersection
 * @param cars an array of every car in the simulation
 * @param numCars amount of cars in 'cars' array
 * @param phase current phase
 * @param info info to the system whether there is a privileged car
 * @return direction signal
 */
int get_direction(const CAR cars[], const int numCars, const int phase, int* info) {

    for (int i = 0; i < numCars; i++) {
        if (cars[i].privileged == TRUE) {
            *info = TRUE;
            return cars[i].direction;
        }
    }

    *info = FALSE;
    return phase == 1 ? DIRECTION_LEFT : DIRECTION_UP;
}


/**
 * This function return a populated array containing cars from specified direction
 * @param cars original array of cars
 * @param carsCount amount of cars in the original array
 * @param direction direction from which we populate
 * @param index amount of cars in the new array
 * @return array of cars from specified direction
 */
CAR* populate_array(const CAR cars[], const int carsCount, const int direction, int* index) {
    int counter = 0;

    // counts how many cars are coming from each direction
    for (int i = 0; i < carsCount; i++) {
        if (cars[i].direction == direction) {
            counter++;
        }
    }

    CAR* carsDirection = malloc( counter * sizeof(CAR) );

    if (carsDirection == NULL && direction > 0) {
        printf("Dont have memory for cars\n");
        exit(1);
    }

    int directionCounter = 0;

    // Populates the arrays with cars
    for (int i = 0; i < carsCount; i++) {
        if (cars[i].direction == direction) {
            carsDirection[directionCounter++] = cars[i];
        }
    }
    *index = directionCounter;
    return carsDirection;
}