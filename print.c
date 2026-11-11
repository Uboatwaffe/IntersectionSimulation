#include <stdio.h>

#define CARS_SHOWN 3
#define CARS_STRING_SIZE 7

#define VERTICAL_CURB 'I'
#define VERTICAL_LINE 'I'

#define HORIZONTAL_CURB '-'

#define INTERSECTION_SIZE ((CARS_STRING_SIZE * 2) + 3)

static void print_spacing(void) {
    // prints the spacing from the left side of the screen
    for (int j = 0; j < CARS_SHOWN * CARS_STRING_SIZE; j++) {
        printf("%c", ' ');
    }
}

static void print_horizontal_curb(void) {
    for (int i = 0; i < CARS_SHOWN * CARS_STRING_SIZE; i++) {
        printf("%c", HORIZONTAL_CURB);
    }
}

static void print_intersection(void) {
    for (int i = 0; i < INTERSECTION_SIZE; i++) {
        printf("%c", ' ');
    }
}

static void print_horizontal_line(void) {
    print_horizontal_curb();
    print_intersection();
    print_horizontal_curb();
    printf("%c", '\n');
}