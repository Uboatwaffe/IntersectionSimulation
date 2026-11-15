#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include "statistics.c"

// BOOLEAN VARIABLES
/**
 * Boolean true
 */
#define TRUE 1

/**
 * Boolean false
 */
#define FALSE 0

// DIRECTION DEFINITIONS
/**
 * Code for signalling that the car is coming from the left
 */
#define DIRECTION_LEFT (-1)
/**
 * Code for signalling that the car is coming from the right
 */
#define DIRECTION_RIGHT (-2)
/**
 * Code for signalling that the car is coming from the top
 */
#define DIRECTION_UP (-3)
/**
 * Code for signalling that the car is coming from the bottom
 */
#define DIRECTION_DOWN (-4)


// SIZE DEFINITIONS
/**
 * Amount of cars that will be shown in each lane in each direction at a single time
 */
#define CARS_SHOWN 5
/**
 * Amount of chars it takes to represent a car
 */
#define CARS_STRING_SIZE 7
/**
 * Amount of chars it takes to represent the whole intersection
 */
#define INTERSECTION_SIZE ((CARS_STRING_SIZE * 2) + 2)


// INTERSECTION ASCII ELEMENTS
/**
 * Char that represents the begging and ending of a direction, it also separates the oncoming traffic
 */
#define VERTICAL_CURB 'I'
/**
 * Char that represents spacing between the vertical lanes
 */
#define VERTICAL_LINE ':'
/**
 * Char that represents the begging and ending of a direction, it also separates the oncoming traffic
 */
#define HORIZONTAL_CURB '~'
/**
 * Char that represents spacing between the horizontal lanes
 */
#define HORIZONTAL_SEPARATOR '-'



/**
 * Struct that has the data of specific car
 */
struct CAR {
    /**
     * This field represents the direction this car is going
     */
    int direction;

    /**
     * This field represents the lane this car is in
     */
    int lane;

    /**
     * This field stores the time when this car was created
     * It is used to calculate how long each car waited
     */
    time_t start;

    /**
     * This field stores the ASCII drawing of this car:
     * [o1o] - id from range 0-9
     * [1-1] - id from range 10-99
     * [111] - id from range 100-999
     */
    char car[6];
};


/**
 * This function prints an empty space that is as long as ASCII representation of the car
 */
static void print_empty_car(void) {
    for (int i = 0; i < CARS_STRING_SIZE; i++) {
        printf("%c", ' ');
    }
}

/**
 * This function prints the spacing from the left side of the screen
 * Its length is equal to length of left/right direction
 */
static void print_spacing(void) {
    for (int j = 0; j < CARS_SHOWN; j++) {
        print_empty_car();
    }
}


/**
 * This function prints the horizontal curb, its used to distinguish where each direction starts/ends
 * Its length is equal to length of left/right direction
 */
static void print_horizontal_curb(void) {
    for (int i = 0; i < CARS_SHOWN * CARS_STRING_SIZE; i++) {
        printf("%c", HORIZONTAL_CURB);
    }
}


/**
 * This function prints the horizontal separator, its used to separate the lanes of direction
 * Its length is equal to length of left/right direction
 */
static void print_horizontal_separator(void) {
    for (int i = 0; i < CARS_SHOWN * CARS_STRING_SIZE; i++) {
        printf("%c", HORIZONTAL_SEPARATOR);
    }
}


/**
 * This function prints empty space long as (cars width + 2 spaces) times amount of lanes
 * @param lanes amount of lanes in the current simulation
 */
static void print_intersection_empty(int lanes, int line, int command) {
    if (command == DIRECTION_LEFT || command == DIRECTION_RIGHT) {
        for (int i = 0; i < INTERSECTION_SIZE * lanes + 1; i++) {
            if (line) printf("%c", VERTICAL_LINE);
            else printf("%c", ' ');
        }
    } else {
        for (int i = 0; i < INTERSECTION_SIZE * lanes + 1; i++) {
            if (i % 8 == 3 || i % 8 == 5) printf("%c", VERTICAL_LINE);
            else printf("%c", ' ');
        }
    }
}


/**
 * This function prints wraps few function, it prints a whole line of curbs interrupted by empty space
 * @param lanes amount of lanes in the current simulation
 */
static void print_horizontal_line_curb(int lanes, int command) {
    print_horizontal_curb();
    print_intersection_empty(lanes, FALSE, command);
    print_horizontal_curb();
    printf("%c", '\n');
}


/**
 * This function prints wraps few function, it prints a whole line of separators interrupted by empty space
 * @param lanes amount of lanes in the current simulation
 */
static void print_horizontal_line_separator(int lanes, int command) {
    print_horizontal_separator();
    print_intersection_empty(lanes, FALSE, command);
    print_horizontal_separator();
    printf("%c", '\n');
}

/**
 * This function prints out which direction are now permitted to cross the intersection
 * @param signal represents the direction from which the traffic will flow
 */
static void display_signal(int signal) {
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
int remove_first_cars(struct CAR cars[], int carsCount, int direction, int lanes) {
    int *deleted = calloc(lanes, sizeof(int));

    if (deleted == NULL && lanes > 0) {
        printf("Memory allocation error\n");
        exit(1);
    }

    int newCount = 0;

    for (int i = 0; i < carsCount; i++) {
        int lane = cars[i].lane;

        if (cars[i].direction == direction && lane >= 0 && lane < lanes && !deleted[lane]) {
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


    return newCount;
}

int get_first_cars(const struct CAR cars[], struct CAR first_cars[], int carsCount, int direction, int lanes) {
    struct CAR* taken_lanes = calloc(lanes, sizeof(struct CAR));

    if (taken_lanes == NULL && lanes > 0) {
        printf("Memory allocation error\n");
        exit(1);
    }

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
        }else {
            print_empty_car();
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
static int update_main_array(struct CAR cars[], int oldCount, int up, int down, int left, int right, struct CAR carsUp[], struct CAR carsDown[], struct CAR carsLeft[], struct CAR carsRight[]) {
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
        cars[i] = (struct CAR){0};
    }

    return total;
}


/**
 * This function prints small info during the simulation
 * @param carsCount amount of the cars in the simulation
 * @param interval current delay between showing new drawing
 * @param cars_per_interval amount of cars that are permitted to cross the intersection during each direction change
 */
void print_small_statistics(int carsCount, int interval, int cars_per_interval) {
    print_spacing();
    printf("Amount of cars in the intersection: %d\n", carsCount);
    print_spacing();
    printf("Current interval: %ds\n", interval);
    print_spacing();
    printf("Amount of cars that are coming through the intersection per interval: %d\n", cars_per_interval);
}

/**
 * This function generates a car inside specified bounds
 * @param cars an array to which the car will be added
 * @param carsCount amount of cars in the array
 * @param top probability of the car spawning on the top
 * @param down probability of the car spawning on the bottom
 * @param left probability of the car spawning on the left
 * @param right probability of the car spawning on the right
 * @param LANES amount of lanes that this simulation has (car can have a lane [0,LANES-1])
 */
void generate_car(struct CAR cars[], int *carsCount, int top, int down, int left, int right, int LANES) {
    struct CAR demo_car;
    char demo_car_graphic[6];

    int i = *carsCount;

    int direction_random = rand() % 100;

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

    demo_car.lane = rand() % LANES;
    demo_car.start = time(NULL);

    if ( i < 10) {
        demo_car_graphic[1] = 'o';
        demo_car_graphic[2] = (char) ((int) '0' + i);
        demo_car_graphic[3] = 'o';
    } else if ( i < 100) {
        demo_car_graphic[1] = (char) ((int) '0' + (i / 10));
        demo_car_graphic[2] = '-';
        demo_car_graphic[3] = (char) ((int) '0' + (i % 10));
    } else if ( i < 1000) {
        demo_car_graphic[1] = (char) ((int) '0' + (i / 100));
        demo_car_graphic[2] = (char) ((int) '0' + ((i / 10)) % 10);
        demo_car_graphic[3] = (char) ((int) '0' + (i % 10));
    }
    demo_car_graphic[0] = '[';
    demo_car_graphic[4] = ']';
    demo_car_graphic[5] = '\0';
    strcpy(demo_car.car, demo_car_graphic);

    cars[i] = demo_car;
    (*carsCount)++;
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

    int correct = FALSE;

    if (response == 'y' || response == 'Y') {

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
 * @param manual flag that indicates whether the program was exited by a human or not
 * @param stop_every_iteration flag that stops the simulation every change of signal
 * @param stop flag that stops the program momentarily
 * @return FALSE if the user decides to exit the program, if not then TRUE
 */
int stop_options(int *manual, int *stop_every_iteration, int *stop) {
    char response;

    printf("\n\nYou have stopped the program, what do you want to do?\n");
    printf("\ts - save the simulation\n\te - exit the program\n\tr - resume\n\tm - control the program manually\n");

    scanf(" %c", &response);
    if (response == 's' || response == 'S') {
        // saving logic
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
