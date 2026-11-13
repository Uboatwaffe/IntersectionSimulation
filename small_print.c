#include <stdio.h>
#include <time.h>

#define TRUE 1
#define FALSE 0

#define DIRECTION_LEFT (-1)
#define DIRECTION_RIGHT (-2)
#define DIRECTION_UP (-3)
#define DIRECTION_DOWN (-4)

#define CARS_SHOWN 5
#define CARS_STRING_SIZE 7

#define VERTICAL_CURB 'I'
#define VERTICAL_LINE ':'

#define HORIZONTAL_CURB '~'
#define HORIZONTAL_SEPARATOR '-'

#define INTERSECTION_SIZE ((CARS_STRING_SIZE * 2) + 3)

struct CAR {
    int direction;
    int lane;
    time_t start;
    char car[6];
};

static void print_empty_car(void) {
    for (int i = 0; i < CARS_STRING_SIZE; i++) {
        printf("%c", ' ');
    }
}


static void print_spacing(void) {
    // prints the spacing from the left side of the screen
    for (int j = 0; j < CARS_SHOWN; j++) {
        print_empty_car();
    }
}


static void print_horizontal_curb(void) {
    for (int i = 0; i < CARS_SHOWN * CARS_STRING_SIZE; i++) {
        printf("%c", HORIZONTAL_CURB);
    }
}


static void print_horizontal_separator(void) {
    for (int i = 0; i < CARS_SHOWN * CARS_STRING_SIZE; i++) {
        printf("%c", HORIZONTAL_SEPARATOR);
    }
}


static void print_intersection_empty(int lanes) {
    for (int i = 0; i < INTERSECTION_SIZE * lanes; i++) {
        printf("%c", ' ');
    }
}


static void print_horizontal_line_curb(int lanes) {
    print_horizontal_curb();
    print_intersection_empty(lanes);
    print_horizontal_curb();
    printf("%c", '\n');
}

static void print_horizontal_line_separator(int lanes) {
    print_horizontal_separator();
    print_intersection_empty(lanes);
    print_horizontal_separator();
    printf("%c", '\n');
}

